#include "AIPlanner.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <sstream>

using namespace geode::prelude;

namespace ailayout {

namespace {

std::string stringField(matjson::Value const& value, char const* key, std::string fallback = {}) {
    return value.get<std::string>(key).unwrapOr(std::move(fallback));
}

int intField(matjson::Value const& value, char const* key, int fallback) {
    return static_cast<int>(value.get<int64_t>(key).unwrapOr(fallback));
}

bool boolField(matjson::Value const& value, char const* key, bool fallback) {
    return value.get<bool>(key).unwrapOr(fallback);
}

float floatField(matjson::Value const& value, char const* key, float fallback) {
    return static_cast<float>(value.get<double>(key).unwrapOr(fallback));
}

matjson::Value enumSchema(std::initializer_list<char const*> values) {
    auto out = matjson::Value::object();
    out["type"] = "string";
    auto allowed = matjson::Value::array();
    for (auto value : values) {
        allowed.push(value);
    }
    out["enum"] = std::move(allowed);
    return out;
}

std::string endpointFor(GeneratorSettings const& settings, AIProvider provider) {
    if (!settings.aiEndpoint.empty()) {
        return settings.aiEndpoint;
    }
    switch (provider) {
        case AIProvider::OpenAI: return "https://api.openai.com/v1/responses";
        case AIProvider::Gemini: return "https://generativelanguage.googleapis.com/v1beta/models/gemini-3.1-pro:generateContent";
        case AIProvider::Claude: return "https://api.anthropic.com/v1/messages";
        case AIProvider::DeepSeek: return "https://api.deepseek.com/chat/completions";
        case AIProvider::Local: break;
    }
    return {};
}

std::string promptFor(MusicTimeline const& timeline, matjson::Value const& schema) {
    std::ostringstream prompt;
    prompt << "You are an expert Geometry Dash level designer. Return ONLY valid JSON matching this schema. "
            << "Do not return markdown, code, object IDs, or explanations. Plan gameplay, visual decoration, "
            << "mode changes and song strategy, but never create unsafe impossible sequences. "
            << "Use only these modes: cube, ship, ball, ufo, wave, robot, spider, swing. "
            << "Use motif names: gentle_step, low_platform, stairs, jump_gap, landing_run, rising_stairs, "
            << "orb_arc, sync_stabs, spike_rhythm, step_down, accent_gap, recovery_platform. "
            << "A drop must increase energy and accents, not remove landing space. Keep transitions at phrase boundaries.\n"
            << "Song strategy must be one of keep, official, custom. officialTrack must be 1..12. "
            << "The local mod remains responsible for validating every value and creating objects.\n"
            << "BPM: " << timeline.bpm << ", duration: " << timeline.duration << ", sections: ";
    for (auto const& section : timeline.sections) {
        prompt << "{" << section.start << "," << section.end << "," << section.name << ",energy=" << section.energy << "} ";
    }
    prompt << "\nJSON schema: " << schema.dump(matjson::NO_INDENTATION);
    return prompt.str();
}

void addMessage(matjson::Value& messages, char const* role, std::string const& content) {
    auto message = matjson::Value::object();
    message["role"] = role;
    message["content"] = content;
    messages.push(std::move(message));
}

std::string choiceText(matjson::Value const& root) {
    auto choicesResult = root["choices"].asArray();
    if (!choicesResult) {
        return {};
    }
    auto const& choices = choicesResult.unwrap();
    if (choices.empty()) {
        return {};
    }
    auto const& message = choices.front()["message"];
    return message.get<std::string>("content").unwrapOrDefault();
}

} // namespace

bool AIPlanner::enabled(GeneratorSettings const& settings) {
    return providerFromInt(settings.aiProvider) != AIProvider::Local
        && !settings.aiApiKey.empty()
        && !endpointFor(settings, providerFromInt(settings.aiProvider)).empty();
}

AIProvider AIPlanner::providerFromInt(int value) {
    return static_cast<AIProvider>(std::clamp(value, 0, 4));
}

char const* AIPlanner::providerName(AIProvider provider) {
    switch (provider) {
        case AIProvider::OpenAI: return "OpenAI / ChatGPT";
        case AIProvider::Gemini: return "Google Gemini";
        case AIProvider::Claude: return "Anthropic Claude";
        case AIProvider::DeepSeek: return "DeepSeek";
        case AIProvider::Local: return "Local fallback";
    }
    return "Local fallback";
}

matjson::Value AIPlanner::schema() {
    auto section = matjson::Value::object();
    section["type"] = "object";
    auto sectionProperties = matjson::Value::object();
    sectionProperties["name"] = enumSchema({"Intro", "Verse", "Build-up", "Drop", "Breakdown", "Outro"});
    sectionProperties["mode"] = enumSchema({"cube", "ship", "ball", "ufo", "wave", "robot", "spider", "swing"});
    sectionProperties["motif"] = enumSchema({
        "gentle_step", "low_platform", "stairs", "jump_gap", "landing_run", "rising_stairs",
        "orb_arc", "sync_stabs", "spike_rhythm", "step_down", "accent_gap", "recovery_platform"
    });
    sectionProperties["drop"] = matjson::Value::object();
    sectionProperties["drop"]["type"] = "boolean";
    sectionProperties["decorate"] = matjson::Value::object();
    sectionProperties["decorate"]["type"] = "boolean";
    sectionProperties["transition"] = matjson::Value::object();
    sectionProperties["transition"]["type"] = "boolean";
    sectionProperties["energy"] = matjson::Value::object();
    sectionProperties["energy"]["type"] = "number";
    sectionProperties["energy"]["minimum"] = 0.0;
    sectionProperties["energy"]["maximum"] = 1.0;
    section["properties"] = std::move(sectionProperties);
    section["required"] = matjson::Value(std::vector<matjson::Value>{
        "name", "mode", "motif", "drop", "decorate", "transition", "energy"
    });
    section["additionalProperties"] = false;

    auto root = matjson::Value::object();
    auto properties = matjson::Value::object();
    properties["title"] = matjson::Value::object();
    properties["title"]["type"] = "string";
    properties["songStrategy"] = enumSchema({"keep", "official", "custom"});
    properties["songID"] = matjson::Value::object();
    properties["songID"]["type"] = "string";
    properties["officialTrack"] = matjson::Value::object();
    properties["officialTrack"]["type"] = "integer";
    properties["officialTrack"]["minimum"] = 1;
    properties["officialTrack"]["maximum"] = 12;
    properties["sections"] = matjson::Value::object();
    properties["sections"]["type"] = "array";
    properties["sections"]["items"] = section;
    root["type"] = "object";
    root["properties"] = std::move(properties);
    root["required"] = matjson::Value(std::vector<matjson::Value>{
        "title", "songStrategy", "songID", "officialTrack", "sections"
    });
    root["additionalProperties"] = false;
    return root;
}

matjson::Value AIPlanner::buildRequest(GeneratorSettings const& settings, MusicTimeline const& timeline) {
    auto provider = providerFromInt(settings.aiProvider);
    auto schemaValue = schema();
    auto prompt = promptFor(timeline, schemaValue);
    auto body = matjson::Value::object();
    body["model"] = settings.aiModel.empty() ? "gpt-5.6" : settings.aiModel;

    if (provider == AIProvider::OpenAI) {
        body["input"] = prompt;
        body["text"] = matjson::Value::object();
        body["text"]["format"] = matjson::Value::object();
        body["text"]["format"]["type"] = "json_schema";
        body["text"]["format"]["name"] = "geometry_dash_level_plan";
        body["text"]["format"]["strict"] = true;
        body["text"]["format"]["schema"] = schemaValue;
    }
    else if (provider == AIProvider::Gemini) {
        auto contents = matjson::Value::array();
        auto content = matjson::Value::object();
        content["role"] = "user";
        auto parts = matjson::Value::array();
        auto part = matjson::Value::object();
        part["text"] = prompt;
        parts.push(std::move(part));
        content["parts"] = std::move(parts);
        contents.push(std::move(content));
        body["contents"] = std::move(contents);
        body["generationConfig"] = matjson::Value::object();
        body["generationConfig"]["responseMimeType"] = "application/json";
        body["generationConfig"]["responseSchema"] = schemaValue;
    }
    else if (provider == AIProvider::Claude) {
        body["max_tokens"] = 4096;
        auto messages = matjson::Value::array();
        addMessage(messages, "user", prompt);
        body["messages"] = std::move(messages);
        body["output_config"] = matjson::Value::object();
        body["output_config"]["format"] = matjson::Value::object();
        body["output_config"]["format"]["type"] = "json_schema";
        body["output_config"]["format"]["schema"] = schemaValue;
    }
    else if (provider == AIProvider::DeepSeek) {
        auto messages = matjson::Value::array();
        addMessage(messages, "system", "Return only JSON. Follow the schema exactly. Empty responses are invalid.");
        addMessage(messages, "user", prompt);
        body["messages"] = std::move(messages);
        body["response_format"] = matjson::Value::object();
        body["response_format"]["type"] = "json_object";
    }
    return body;
}

geode::utils::web::WebFuture AIPlanner::request(GeneratorSettings const& settings, MusicTimeline const& timeline) {
    auto provider = providerFromInt(settings.aiProvider);
    auto request = web::WebRequest();
    request.header("Content-Type", "application/json");
    request.userAgent("AI Layout Studio/0.4.0 (Geode)");
    request.timeout(std::chrono::seconds(45));
    if (provider == AIProvider::Claude) {
        request.header("x-api-key", settings.aiApiKey);
        request.header("anthropic-version", "2023-06-01");
    }
    else if (provider == AIProvider::Gemini) {
        request.header("x-goog-api-key", settings.aiApiKey);
    }
    else {
        request.header("Authorization", "Bearer " + settings.aiApiKey);
    }
    request.bodyJSON(buildRequest(settings, timeline));
    return request.post(endpointFor(settings, provider));
}

std::string AIPlanner::extractPlanText(AIProvider provider, matjson::Value const& root) {
    if (provider == AIProvider::OpenAI) {
        auto direct = root.get<std::string>("output_text").unwrapOrDefault();
        if (!direct.empty()) {
            return direct;
        }
    }

    if (provider == AIProvider::Gemini) {
        auto candidatesResult = root["candidates"].asArray();
        if (candidatesResult) {
            auto const& candidates = candidatesResult.unwrap();
            if (!candidates.empty()) {
                auto partsResult = candidates.front()["content"]["parts"].asArray();
                if (partsResult && !partsResult.unwrap().empty()) {
                    return partsResult.unwrap().front().get<std::string>("text").unwrapOrDefault();
                }
            }
        }
    }

    if (provider == AIProvider::Claude) {
        auto contentResult = root["content"].asArray();
        if (!contentResult) {
            return {};
        }
        auto const& content = contentResult.unwrap();
        for (auto const& item : content) {
            if (item.get<std::string>("type").unwrapOrDefault() == "text") {
                return item.get<std::string>("text").unwrapOrDefault();
            }
        }
    }

    if (provider == AIProvider::OpenAI || provider == AIProvider::DeepSeek) {
        return choiceText(root);
    }
    return {};
}

AIPlanResult AIPlanner::parse(GeneratorSettings const& settings, geode::utils::web::WebResponse const& response) {
    AIPlanResult result;
    if (!response.ok()) {
        result.message = "La API de IA respondió con HTTP " + std::to_string(response.code())
            + ": " + std::string(response.errorMessage());
        return result;
    }

    auto root = response.json().unwrapOrDefault();
    auto text = extractPlanText(providerFromInt(settings.aiProvider), root);
    if (text.empty()) {
        result.message = "El proveedor IA devolvió una respuesta vacía o no reconocida.";
        return result;
    }

    auto planJSON = matjson::Value::parse(text).unwrapOrDefault();
    result = parsePlanJSON(planJSON, MusicTimeline{});
    if (!result.success) {
        result.message = "El plan IA no cumple el contrato estructurado: " + result.message;
    }
    return result;
}

AIPlanResult AIPlanner::parsePlanJSON(matjson::Value const& value, MusicTimeline const& timeline) {
    AIPlanResult result;
    if (!value.isObject()) {
        result.message = "la raíz no es un objeto JSON";
        return result;
    }

    result.plan.title = stringField(value, "title", "AI Layout Studio Level");
    result.plan.songStrategy = stringField(value, "songStrategy", "keep");
    result.plan.songID = stringField(value, "songID");
    result.plan.officialTrack = std::clamp(intField(value, "officialTrack", 1), 1, 12);
    auto sectionsResult = value.get("sections");
    if (!sectionsResult) {
        result.message = "falta el array sections";
        return result;
    }
    auto sectionValuesResult = sectionsResult.unwrap().asArray();
    if (!sectionValuesResult) {
        result.message = "sections no es un array";
        return result;
    }
    for (auto const& sectionValue : sectionValuesResult.unwrap()) {
        AISectionPlan section;
        section.name = stringField(sectionValue, "name", "Verse");
        section.mode = stringField(sectionValue, "mode", "cube");
        section.motif = stringField(sectionValue, "motif", "gentle_step");
        section.drop = boolField(sectionValue, "drop", false);
        section.decorate = boolField(sectionValue, "decorate", true);
        section.transition = boolField(sectionValue, "transition", false);
        section.energy = std::clamp(floatField(sectionValue, "energy", 0.5f), 0.f, 1.f);
        result.plan.sections.push_back(std::move(section));
    }
    result.plan = sanitize(std::move(result.plan), timeline);
    result.success = !result.plan.sections.empty();
    result.message = result.success ? "Plan IA validado." : "no se recibieron secciones";
    return result;
}

LevelPlan AIPlanner::sanitize(LevelPlan plan, MusicTimeline const& timeline) {
    static constexpr std::array<char const*, 8> modes = {"cube", "ship", "ball", "ufo", "wave", "robot", "spider", "swing"};
    static constexpr std::array<char const*, 12> motifs = {
        "gentle_step", "low_platform", "stairs", "jump_gap", "landing_run", "rising_stairs",
        "orb_arc", "sync_stabs", "spike_rhythm", "step_down", "accent_gap", "recovery_platform"
    };
    auto valid = [](auto const& values, std::string const& value) {
        return std::find(values.begin(), values.end(), value) != values.end();
    };

    if (plan.title.empty()) {
        plan.title = "AI Layout Studio Level";
    }
    if (plan.songStrategy != "keep" && plan.songStrategy != "official" && plan.songStrategy != "custom") {
        plan.songStrategy = "keep";
    }
    plan.officialTrack = std::clamp(plan.officialTrack, 1, 12);
    auto expected = timeline.sections.size();
    if (expected > 0 && plan.sections.size() > expected) {
        plan.sections.resize(expected);
    }
    for (auto& section : plan.sections) {
        if (!valid(modes, section.mode)) section.mode = "cube";
        if (!valid(motifs, section.motif)) section.motif = "gentle_step";
        if (section.name.empty()) section.name = "Verse";
        section.energy = std::clamp(section.energy, 0.f, 1.f);
    }
    return plan;
}

} // namespace ailayout
