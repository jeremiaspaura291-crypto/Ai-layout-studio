#include "AudioAnalyzer.hpp"

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace ailayout {

std::vector<MusicEvent> MusicTimeline::eventsBetween(float start, float end) const {
    std::vector<MusicEvent> result;
    for (auto const& event : events) {
        if (event.time >= start && event.time < end) {
            result.push_back(event);
        }
    }
    return result;
}

MusicSection const& MusicTimeline::sectionAt(float time) const {
    for (auto const& section : sections) {
        if (time >= section.start && time < section.end) {
            return section;
        }
    }
    static MusicSection fallback{0.f, 0.f, "Unknown", 0.f};
    return fallback;
}

MusicTimeline AudioAnalyzer::analyzeFallback(float durationSeconds, float bpm) {
    MusicTimeline timeline;
    timeline.duration = std::clamp(durationSeconds, 4.f, 180.f);
    timeline.bpm = std::clamp(bpm, 60.f, 240.f);
    timeline.hasMeasuredAudioFeatures = false;
    timeline.source = "tempo-grid fallback (Geode Android PCM adapter pending)";

    auto beatDuration = 60.f / timeline.bpm;
    auto sectionDuration = beatDuration * 16.f;
    auto beatCount = static_cast<int>(std::ceil(timeline.duration / beatDuration));

    timeline.events.reserve(static_cast<size_t>(beatCount) * 3);
    for (int index = 0; index < beatCount; ++index) {
        auto beatTime = static_cast<float>(index) * beatDuration;
        if (beatTime >= timeline.duration) {
            break;
        }

        auto beatInBar = index % 4;
        timeline.events.push_back({
            beatTime,
            beatInBar == 0 ? 1.f : 0.62f,
            beatInBar == 0 ? MusicEventType::StrongBeat : MusicEventType::Beat,
        });

        auto subBeatTime = beatTime + beatDuration * 0.5f;
        if (subBeatTime < timeline.duration) {
            timeline.events.push_back({subBeatTime, 0.45f, MusicEventType::SubBeat});
        }

        auto onsetTime = beatTime + beatDuration * 0.25f;
        if (onsetTime < timeline.duration) {
            timeline.events.push_back({onsetTime, beatInBar == 0 ? 0.8f : 0.52f, MusicEventType::Onset});
        }
    }

    auto sectionCount = static_cast<int>(std::ceil(timeline.duration / sectionDuration));
    timeline.sections.reserve(static_cast<size_t>(sectionCount));
    for (int index = 0; index < sectionCount; ++index) {
        auto start = static_cast<float>(index) * sectionDuration;
        auto end = std::min(timeline.duration, start + sectionDuration);
        std::string name;
        float energy = 0.45f;
        switch (index % 5) {
            case 0: name = "Intro"; energy = 0.30f; break;
            case 1: name = "Verse"; energy = 0.50f; break;
            case 2: name = "Build-up"; energy = 0.72f; break;
            case 3: name = "Drop"; energy = 1.00f; break;
            default: name = "Breakdown"; energy = 0.38f; break;
        }
        timeline.sections.push_back({start, end, std::move(name), energy});
        timeline.events.push_back({
            start,
            energy,
            index % 5 == 3 ? MusicEventType::Drop : MusicEventType::SectionStart,
        });
    }

    std::sort(timeline.events.begin(), timeline.events.end(), [](auto const& left, auto const& right) {
        return left.time < right.time;
    });
    return timeline;
}

MusicTimeline AudioAnalyzer::analyzeForEditor(LevelEditorLayer* editor) {
    if (!editor) {
        return analyzeFallback(32.f, 120.f);
    }

    auto timeline = analyzeFallback(32.f, 120.f);
    timeline.source = "current editor song | " + timeline.source;
    return timeline;
}

} // namespace ailayout
