#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/general.hpp>

using namespace geode::prelude;

// url: ranked list from a website. query/demon: GD server search (not a ranking)
struct List { const char* name; const char* url; const char* query; int demon; };

static const List LISTS[] = {
    {"Platformer List", "https://pemonlist.com/api/list?limit=150", "", 0},
    {"Challenge List", "https://challengelist.gd/api/v1/demons/?limit=100", "", 0},
    {"Nine Circles", nullptr, "nine circles", 0},
    {"Impossible Levels", nullptr, "impossible", 0},
    {"Physically Impossible", nullptr, "physically impossible", 0},
    {"Easy Demons", nullptr, "", 1},
    {"Medium Demons", nullptr, "", 2},
    {"Hard Demons", nullptr, "", 3},
    {"Insane Demons", nullptr, "", 4},
    {"Extreme Demons by Likes", nullptr, "", 5},
    {"2 Player", nullptr, "2 player", 0},
    {"Future Demons", nullptr, "future demons", 0},
    {"Upcoming", nullptr, "upcoming", 0},
    {"Wave Challenge", nullptr, "wave challenge", 0},
    {"Ship Challenge", nullptr, "ship challenge", 0},
    {"Ball Challenge", nullptr, "ball challenge", 0},
    {"UFO Challenge", nullptr, "ufo challenge", 0},
    {"Spider Challenge", nullptr, "spider challenge", 0},
    {"Swing Challenge", nullptr, "swing challenge", 0},
    {"Robot Challenge", nullptr, "robot challenge", 0},
    {"Timings", nullptr, "timings", 0},
    {"Spam Challenge", nullptr, "spam challenge", 0},
    {"Memory", nullptr, "memory", 0},
    {"Nerve Control", nullptr, "nerve control", 0},
    {"Unrated Demon", nullptr, "unrated demon", 0},
    {"Underrated", nullptr, "underrated", 0},
    {"Hardest Coins", nullptr, "hardest coins", 0},
    {"Platformer Challenge", nullptr, "platformer challenge", 0},
    {"Silent", nullptr, "silent", 0},
};

struct Level { std::string name; std::string creator; int id; Ref<GJGameLevel> info = nullptr; };

class ListScene : public CCLayer, public LevelManagerDelegate {
    static constexpr int PER_PAGE = 10;
    static constexpr float W = 356.f, H = 220.f;

    int m_index = -1; // -1 shows the menu of lists
    int m_page = 0;
    std::vector<Level> m_levels;
    async::TaskHolder<web::WebResponse> m_task;
    std::string m_key;
    GJListLayer* m_frame = nullptr;
    CCNode* m_rows = nullptr;
    CCLabelBMFont* m_status = nullptr;
    CCLabelBMFont* m_count = nullptr;

    bool isSearch() { return m_index >= 0 && !LISTS[m_index].url; }
    int total() {
        return m_index < 0 ? static_cast<int>(std::size(LISTS)) : static_cast<int>(m_levels.size());
    }
    int first() { return isSearch() ? 0 : m_page * PER_PAGE; }

    static CCMenu* makeMenu() {
        auto menu = CCMenu::create();
        menu->ignoreAnchorPointForPosition(false);
        menu->setAnchorPoint({0.f, 0.f});
        menu->setPosition({0.f, 0.f});
        return menu;
    }

    static void label(CCNode* parent, std::string const& text, char const* font, CCPoint pos, float scale, float maxWidth) {
        auto node = CCLabelBMFont::create(text.c_str(), font);
        node->setAnchorPoint({0.f, .5f});
        node->setPosition(pos);
        node->limitLabelWidth(maxWidth, scale, .1f);
        parent->addChild(node);
    }

    void button(CCSprite* sprite, SEL_MenuHandler handler, CCMenu* menu, CCPoint pos, int tag = 0) {
        auto item = CCMenuItemSpriteExtra::create(sprite, this, handler);
        item->setPosition(pos);
        item->setTag(tag);
        menu->addChild(item);
    }

