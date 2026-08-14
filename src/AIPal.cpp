#include "AIPal.hpp"

#include "GeneratorPopup.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>
#include <chrono>
#include <cctype>
#include <sstream>

using namespace geode::prelude;

namespace ailayout {

namespace {

AIPalSnapshot g_snapshot;

AIProvider providerFor(GeneratorSettings const& settings) {
    return AIPlanner::providerFromInt(settings.aiProvider);
}

std::string endpointFor(GeneratorSettings const& settings, AIProvider provider) {
    if (!settings.aiEndpoint.empty()) {
        return settings.aiEndpoint;
    }
    switch (provider) {
        case AIProvider::OpenAI: return "https://api.openai.com/v1/responses";
        case AIProvider::Gemini: return "https://generativelanguage.googleapis.com/v1beta/models/gemini-3.1-pro:generateContent";
        case AIProvider::Claude: return "https://api.anthropic.com/v1/messages";
        case AIProvider::DeepSeek: return "https://api.deepseek.com/chat/completions";
        case AIProvider::Local: break;
    }
    return {};
}

void addMessage(matjson::Value& messages, char const* role, std::string const& content) {
    auto message = matjson::Value::object();
    message["role"] = role;
    message["content"] = content;
    messages.push(std::move(message));
}

std::string choiceText(matjson::Value const& root) {
    auto choicesResult = root["choices"].asArray();
    if (!choicesResult || choicesResult.unwrap().empty()) {
        return {};
    }
    auto const& message = choicesResult.unwrap().front()["message"];
    return message.get<std::string>("content").unwrapOrDefault();
}

std::string responseText(AIProvider provider, matjson::Value const& root) {
    if (provider == AIProvider::OpenAI) {
        auto direct = root.get<std::string>("output_text").unwrapOrDefault();
        if (!direct.empty()) {
            return direct;
        }
    }

    if (provider == AIProvider::Gemini) {
        auto candidates = root["candidates"].asArray();
        if (candidates && !candidates.unwrap().empty()) {
            auto parts = candidates.unwrap().front()["content"]["parts"].asArray();
            if (parts && !parts.unwrap().empty()) {
                return parts.unwrap().front().get<std::string>("text").unwrapOrDefault();
            }
        }
    }

    if (provider == AIProvider::Claude) {
        auto content = root["content"].asArray();
        if (content) {
            for (auto const& item : content.unwrap()) {
                if (item.get<std::string>("type").unwrapOrDefault() == "text") {
                    return item.get<std::string>("text").unwrapOrDefault();
                }
            }
        }
    }

    if (provider == AIProvider::OpenAI || provider == AIProvider::DeepSeek) {
        return choiceText(root);
    }
    return {};
}

std::string sanitizeReply(std::string reply) {
    reply.erase(std::remove(reply.begin(), reply.end(), '\0'), reply.end());
    for (auto& character : reply) {
        if (character == '\r') {
            character = '\n';
        }
    }
    constexpr size_t maximum = 2800;
    if (reply.size() > maximum) {
        reply.resize(maximum);
        reply += "\n[Respuesta recortada para mantener fluido el juego.]";
    }
    return reply;
}

std::string lower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return value;
}

} // namespace

