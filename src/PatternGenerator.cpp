#include "PatternGenerator.hpp"
#include "AIPlanner.hpp"

#include <algorithm>
#include <array>
#include <cmath>

namespace ailayout {

namespace {
// Geometry Dash object origins use a 30-unit grid; the playable ground is at Y=15.
constexpr float kGroundY = 15.f;
constexpr float kStep1Y = 45.f;
constexpr float kStep2Y = 75.f;
constexpr float kStep3Y = 105.f;
constexpr float kOrbOffsetY = 78.f;

float supportStep(float beat) {
    return std::clamp(beat * 0.18f, 0.075f, 0.11f);
}
int modeObjectKey(GameMode mode) {
    switch (mode) {
        case GameMode::Cube: return ObjectKey::CubePortal;
        case GameMode::Ship: return ObjectKey::ShipPortal;
        case GameMode::Ball: return ObjectKey::BallPortal;
        case GameMode::UFO: return ObjectKey::UFOPortal;
        case GameMode::Wave: return ObjectKey::WavePortal;
        case GameMode::Robot: return ObjectKey::RobotPortal;
        case GameMode::Spider: return ObjectKey::SpiderPortal;
        case GameMode::Swing: return ObjectKey::SwingPortal;
    }
    return ObjectKey::CubePortal;
}

int hexDigit(char value) {
    if (value >= '0' && value <= '9') return value - '0';
    if (value >= 'a' && value <= 'f') return value - 'a' + 10;
    if (value >= 'A' && value <= 'F') return value - 'A' + 10;
    return -1;
}

cocos2d::ccColor3B parseHexColor(std::string const& value, cocos2d::ccColor3B fallback) {
    if (value.size() != 7 || value.front() != '#') {
        return fallback;
    }
    auto redHigh = hexDigit(value[1]);
    auto redLow = hexDigit(value[2]);
    auto greenHigh = hexDigit(value[3]);
    auto greenLow = hexDigit(value[4]);
    auto blueHigh = hexDigit(value[5]);
    auto blueLow = hexDigit(value[6]);
    if (redHigh < 0 || redLow < 0 || greenHigh < 0 || greenLow < 0 || blueHigh < 0 || blueLow < 0) {
        return fallback;
    }
    return {
        static_cast<GLubyte>(redHigh * 16 + redLow),
        static_cast<GLubyte>(greenHigh * 16 + greenLow),
        static_cast<GLubyte>(blueHigh * 16 + blueLow),
    };
}

GameMode modeFromName(std::string const& name) {
    if (name == "ship") return GameMode::Ship;
    if (name == "ball") return GameMode::Ball;
    if (name == "ufo") return GameMode::UFO;
    if (name == "wave") return GameMode::Wave;
    if (name == "robot") return GameMode::Robot;
    if (name == "spider") return GameMode::Spider;
    if (name == "swing") return GameMode::Swing;
    return GameMode::Cube;
}

PatternGenerator::Motif motifFromName(std::string const& name) {
    if (name == "low_platform") return PatternGenerator::Motif::LowPlatform;
    if (name == "stairs") return PatternGenerator::Motif::Stairs;
    if (name == "jump_gap") return PatternGenerator::Motif::JumpGap;
    if (name == "landing_run") return PatternGenerator::Motif::LandingRun;
    if (name == "rising_stairs") return PatternGenerator::Motif::RisingStairs;
    if (name == "orb_arc") return PatternGenerator::Motif::OrbArc;
    if (name == "sync_stabs") return PatternGenerator::Motif::SyncStabs;
    if (name == "spike_rhythm") return PatternGenerator::Motif::SpikeRhythm;
    if (name == "step_down") return PatternGenerator::Motif::StepDown;
    if (name == "accent_gap") return PatternGenerator::Motif::AccentGap;
    if (name == "recovery_platform") return PatternGenerator::Motif::RecoveryPlatform;
    return PatternGenerator::Motif::GentleStep;
}
} // namespace

float PatternGenerator::beatDuration(MusicTimeline const& timeline) {
    return 60.f / std::clamp(timeline.bpm, 60.f, 240.f);
}

void PatternGenerator::addSupport(
    PlannedSection& output,
    float time,
    float y,
    int phraseIndex,
    char const* reason
) {
    for (auto const& existing : output.objects) {
        if (existing.isSupport && std::abs(existing.time - time) < 0.025f && std::abs(existing.y - y) < 2.f) {
            return;
        }
    }
    PlannedObject object;
    object.objectKey = ObjectKey::BasicBlock;
    object.time = time;
    object.y = y;
    object.isSupport = true;
    object.phraseIndex = phraseIndex;
    object.reason = reason;
    output.objects.push_back(std::move(object));
}

void PatternGenerator::addSpike(
    PlannedSection& output,
    float time,
    float y,
    int phraseIndex,
    char const* reason
) {
    PlannedObject object;
    object.objectKey = ObjectKey::Spike;
    object.time = time;
    object.y = y;
    object.phraseIndex = phraseIndex;
    object.reason = reason;
    output.objects.push_back(std::move(object));
}

void PatternGenerator::addOrb(
    PlannedSection& output,
    float time,
    float y,
    int phraseIndex,
    char const* reason,
    int objectKey
) {
    PlannedObject object;
    object.objectKey = objectKey;
    object.time = time;
    object.y = y;
    object.phraseIndex = phraseIndex;
    object.isOrb = true;
    object.reason = reason;
    output.objects.push_back(std::move(object));
}

void PatternGenerator::addPad(
    PlannedSection& output,
    float time,
    float y,
    int phraseIndex,
    char const* reason,
    int objectKey
) {
    PlannedObject object;
    object.objectKey = objectKey;
    object.time = time;
    object.y = y + 30.f;
    object.phraseIndex = phraseIndex;
    object.isPad = true;
    object.reason = reason;
    output.objects.push_back(std::move(object));
}

void PatternGenerator::addColorTrigger(
    PlannedSection& output,
    float time,
    int phraseIndex,
    cocos2d::ccColor3B color,
    int targetChannel
) {
    PlannedObject trigger;
    trigger.objectKey = ObjectKey::ColorTrigger;
    trigger.time = time;
    trigger.y = 330.f;
    trigger.phraseIndex = phraseIndex;
    trigger.trigger = PlannedTrigger::Color;
    trigger.triggerColorChannel = targetChannel;
    trigger.triggerColor = color;
    trigger.triggerDuration = 0.65f;
    trigger.reason = "section color transition";
    output.objects.push_back(std::move(trigger));
}

void PatternGenerator::addPulseTrigger(
    PlannedSection& output,
    float time,
    int phraseIndex,
    cocos2d::ccColor3B color,
    float duration
) {
    PlannedObject trigger;
    trigger.objectKey = ObjectKey::PulseTrigger;
    trigger.time = time;
    trigger.y = 360.f;
    trigger.phraseIndex = phraseIndex;
    trigger.trigger = PlannedTrigger::Pulse;
    trigger.triggerColor = color;
    trigger.triggerDuration = duration;
    trigger.reason = "phrase pulse accent";
    output.objects.push_back(std::move(trigger));
}

void PatternGenerator::addSpeedPortal(PlannedSection& output, float time, int phraseIndex, int speedIndex) {
    static constexpr std::array<int, 5> keys = {
        ObjectKey::NormalSpeedPortal,
        ObjectKey::SlowSpeedPortal,
        ObjectKey::FastSpeedPortal,
        ObjectKey::FasterSpeedPortal,
        ObjectKey::FastestSpeedPortal,
    };
    auto index = std::clamp(speedIndex, 0, static_cast<int>(keys.size()) - 1);
    PlannedObject portal;
    portal.objectKey = keys.at(static_cast<size_t>(index));
    portal.time = time;
    portal.y = kGroundY + 30.f;
    portal.phraseIndex = phraseIndex;
    portal.isSpeedPortal = true;
    portal.reason = "musical speed transition";
    output.objects.push_back(std::move(portal));
}

void PatternGenerator::addModePortal(PlannedSection& output, float time, int phraseIndex, GameMode mode) {
    PlannedObject portal;
    portal.objectKey = modeObjectKey(mode);
    portal.time = time;
    portal.y = kGroundY + 30.f;
    portal.phraseIndex = phraseIndex;
    portal.mode = mode;
    portal.isModePortal = true;
    portal.reason = "AI phrase mode transition";
    output.objects.push_back(std::move(portal));
}

void PatternGenerator::appendModeMotif(
    PlannedSection& output,
    GameMode mode,
    float start,
    float beat,
    int phraseIndex,
    GeneratorSettings const& settings
) {
    auto step = supportStep(beat);
    auto platform = [&](float offset, float duration, float y, char const* reason) {
        auto end = start + offset + duration;
        for (float time = start + offset; time <= end + 0.001f; time += step) {
            addSupport(output, time, y, phraseIndex, reason);
        }
    };
    switch (mode) {
        case GameMode::Ship:
            platform(0.f, 4.f * beat, 70.f, "ship lower tunnel");
            platform(0.f, 4.f * beat, 285.f, "ship upper tunnel");
            break;
        case GameMode::Wave:
            platform(0.f, 0.90f * beat, 75.f, "wave lower guide");
            platform(0.90f * beat, 0.90f * beat, 255.f, "wave upper guide");
            platform(1.80f * beat, 0.90f * beat, 105.f, "wave center guide");
            platform(2.70f * beat, 1.30f * beat, 225.f, "wave exit guide");
            break;
        case GameMode::UFO:
            platform(0.f, 1.1f * beat, 120.f, "ufo takeoff");
            platform(1.35f * beat, 0.95f * beat, 195.f, "ufo bounce target");
            platform(2.55f * beat, 1.45f * beat, 135.f, "ufo landing");
            if (settings.musicSync >= 4) addOrb(output, start + 1.15f * beat, 120.f + kOrbOffsetY, phraseIndex, "ufo beat orb");
            break;
        case GameMode::Swing:
            platform(0.f, 1.0f * beat, 85.f, "swing lower guide");
            platform(1.0f * beat, 1.0f * beat, 250.f, "swing upper guide");
            platform(2.0f * beat, 2.0f * beat, 120.f, "swing center recovery");
            break;
        case GameMode::Ball:
        case GameMode::Robot:
        case GameMode::Spider:
        case GameMode::Cube:
            appendMotif(output, Motif::Stairs, start, beat, phraseIndex, settings);
            break;
    }
}

PatternGenerator::Motif PatternGenerator::chooseMotif(
    MusicSection const& section,
    GeneratorSettings const& settings,
    int phraseIndex
) {
    auto styleOffset = static_cast<int>(settings.style);
    auto difficultyOffset = settings.difficultyLevel();
    auto select = [&](auto const& motifs) {
        auto index = (phraseIndex * 3 + styleOffset + difficultyOffset) % static_cast<int>(motifs.size());
        return motifs.at(static_cast<size_t>(index));
    };

    if (section.name == "Intro") {
        return select(std::array{Motif::GentleStep, Motif::LowPlatform, Motif::GentleStep});
    }
    if (section.name == "Verse") {
        return select(std::array{Motif::Stairs, Motif::JumpGap, Motif::LandingRun});
    }
    if (section.name == "Build-up") {
        return select(std::array{Motif::RisingStairs, Motif::OrbArc, Motif::SyncStabs});
    }
    if (section.name == "Drop") {
        return select(std::array{Motif::SpikeRhythm, Motif::OrbArc, Motif::StepDown, Motif::AccentGap});
    }
    return select(std::array{Motif::RecoveryPlatform, Motif::GentleStep, Motif::LowPlatform});
}

void PatternGenerator::appendMotif(
    PlannedSection& output,
    Motif motif,
    float start,
    float beat,
    int phraseIndex,
    GeneratorSettings const& settings
) {
    auto step = supportStep(beat);
    auto difficulty = settings.difficultyLevel();
    auto allowSpike = difficulty >= static_cast<int>(Difficulty::Normal);
    auto allowSecondSpike = difficulty >= static_cast<int>(Difficulty::Harder);
    auto allowOrb = settings.generateOrbs
        && settings.musicSync >= 5
        && difficulty >= static_cast<int>(Difficulty::Normal);
    auto allowPad = settings.generatePads
        && difficulty >= static_cast<int>(Difficulty::Normal);
    auto technical = settings.style == Style::Technical || difficulty >= static_cast<int>(Difficulty::EasyDemon);

    auto platform = [&](float offset, float duration, float y, char const* reason) {
        auto end = start + offset + duration;
        for (float time = start + offset; time <= end + 0.001f; time += step) {
            addSupport(output, time, y, phraseIndex, reason);
        }
    };
    auto spike = [&](float offset, float supportY, char const* reason) {
        if (allowSpike) {
            addSpike(output, start + offset, supportY + 30.f, phraseIndex, reason);
        }
    };
    auto orb = [&](float offset, float supportY, char const* reason, int objectKey = ObjectKey::YellowOrb) {
        if (allowOrb) {
            addOrb(output, start + offset, supportY + kOrbOffsetY, phraseIndex, reason, objectKey);
        }
    };
    auto pad = [&](float offset, float supportY, char const* reason, int objectKey = ObjectKey::YellowPad) {
        if (allowPad) {
            addPad(output, start + offset, supportY, phraseIndex, reason, objectKey);
        }
    };

    switch (motif) {
        case Motif::GentleStep:
            platform(0.f, 1.20f * beat, kGroundY, "gentle step takeoff");
            platform(1.20f * beat, 1.25f * beat, kStep1Y, "gentle step rise");
            platform(2.45f * beat, 1.55f * beat, kGroundY, "gentle step landing");
            pad(0.92f * beat, kGroundY, "gentle step launch pad");
            break;

        case Motif::LowPlatform:
            platform(0.f, 1.45f * beat, kGroundY, "low platform start");
            platform(1.45f * beat, 1.25f * beat, kStep1Y, "low platform upper");
            platform(2.70f * beat, 1.30f * beat, kGroundY, "low platform exit");
            break;

        case Motif::Stairs:
            platform(0.f, 0.95f * beat, kGroundY, "stairs base");
            platform(0.95f * beat, 0.90f * beat, kStep1Y, "stairs first rise");
            platform(1.85f * beat, 0.90f * beat, kStep2Y, "stairs second rise");
            platform(2.75f * beat, 1.25f * beat, kStep1Y, "stairs exit");
            break;

        case Motif::JumpGap:
            platform(0.f, 1.15f * beat, kGroundY, "jump gap takeoff");
            platform(1.58f * beat, 1.12f * beat, kStep1Y, "jump gap target");
            platform(2.70f * beat, 1.30f * beat, kGroundY, "jump gap landing");
            if (technical) {
                orb(1.28f * beat, kGroundY, "jump gap sync orb", ObjectKey::PinkOrb);
            }
            pad(0.84f * beat, kGroundY, "jump gap prepared pad", ObjectKey::PinkPad);
            break;

        case Motif::LandingRun:
            platform(0.f, 4.f * beat, kGroundY, "landing run support");
            if (allowSpike) {
                spike(1.00f * beat, kGroundY, "landing run first accent");
            }
            if (allowSecondSpike) {
                spike(2.75f * beat, kGroundY, "landing run second accent");
            } else if (allowOrb) {
                orb(2.10f * beat, kGroundY, "landing run orb accent", ObjectKey::YellowOrb);
            }
            pad(1.78f * beat, kGroundY, "landing run controlled pad", ObjectKey::BluePad);
            break;

        case Motif::RisingStairs:
            platform(0.f, 0.85f * beat, kGroundY, "build-up base");
            platform(0.85f * beat, 0.85f * beat, kStep1Y, "build-up step one");
            platform(1.70f * beat, 0.85f * beat, kStep2Y, "build-up step two");
            platform(2.55f * beat, 1.45f * beat, kStep3Y, "build-up climax platform");
            if (allowOrb) {
                orb(2.15f * beat, kStep2Y, "build-up orb accent");
            }
            break;

        case Motif::OrbArc:
            platform(0.f, 0.90f * beat, kGroundY, "orb arc takeoff");
            platform(1.50f * beat, 1.00f * beat, kStep2Y, "orb arc apex support");
            platform(2.65f * beat, 1.35f * beat, kGroundY, "orb arc landing");
            orb(1.10f * beat, kGroundY, "orb arc input");
            if (technical && allowOrb) {
                orb(2.30f * beat, kStep2Y, "orb arc exit input");
            }
            break;

        case Motif::SyncStabs:
            platform(0.f, 0.90f * beat, kGroundY, "sync stabs start");
            platform(1.05f * beat, 0.75f * beat, kStep1Y, "sync stabs upper one");
            platform(2.00f * beat, 0.75f * beat, kGroundY, "sync stabs lower");
            platform(2.95f * beat, 1.05f * beat, kStep1Y, "sync stabs exit");
            if (allowOrb) {
                orb(0.88f * beat, kGroundY, "sync stab one", ObjectKey::YellowOrb);
                orb(2.72f * beat, kGroundY, "sync stab two", ObjectKey::RedOrb);
            }
            pad(1.42f * beat, kGroundY, "sync stab bounce pad", ObjectKey::PinkPad);
            break;

        case Motif::SpikeRhythm:
            platform(0.f, 4.f * beat, kGroundY, "spike rhythm support");
            spike(0.90f * beat, kGroundY, "spike rhythm one");
            if (allowSecondSpike) {
                spike(2.00f * beat, kGroundY, "spike rhythm two");
            }
            if (technical) {
                spike(3.10f * beat, kGroundY, "spike rhythm three");
            }
            break;

        case Motif::StepDown:
            platform(0.f, 1.10f * beat, kStep2Y, "step down high start");
            platform(1.10f * beat, 0.95f * beat, kStep1Y, "step down middle");
            platform(2.05f * beat, 1.95f * beat, kGroundY, "step down recovery");
            if (allowOrb) {
                orb(1.75f * beat, kStep1Y, "step down sync orb", ObjectKey::PinkOrb);
            }
            pad(2.26f * beat, kGroundY, "step down recovery pad", ObjectKey::BluePad);
            break;

        case Motif::AccentGap:
            platform(0.f, 1.00f * beat, kGroundY, "accent gap takeoff");
            platform(1.45f * beat, 0.95f * beat, kStep1Y, "accent gap center");
            platform(2.75f * beat, 1.25f * beat, kGroundY, "accent gap landing");
            if (allowSpike) {
                spike(0.78f * beat, kGroundY, "accent gap spike");
            }
            if (allowOrb) {
                orb(2.35f * beat, kStep1Y, "accent gap orb", ObjectKey::YellowOrb);
            }
            pad(0.54f * beat, kGroundY, "accent gap launch pad");
            break;

        case Motif::RecoveryPlatform:
            platform(0.f, 1.65f * beat, kGroundY, "recovery start");
            platform(1.65f * beat, 1.05f * beat, kStep1Y, "recovery lift");
            platform(2.70f * beat, 1.30f * beat, kGroundY, "recovery exit");
            break;
    }
}

std::vector<PlannedSection> PatternGenerator::generate(
    MusicTimeline const& timeline,
    GeneratorSettings const& settings,
    LevelPlan const* aiPlan
) {
    std::vector<PlannedSection> result;
    result.reserve(timeline.sections.size());

    auto beat = beatDuration(timeline);
    auto phraseDuration = beat * 4.f;
    int globalPhrase = 0;
    GameMode previousMode = GameMode::Cube;
    bool hasPreviousMode = false;

    for (size_t sectionIndex = 0; sectionIndex < timeline.sections.size(); ++sectionIndex) {
        auto const& section = timeline.sections[sectionIndex];
        PlannedSection output;
        output.section = section;
        constexpr float kGameplayLead = 1.05f;
        auto phraseCount = static_cast<int>(std::ceil((section.end - section.start) / phraseDuration));
        if (sectionIndex == 0) {
            for (int runway = 0; runway < 8; ++runway) {
                addSupport(output, 0.32f + static_cast<float>(runway) * 0.10f, kGroundY, -1, "safe starting runway");
            }
        }

        for (int localPhrase = 0; localPhrase < phraseCount; ++localPhrase) {
            auto start = section.start + kGameplayLead + static_cast<float>(localPhrase) * phraseDuration;
            if (start >= section.end + kGameplayLead) {
                break;
            }
            auto motif = chooseMotif(section, settings, globalPhrase);
            auto mode = GameMode::Cube;
            AISectionPlan const* guide = nullptr;
            if (aiPlan && !aiPlan->sections.empty()) {
                guide = &aiPlan->sections.at(std::min(sectionIndex, aiPlan->sections.size() - 1));
                motif = motifFromName(guide->motif);
                mode = modeFromName(guide->mode);
            }
            if (guide && localPhrase == 0 && hasPreviousMode && mode != previousMode && settings.modeChanges > 0) {
                addModePortal(output, start + 0.15f * beat, globalPhrase, mode);
            }
            if (guide && mode != GameMode::Cube) {
                appendModeMotif(output, mode, start, beat, globalPhrase, settings);
            }
            else {
                appendMotif(output, motif, start, beat, globalPhrase, settings);
            }
            if (guide && guide->drop) {
                appendMotif(output, Motif::SpikeRhythm, start, beat, globalPhrase, settings);
            }
            if (settings.decorationStyle != DecorationStyle::Minimal
                && (!guide || guide->decorate)) {
                auto decorationCount = static_cast<int>(settings.decorationStyle) == static_cast<int>(DecorationStyle::Tech)
                    ? 5
                    : static_cast<int>(settings.decorationStyle) == static_cast<int>(DecorationStyle::Classic)
                        ? 2
                        : 3;
                for (int decoration = 0; decoration < decorationCount; ++decoration) {
                    PlannedObject object;
                    object.objectKey = ObjectKey::BasicBlock;
                    object.time = start + (0.50f + decoration * 1.25f) * beat;
                    object.y = 300.f + static_cast<float>((decoration + globalPhrase) % 2) * 30.f;
                    object.phraseIndex = globalPhrase;
                    object.isDecoration = true;
                    object.rotation = decoration == 1 ? 15.f : (decoration == 2 ? -15.f : 0.f);
                    object.reason = guide->drop ? "drop decoration accent" : "phrase decoration accent";
                    output.objects.push_back(std::move(object));
                }
            }

            if (settings.generateEffects && globalPhrase == 0) {
                addColorTrigger(output, 0.08f, globalPhrase,
                    parseHexColor(settings.backgroundColor, {19, 32, 51}), 1000);
                addColorTrigger(output, 0.12f, globalPhrase,
                    parseHexColor(settings.groundColor, {51, 74, 100}), 1001);
                addColorTrigger(output, 0.16f, globalPhrase,
                    parseHexColor(settings.middleGroundColor, {32, 48, 68}), 1002);
            }

            if (settings.speedChanges != SpeedChangeMode::None) {
                auto mode = settings.speedChanges;
                auto shouldChange = mode == SpeedChangeMode::EveryPhrase
                    || (mode == SpeedChangeMode::EverySection && localPhrase == 0)
                    || (mode == SpeedChangeMode::DropsOnly && guide && guide->drop && localPhrase == 0);
                if (shouldChange) {
                    auto speedIndex = guide && guide->drop
                        ? static_cast<int>(StartSpeed::Faster)
                        : (globalPhrase % 3 == 0 ? static_cast<int>(StartSpeed::Normal)
                            : static_cast<int>(StartSpeed::Fast));
                    addSpeedPortal(output, start + 0.42f * beat, globalPhrase, speedIndex);
                }
            }

            static const std::array<cocos2d::ccColor3B, 5> palette = {{
                {77, 166, 255},
                {168, 97, 255},
                {255, 102, 153},
                {255, 178, 70},
                {71, 225, 169},
            }};
            auto colorIndex = static_cast<size_t>((globalPhrase + static_cast<int>(settings.style)) % static_cast<int>(palette.size()));
            auto color = palette.at(colorIndex);
            if (settings.generateEffects) {
                addColorTrigger(output, start + 0.03f, globalPhrase, color);
                if (settings.musicSync >= 4) {
                    addPulseTrigger(output, start + beat * 2.f, globalPhrase, color, std::clamp(beat * 0.55f, 0.18f, 0.45f));
                }
            }
            if (guide) {
                previousMode = mode;
                hasPreviousMode = true;
            }
            ++globalPhrase;
        }

        std::sort(output.objects.begin(), output.objects.end(), [](auto const& left, auto const& right) {
            if (std::abs(left.time - right.time) < 0.001f) {
                return left.isSupport && !right.isSupport;
            }
            return left.time < right.time;
        });
        result.push_back(std::move(output));
    }

    return result;
}

} // namespace ailayout