    static std::string face(GJGameLevel* level) {
        if (level->m_stars.value() == 10) {
            int frame = 6; // hard
            switch (level->m_demonDifficulty) {
                case 3: frame = 7; break;  // easy
                case 4: frame = 8; break;  // medium
                case 5: frame = 9; break;  // insane
                case 6: frame = 10; break; // extreme
            }
            return fmt::format("difficulty_{:02}_btn2_001.png", frame);
        }
        if (level->m_autoLevel) return "difficulty_auto_btn_001.png";
        int average = std::clamp(static_cast<int>(level->getAverageDifficulty()), 0, 5);
        return fmt::format("difficulty_{:02}_btn_001.png", average);
    }

    void refresh() {
        m_rows->removeAllChildren();
        int begin = first();
        int end = std::min(begin + PER_PAGE, total());
        float rowH = m_index < 0 ? H / 3 : 90.f;
        float height = std::max(H, rowH * (end - begin));

        // anchor at 0,0 keeps the clipping area in the right place
        auto scroll = ScrollLayer::create({W, H});
        scroll->setAnchorPoint({0.f, 0.f});
        scroll->setPosition({0.f, 0.f});
        auto content = scroll->m_contentLayer;
        content->setContentSize({W, height});
        auto menu = makeMenu();

        for (int i = begin; i < end; i++) {
            float y = height - rowH * (i - begin + 1);
            auto bg = CCLayerColor::create(
                i % 2 ? ccColor4B{194, 114, 62, 255} : ccColor4B{161, 88, 44, 255}, W, rowH - 1.f
            );
            bg->setPosition({0.f, y});
            content->addChild(bg);

            if (m_index < 0) {
                label(bg, LISTS[i].name, "bigFont.fnt", {16.f, rowH / 2}, .8f, 245.f);
            } else {
                auto const& level = m_levels[i];
                auto rank = isSearch() ? level.name : fmt::format("#{} {}", i + 1, level.name);
                label(bg, rank, "bigFont.fnt", {70.f, 68.f}, .75f, 270.f);
                auto creator = level.creator;
                if (level.info) {
                    auto sprite = CCSprite::createWithSpriteFrameName(face(level.info).c_str());
                    sprite->setPosition({36.f, 52.f});
                    bg->addChild(sprite);
                    creator = std::string(level.info->m_creatorName);
                    label(bg, fmt::format("{} stars", level.info->m_stars.value()), "bigFont.fnt", {10.f, 14.f}, .4f, 55.f);
                    label(bg, fmt::format("{} downloads", level.info->m_downloads), "bigFont.fnt", {70.f, 18.f}, .35f, 140.f);
                }
                if (!creator.empty())
                    label(bg, "By " + creator, "goldFont.fnt", {70.f, 44.f}, .65f, 190.f);
                if (level.id > 0)
                    label(bg, fmt::format("ID {}", level.id), "chatFont.fnt", {215.f, 18.f}, .5f, 60.f);
            }
            button(ButtonSprite::create("View", "bigFont.fnt", "GJ_button_01.png", .8f),
                menu_selector(ListScene::onView), menu, {W - 42.f, y + rowH / 2 - (m_index < 0 ? 0.f : 8.f)}, i);
        }
        content->addChild(menu);
        m_rows->addChild(scroll);
        scroll->moveToTop();

        m_count->setString(fmt::format("Page {}", m_page + 1).c_str());
        m_status->setVisible(total() == 0);
    }

    void request(GJSearchObject* search) {
        m_key = search->getKey();
        auto manager = GameLevelManager::get();
        manager->m_levelManagerDelegate = this;
        manager->getOnlineLevels(search);
    }

    // asks GD for the levels on this page so ratings and creators are real
    void loadPage() {
        if (m_index < 0) return refresh();
        auto const& list = LISTS[m_index];
        if (isSearch()) {
            m_levels.clear();
            this->parse(Mod::get()->getSavedValue<std::string>(list.name));
            if (m_levels.empty()) {
                m_status->setString("Loading...");
                refresh();
                auto search = GJSearchObject::create(SearchType::MostLiked);
                search->m_searchQuery = list.query;
                if (list.demon) {
                    search->m_difficulty = "-2";
                    search->m_demonFilter = static_cast<decltype(search->m_demonFilter)>(list.demon);
                }
                search->m_page = m_page;
                return request(search);
            }
            // a pasted list replaces the search
            auto start = std::min<size_t>(m_page * PER_PAGE, m_levels.size());
            auto stop = std::min<size_t>(start + PER_PAGE, m_levels.size());
            m_levels = std::vector<Level>(m_levels.begin() + start, m_levels.begin() + stop);
        }
        refresh();
        std::string ids;
        for (int i = first(); i < std::min(first() + PER_PAGE, total()); i++)
            if (m_levels[i].id > 0) ids += (ids.empty() ? "" : ",") + std::to_string(m_levels[i].id);
        if (!ids.empty()) request(GJSearchObject::create(SearchType::Type19, ids));
    }

