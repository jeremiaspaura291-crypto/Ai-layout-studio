#include "AIPal.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(AIPalPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto menu = CCMenu::create();
        menu->setID("ai-pal-pause-menu");
        auto size = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition(size.width - 62.f, size.height - 48.f);
        menu->setZOrder(2000);

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AI-PAL"),
            this,
            menu_selector(AIPalPauseLayer::onAIPalPause)
        );
        button->setID("ai-pal-pause-button");
        menu->addChild(button);
        this->addChild(menu);
    }

    void onAIPalPause(CCObject*) {
        ailayout::AIPal::openForPlay(PlayLayer::get());
    }
};

class $modify(AIPalPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        ailayout::AIPal::recordDeath(this, player, object);
        PlayLayer::destroyPlayer(player, object);
    }
};
