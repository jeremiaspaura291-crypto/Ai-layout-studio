#pragma once

#include "LevelBuilder.hpp"

#include <Geode/ui/Popup.hpp>

namespace ailayout {

class GeneratorPopup final : public geode::Popup {
protected:
    bool init(LevelEditorLayer* editor);

public:
    static GeneratorPopup* create(LevelEditorLayer* editor);

private:
    void onGenerate(cocos2d::CCObject* sender);
    void onRestore(cocos2d::CCObject* sender);
    LevelEditorLayer* m_editor = nullptr;
};

} // namespace ailayout
