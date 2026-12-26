#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/general.hpp>

using namespace geode::prelude;

struct List { const char* name; const char* url; };

// url == nullptr: the player pastes the list in from the clipboard
static const List LISTS[] = {
    {"Pointercrate Demonlist", "https://pointercrate.com/api/v2/demons/listed/?limit=100"},
    {"All Rated Extreme Demons", "https://api.aredl.net/v2/api/aredl/levels"},
    {"Platformer List", "https://pemonlist.com/api/list?limit=150"},
    {"Challenge List", "https://challengelist.gd/api/v1/demons/?limit=100"},
    {"Nine Circles List", nullptr},
    {"Impossible Levels List", nullptr},
    {"Physically Impossible", nullptr},
    {"Insane Demon List", nullptr},
    {"Hard Demon List", nullptr},
    {"Medium Demon List", nullptr},
    {"Easy Demon List", nullptr},
    {"2 Player List", nullptr},
    {"Future Demons List", nullptr},
    {"Upcoming Levels List", nullptr},
    {"Wave Challenge List", nullptr},
    {"Ship Challenge List", nullptr},
    {"Ball Challenge List", nullptr},
    {"UFO Challenge List", nullptr},
    {"Spider Challenge List", nullptr},
    {"Swing Challenge List", nullptr},
    {"Robot Challenge List", nullptr},
    {"Timings List", nullptr},
    {"Spam Challenge List", nullptr},
    {"Memory Level List", nullptr},
    {"Nerve Control List", nullptr},
    {"Unrated Demon List", nullptr},
    {"Underrated Non-Demons", nullptr},
    {"Hardest Coins List", nullptr},
    {"Platformer Challenges", nullptr},
    {"Silent Levels List", nullptr},
};

struct Level { std::string name; std::string creator; int id; };

class ListScene : public CCLayer {
    static constexpr int ROWS = 5;
    static constexpr float W = 356.f, H = 220.f, ROW = H / ROWS;

    int m_index = -1; // -1 shows the menu of lists
    int m_page = 0;
    std::vector<Level> m_levels;
    async::TaskHolder<web::WebResponse> m_task;
    GJListLayer* m_frame = nullptr;
    CCNode* m_rows = nullptr;
    CCLabelBMFont* m_status = nullptr;
    CCLabelBMFont* m_count = nullptr;

    int total() {
        return m_index < 0 ? static_cast<int>(std::size(LISTS)) : static_cast<int>(m_levels.size());
    }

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

    static CCMenuItemSpriteExtra* button(CCSprite* sprite, CCObject* target, SEL_MenuHandler handler, CCMenu* menu, CCPoint pos) {
        auto item = CCMenuItemSpriteExtra::create(sprite, target, handler);
        item->setPosition(pos);
        menu->addChild(item);
        return item;
    }

    void refresh() {
        m_rows->removeAllChildren();
        auto menu = makeMenu();
        int first = m_page * ROWS;
        int last = std::min(first + ROWS, total());

        for (int i = first; i < last; i++) {
            float y = H - ROW * (i - first + 1);
            auto bg = CCLayerColor::create(
                i % 2 ? ccColor4B{194, 114, 62, 255} : ccColor4B{161, 88, 44, 255}, W, ROW
            );
            bg->setPosition({0.f, y});
            m_rows->addChild(bg);

            if (m_index < 0) {
                label(bg, LISTS[i].name, "bigFont.fnt", {14.f, ROW / 2}, .6f, 250.f);
            } else {
                auto const& level = m_levels[i];
                auto face = CCSprite::createWithSpriteFrameName("difficulty_06_btn_001.png");
                face->setScale(.7f);
                face->setPosition({24.f, ROW / 2});
                bg->addChild(face);
                label(bg, fmt::format("#{} {}", i + 1, level.name), "bigFont.fnt", {48.f, 29.f}, .55f, 220.f);
                if (!level.creator.empty())
                    label(bg, "By " + level.creator, "goldFont.fnt", {48.f, 12.f}, .5f, 140.f);
                if (level.id > 0)
                    label(bg, fmt::format("ID {}", level.id), "chatFont.fnt", {200.f, 11.f}, .5f, 80.f);
            }

            auto view = ButtonSprite::create("View", "bigFont.fnt", "GJ_button_01.png", .8f);
            view->setScale(.7f);
            button(view, this, menu_selector(ListScene::onView), menu, {W - 40.f, y + ROW / 2})->setTag(i);
        }
        m_rows->addChild(menu);

        m_count->setString(total() ? fmt::format("{} to {} of {}", first + 1, last, total()).c_str() : "");
        m_status->setVisible(total() == 0);
    }

    void add(matjson::Value const& json) {
        auto const& array = json.contains("data") ? json["data"] : json;
        if (!array.isArray()) return;
        for (auto const& item : array) {
            if (m_levels.size() >= 150) break;
            if (item["legacy"].asBool().unwrapOr(false)) continue;
            auto name = item["name"].asString().unwrapOr("");
            if (name.empty()) continue;
            auto creator = item["publisher"]["name"].asString().unwrapOr(
                item["creator"].asString().unwrapOr(""));
            m_levels.push_back({name, creator, static_cast<int>(item["level_id"].asInt().unwrapOr(0))});
        }
    }