geode::utils::web::WebFuture AIChat::request(
    GeneratorSettings const& settings,
    std::string const& context,
    std::string const& history,
    std::string const& userMessage
) {
    auto provider = providerFor(settings);
    auto prompt = std::string(
        "Eres AI-Pal, un compañero amable y experto de Geometry Dash. "
        "Responde en español salvo que el jugador pida otro idioma. "
        "Puedes conversar también sobre temas generales de forma respetuosa, además de hablar de Geometry Dash, "
        "ayudar a superar niveles, explicar sincronización, dar consejos de práctica y ayudar a crear o decorar niveles. "
        "No afirmes que controlas el juego, no pulses botones por el jugador y no inventes datos "
        "que no aparecen en el contexto. Da consejos concretos, breves y seguros.\n\n"
    );
    prompt += "CONTEXTO DEL JUGADOR:\n" + context + "\n\n";
    prompt += "CONVERSACIÓN RECIENTE:\n" + history + "\n\n";
    prompt += "MENSAJE DEL JUGADOR:\n" + userMessage;

    auto request = web::WebRequest();
    request.header("Content-Type", "application/json");
    request.userAgent("AI-Pal/0.5.0 (Geode)");
    request.timeout(std::chrono::seconds(45));
    if (provider == AIProvider::Claude) {
        request.header("x-api-key", settings.aiApiKey);
        request.header("anthropic-version", "2023-06-01");
    }
    else if (provider == AIProvider::Gemini) {
        request.header("x-goog-api-key", settings.aiApiKey);
    }
    else {
        request.header("Authorization", "Bearer " + settings.aiApiKey);
    }

    auto body = matjson::Value::object();
    auto model = settings.aiModel.empty() ? std::string("gpt-5.6") : settings.aiModel;
    if (provider == AIProvider::OpenAI) {
        body["model"] = model;
        body["input"] = prompt;
    }
    else if (provider == AIProvider::Gemini) {
        auto contents = matjson::Value::array();
        auto content = matjson::Value::object();
        content["role"] = "user";
        auto parts = matjson::Value::array();
        auto part = matjson::Value::object();
        part["text"] = prompt;
        parts.push(std::move(part));
        content["parts"] = std::move(parts);
        contents.push(std::move(content));
        body["contents"] = std::move(contents);
        body["generationConfig"] = matjson::Value::object();
        body["generationConfig"]["temperature"] = 0.55;
        body["generationConfig"]["maxOutputTokens"] = 900;
    }
    else if (provider == AIProvider::Claude) {
        body["model"] = model;
        body["max_tokens"] = 900;
        auto messages = matjson::Value::array();
        addMessage(messages, "user", prompt);
        body["messages"] = std::move(messages);
    }
    else if (provider == AIProvider::DeepSeek) {
        body["model"] = model;
        auto messages = matjson::Value::array();
        addMessage(messages, "system", "Responde en español y no uses markdown excesivo.");
        addMessage(messages, "user", prompt);
        body["messages"] = std::move(messages);
        body["temperature"] = 0.55;
        body["max_tokens"] = 900;
    }
    request.bodyJSON(std::move(body));
    return request.post(endpointFor(settings, provider));
}

std::string AIChat::parse(GeneratorSettings const& settings, geode::utils::web::WebResponse const& response) {
    if (!response.ok()) {
        return "No pude conectarme con la IA. HTTP " + std::to_string(response.code())
            + ": " + std::string(response.errorMessage());
    }
    auto root = response.json().unwrapOrDefault();
    auto reply = sanitizeReply(responseText(providerFor(settings), root));
    if (reply.empty()) {
        return "El proveedor respondió sin texto. Prueba otra vez o usa el fallback local.";
    }
    return reply;
}

std::string AIChat::localReply(std::string const& userMessage, std::string const& context) {
    auto message = lower(userMessage);
    if (message.find("crear") != std::string::npos || message.find("nivel") != std::string::npos) {
        return "Puedo ayudarte a crear un nivel. Abre el generador desde el botón CREAR NIVEL, elige canción, velocidad, estilo, pads, orbes y colores, y después puedo ayudarte a ajustar la dificultad y la decoración.\n\n" + context;
    }
    if (message.find("morí") != std::string::npos || message.find("morí") != std::string::npos || message.find("mori") != std::string::npos) {
        return "He registrado tu última muerte. Prueba practicar la sección donde fallaste, baja la velocidad y observa el primer input después del obstáculo. Cuando configures una IA remota podré darte un análisis más específico de la canción y del patrón.\n\n" + context;
    }
    if (message.find("consejo") != std::string::npos || message.find("tip") != std::string::npos || message.find("ayuda") != std::string::npos) {
        return "Consejo rápido: practica en segmentos cortos, memoriza los cambios de modo y no mantengas pulsado por reflejo después de un pad. Puedo analizar más contexto si activas un proveedor IA con tu propia clave.\n\n" + context;
    }
    return "Soy AI-Pal. El chat remoto no está configurado todavía, pero puedo abrir el creador de niveles, registrar tus muertes y darte consejos básicos. Introduce una clave BYOK de OpenAI, Gemini, Claude o DeepSeek para conversar sobre cualquier tema con más profundidad.";
}

