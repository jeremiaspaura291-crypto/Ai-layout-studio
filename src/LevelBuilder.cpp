#include "LevelBuilder.hpp"

#include "AIPlanner.hpp"
#include "BackupManager.hpp"
#include "PatternGenerator.hpp"
#include "SongSelector.hpp"

#include <algorithm>
#include <utility>

namespace {

constexpr int kGeneratedColorChannel = 1;

void configureGeneratedTrigger(GameObject* object, ailayout::PlannedObject const& planned) {
    if (!object || planned.trigger == ailayout::PlannedTrigger::None) {
        return;
    }

    auto* trigger = static_cast<EffectGameObject*>(object);
    if (planned.trigger == ailayout::PlannedTrigger::Color) {
        trigger->m_targetColor = kGeneratedColorChannel;
        trigger->m_triggerTargetColor = planned.triggerColor;
        trigger->m_duration = planned.triggerDuration;
        trigger->m_usesBlending = true;
        return;
    }

    trigger->m_targetGroupID = kGeneratedColorChannel;
    trigger->m_pulseTargetType = 0;
    trigger->m_triggerTargetColor = planned.triggerColor;
    trigger->m_fadeInDuration = planned.triggerDuration * 0.25f;
    trigger->m_holdDuration = planned.triggerDuration * 0.50f;
    trigger->m_fadeOutDuration = planned.triggerDuration * 0.25f;
    trigger->m_pulseMode = 0;
    trigger->m_pulseMainOnly = false;
    trigger->m_pulseDetailOnly = false;
}

} // namespace

namespace ailayout {

GenerationReport LevelBuilder::generate(
    LevelEditorLayer* editor,
    GeneratorSettings const& settings,
    LevelPlan const* aiPlan
) {
    GenerationReport report;
    if (!editor) {
        report.message = "El editor de Geometry Dash no está disponible.";
        return report;
    }

    if (settings.backupBeforeGenerate && !BackupManager::create(editor)) {
        report.message = "No se pudo crear el backup; se canceló la operación destructiva.";
        return report;
    }

    auto timeline = AudioAnalyzer::analyzeForEditor(editor);
    auto planned = PatternGenerator::generate(timeline, settings, aiPlan);
    auto evaluation = GameplayEvaluator::evaluate(planned, settings);

    // Regenerate once with a lower density when the first pass is too repetitive.
    if (!evaluation.accepted) {
        auto retrySettings = settings;
        retrySettings.density = std::max(1, settings.density - 1);
        auto retry = PatternGenerator::generate(timeline, retrySettings);
        auto retryEvaluation = GameplayEvaluator::evaluate(retry, retrySettings);
        if (retryEvaluation.score > evaluation.score) {
            planned = std::move(retry);
            evaluation = std::move(retryEvaluation);
        }
    }

    editor->removeAllObjects();
    for (auto const& section : planned) {
        ++report.sections;
        for (auto const& object : section.objects) {
            auto position = editor->posForTime(object.time);
            position.y = object.y;
            auto* created = editor->createObject(object.objectKey, position, true);
            if (!created) {
                ++report.skipped;
                continue;
            }
            if (object.rotation != 0.f) {
                created->setRotation(object.rotation);
            }
            if (object.trigger != PlannedTrigger::None) {
                configureGeneratedTrigger(created, object);
                ++report.triggers;
            }
            ++report.created;
        }
    }

    auto song = SongSelector::apply(editor, settings, report.sections, aiPlan);
    report.songSelection = song.description;
    editor->dirtifyTriggers();
    editor->updateGameObjects();
    editor->updateEditor(0.f);

    report.evaluation = evaluation;
    report.audioSource = timeline.source;
    report.success = report.created > 0;
    report.message = report.success
        ? "Generación terminada: " + std::to_string(report.triggers)
            + " triggers añadidos. " + report.songSelection
            + " El backup permanece disponible en memoria."
        : "No se pudo crear ningún objeto; restaura el backup si el editor quedó vacío.";
    return report;
}

bool LevelBuilder::restoreBackup(LevelEditorLayer* editor) {
    return BackupManager::restore(editor);
}

} // namespace ailayout
