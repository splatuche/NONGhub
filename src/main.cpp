#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(NONGHubLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) {
            return false;
        }

        // Add NONGHub to the existing left-side menu on the level information screen.
        auto menu = this->getChildByID("left-side-menu");
        if (!menu) {
            log::warn("NONGHub: could not find the level info left-side menu.");
            return true;
        }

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
        button->setPosition({0.f, -100.f});
        menu->addChild(button);

        log::info("NONGHub button added to the level information screen.");
        return true;
    }

    void openNONGHub() {
        FLAlertLayer::create(
            "NONGHub",
            "The NONGHub interface is now connected to the level screen!<cr><cy>Audio import and music replacement are the next development steps.</c>",
            "OK"
        )->show();
    }
};