AIPalPopup* AIPalPopup::create(LevelEditorLayer* editor, PlayLayer* play) {
    auto ret = new AIPalPopup();
    if (ret->init(editor, play)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool AIPalPopup::init(LevelEditorLayer* editor, PlayLayer* play) {
    if (!Popup::init(360.f, 330.f)) {
        return false;
    }
    m_editor = editor;
    m_play = play;
    this->setTitle("AI-PAL");
    this->refreshContext();

    auto intro = CCLabelBMFont::create(
        "Tu compañero para jugar, practicar y crear niveles",
        "goldFont.fnt"
    );
    intro->setScale(0.40f);
    intro->setPosition(180.f, 284.f);
    m_mainLayer->addChild(intro);

    m_historyLabel = CCLabelBMFont::create(
        "AI-Pal: Hola. ¿Quieres un consejo, hablar o crear un nivel?",
        "chatFont.fnt"
    );
    m_historyLabel->setScale(0.42f);
    m_historyLabel->setAnchorPoint({0.f, 1.f});
    m_historyLabel->setPosition(30.f, 260.f);
    m_mainLayer->addChild(m_historyLabel);
    m_history = "AI-Pal: Hola. ¿Quieres un consejo, hablar o crear un nivel?";

    m_input = geode::TextInput::create(295.f, "Escribe a AI-Pal...", "chatFont.fnt");
    m_input->setCommonFilter(geode::CommonFilter::Any);
    m_input->setMaxCharCount(420);
    m_input->setTextAlign(geode::TextInputAlign::Left);
    m_input->setScale(0.72f);
    m_input->setPosition(180.f, 108.f);
    m_mainLayer->addChild(m_input);

    auto menu = CCMenu::create();
    menu->setPosition(180.f, 0.f);
    m_mainLayer->addChild(menu);

    auto send = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("ENVIAR"), this, menu_selector(AIPalPopup::onSend));
    send->setPosition(-105.f, 62.f);
    menu->addChild(send);

    auto tip = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("CONSEJO"), this, menu_selector(AIPalPopup::onTip));
    tip->setPosition(0.f, 62.f);
    menu->addChild(tip);

    auto createLevel = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("CREAR NIVEL"), this, menu_selector(AIPalPopup::onCreateLevel));
    createLevel->setPosition(105.f, 62.f);
    menu->addChild(createLevel);

    m_statusLabel = CCLabelBMFont::create(
        "Listo. La IA remota es opcional y usa BYOK.", "chatFont.fnt");
    m_statusLabel->setScale(0.36f);
    m_statusLabel->setPosition(180.f, 24.f);
    m_mainLayer->addChild(m_statusLabel);
    return true;
}

void AIPalPopup::refreshContext() {
    m_context = m_play ? AIPal::contextForPlay(m_play) : AIPal::contextForEditor(m_editor);
}

void AIPalPopup::appendMessage(char const* speaker, std::string const& message) {
    m_history += "\n\n";
    m_history += speaker;
    m_history += ": ";
    m_history += sanitizeReply(message);
    if (m_history.size() > 5000) {
        m_history.erase(0, m_history.size() - 5000);
    }
    if (m_historyLabel) {
        m_historyLabel->setString(m_history.c_str());
    }
}

