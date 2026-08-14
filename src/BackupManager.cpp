#include "BackupManager.hpp"

namespace ailayout {

gd::string BackupManager::s_levelString;
bool BackupManager::s_valid = false;

bool BackupManager::create(LevelEditorLayer* editor) {
    if (!editor) {
        return false;
    }

    auto value = editor->getLevelString();
    if (value.empty()) {
        return false;
    }

    s_levelString = std::move(value);
    s_valid = true;
    return true;
}

bool BackupManager::restore(LevelEditorLayer* editor) {
    if (!editor || !s_valid || s_levelString.empty()) {
        return false;
    }

    editor->removeAllObjects();
    auto restored = editor->createObjectsFromString(s_levelString, true, true);
    if (!restored) {
        return false;
    }

    editor->updateGameObjects();
    editor->updateEditor(0.f);
    return true;
}

bool BackupManager::hasBackup() {
    return s_valid;
}

void BackupManager::clear() {
    s_levelString.clear();
    s_valid = false;
}

} // namespace ailayout
