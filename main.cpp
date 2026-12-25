#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/ui/ScrollLayer.hpp>

using namespace geode::prelude;

struct ListEntry {
    const char* name;
    const char* url; // nullptr = web search for the name
};

// Edit this table to add lists or swap a search for a real website
static const ListEntry LISTS[] = {
    {"Nine Circles List", nullptr},
    {"Platformer List", "https://pemonlist.com"},
    {"Challenge List", "https://challengelist.gd"},
    {"Impossible Levels List", nullptr},
    {"Hardest Physically Impossible", nullptr},
    {"Global Demonlist", "https://demonlist.org"},
    {"Pointercrate Demonlist", "https://pointercrate.com/demonlist"},
    {"All Rated Extreme Demons", "https://aredl.net"},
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
    {"Underrated Non-Demons List", nullptr},
    {"Hardest Coins List", nullptr},
    {"Platformer Challenge List", nullptr},
};

class ListsPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(300.f, 260.f)) return false;
        this->setTitle("Level Lists");

        constexpr float width = 260.f, height = 200.f, row = 34.f;
        int count = static_cast<int>(std::size(LISTS));
        float total = row * count;

        auto scroll = ScrollLayer::create({width, height});
        scroll->setPosition({20.f, 18.f});
        scroll->m_contentLayer->setContentSize({width, total});

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        menu->setContentSize({width, total});

        for (int i = 0; i < count; i++) {
            auto sprite = ButtonSprite::create(
                LISTS[i].name, 220, true, "bigFont.fnt", "GJ_button_01.png", 30.f, .6f
            );
            auto button = CCMenuItemSpriteExtra::create(
                sprite, this, menu_selector(ListsPopup::onList)
            );
            button->setTag(i);
            button->setPosition({width / 2, total - row * i - row / 2});
            menu->addChild(button);
        }

        scroll->m_contentLayer->addChild(menu);
        m_mainLayer->addChild(scroll);
        scroll->moveToTop();
        return true;
    }

    void onList(CCObject* sender) {
        auto const& entry = LISTS[sender->getTag()];
        std::string url;
        if (entry.url) {
            url = entry.url;
        } else {
            url = "https://www.google.com/search?q=geometry+dash+";
            for (char c : std::string(entry.name)) url += c == ' ' ? '+' : c;
        }
        web::openLinkInBrowser(url);
    }

public:
    static ListsPopup* create() {
        auto ret = new ListsPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(MoreListsSearchLayer, LevelSearchLayer) {
    bool init(int type) {
        if (!LevelSearchLayer::init(type)) return false;

        auto menu = CCMenu::create();
        menu->setID("more-lists-menu"_spr);
        menu->setPosition({0.f, 0.f});

        auto sprite = CircleButtonSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(MoreListsSearchLayer::onMoreLists)
        );
        button->setID("more-lists-button"_spr);
        button->setPosition({30.f, 30.f}); // change if it overlaps another mod

        menu->addChild(button);
        this->addChild(menu, 10);
        return true;
    }

    void onMoreLists(CCObject*) {
        ListsPopup::create()->show();
    }
};
