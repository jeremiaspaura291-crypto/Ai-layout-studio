#pragma once

#include "PatternGenerator.hpp"

#include <string>
#include <vector>

namespace ailayout {

struct EvaluationResult {
    float score = 0.f;
    float sync = 0.f;
    float spacing = 0.f;
    float variety = 0.f;
    float safety = 0.f;
    int repeatedRuns = 0;
    int rejectedProblems = 0;
    bool accepted = false;
    std::string explanation;
};

class GameplayEvaluator {
public:
    static EvaluationResult evaluate(
        std::vector<PlannedSection> const& sections,
        GeneratorSettings const& settings
    );
};

} // namespace ailayout
