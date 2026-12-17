#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

#include "HeartStyle.hpp"
#include "ui/HeartMapPopup.hpp"

using namespace geode::prelude;

class $modify(HRPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto icon = CCSprite::create(heart_style::current());
        icon->setColor({ 255, 55, 80 });
        auto sprite = CircleButtonSprite::create(icon, CircleBaseColor::Green, CircleBaseSize::Small);

        auto button = CCMenuItemExt::createSpriteExtra(sprite, [](auto) {
            HeartMapPopup::create(true)->show();
        });
        button->setID("heart-map-button"_spr);

        // Since GD 2.2091 node IDs puts the pause menu's menus inside a
        // "main-layer", so search all children, not only direct ones.
        if (auto menu = this->getChildByIDRecursive("right-button-menu")) {
            menu->addChild(button);
            menu->updateLayout();
            return;
        }

        // Fallback: never lose the button (it is the only way to the HUD
        // editor) - put it in our own menu at the right edge.
        log::warn("right-button-menu not found, adding the Heart Map button to an own menu");
        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setID("heart-map-menu"_spr);
        menu->setPosition({ winSize.width - 30.f, winSize.height / 2 });
        menu->addChild(button);
        this->addChild(menu, 10);
    }
};
