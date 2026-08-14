#include "LevelBuilder.hpp"

#include "BackupManager.hpp"
#include "PatternGenerator.hpp"

#include <algorithm>
#include <utility>

namespace ailayout {

GenerationReport LevelBuilder::generate(LevelEditorLayer* editor, GeneratorSettings const& settings) {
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
    auto planned = PatternGenerator::generate(timeline, settings);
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
            ++report.created;
        }
    }

    editor->updateGameObjects();
    editor->updateEditor(0.f);

    report.evaluation = evaluation;
    report.audioSource = timeline.source;
    report.success = report.created > 0;
    report.message = report.success
        ? "Generación terminada por secciones; el backup permanece disponible en memoria."
        : "No se pudo crear ningún objeto; restaura el backup si el editor quedó vacío.";
    return report;
}

bool LevelBuilder::restoreBackup(LevelEditorLayer* editor) {
    return BackupManager::restore(editor);
}

} // namespace ailayout
