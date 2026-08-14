#pragma once

#include "AIPlanner.hpp"

#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/utils/async.hpp>
#include <string>

class LevelEditorLayer;
class PlayLayer;
class PlayerObject;
class GameObject;

namespace ailayout {

struct AIPalSnapshot {
    std::string levelName;
    int attempts = 0;
    int progress = 0;
    double currentTime = 0.0;
    int jumps = 0;
    std::string deathReason;
    int deathObjectID = 0;
};

class AIChat {
public:
    static geode::utils::web::WebFuture request(
        GeneratorSettings const& settings,
        std::string const& context,
        std::string const& history,
        std::string const& userMessage
    );
    static std::string parse(GeneratorSettings const& settings, geode::utils::web::WebResponse const& response);
    static std::string localReply(std::string const& userMessage, std::string const& context);
};

class AIPalPopup final : public geode::Popup {
protected:
    bool init(LevelEditorLayer* editor, PlayLayer* play);

public:
    static AIPalPopup* create(LevelEditorLayer* editor = nullptr, PlayLayer* play = nullptr);

private:
    void onSend(cocos2d::CCObject* sender);
    void onTip(cocos2d::CCObject* sender);
    void onCreateLevel(cocos2d::CCObject* sender);
    void sendMessage(std::string message);
    void appendMessage(char const* speaker, std::string const& message);
    void refreshContext();

    LevelEditorLayer* m_editor = nullptr;
    PlayLayer* m_play = nullptr;
    geode::TextInput* m_input = nullptr;
    cocos2d::CCLabelBMFont* m_historyLabel = nullptr;
    cocos2d::CCLabelBMFont* m_statusLabel = nullptr;
    std::string m_context;
    std::string m_history;
    geode::async::TaskHolder<geode::utils::web::WebResponse> m_chatTask;
};

class AIPal {
public:
    static void openForEditor(LevelEditorLayer* editor);
    static void openForPlay(PlayLayer* play);
    static void recordDeath(PlayLayer* play, PlayerObject* player, GameObject* object);
    static AIPalSnapshot snapshot();
    static std::string contextForEditor(LevelEditorLayer* editor);
    static std::string contextForPlay(PlayLayer* play);
};

} // namespace ailayout
