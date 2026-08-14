from __future__ import annotations

import json
from pathlib import Path

root = Path(__file__).parent
errors: list[str] = []

try:
    data = json.loads((root / "mod.json").read_text())
except Exception as exc:
    errors.append(f"mod.json invalido: {exc}")
else:
    required = {"geode", "gd", "id", "name", "version", "developer"}
    missing = required - data.keys()
    if missing:
        errors.append(f"faltan campos mod.json: {sorted(missing)}")
    if data.get("gd", {}).get("android") != "2.2081":
        errors.append("el objetivo Android no es 2.2081")
    if not data.get("settings"):
        errors.append("no hay settings declarados")

cmake = (root / "CMakeLists.txt").read_text()
for token in ("project(AILayoutStudio", "setup_geode_mod", "GEODE_SDK", "src/*.cpp"):
    if token not in cmake:
        errors.append(f"CMakeLists.txt no contiene {token}")

sources = sorted((root / "src").glob("*.cpp"))
headers = sorted((root / "src").glob("*.hpp"))
expected_sources = {
    "AIPal.cpp", "AIPalHooks.cpp", "AIPlanner.cpp", "AudioAnalyzer.cpp", "BackupManager.cpp",
    "GameplayEvaluator.cpp", "GeneratorPopup.cpp", "LevelBuilder.cpp", "Main.cpp",
    "PatternGenerator.cpp", "SongSelector.cpp", "SpanishLocalization.cpp", "SpanishLocalizationHooks.cpp",
}
expected_headers = {
    "AIPal.hpp", "AIPlanner.hpp", "AudioAnalyzer.hpp", "BackupManager.hpp", "GameplayEvaluator.hpp",
    "GeneratorPopup.hpp", "GeneratorSettings.hpp", "LevelBuilder.hpp", "PatternGenerator.hpp",
    "SongSelector.hpp", "SpanishLocalization.hpp",
}
actual_sources = {path.name for path in sources}
actual_headers = {path.name for path in headers}
if actual_sources != expected_sources:
    errors.append(f"fuentes inesperadas o faltantes: {sorted(actual_sources ^ expected_sources)}")
if actual_headers != expected_headers:
    errors.append(f"headers inesperados o faltantes: {sorted(actual_headers ^ expected_headers)}")
if (root / "src" / "main.cpp").exists():
    errors.append("queda el main.cpp de plantilla duplicado")

all_text = "\n".join(path.read_text() for path in sources + headers)
for forbidden in ("TODO INVENTED API", "FakeGeometryDashClass"):
    if forbidden in all_text:
        errors.append(f"referencia prohibida: {forbidden}")
for required in ("createObject(", "LevelEditorLayer", "getLevelString", "createObjectsFromString", "dirtifyTriggers", "m_audioTrack", "CCLabelBMFont", "WebRequest", "PlayLayer", "PauseLayer"):
    if required not in all_text:
        errors.append(f"no aparece API requerida: {required}")

if errors:
    for error in errors:
        print(f"ERROR: {error}")
    raise SystemExit(1)

print("OK: estructura, mod.json, CMake y referencias principales validadas estáticamente")
print(f"cpp={len(sources)} hpp={len(headers)} settings={len(data['settings'])}")
