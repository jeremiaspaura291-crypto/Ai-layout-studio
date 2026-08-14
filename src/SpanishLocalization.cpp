#include "SpanishLocalization.hpp"

#include <array>
#include <string>
#include <unordered_map>

namespace ailayout {

namespace {

std::string replaceAll(std::string value, std::string_view needle, std::string_view replacement) {
    if (needle.empty()) {
        return value;
    }
    size_t position = 0;
    while ((position = value.find(needle, position)) != std::string::npos) {
        value.replace(position, needle.size(), replacement);
        position += replacement.size();
    }
    return value;
}

std::string translateAttempts(std::string value) {
    value = replaceAll(std::move(value), "ATTEMPT ", "INTENTO ");
    value = replaceAll(std::move(value), "ATTEMPTS", "INTENTOS");
    return value;
}

} // namespace

std::string SpanishLocalization::translate(std::string_view source) {
    if (source.empty()) {
        return {};
    }

    static const std::unordered_map<std::string, std::string> dictionary = {
        {"PLAY", "JUGAR"},
        {"PRACTICE", "PRÁCTICA"},
        {"RETRY", "REINTENTAR"},
        {"QUIT", "SALIR"},
        {"BACK", "ATRÁS"},
        {"CANCEL", "CANCELAR"},
        {"CONFIRM", "CONFIRMAR"},
        {"CONTINUE", "CONTINUAR"},
        {"SETTINGS", "AJUSTES"},
        {"OPTIONS", "OPCIONES"},
        {"CREATE", "CREAR"},
        {"EDIT", "EDITAR"},
        {"DELETE", "ELIMINAR"},
        {"SAVE", "GUARDAR"},
        {"LOAD", "CARGAR"},
        {"SEARCH", "BUSCAR"},
        {"DOWNLOAD", "DESCARGAR"},
        {"UPLOAD", "SUBIR"},
        {"COPY", "COPIAR"},
        {"PASTE", "PEGAR"},
        {"NEW", "NUEVO"},
        {"YES", "SÍ"},
        {"NO", "NO"},
        {"ON", "ACTIVADO"},
        {"OFF", "DESACTIVADO"},
        {"NORMAL MODE", "MODO NORMAL"},
        {"PRACTICE MODE", "MODO PRÁCTICA"},
        {"NEW BEST!", "¡NUEVO RÉCORD!"},
        {"LEVEL COMPLETE!", "¡NIVEL COMPLETADO!"},
        {"LEVEL COMPLETE", "NIVEL COMPLETADO"},
        {"YOU WIN!", "¡GANASTE!"},
        {"GAME OVER", "FIN DEL JUEGO"},
        {"FAILED", "FALLASTE"},
        {"CONGRATULATIONS!", "¡FELICIDADES!"},
        {"COMPLETE", "COMPLETAR"},
        {"UNLOCKED!", "¡DESBLOQUEADO!"},
        {"LOCKED", "BLOQUEADO"},
        {"COMING SOON!", "¡PRÓXIMAMENTE!"},
        {"STEREO MADNESS", "LOCURA ESTÉREO"},
        {"BACK ON TRACK", "DE VUELTA EN CAMINO"},
        {"POLARGEIST", "POLARGEIST"},
        {"DRY OUT", "SEQUÍA"},
        {"BASE AFTER BASE", "BASE TRAS BASE"},
        {"CANT LET GO", "NO PUEDO SOLTAR"},
        {"JUMPER", "SALTADOR"},
        {"TIME MACHINE", "MÁQUINA DEL TIEMPO"},
        {"CYCLES", "CICLOS"},
        {"XSTEP", "PASO X"},
        {"CLUTTERFUNK", "FUNK CAÓTICO"},
        {"THEORY OF EVERYTHING", "TEORÍA DE TODO"},
        {"ELECTROMAN ADVENTURES", "AVENTURAS ELECTROMAN"},
        {"CLUBSTEP", "PASO DE CLUB"},
        {"ELECTRODYNAMIX", "ELECTRODINÁMIX"},
        {"HEXAGON FORCE", "FUERZA HEXÁGONO"},
        {"BLAST PROCESSING", "PROCESAMIENTO EXPLOSIVO"},
        {"THEORY OF EVERYTHING 2", "TEORÍA DE TODO 2"},
        {"GEOMETRICAL DOMINATOR", "DOMINADOR GEOMÉTRICO"},
        {"DEADLOCKED", "BLOQUEADO"},
        {"FINGERDASH", "DASH DE DEDOS"},
        {"DASH", "DASH"},
    };

    auto exact = dictionary.find(std::string(source));
    if (exact != dictionary.end()) {
        return exact->second;
    }

    auto translated = translateAttempts(std::string(source));
    translated = replaceAll(std::move(translated), "NEW BEST!", "¡NUEVO RÉCORD!");
    translated = replaceAll(std::move(translated), "LEVEL COMPLETE!", "¡NIVEL COMPLETADO!");
    translated = replaceAll(std::move(translated), "CONGRATULATIONS!", "¡FELICIDADES!");
    translated = replaceAll(std::move(translated), "YOU WIN!", "¡GANASTE!");
    translated = replaceAll(std::move(translated), "GAME OVER", "FIN DEL JUEGO");
    return translated;
}

} // namespace ailayout
