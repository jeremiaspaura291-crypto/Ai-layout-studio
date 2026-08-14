#include "GeneratorPopup.hpp"

#include "BackupManager.hpp"
#include "GeneratorSettings.hpp"

#include <Geode/Geode.hpp>
#include <sstream>
#include <string>

using namespace geode::prelude;

namespace ailayout {

bool GeneratorPopup::init(LevelEditorLayer* editor) {
    if (!Popup::init(340.f, 290.f)) {
        return false;
    }

    m_editor = editor;
    this->setTitle("GENERADOR IA DE NIVELES");

    auto subtitle = CCLabelBMFont::create(
        "Analizar  >  Planificar  >  Generar  >  Evaluar",
        "goldFont.fnt"
    );
    subtitle->setScale(0.42f);
    subtitle->setPosition(170.f, 235.f);
    m_mainLayer->addChild(subtitle);

    auto settings = GeneratorSettings::load();
    std::stringstream detail;
    detail << "Dificultad " << settings.difficultyLevel()
           << "   Densidad " << settings.density
           << "   Sincronía " << settings.musicSync
           << "\nEstilo " << static_cast<int>(settings.style)
           << "   Modos " << settings.modeChanges
           << "   IA: " << AIPlanner::providerName(AIPlanner::providerFromInt(settings.aiProvider));
    auto detailLabel = CCLabelBMFont::create(detail.str().c_str(), "chatFont.fnt");
    detailLabel->setScale(0.43f);
    detailLabel->setAlignment(kCCTextAlignmentCenter);
    detailLabel->setPosition(170.f, 204.f);
    m_mainLayer->addChild(detailLabel);

    m_songInput = geode::TextInput::create(250.f, "ID de canción custom u oficial", "chatFont.fnt");
    m_songInput->setLabel("ID de canción (opcional)");
    m_songInput->setCommonFilter(geode::CommonFilter::Uint);
    m_songInput->setMaxCharCount(12);
    m_songInput->setTextAlign(geode::TextInputAlign::Left);
    m_songInput->setString(settings.songID);
    m_songInput->setScale(0.72f);
    m_songInput->setPosition(170.f, 160.f);
    m_mainLayer->addChild(m_songInput);

    auto menu = CCMenu::create();
    menu->setPosition(170.f, 0.f);
    m_mainLayer->addChild(menu);

    auto generate = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("GENERAR NIVEL"),
        this,
        menu_selector(GeneratorPopup::onGenerate)
    );
    generate->setPosition(0.f, 100.f);
    menu->addChild(generate);

    auto restore = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("RESTAURAR COPIA"),
        this,
        menu_selector(GeneratorPopup::onRestore)
    );
    restore->setPosition(0.f, 58.f);
    menu->addChild(restore);

    m_statusLabel = CCLabelBMFont::create(
        "La IA remota es opcional; siempre existe un fallback local",
        "chatFont.fnt"
    );
    m_statusLabel->setScale(0.36f);
    m_statusLabel->setPosition(170.f, 22.f);
    m_mainLayer->addChild(m_statusLabel);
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

void GeneratorPopup::showReport(GenerationReport const& report) {
    std::stringstream message;
    message << report.message
            << "\nCreados: " << report.created
            << "\nOmitidos: " << report.skipped
            << "\nSecciones: " << report.sections
            << "\nTriggers: " << report.triggers
            << "\nPuntuación: " << static_cast<int>(report.evaluation.score * 100.f) << "%"
            << "\nAudio: " << report.audioSource;
    FLAlertLayer::create("AI Layout Studio", message.str().c_str(), "Aceptar")->show();
}

void GeneratorPopup::runGeneration(GeneratorSettings const& settings) {
    if (!m_editor) {
        return;
    }

    if (!AIPlanner::enabled(settings)) {
        if (m_statusLabel) {
            m_statusLabel->setString("Generando con el planificador local...");
        }
        auto report = LevelBuilder::generate(m_editor, settings, nullptr);
        report.message = "Proveedor IA: fallback local.\n" + report.message;
        this->showReport(report);
        return;
    }

    if (m_statusLabel) {
        m_statusLabel->setString("Solicitando plan IA...");
    }
    auto timeline = AudioAnalyzer::analyzeForEditor(m_editor);
    m_aiTask.spawn(
        "AI Layout Studio Planner",
        AIPlanner::request(settings, timeline),
        [this, settings](geode::utils::web::WebResponse response) mutable {
            auto result = AIPlanner::parse(settings, response);
            if (!result.success) {
                auto fallback = LevelBuilder::generate(this->m_editor, settings, nullptr);
                fallback.message = "Plan IA no disponible; se usó el fallback local. " + result.message
                    + "\n" + fallback.message;
                if (this->m_statusLabel) {
                    this->m_statusLabel->setString("La IA falló; usando fallback local...");
                }
                this->showReport(fallback);
                return;
            }

            if (this->m_statusLabel) {
                this->m_statusLabel->setString("Plan IA recibido; generando layout...");
            }
            auto plan = std::move(result.plan);
            auto report = LevelBuilder::generate(this->m_editor, settings, &plan);
            report.message = std::string("Proveedor IA: ")
                + AIPlanner::providerName(AIPlanner::providerFromInt(settings.aiProvider))
                + ".\n" + report.message;
            if (this->m_statusLabel) {
                this->m_statusLabel->setString("Generación terminada.");
            }
            this->showReport(report);
        }
    );
}

void GeneratorPopup::onGenerate(CCObject*) {
    auto settings = GeneratorSettings::load();
    if (m_songInput) {
        settings.songID = std::string(m_songInput->getString());
        geode::Mod::get()->setSettingValue<std::string>("song-id", settings.songID);
    }

    geode::createQuickPopup(
        "Generar nivel",
        "El layout actual se guardará y será reemplazado. ¿Continuar?",
        "Cancelar",
        "Generar",
        [this, settings](auto, bool confirmed) {
            if (confirmed) {
                this->runGeneration(settings);
            }
        }
    );
}

void GeneratorPopup::onRestore(CCObject*) {
    if (!BackupManager::hasBackup()) {
        FLAlertLayer::create("AI Layout Studio", "No hay una copia de seguridad en memoria.", "Aceptar")->show();
        return;
    }

    geode::createQuickPopup(
        "Restaurar copia",
        "¿Restaurar el layout guardado antes de la última generación?",
        "Cancelar",
        "Restaurar",
        [editor = m_editor](auto, bool confirmed) {
            if (!confirmed) {
                return;
            }
            auto restored = LevelBuilder::restoreBackup(editor);
            FLAlertLayer::create(
                "AI Layout Studio",
                restored ? "Copia restaurada." : "Falló la restauración de la copia.",
                "Aceptar"
            )->show();
        }
    );
}

} // namespace ailayout
