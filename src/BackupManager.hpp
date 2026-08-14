#pragma once

#include <Geode/Geode.hpp>
#include <string>

namespace ailayout {

class BackupManager {
public:
    static bool create(LevelEditorLayer* editor);
    static bool restore(LevelEditorLayer* editor);
    static bool hasBackup();
    static void clear();

private:
    static gd::string s_levelString;
    static bool s_valid;
};

} // namespace ailayout
