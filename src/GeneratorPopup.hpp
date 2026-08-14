#pragma once

#include "AIPlanner.hpp"
#include "LevelBuilder.hpp"

#include <Geode/ui/Popup.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/ui/TextInput.hpp>

namespace ailayout {

class GeneratorPopup final : public geode::Popup {
protected:
    bool init(LevelEditorLayer* editor);

public:
    static GeneratorPopup* create(LevelEditorLayer* editor);

private:
    void onGenerate(cocos2d::CCObject* sender);
    void onRestore(cocos2d::CCObject* sender);
    void runGeneration(GeneratorSettings const& settings);
    void showReport(GenerationReport const& report);
    LevelEditorLayer* m_editor = nullptr;
    cocos2d::CCLabelBMFont* m_statusLabel = nullptr;
    geode::TextInput* m_songInput = nullptr;
    geode::async::TaskHolder<geode::utils::web::WebResponse> m_aiTask;
};

} // namespace ailayout
