#pragma once

#include "GeneratorSettings.hpp"

#include <Geode/Geode.hpp>
#include <string>

namespace ailayout {

struct LevelPlan;

struct SongSelection {
    bool usesCustomSong = false;
    int officialTrack = 0;
    int customSongID = 0;
    std::string description;
};

class SongSelector {
public:
    static SongSelection apply(
        LevelEditorLayer* editor,
        GeneratorSettings const& settings,
        int sectionCount,
        LevelPlan const* aiPlan = nullptr
    );

private:
    static int parseCustomSongID(std::string const& value);
    static int chooseOfficialTrack(GeneratorSettings const& settings, int sectionCount);
};

} // namespace ailayout
