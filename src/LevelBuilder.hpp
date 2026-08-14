#pragma once

#include "AudioAnalyzer.hpp"
#include "GameplayEvaluator.hpp"
#include "GeneratorSettings.hpp"

#include <string>

namespace ailayout {

struct GenerationReport {
    bool success = false;
    int created = 0;
    int skipped = 0;
    int sections = 0;
    int triggers = 0;
    EvaluationResult evaluation;
    std::string audioSource;
    std::string songSelection;
    std::string message;
};

class LevelBuilder {
public:
    static GenerationReport generate(LevelEditorLayer* editor, GeneratorSettings const& settings);
    static bool restoreBackup(LevelEditorLayer* editor);
};

} // namespace ailayout
