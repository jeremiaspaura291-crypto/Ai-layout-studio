#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <vector>

namespace ailayout {

enum class MusicEventType {
    Beat,
    StrongBeat,
    SubBeat,
    Onset,
    Transient,
    SectionStart,
    Drop,
    Breakdown,
    Pause,
};

struct MusicEvent {
    float time = 0.f;
    float strength = 0.f;
    MusicEventType type = MusicEventType::Beat;
};

struct MusicSection {
    float start = 0.f;
    float end = 0.f;
    std::string name;
    float energy = 0.f;
};

struct MusicTimeline {
    float duration = 0.f;
    float bpm = 120.f;
    bool hasMeasuredAudioFeatures = false;
    std::string source;
    std::vector<MusicEvent> events;
    std::vector<MusicSection> sections;

    std::vector<MusicEvent> eventsBetween(float start, float end) const;
    MusicSection const& sectionAt(float time) const;
};

class AudioAnalyzer {
public:
    static MusicTimeline analyzeFallback(float durationSeconds, float bpm);
    static MusicTimeline analyzeForEditor(LevelEditorLayer* editor);
};

} // namespace ailayout
