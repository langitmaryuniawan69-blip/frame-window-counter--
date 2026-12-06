#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class FrameWindowPopup final : public Popup {
protected:
    bool init() {
        if (!Popup::init(310.f, 236.f))
            return false;

        this->setTitle("Frame Window Counter");

        auto size = m_mainLayer->getContentSize();

        auto subtitle = CCLabelBMFont::create(
            "Choose an analysis mode", "goldFont.fnt"
        );
        subtitle->setScale(0.42f);
        subtitle->setColor({190, 205, 225});
        subtitle->setPosition({size.width / 2.f, size.height - 39.f});
        m_mainLayer->addChild(subtitle);

        // A compact status panel keeps the two modes visually grouped.
        auto panel = CCLayerColor::create({27, 36, 55, 220}, 270.f, 46.f);
        panel->setPosition({20.f, size.height - 96.f});
        m_mainLayer->addChild(panel);

        auto liveTitle = CCLabelBMFont::create("LIVE ANALYSIS", "bigFont.fnt");
        liveTitle->setAnchorPoint({0.f, 0.5f});
        liveTitle->setScale(0.38f);
        liveTitle->setPosition({12.f, 29.f});
        panel->addChild(liveTitle);

        auto liveDesc = CCLabelBMFont::create(
            "Capture input timing in a level", "goldFont.fnt"
        );
        liveDesc->setAnchorPoint({0.f, 0.5f});
        liveDesc->setScale(0.34f);
        liveDesc->setColor({185, 198, 215});
        liveDesc->setPosition({12.f, 12.f});
        panel->addChild(liveDesc);

        auto macroPanel = CCLayerColor::create({27, 36, 55, 220}, 270.f, 46.f);
        macroPanel->setPosition({20.f, size.height - 151.f});
        m_mainLayer->addChild(macroPanel);

        auto macroTitle = CCLabelBMFont::create("MACRO ANALYSIS", "bigFont.fnt");
        macroTitle->setAnchorPoint({0.f, 0.5f});
        macroTitle->setScale(0.38f);
        macroTitle->setPosition({12.f, 29.f});
        macroPanel->addChild(macroTitle);

        auto macroDesc = CCLabelBMFont::create(
            "Analyze a supported timing CSV", "goldFont.fnt"
        );
        macroDesc->setAnchorPoint({0.f, 0.5f});
        macroDesc->setScale(0.34f);
        macroDesc->setColor({185, 198, 215});
        macroDesc->setPosition({12.f, 12.f});
        macroPanel->addChild(macroDesc);

        auto menu = CCMenu::create();
        menu->setPosition({size.width / 2.f, 48.f});
        m_mainLayer->addChild(menu);

        auto liveButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Live Analysis", 108, true, "goldFont.fnt",
                                 "GJ_button_01.png", 30.f, 0.7f),
            this, menu_selector(FrameWindowPopup::onLive)
        );
        menu->addChild(liveButton);

        auto macroButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Import CSV", 108, true, "goldFont.fnt",
                                 "GJ_button_02.png", 30.f, 0.7f),
            this, menu_selector(FrameWindowPopup::onImport)
        );
        menu->addChild(macroButton);

        auto statsButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Statistics", 108, true, "goldFont.fnt",
                                 "GJ_button_04.png", 30.f, 0.7f),
            this, menu_selector(FrameWindowPopup::onStats)
        );
        menu->addChild(statsButton);

        liveButton->setPosition({-112.f, 0.f});
        macroButton->setPosition({0.f, 0.f});
        statsButton->setPosition({112.f, 0.f});

        auto footer = CCLabelBMFont::create(
            "Window counts  |  Precision  |  Reset", "goldFont.fnt"
        );
        footer->setScale(0.32f);
        footer->setColor({145, 160, 180});
        footer->setPosition({size.width / 2.f, 17.f});
        m_mainLayer->addChild(footer);

        return true;
    }

    void showInfo(char const* title, char const* body) {
        FLAlertLayer::create(title, body, "OK")->show();
    }

    void onLive(CCObject*) {
        showInfo(
            "Live Analysis",
            "Live input capture is planned for the next implementation step. "
            "This menu is ready, but timing capture is not enabled in this "
            "starter build."
        );
    }

    void onImport(CCObject*) {
        showInfo(
            "Macro Import",
            "The first importer will use UTF-8 CSV with columns "
            "time_ms,button,action. Import is not connected yet."
        );
    }

    void onStats(CCObject*) {
        showInfo(
            "Statistics",
            "No analysis data yet. Run a live capture or import a supported "
            "macro after those features are implemented."
        );
    }

public:
    static FrameWindowPopup* create() {
        auto ret = new FrameWindowPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(FWC_MenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto menu = this->getChildByID("bottom-menu");
        if (!menu) {
            log::warn("Frame Window Counter: bottom-menu not found");
            return true;
        }

        auto sprite = ButtonSprite::create(
            "Frame Windows", 100, true, "goldFont.fnt",
            "GJ_button_01.png", 0, 0.8f
        );
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(FWC_MenuLayer::onFrameWindowCounter)
        );
        button->setID("fwc-open-button");
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void onFrameWindowCounter(CCObject*) {
        FrameWindowPopup::create()->show();
    }
};
