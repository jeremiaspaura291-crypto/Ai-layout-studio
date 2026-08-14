#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include "AIPal.hpp"

using namespace geode::prelude;

class $modify(AIPalEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        auto menu = CCMenu::create();
        menu->setID("ai-pal-menu"_spr);
        menu->setPosition(
            CCDirector::sharedDirector()->getWinSize().width - 58.f,
            CCDirector::sharedDirector()->getWinSize().height - 42.f
        );
        menu->setZOrder(1000);

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AI-PAL"),
            this,
            menu_selector(AIPalEditorUI::onAIPal)
        );
        button->setID("ai-pal-button"_spr);
        menu->addChild(button);
        this->addChild(menu);
        return true;
    }

    void onAIPal(CCObject*) {
        ailayout::AIPal::openForEditor(this->m_editorLayer);
    }
};

$on_mod(Loaded) {
    log::info("AI-Pal loaded for Geometry Dash Android 2.2081");
}