    void loadLevelsFinished(CCArray* levels, char const* key) override {
        if (m_key != key) return;
        bool fill = m_levels.empty();
        for (auto level : CCArrayExt<GJGameLevel*>(levels)) {
            int id = level->m_levelID.value();
            if (fill) m_levels.push_back({std::string(level->m_levelName), "", id, level});
            else for (auto& entry : m_levels) if (entry.id == id) entry.info = level;
        }
        refresh();
    }

    void loadLevelsFailed(char const* key) override {
        if (m_key == key) m_status->setString("No levels found");
    }

    void add(matjson::Value const& json) {
        auto const& array = json.contains("data") ? json["data"] : json;
        if (!array.isArray()) return;
        for (auto const& item : array) {
            if (m_levels.size() >= 150) break;
            auto name = item["name"].asString().unwrapOr("");
            if (name.empty()) continue;
            m_levels.push_back({name, "", static_cast<int>(item["level_id"].asInt().unwrapOr(0))});
        }
    }

    void fetch(std::string const& url, bool secondPage) {
        m_task.spawn(web::WebRequest().get(url), [this, secondPage](web::WebResponse res) {
            auto json = res.json();
            if (!res.ok() || !json) return m_status->setString("Could not load list");
            this->add(json.unwrap());
            std::string base = LISTS[m_index].url;
            if (!secondPage && m_levels.size() == 100 && base.find("limit=100") != std::string::npos)
                return this->fetch(base.substr(0, base.find('?')) + "?limit=50&after=100", true);
            m_status->setString("No levels found");
            this->loadPage();
        });
    }

    // one level per line: Name, ID (top of the list first)
    void parse(std::string const& text) {
        m_levels.clear();
        std::istringstream lines(text);
        std::string line;
        while (m_levels.size() < 150 && std::getline(lines, line)) {
            auto comma = line.rfind(',');
            if (comma == std::string::npos) continue;
            auto digits = line.substr(comma + 1);
            std::erase_if(digits, [](char c) { return c < '0' || c > '9'; });
            auto id = numFromString<int>(digits).unwrapOr(0);
            m_levels.push_back({line.substr(0, comma), "", id});
        }
    }

    bool init(int index) {
        if (!CCLayer::init()) return false;
        m_index = index;
        auto win = CCDirector::get()->getWinSize();
        this->addChild(createLayerBG(), -1);

        auto title = index < 0 ? "Level Lists" : LISTS[index].name;
        m_frame = GJListLayer::create(nullptr, title, {191, 114, 62, 255}, W, H, 0);
        m_frame->setPosition({(win.width - W) / 2, (win.height - H) / 2 - 5.f});
        this->addChild(m_frame);
        m_rows = CCNode::create();
        m_frame->addChild(m_rows);

        m_status = CCLabelBMFont::create("Loading...", "bigFont.fnt");
        m_status->setScale(.5f);
        m_status->setPosition({W / 2, H / 2});
        m_frame->addChild(m_status, 5);

        m_count = CCLabelBMFont::create("", "goldFont.fnt");
        m_count->setAnchorPoint({1.f, 1.f});
        m_count->setScale(.5f);
        m_count->setPosition({win.width - 7.f, win.height - 3.f});
        this->addChild(m_count);

        auto menu = makeMenu();
        this->addChild(menu);
        button(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), menu_selector(ListScene::onBack), menu, {25.f, win.height - 25.f});
        button(CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png"), menu_selector(ListScene::onPrev), menu, {25.f, win.height / 2});
        auto next = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        next->setFlipX(true);
        button(next, menu_selector(ListScene::onNext), menu, {win.width - 25.f, win.height / 2});

        if (isSearch()) {
            auto paste = ButtonSprite::create("Paste", "bigFont.fnt", "GJ_button_02.png", .8f);
            paste->setScale(.7f);
            button(paste, menu_selector(ListScene::onPaste), menu, {win.width - 40.f, 25.f});
        }

        this->setKeypadEnabled(true);
        if (index >= 0 && LISTS[index].url) {
            refresh();
            this->fetch(LISTS[index].url, false);
        } else {
            this->loadPage();
        }
        return true;
    }

