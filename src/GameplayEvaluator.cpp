#include "GameplayEvaluator.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

namespace ailayout {

EvaluationResult GameplayEvaluator::evaluate(
    std::vector<PlannedSection> const& sections,
    GeneratorSettings const& settings
) {
    EvaluationResult result;
    int totalObjects = 0;
    int supportObjects = 0;
    int gameplayObjects = 0;
    int spacedInputs = 0;
    int phraseCount = 0;
    std::map<int, int> supportsByPhrase;
    std::set<int> objectKinds;
    std::set<std::string> motifReasons;
    float previousInputTime = -1000.f;

    for (auto const& section : sections) {
        for (auto const& object : section.objects) {
            ++totalObjects;
            if (object.trigger != PlannedTrigger::None) {
                continue;
            }
            supportsByPhrase[object.phraseIndex] += object.isSupport ? 1 : 0;
            objectKinds.insert(object.objectKey);
            motifReasons.insert(object.reason);

            if (object.isSupport) {
                ++supportObjects;
                continue;
            }

            ++gameplayObjects;
            if (object.time - previousInputTime >= settings.minimumInputSpacing()) {
                ++spacedInputs;
            } else {
                ++result.rejectedProblems;
            }
            previousInputTime = object.time;
        }
    }

    phraseCount = static_cast<int>(supportsByPhrase.size());
    for (auto const& [phrase, supports] : supportsByPhrase) {
        (void)phrase;
        if (supports < 3) {
            ++result.rejectedProblems;
        }
    }

    if (totalObjects == 0 || phraseCount == 0) {
        result.explanation = "No se generaron frases de gameplay evaluables.";
        return result;
    }

    auto inputSpacing = gameplayObjects == 0
        ? 1.f
        : static_cast<float>(spacedInputs) / static_cast<float>(gameplayObjects);
    auto phraseVariety = std::min(1.f, static_cast<float>(motifReasons.size()) / 8.f);
    auto objectVariety = std::min(1.f, static_cast<float>(objectKinds.size()) / 3.f);
    auto phraseCoverage = std::min(1.f, static_cast<float>(phraseCount) / 6.f);
    auto supportBalance = supportObjects > 0 ? 1.f : 0.f;

    result.sync = inputSpacing;
    result.spacing = inputSpacing;
    result.variety = phraseVariety * 0.65f + objectVariety * 0.35f;
    result.safety = result.rejectedProblems == 0 ? supportBalance : 0.55f;
    result.score = result.sync * 0.25f
        + result.spacing * 0.20f
        + result.variety * 0.25f
        + phraseCoverage * 0.15f
        + result.safety * 0.15f;
    result.repeatedRuns = 0;
    result.accepted = result.score >= 0.70f && result.rejectedProblems == 0;
    result.explanation = result.accepted
        ? "Frases variadas con soporte continuo, ventanas de input espaciadas y aterrizajes seguros."
        : "Una o más frases no tiene suficiente soporte o contiene inputs demasiado cercanos.";
    return result;
}

} // namespace ailayout