    void fetch(std::string const& url, bool secondPage) {
        m_task.spawn(web::WebRequest().get(url), [this, secondPage](web::WebResponse res) {
            auto json = res.json();
            if (!res.ok() || !json) return m_status->setString("Could not load list");
            this->add(json.unwrap());
            std::string base = LISTS[m_index].url;
            // these sites give 100 per page, so ask for the rest
            if (!secondPage && m_levels.size() == 100 && base.find("limit=100") != std::string::npos) {
                auto next = base.substr(0, base.find('?')) + "?limit=50&after=100";
                return this->fetch(next, true);
            }
            m_status->setString("No levels found");
            this->refresh();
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
        button(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), this,
            menu_selector(ListScene::onBack), menu, {25.f, win.height - 25.f});
        button(CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png"), this,
            menu_selector(ListScene::onPrev), menu, {25.f, win.height / 2});
        auto next = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        next->setFlipX(true);
        button(next, this, menu_selector(ListScene::onNext), menu, {win.width - 25.f, win.height / 2});

        if (index >= 0 && !LISTS[index].url) {
            auto paste = ButtonSprite::create("Paste", "bigFont.fnt", "GJ_button_02.png", .8f);
            paste->setScale(.7f);
            button(paste, this, menu_selector(ListScene::onPaste), menu, {win.width - 40.f, 25.f});
            m_status->setString("Copy lines like\nName, 12345\nthen tap Paste");
            this->parse(Mod::get()->getSavedValue<std::string>(LISTS[index].name));
        }

        this->setKeypadEnabled(true);
        this->refresh();
        if (index >= 0 && LISTS[index].url) this->fetch(LISTS[index].url, false);
        return true;
    }

    void turn(int step) {
        int pages = std::max(1, (total() + ROWS - 1) / ROWS);
        m_page = (m_page + step + pages) % pages;
        this->refresh();
    }
    void onPrev(CCObject*) { turn(-1); }
    void onNext(CCObject*) { turn(1); }

    void onPaste(CCObject*) {
        auto text = utils::clipboard::read();
        this->parse(text);
        if (m_levels.empty())
            FLAlertLayer::create("Nothing added", "Copy lines like: Name, 12345", "OK")->show();
        else
            Mod::get()->setSavedValue<std::string>(LISTS[m_index].name, text);
        m_page = 0;
        this->refresh();
    }

    void onView(CCObject* sender) {
        int i = sender->getTag();
        if (m_index < 0) return open(i);
        if (m_levels[i].id <= 0) {
            FLAlertLayer::create("No ID", "This level has no in-game ID.", "OK")->show();
            return;
        }
        auto search = GJSearchObject::create(SearchType::Search, std::to_string(m_levels[i].id));
        CCDirector::get()->pushScene(CCTransitionFade::create(.5f, LevelBrowserLayer::scene(search)));
    }

    void onBack(CCObject*) {
        CCDirector::get()->popSceneWithTransition(.5f, PopTransition::kPopTransitionFade);
    }
    void keyBackClicked() override { onBack(nullptr); }

public:
    static void open(int index) {
        auto layer = new ListScene();
        if (!layer->init(index)) return delete layer;
        layer->autorelease();
        auto scene = CCScene::create();
        scene->addChild(layer);
        CCDirector::get()->pushScene(CCTransitionFade::create(.5f, scene));
    }
};

// Looks for a button that Global List Integration added
static CCNode* findGLI(CCNode* node) {
    for (auto child : CCArrayExt<CCNode*>(node->getChildren())) {
        std::string id(child->getID());
        if (id.find("xboctatuk.globallistpositions/") == 0 && typeinfo_cast<CCMenuItem*>(child)) return child;
        if (auto found = findGLI(child)) return found;
    }
    return nullptr;
}

class $modify(MoreListsSearchLayer, LevelSearchLayer) {
    static void onModify(auto& self) {
        // run after other mods have added their buttons
        (void)self.setHookPriorityPost("LevelSearchLayer::init", Priority::Late);
    }

    bool init(int type) {
        if (!LevelSearchLayer::init(type)) return false;

        auto sprite = CircleButtonSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        sprite->setScale(.8f);
        auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(MoreListsSearchLayer::onMoreLists));
        button->setID("more-lists-button"_spr);

        if (auto gli = findGLI(this)) {
            auto parent = gli->getParent();
            parent->addChild(button);
            button->setPosition(gli->getPosition() + ccp(40.f, 0.f));
            parent->updateLayout(); // lines it up if the menu has a layout
        } else {
            auto menu = CCMenu::create();
            menu->setPosition({0.f, 0.f});
            button->setPosition({30.f, 30.f});
            menu->addChild(button);
            this->addChild(menu, 10);
        }
        return true;
    }

    void onMoreLists(CCObject*) {
        ListScene::open(-1);
    }
};
