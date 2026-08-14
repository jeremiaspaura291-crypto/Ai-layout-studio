#pragma once

#include "AudioAnalyzer.hpp"
#include "GeneratorSettings.hpp"

#include <Geode/Geode.hpp>
#include <string>
#include <vector>

namespace ailayout {

struct LevelPlan;

namespace ObjectKey {
    constexpr int BasicBlock = 1;
    constexpr int Spike = 8;
    constexpr int YellowPad = 35;
    constexpr int PinkPad = 140;
    constexpr int BluePad = 67;
    constexpr int YellowOrb = 36;
    constexpr int PinkOrb = 84;
    constexpr int RedOrb = 1022;
    constexpr int ColorTrigger = 899;
    constexpr int PulseTrigger = 1006;
    constexpr int NormalSpeedPortal = 200;
    constexpr int SlowSpeedPortal = 201;
    constexpr int FastSpeedPortal = 202;
    constexpr int FasterSpeedPortal = 203;
    constexpr int FastestSpeedPortal = 1334;
    constexpr int CubePortal = 12;
    constexpr int ShipPortal = 13;
    constexpr int BallPortal = 47;
    constexpr int UFOPortal = 111;
    constexpr int WavePortal = 660;
    constexpr int RobotPortal = 745;
    constexpr int SpiderPortal = 1331;
    constexpr int SwingPortal = 1933;
}

enum class PlannedTrigger {
    None,
    Color,
    Pulse,
};

enum class GameMode {
    Cube,
    Ship,
    Ball,
    UFO,
    Wave,
    Robot,
    Spider,
    Swing,
};

struct PlannedObject {
    int objectKey = ObjectKey::BasicBlock;
    float time = 0.f;
    float y = 15.f;
    float rotation = 0.f;
    bool isSupport = false;
    bool isDecoration = false;
    bool isModePortal = false;
    bool isSpeedPortal = false;
    bool isPad = false;
    bool isOrb = false;
    GameMode mode = GameMode::Cube;
    int phraseIndex = 0;
    PlannedTrigger trigger = PlannedTrigger::None;
    int triggerColorChannel = 1;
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
        GeneratorSettings const& settings,
        LevelPlan const* aiPlan = nullptr
    );

public:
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
    static void addOrb(PlannedSection& output, float time, float y, int phraseIndex, char const* reason, int objectKey = ObjectKey::YellowOrb);
    static void addPad(PlannedSection& output, float time, float y, int phraseIndex, char const* reason, int objectKey = ObjectKey::YellowPad);
    static void addColorTrigger(PlannedSection& output, float time, int phraseIndex, cocos2d::ccColor3B color, int targetChannel = 1);
    static void addPulseTrigger(PlannedSection& output, float time, int phraseIndex, cocos2d::ccColor3B color, float duration);
    static void addModePortal(PlannedSection& output, float time, int phraseIndex, GameMode mode);
    static void addSpeedPortal(PlannedSection& output, float time, int phraseIndex, int speedIndex);
    static void appendModeMotif(PlannedSection& output, GameMode mode, float start, float beat, int phraseIndex, GeneratorSettings const& settings);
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
