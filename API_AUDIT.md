# Hallazgos iniciales sobre Geode Android

Fecha de consulta: 2026-08-14.

## Fuentes oficiales

- Documentación general: https://docs.geode-sdk.org/
- Crear y compilar mods: https://docs.geode-sdk.org/getting-started/create-mod/
- Instalación de Geode: https://geode-sdk.org/install

## Hallazgos

1. Geode usa proyectos CMake y espera, como mínimo, `CMakeLists.txt`, `mod.json` y código fuente dentro de `src/`; `about.md` y `logo.png` son recomendados.
2. La compilación Android requiere Android NDK, los binarios del SDK de Geode para la plataforma y un perfil Android. La documentación oficial indica instalar binarios con `geode sdk install-binaries -p android64` o `android32`, y compilar con `geode build -p android64` o `android32`.
3. La documentación advierte que el destino Android debe tratarse explícitamente; no se debe asumir que una API o dirección disponible en PC existe igual en Android.
4. La documentación general ofrece tutoriales oficiales para configuración de mods, settings, popups, layouts, tareas/coroutines, modificación de UI, hooks y gestión de memoria. Estos serán preferibles a APIs inventadas.
5. El alcance de la especificación del usuario es mayor que un mod mínimo: requiere una primera versión verticalmente funcional y una arquitectura extensible para análisis de audio, detección de beats/secciones, generación por bloques, evaluación, UI y recuperación segura.

## Decisión de alcance inicial

Se implementará primero un esqueleto Geode Android compilable y un núcleo determinista sin dependencias externas: configuración, modelo de eventos musicales, patrones básicos, evaluación estática, generación por secciones y un punto de integración con el editor. Las APIs específicas de creación de objetos y el acceso al audio se validarán contra los bindings actuales antes de usarlas. Si alguna función no está expuesta de forma portable por Geode Android, se dejará una interfaz de adaptación documentada en lugar de inventar clases o métodos.

## Verificaciones adicionales

6. La página oficial de instalación publicada el 2026-08-14 muestra Geode v5.9.0 como última versión y el launcher Android v1.8.0; Android aparece como plataforma soportada.
7. `mod.json` se ubica en la raíz y requiere, como mínimo, la versión de Geode, el objetivo de Geometry Dash por plataforma (`gd.android` y/o `gd.win`), `id`, `name`, `version` y `developer`/`developers`.
8. La interfaz de configuración debe implementarse con el sistema de settings de Geode, no con metadatos inventados; la documentación oficial enlaza además tutoriales de popups, layouts y modificación de UI.

## APIs verificadas para la primera implementación

9. En los bindings de Geometry Dash 2.2081, `LevelEditorLayer` está marcado con `[[link(android)]]` y expone para Android `create`, `get`, `createObject(int, cocos2d::CCPoint, bool)`, `createObjectsFromString`, `getAllObjects`, `getLevelString`, `removeObject`, `removeAllObjects` y `objectAtPosition`, entre otros. Por tanto, la integración de generación debe apoyarse en `LevelEditorLayer::get()` cuando el editor está activo.
10. `GameObject` está marcado para Android y expone `createWithKey(int)`, `setPosition`, `setRotation`, `setScale`, `setFlipX`, `setFlipY`, `getSaveString` y métodos relacionados. La creación directa requiere respetar la clave de objeto y el registro/propagación del nivel; no se debe añadir un sprite arbitrario como sustituto.
11. El tutorial oficial de popups muestra que `geode::Popup` se inicializa con `Popup::init(width, height)`, puede usar `setTitle` y crear controles sobre `m_mainLayer`; para avisos simples se recomienda `FLAlertLayer::create`. La interfaz inicial puede usar un popup Geode válido y settings persistentes.
12. En el entorno sandbox no están instalados `geode`, `cmake` ni Android NDK; por ello se puede validar sintaxis/estructura estática y diseñar un proyecto compilable con el toolchain oficial, pero no afirmar una compilación Android local hasta disponer de ese toolchain.

## APIs verificadas para configuración e interacción

13. Los settings actuales se declaran en `mod.json` como objetos con `type`, `default`, `name` y `description`, y se leen desde C++ con `Mod::get()->getSettingValue<T>("key")`; para enteros la documentación usa `int64_t`.
14. Los botones de Geode se construyen como `CCMenuItemSpriteExtra` dentro de un `CCMenu`, usando `ButtonSprite::create` y un callback de instancia pasado mediante `menu_selector`. El menú debe actualizarse/posicionarse de acuerdo con la capa que lo contiene.

## Verificación del loader local

15. La cabecera oficial del loader `Geode/loader/Mod.hpp` define `template <class T> T Mod::getSettingValue(std::string_view key) const`; por tanto, las lecturas `int64_t`, `bool` y `std::string` del proyecto siguen la API real.
16. CMake 3.28.3 y g++ 13.3.0 se instalaron correctamente en el sandbox. La configuración del proyecto fue analizada y se detuvo únicamente en la ausencia de la variable `GEODE_SDK`; no se simuló una compilación Android sin el SDK/NDK.
17. La cabecera oficial del loader confirma que `geode::Popup::init(float, float)`, `setTitle` y `geode::createQuickPopup` tienen las firmas utilizadas por el popup.

## Toolchain de compilación

18. La documentación oficial indica que Linux usa binarios precompilados de Geode CLI publicados en los releases y que el ejecutable debe estar disponible en `PATH` para CMake.
19. El release oficial actual `CLI v3.8.0` publica `geode-cli-v3.8.0-linux.zip` para Linux x86_64, con SHA-256 `266750deaf84ba9249e63ddd62984f44ee0723a8add292db79191be50b07ca5b`.
20. La documentación de Geode indica instalar los binarios Android con `geode sdk install-binaries -p android64` y compilar con `geode build -p android64`; ambos pasos requieren previamente el SDK y Android NDK.

21. El Android NDK oficial publica r27d como versión LTS para Linux x86_64, con SHA-1 `22105e410cf29afcf163760cc95522b9fb981121`; se elegirá esta versión estable de soporte prolongado para el toolchain.
22. La guía oficial de Geode indica instalar primero el SDK con `geode sdk install`, que configura `GEODE_SDK`, y después instalar binarios con `geode sdk install-binaries`; para Android se utiliza el perfil explícito `-p android64`.
