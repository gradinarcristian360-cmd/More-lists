#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/file.hpp>

using namespace geode::prelude;

struct List { const char* name; const char* url; const char* file; };

static const List LISTS[] = {
    {"Demonlist (Pointercrate)", "https://pointercrate.com/api/v2/demons/listed/?limit=100", nullptr},
    {"Extreme Demons (AREDL)", "https://api.aredl.net/v2/api/aredl/levels", nullptr},
    {"Platformer List", "https://pemonlist.com/api/list?limit=150", nullptr},
    {"Challenge List", "https://challengelist.gd/api/v1/demons/?limit=100", nullptr},
    {"Nine Circles List", nullptr, "nine-circles.json"},
    {"Impossible Levels List", nullptr, "impossible.json"},
    {"Physically Impossible", nullptr, "physically-impossible.json"},
};

struct Level { std::string name; int id; };

// A scrolling column of buttons; each button's tag is its row number
static ScrollLayer* makeColumn(std::vector<std::string> const& labels, CCObject* target, SEL_MenuHandler handler) {
    constexpr float width = 280.f, height = 200.f, row = 32.f;
    float total = std::max(height, row * labels.size());

    auto scroll = ScrollLayer::create({width, height});
    scroll->setPosition({20.f, 18.f});
    scroll->m_contentLayer->setContentSize({width, total});

    auto menu = CCMenu::create();
    menu->setContentSize({width, total});
    menu->setPosition({width / 2, total / 2}); // the old scroll/offset bug was here

    for (size_t i = 0; i < labels.size(); i++) {
        auto sprite = ButtonSprite::create(labels[i].c_str(), 240, true, "bigFont.fnt", "GJ_button_01.png", 28.f, .55f);
        auto button = CCMenuItemSpriteExtra::create(sprite, target, handler);
        button->setTag(i);
        button->setPosition({width / 2, total - row * i - row / 2});
        menu->addChild(button);
    }

    scroll->m_contentLayer->addChild(menu);
    scroll->moveToTop();
    return scroll;
}

class LevelsPopup : public Popup {
    std::vector<Level> m_levels;
    async::TaskHolder<web::WebResponse> m_task;
    CCLabelBMFont* m_status = nullptr;
    List const* m_list = nullptr;

    void add(matjson::Value const& json) {
        auto const& array = json.contains("data") ? json["data"] : json;
        if (!array.isArray()) return;
        for (auto const& item : array) {
            if (m_levels.size() >= 150) break;
            if (item["legacy"].asBool().unwrapOr(false)) continue;
            auto name = item["name"].asString().unwrapOr("");
            if (name.empty()) continue;
            m_levels.push_back({name, static_cast<int>(item["level_id"].asInt().unwrapOr(0))});
        }
    }

    void show150() {
        if (m_levels.empty()) return m_status->setString("No levels found");
        m_status->setVisible(false);
        std::vector<std::string> labels;
        for (size_t i = 0; i < m_levels.size(); i++)
            labels.push_back(fmt::format("#{} {}", i + 1, m_levels[i].name));
        m_mainLayer->addChild(makeColumn(labels, this, menu_selector(LevelsPopup::onLevel)));
    }

    void fetch(std::string const& url, bool secondPage) {
        m_task.spawn(web::WebRequest().get(url), [this, secondPage](web::WebResponse res) {
            auto json = res.json();
            if (!res.ok() || !json) return m_status->setString("Could not load list");
            this->add(json.unwrap());
            // Pointercrate gives 100 per page, so ask for the rest
            if (!secondPage && m_levels.size() == 100 && std::string(m_list->url).find("pointercrate") != std::string::npos)
                return this->fetch("https://pointercrate.com/api/v2/demons/listed/?limit=50&after=100", true);
            this->show150();
        });
    }

    bool init(List const& list) {
        if (!Popup::init(320.f, 260.f)) return false;
        m_list = &list;
        this->setTitle(list.name);
        m_status = CCLabelBMFont::create("Loading...", "bigFont.fnt");
        m_status->setScale(.5f);
        m_status->setPosition({160.f, 120.f});
        m_mainLayer->addChild(m_status);

        if (list.url) {
            this->fetch(list.url, false);
        } else if (auto json = file::readJson(Mod::get()->getConfigDir() / list.file)) {
            this->add(json.unwrap());
            this->show150();
        } else {
            m_status->setString(fmt::format("Add {} to the\nmod's config folder", list.file).c_str());
        }
        return true;
    }

    void onLevel(CCObject* sender) {
        auto const& level = m_levels[sender->getTag()];
        if (level.id <= 0) {
            FLAlertLayer::create("No ID", "This level has no in-game ID.", "OK")->show();
            return;
        }
        auto search = GJSearchObject::create(SearchType::Search, std::to_string(level.id));
        CCDirector::get()->pushScene(CCTransitionFade::create(.5f, LevelBrowserLayer::scene(search)));
    }

public:
    static LevelsPopup* create(List const& list) {
        auto ret = new LevelsPopup();
        if (ret->init(list)) { ret->autorelease(); return ret; }
        delete ret;
        return nullptr;
    }
};

class ListsPopup : public Popup {
    bool init() {
        if (!Popup::init(320.f, 260.f)) return false;
        this->setTitle("Level Lists");
        std::vector<std::string> labels;
        for (auto const& list : LISTS) labels.push_back(list.name);
        m_mainLayer->addChild(makeColumn(labels, this, menu_selector(ListsPopup::onList)));
        return true;
    }
    void onList(CCObject* sender) {
        LevelsPopup::create(LISTS[sender->getTag()])->show();
    }
public:
    static ListsPopup* create() {
        auto ret = new ListsPopup();
        if (ret->init()) { ret->autorelease(); return ret; }
        delete ret;
        return nullptr;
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
        ListsPopup::create()->show();
    }
};
