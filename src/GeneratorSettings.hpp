#pragma once

#include <Geode/Geode.hpp>
#include <algorithm>
#include <cstdint>

namespace ailayout {

enum class Difficulty : int {
    Easy = 0,
    Normal,
    Hard,
    Harder,
    Insane,
    EasyDemon,
    MediumDemon,
    HardDemon,
    InsaneDemon,
    ExtremeDemon,
};

enum class Style : int {
    Classic = 0,
    Modern,
    Sync,
    Flow,
    Technical,
    Experimental,
    Balanced,
};

enum class SongSource : int {
    Auto = 0,
    Official,
    Custom,
};

enum class DecorationStyle : int {
    Minimal = 0,
    Classic,
    Modern,
    Glow,
    Tech,
    Organic,
    Mixed,
};

enum class StartSpeed : int {
    Normal = 0,
    Slow,
    Fast,
    Faster,
    Fastest,
};

enum class SpeedChangeMode : int {
    None = 0,
    EverySection,
    DropsOnly,
    EveryPhrase,
};

struct GeneratorSettings {
    Difficulty difficulty = Difficulty::Hard;
    Style style = Style::Balanced;
    int density = 5;
    int musicSync = 8;
    int variation = 7;
    int modeChanges = 3;
    int transitions = 8;
    bool backupBeforeGenerate = true;
    SongSource songSource = SongSource::Auto;
    std::string songID;

    bool generateOrbs = true;
    bool generatePads = true;
    bool generateEffects = true;
    DecorationStyle decorationStyle = DecorationStyle::Mixed;
    StartSpeed startSpeed = StartSpeed::Normal;
    SpeedChangeMode speedChanges = SpeedChangeMode::EverySection;
    bool removeGround = false;
    bool aiPalEnabled = true;
    bool aiPalAutoTip = false;
    std::string backgroundColor = "#132033";
    std::string groundColor = "#334A64";
    std::string middleGroundColor = "#203044";

    int aiProvider = 0;
    std::string aiModel = "gpt-5.6";
    std::string aiEndpoint;
    std::string aiApiKey;

    static GeneratorSettings load() {
        auto* mod = geode::Mod::get();
        auto clampSetting = [mod](char const* key, int fallback, int minimum, int maximum) {
            auto value = static_cast<int>(mod->getSettingValue<int64_t>(key));
            if (value < minimum || value > maximum) {
                return fallback;
            }
            return value;
        };

        GeneratorSettings out;
        out.difficulty = static_cast<Difficulty>(clampSetting("difficulty", 2, 0, 9));
        out.style = static_cast<Style>(clampSetting("style", 6, 0, 6));
        out.density = clampSetting("gameplay-density", 5, 1, 10);
        out.musicSync = clampSetting("music-sync", 8, 0, 10);
        out.variation = clampSetting("variation", 7, 0, 10);
        out.modeChanges = clampSetting("mode-changes", 3, 0, 10);
        out.transitions = clampSetting("transitions", 8, 0, 10);
        out.songSource = static_cast<SongSource>(clampSetting("song-source", 0, 0, 2));
        out.backupBeforeGenerate = mod->getSettingValue<bool>("backup-on-generate");
        out.songID = mod->getSettingValue<std::string>("song-id");

        out.generateOrbs = mod->getSettingValue<bool>("generate-orbs");
        out.generatePads = mod->getSettingValue<bool>("generate-pads");
        out.generateEffects = mod->getSettingValue<bool>("generate-effects");
        out.decorationStyle = static_cast<DecorationStyle>(clampSetting("decoration-style", 6, 0, 6));
        out.startSpeed = static_cast<StartSpeed>(clampSetting("start-speed", 0, 0, 4));
        out.speedChanges = static_cast<SpeedChangeMode>(clampSetting("speed-changes", 1, 0, 3));
        out.removeGround = mod->getSettingValue<bool>("remove-ground");
        out.aiPalEnabled = mod->getSettingValue<bool>("ai-pal-enabled");
        out.aiPalAutoTip = mod->getSettingValue<bool>("ai-pal-auto-tip");
        out.backgroundColor = mod->getSettingValue<std::string>("background-color");
        out.groundColor = mod->getSettingValue<std::string>("ground-color");
        out.middleGroundColor = mod->getSettingValue<std::string>("middleground-color");

        out.aiProvider = clampSetting("ai-provider", 0, 0, 4);
        out.aiModel = mod->getSettingValue<std::string>("ai-model");
        out.aiEndpoint = mod->getSettingValue<std::string>("ai-endpoint");
        out.aiApiKey = mod->getSettingValue<std::string>("ai-api-key");
        return out;
    }

    int difficultyLevel() const {
        return static_cast<int>(difficulty);
    }

    int targetEventsPerBeat() const {
        auto base = 1 + density / 4;
        auto difficultyBonus = difficultyLevel() >= static_cast<int>(Difficulty::Hard) ? 1 : 0;
        return std::clamp(base + difficultyBonus, 1, 3);
    }

    float minimumInputSpacing() const {
        auto difficultyFactor = 1.f - static_cast<float>(difficultyLevel()) * 0.045f;
        auto transitionFactor = 1.f + static_cast<float>(10 - transitions) * 0.02f;
        return std::clamp(0.22f * difficultyFactor * transitionFactor, 0.10f, 0.28f);
    }
};

} // namespace ailayout
