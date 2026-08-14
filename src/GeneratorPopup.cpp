#include "GeneratorPopup.hpp"

#include "BackupManager.hpp"
#include "GeneratorSettings.hpp"

#include <Geode/Geode.hpp>
#include <sstream>

using namespace geode::prelude;

namespace ailayout {

bool GeneratorPopup::init(LevelEditorLayer* editor) {
    if (!Popup::init(320.f, 220.f)) {
        return false;
    }

    m_editor = editor;
    this->setTitle("AI LEVEL GENERATOR");

    auto subtitle = CCLabelBMFont::create(
        "Analyze  >  Generate  >  Evaluate  >  Improve",
        "goldFont.fnt"
    );
    subtitle->setScale(0.42f);
    subtitle->setPosition(160.f, 160.f);
    m_mainLayer->addChild(subtitle);

    auto settings = GeneratorSettings::load();
    std::stringstream detail;
    detail << "Difficulty " << settings.difficultyLevel()
           << "   Density " << settings.density
           << "   Sync " << settings.musicSync
           << "\nStyle " << static_cast<int>(settings.style)
           << "   Variation " << settings.variation
           << "   Sections: adaptive";
    auto detailLabel = CCLabelBMFont::create(detail.str().c_str(), "chatFont.fnt");
    detailLabel->setScale(0.52f);
    detailLabel->setAlignment(kCCTextAlignmentCenter);
    detailLabel->setPosition(160.f, 120.f);
    m_mainLayer->addChild(detailLabel);

    auto menu = CCMenu::create();
    menu->setPosition(160.f, 0.f);
    m_mainLayer->addChild(menu);

    auto generate = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("GENERATE LEVEL"),
        this,
        menu_selector(GeneratorPopup::onGenerate)
    );
    generate->setPosition(0.f, 76.f);
    menu->addChild(generate);

    auto restore = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("RESTORE BACKUP"),
        this,
        menu_selector(GeneratorPopup::onRestore)
    );
    restore->setPosition(0.f, 34.f);
    menu->addChild(restore);

    auto hint = CCLabelBMFont::create(
        "Configure details from Geode Mod Settings",
        "chatFont.fnt"
    );
    hint->setScale(0.42f);
    hint->setPosition(160.f, 22.f);
    m_mainLayer->addChild(hint);
    return true;
}

GeneratorPopup* GeneratorPopup::create(LevelEditorLayer* editor) {
    auto ret = new GeneratorPopup();
    if (ret->init(editor)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void GeneratorPopup::onGenerate(CCObject*) {
    auto editor = m_editor;
    geode::createQuickPopup(
        "Generate level",
        "The current layout will be backed up and replaced. Continue?",
        "Cancel",
        "Generate",
        [editor](auto, bool confirmed) {
            if (!confirmed) {
                return;
            }
            auto report = LevelBuilder::generate(editor, GeneratorSettings::load());
            std::stringstream message;
            message << report.message
                    << "\nCreated: " << report.created
                    << "\nSkipped: " << report.skipped
                    << "\nSections: " << report.sections
                    << "\nScore: " << static_cast<int>(report.evaluation.score * 100.f) << "%"
                    << "\nAudio: " << report.audioSource;
            FLAlertLayer::create("AI Layout Studio", message.str().c_str(), "OK")->show();
        }
    );
}

void GeneratorPopup::onRestore(CCObject*) {
    if (!BackupManager::hasBackup()) {
        FLAlertLayer::create("AI Layout Studio", "No in-memory backup is available.", "OK")->show();
        return;
    }

    geode::createQuickPopup(
        "Restore backup",
        "Restore the layout captured before the last generation?",
        "Cancel",
        "Restore",
        [editor = m_editor](auto, bool confirmed) {
            if (!confirmed) {
                return;
            }
            auto restored = LevelBuilder::restoreBackup(editor);
            FLAlertLayer::create(
                "AI Layout Studio",
                restored ? "Backup restored." : "Backup restoration failed.",
                "OK"
            )->show();
        }
    );
}

} // namespace ailayout