void AIPalPopup::sendMessage(std::string message) {
    if (message.empty() || m_chatTask.isPending()) {
        return;
    }
    this->refreshContext();
    appendMessage("Tú", message);
    if (m_input) {
        m_input->setString("");
    }

    auto settings = GeneratorSettings::load();
    if (!AIPlanner::enabled(settings)) {
        appendMessage("AI-Pal", AIChat::localReply(message, m_context));
        if (m_statusLabel) {
            m_statusLabel->setString("Modo local: configura BYOK para conversación avanzada.");
        }
        return;
    }

    if (m_statusLabel) {
        m_statusLabel->setString("AI-Pal está pensando...");
    }
    auto self = geode::WeakRef(this);
    m_chatTask.spawn(
        "AI-Pal Chat",
        AIChat::request(settings, m_context, m_history, message),
        [self](geode::utils::web::WebResponse response) {
            auto popup = self.lock();
            if (!popup) {
                return;
            }
            auto reply = AIChat::parse(GeneratorSettings::load(), response);
            popup->appendMessage("AI-Pal", reply);
            if (popup->m_statusLabel) {
                popup->m_statusLabel->setString("Listo.");
            }
        }
    );
}

void AIPalPopup::onSend(CCObject*) {
    if (m_input) {
        this->sendMessage(std::string(m_input->getString()));
    }
}

void AIPalPopup::onTip(CCObject*) {
    this->sendMessage("Dame un consejo concreto para superar este nivel y mejorar en mi última sección.");
}

void AIPalPopup::onCreateLevel(CCObject*) {
    this->onClose(nullptr);
    auto popup = GeneratorPopup::create(m_editor);
    if (popup) {
        popup->show();
    }
}

void AIPal::openForEditor(LevelEditorLayer* editor) {
    auto popup = AIPalPopup::create(editor, nullptr);
    if (popup) {
        popup->show();
    }
}

void AIPal::openForPlay(PlayLayer* play) {
    auto popup = AIPalPopup::create(nullptr, play);
    if (popup) {
        popup->show();
    }
}

void AIPal::recordDeath(PlayLayer* play, PlayerObject*, GameObject* object) {
    if (!play) {
        return;
    }
    g_snapshot.levelName = play->m_level ? std::string(play->m_level->m_levelName) : "Nivel actual";
    g_snapshot.progress = std::clamp(play->m_lastAttemptPercent, 0, 100);
    g_snapshot.currentTime = std::max(0.0, play->m_currentTime);
    g_snapshot.jumps = std::max(0, play->m_jumps);
    g_snapshot.deathObjectID = object ? object->m_objectID : 0;
    g_snapshot.deathReason = object
        ? "obstáculo u objeto ID " + std::to_string(g_snapshot.deathObjectID)
        : "colisión o caída";
}

AIPalSnapshot AIPal::snapshot() {
    return g_snapshot;
}

std::string AIPal::contextForEditor(LevelEditorLayer* editor) {
    std::ostringstream context;
    context << "Modo: editor. ";
    if (!editor || !editor->m_level) {
        context << "No hay un nivel activo.";
        return context.str();
    }
    context << "Nivel: " << std::string(editor->m_level->m_levelName)
            << ". Objetos actuales aproximados: " << editor->m_objectVector.size()
            << ". Song ID custom: " << editor->m_level->m_songID << ".";
    return context.str();
}

std::string AIPal::contextForPlay(PlayLayer* play) {
    std::ostringstream context;
    context << "Modo: gameplay. ";
    if (play && play->m_level) {
        context << "Nivel: " << std::string(play->m_level->m_levelName)
                << ". Progreso actual: " << std::clamp(play->m_lastAttemptPercent, 0, 100)
                << "%. Tiempo de intento: " << std::max(0.0, play->m_currentTime)
                << " segundos. Saltos registrados: " << std::max(0, play->m_jumps) << ". ";
    }
    if (!g_snapshot.deathReason.empty()) {
        context << "Última muerte: " << g_snapshot.deathReason
                << " alrededor del " << g_snapshot.progress << "%.";
    }
    return context.str();
}

} // namespace ailayout
