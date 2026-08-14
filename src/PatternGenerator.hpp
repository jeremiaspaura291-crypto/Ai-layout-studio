#pragma once

#include "AudioAnalyzer.hpp"
#include "GeneratorSettings.hpp"

#include <Geode/Geode.hpp>
#include <string>
#include <vector>

namespace ailayout {

namespace ObjectKey {
    constexpr int BasicBlock = 1;
    constexpr int Spike = 8;
    constexpr int YellowOrb = 36;
    constexpr int ColorTrigger = 899;
    constexpr int PulseTrigger = 1006;
}

enum class PlannedTrigger {
    None,
    Color,
    Pulse,
};

struct PlannedObject {
    int objectKey = ObjectKey::BasicBlock;
    float time = 0.f;
    float y = 105.f;
    float rotation = 0.f;
    bool isSupport = false;
    int phraseIndex = 0;
    PlannedTrigger trigger = PlannedTrigger::None;
    cocos2d::ccColor3B triggerColor = {255, 255, 255};
    float triggerDuration = 0.f;
    std::string reason;
};

struct PlannedSection {
    MusicSection section;
    std::vector<PlannedObject> objects;
};

class PatternGenerator {
public:
    static std::vector<PlannedSection> generate(
        MusicTimeline const& timeline,
        GeneratorSettings const& settings
    );

private:
    enum class Motif {
        GentleStep,
        LowPlatform,
        Stairs,
        JumpGap,
        LandingRun,
        RisingStairs,
        OrbArc,
        SyncStabs,
        SpikeRhythm,
        StepDown,
        AccentGap,
        RecoveryPlatform,
    };

    static Motif chooseMotif(
        MusicSection const& section,
        GeneratorSettings const& settings,
        int phraseIndex
    );
    static float beatDuration(MusicTimeline const& timeline);
    static void addSupport(PlannedSection& output, float time, float y, int phraseIndex, char const* reason);
    static void addSpike(PlannedSection& output, float time, float y, int phraseIndex, char const* reason);
    static void addOrb(PlannedSection& output, float time, float y, int phraseIndex, char const* reason);
    static void addColorTrigger(PlannedSection& output, float time, int phraseIndex, cocos2d::ccColor3B color);
    static void addPulseTrigger(PlannedSection& output, float time, int phraseIndex, cocos2d::ccColor3B color, float duration);
    static void appendMotif(
        PlannedSection& output,
        Motif motif,
        float start,
        float beat,
        int phraseIndex,
        GeneratorSettings const& settings
    );
};

} // namespace ailayout
