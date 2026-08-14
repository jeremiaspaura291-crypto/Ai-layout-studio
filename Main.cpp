#include "GeneratorPopup.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AILayoutEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        auto menu = CCMenu::create();
        menu->setID("ai-layout-studio-menu"_spr);
        menu->setPosition(CCDirector::sharedDirector()->getWinSize().width - 54.f,
                           CCDirector::sharedDirector()->getWinSize().height - 42.f);
        menu->setZOrder(1000);

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AI"),
            this,
            menu_selector(AILayoutEditorUI::onAILayoutStudio)
        );
        button->setID("ai-layout-studio-button"_spr);
        menu->addChild(button);
        this->addChild(menu);
        return true;
    }

    void onAILayoutStudio(CCObject*) {
        auto popup = ailayout::GeneratorPopup::create(LevelEditorLayer::get());
        if (popup) {
            popup->show();
        }
    }
};

$on_mod(Loaded) {
    log::info("AI Layout Studio loaded for Geometry Dash Android 2.2081");
}
