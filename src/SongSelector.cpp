#include "SongSelector.hpp"
#include "AIPlanner.hpp"

#include <array>
#include <charconv>
#include <system_error>

namespace ailayout {

int SongSelector::parseCustomSongID(std::string const& value) {
    if (value.empty()) {
        return 0;
    }

    int parsed = 0;
    auto [end, error] = std::from_chars(value.data(), value.data() + value.size(), parsed);
    if (error != std::errc{} || end != value.data() + value.size() || parsed <= 0) {
        return 0;
    }
    return parsed;
}

int SongSelector::chooseOfficialTrack(GeneratorSettings const& settings, int sectionCount) {
    // The editor accepts main-level track indexes. The palette intentionally
    // stays within the original, broadly available tracks for Android safety.
    static constexpr std::array<int, 12> tracks = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    auto seed = settings.difficultyLevel() * 5
        + static_cast<int>(settings.style) * 3
        + sectionCount;
    return tracks.at(static_cast<size_t>(seed % static_cast<int>(tracks.size())));
}

SongSelection SongSelector::apply(
    LevelEditorLayer* editor,
    GeneratorSettings const& settings,
    int sectionCount,
    LevelPlan const* aiPlan
) {
    SongSelection selection;
    if (!editor || !editor->m_level) {
        selection.description = "No se pudo aplicar una canción porque no hay nivel activo.";
        return selection;
    }

    auto* level = editor->m_level;
    auto requestedCustomSong = parseCustomSongID(settings.songID);
    auto existingCustomSong = level->m_songID > 0 ? level->m_songID : 0;
    auto planCustomSong = aiPlan ? parseCustomSongID(aiPlan->songID) : 0;
    auto planWantsCustom = aiPlan && aiPlan->songStrategy == "custom" && planCustomSong > 0;
    auto planWantsOfficial = aiPlan && aiPlan->songStrategy == "official";
    auto wantsCustomSong = settings.songSource == SongSource::Custom
        || (settings.songSource == SongSource::Auto && (planCustomSong > 0 || requestedCustomSong > 0 || existingCustomSong > 0)
            && !planWantsOfficial);

    if (wantsCustomSong && (planCustomSong > 0 || requestedCustomSong > 0 || existingCustomSong > 0)) {
        selection.usesCustomSong = true;
        selection.customSongID = settings.songSource == SongSource::Auto && planWantsCustom
            ? planCustomSong
            : (requestedCustomSong > 0 ? requestedCustomSong : existingCustomSong);
        level->m_songID = selection.customSongID;
        level->m_audioTrack = 0;
        selection.description = "Canción personalizada seleccionada automáticamente: ID "
            + std::to_string(selection.customSongID) + ".";
        level->levelWasAltered();
        return selection;
    }

    selection.officialTrack = planWantsOfficial && aiPlan
        ? std::clamp(aiPlan->officialTrack, 1, 12)
        : chooseOfficialTrack(settings, sectionCount);
    level->m_songID = 0;
    level->m_audioTrack = selection.officialTrack;
    selection.description = "Pista oficial seleccionada automáticamente: "
        + std::to_string(selection.officialTrack) + ".";
    level->levelWasAltered();
    return selection;
}

} // namespace ailayout
