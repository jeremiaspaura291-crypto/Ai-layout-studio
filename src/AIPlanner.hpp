#pragma once

#include "AudioAnalyzer.hpp"
#include "GeneratorSettings.hpp"

#include <Geode/utils/web.hpp>
#include <functional>
#include <string>
#include <vector>

namespace ailayout {

enum class AIProvider : int {
    Local = 0,
    OpenAI,
    Gemini,
    Claude,
    DeepSeek,
};

struct AISectionPlan {
    std::string name = "Verse";
    std::string mode = "cube";
    std::string motif = "stairs";
    bool drop = false;
    bool decorate = true;
    bool transition = false;
    float energy = 0.5f;
};

struct LevelPlan {
    std::string title = "AI Layout Studio Level";
    std::string songStrategy = "keep";
    std::string songID;
    int officialTrack = 1;
    std::vector<AISectionPlan> sections;
};

struct AIPlanResult {
    bool success = false;
    LevelPlan plan;
    std::string message;
};

class AIPlanner {
public:
    static bool enabled(GeneratorSettings const& settings);
    static geode::utils::web::WebFuture request(GeneratorSettings const& settings, MusicTimeline const& timeline);
    static AIPlanResult parse(GeneratorSettings const& settings, geode::utils::web::WebResponse const& response);
    static LevelPlan sanitize(LevelPlan plan, MusicTimeline const& timeline);
    static char const* providerName(AIProvider provider);
    static AIProvider providerFromInt(int value);

private:
    static matjson::Value schema();
    static matjson::Value buildRequest(GeneratorSettings const& settings, MusicTimeline const& timeline);
    static std::string extractPlanText(AIProvider provider, matjson::Value const& root);
    static AIPlanResult parsePlanJSON(matjson::Value const& value, MusicTimeline const& timeline);
};

} // namespace ailayout