    void turn(int step) {
        int pages = std::max(1, (total() + PER_PAGE - 1) / PER_PAGE);
        if (isSearch()) m_page = std::max(0, m_page + step);
        else m_page = (m_page + step + pages) % pages;
        loadPage();
    }
    void onPrev(CCObject*) { turn(-1); }
    void onNext(CCObject*) { turn(1); }

    void onPaste(CCObject*) {
        auto text = utils::clipboard::read();
        m_levels.clear();
        this->parse(text);
        if (m_levels.empty())
            FLAlertLayer::create("Nothing added", "Copy lines like: Name, 12345", "OK")->show();
        else
            Mod::get()->setSavedValue<std::string>(LISTS[m_index].name, text);
        m_page = 0;
        loadPage();
    }

    void onView(CCObject* sender) {
        int i = sender->getTag();
        if (m_index < 0) return open(i);
        auto const& level = m_levels[i];
        CCScene* scene = nullptr;
        if (level.info) scene = LevelInfoLayer::scene(level.info, false);
        else if (level.id > 0)
            scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::Search, std::to_string(level.id)));
        if (scene) CCDirector::get()->pushScene(CCTransitionFade::create(.5f, scene));
    }

    void onBack(CCObject*) {
        CCDirector::get()->popSceneWithTransition(.5f, PopTransition::kPopTransitionFade);
    }
    void keyBackClicked() override { onBack(nullptr); }

public:
    ~ListScene() {
        auto manager = GameLevelManager::get();
        if (manager->m_levelManagerDelegate == this) manager->m_levelManagerDelegate = nullptr;
    }

    static void open(int index) {
        auto layer = new ListScene();
        if (!layer->init(index)) return delete layer;
        layer->autorelease();
        auto scene = CCScene::create();
        scene->addChild(layer);
        CCDirector::get()->pushScene(CCTransitionFade::create(.5f, scene));
    }
};

// Adds the star to Global List Integration's demonlist screen
static bool isDemonlist(CCNode* node) {
    if (auto label = typeinfo_cast<CCLabelBMFont*>(node))
        if (std::string(label->getString()) == "Global Demonlist") return true;
    for (auto child : CCArrayExt<CCNode*>(node->getChildren()))
        if (isDemonlist(child)) return true;
    return false;
}

class StarButton : public CCMenu {
public:
    static StarButton* create() {
        auto menu = new StarButton();
        menu->init();
        menu->autorelease();
        menu->ignoreAnchorPointForPosition(false);
        menu->setAnchorPoint({0.f, 0.f});
        menu->setPosition({0.f, 0.f});
        auto sprite = CircleButtonSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        sprite->setScale(.8f);
        auto button = CCMenuItemSpriteExtra::create(sprite, menu, menu_selector(StarButton::onOpen));
        button->setPosition({30.f, 72.f}); // just above the info button
        menu->addChild(button);
        return menu;
    }
    void onOpen(CCObject*) { ListScene::open(-1); }
};

class $modify(CCScheduler) {
    void update(float dt) {
        CCScheduler::update(dt);
        static float timer = 0.f;
        if ((timer += dt) < .25f) return;
        timer = 0.f;
        auto scene = CCDirector::get()->getRunningScene();
        if (!scene || typeinfo_cast<CCTransitionScene*>(scene)) return;
        if (scene->getChildByID("more-lists-star"_spr) || !isDemonlist(scene)) return;
        auto star = StarButton::create();
        star->setID("more-lists-star"_spr);
        scene->addChild(star, 50);
    }
};
