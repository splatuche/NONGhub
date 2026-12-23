#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(NONGHubLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) {
            return false;
        }

        // Create our own menu instead of relying on optional Node ID mods.
        // This keeps the NONGHub button visible on a standard Geode install.
        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        if (!menu) {
            log::warn("NONGHub: failed to create the button menu.");
            return true;
        }

        menu->setPosition({winSize.width / 2.f, 35.f});
        this->addChild(menu, 100);

        auto button = CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("NONGHub"),
            [this](CCMenuItemSpriteExtra*) {
                this->openNONGHub();
            }
        );

        if (!button) {
            log::warn("NONGHub: failed to create the level info button.");
            return true;
        }

        button->setID("nonghub-button"_spr);
        menu->addChild(button);
        menu->updateLayout();

        log::info("NONGHub: level info button created.");
        return true;
    }

    void openNONGHub() {
        FLAlertLayer::create(
            "NONGHub",
            "The NONGHub interface is connected!<cr><cy>Audio import and music replacement are the next development steps.</c>",
            "OK"
        )->show();
    }
};
