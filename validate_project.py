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
if len(sources) != 7:
    errors.append(f"se esperaban 7 .cpp y hay {len(sources)}")
if len(headers) != 7:
    errors.append(f"se esperaban 7 .hpp y hay {len(headers)}")
if (root / "src" / "main.cpp").exists():
    errors.append("queda el main.cpp de plantilla duplicado")

all_text = "\n".join(path.read_text() for path in sources + headers)
for forbidden in ("TODO INVENTED API", "FakeGeometryDashClass"):
    if forbidden in all_text:
        errors.append(f"referencia prohibida: {forbidden}")
for required in ("createObject(", "LevelEditorLayer::get", "getLevelString", "createObjectsFromString"):
    if required not in all_text:
        errors.append(f"no aparece API requerida: {required}")

if errors:
    for error in errors:
        print(f"ERROR: {error}")
    raise SystemExit(1)

print("OK: estructura, mod.json, CMake y referencias principales validadas estáticamente")
print(f"cpp={len(sources)} hpp={len(headers)} settings={len(data['settings'])}")
