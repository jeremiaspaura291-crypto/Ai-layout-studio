# AI Layout Studio

**AI Layout Studio** es un mod de Geode Android para Geometry Dash 2.2081 que añade al editor un generador procedural de layouts por secciones. La primera versión prioriza compatibilidad, estabilidad y recuperación segura antes que cantidad de objetos o funciones decorativas.

> El proyecto no utiliza objetos aleatorios sin estructura. Cada objeto planificado se deriva de un evento temporal, de la energía de una sección y de reglas de espaciado asociadas a la dificultad y al estilo.

## Estado de la versión v0.1.0

La versión incluida en este repositorio es un **MVP funcional de arquitectura vertical**. Añade el botón `AI` al editor, muestra un popup de configuración, lee los parámetros de Geode, genera por secciones, evalúa espaciado/variedad/seguridad, reintenta con menor densidad cuando la evaluación es deficiente, crea objetos mediante `LevelEditorLayer::createObject` y conserva un backup en memoria antes de reemplazar el layout.

El analizador musical de esta primera versión trabaja con una rejilla temporal de 120 BPM y declara explícitamente que es un fallback. Geode Android expone reproducción, tiempo y metering de FMOD, pero no ofrece en estos bindings una ruta portable y completa para leer el PCM entero de la canción, ejecutar una FFT offline y recuperar onsets históricos dentro del editor. El código deja el modelo `MusicTimeline` preparado para conectar posteriormente un adaptador PCM/FFT sin cambiar el generador ni el evaluador.

## Compatibilidad objetivo

| Elemento | Objetivo |
|---|---|
| Plataforma | Geometry Dash Android |
| Loader/SDK | Geode v5.9.0 |
| Geometry Dash | 2.2081 |
| Arquitectura | C++23 + CMake + Geode SDK |
| ABIs previstas | `android64` y, cuando el toolchain esté disponible, `android32` |
| Dependencias | `geode.node-ids >= v1.23.3` |

## Estructura

| Archivo | Responsabilidad |
|---|---|
| `src/Main.cpp` | Hook de `EditorUI::init` y botón de acceso |
| `src/GeneratorPopup.*` | Popup de configuración, confirmación y restauración |
| `src/GeneratorSettings.hpp` | Presets, límites y lectura de settings |
| `src/AudioAnalyzer.*` | Timeline de eventos, secciones y fallback musical |
| `src/PatternGenerator.*` | Patrones deterministas por energía, estilo y dificultad |
| `src/GameplayEvaluator.*` | Evaluación estática y puntuación |
| `src/LevelBuilder.*` | Backup, generación adaptativa y creación real de objetos |
| `src/BackupManager.*` | Restauración en memoria del level string |
| `mod.json` | Metadatos y configuración del mod |
| `CMakeLists.txt` | Integración con el SDK oficial de Geode |

## Uso

Instala el mod compilado en la carpeta de mods de Geode Android, abre un nivel editable en el editor y pulsa el botón `AI`. Los parámetros se cambian desde la configuración del mod de Geode. `GENERATE LEVEL` solicita confirmación, crea un backup en memoria y solo después reemplaza los objetos. `RESTORE BACKUP` recupera el estado capturado antes de la última generación.

La generación inicial usa bloques, spikes y orbs amarillos con claves de objeto verificadas en los bindings 2.2081. Los modos de juego, portales, triggers y lectura de audio real están modelados como extensiones futuras; no se presentan como implementados cuando la versión actual no los realiza.

## Compilación Android

Consulta `ANDROID_BUILD.md`. La compilación requiere el Geode CLI, el Android NDK y los binarios Android del SDK. En este entorno de desarrollo no están instalados CMake, el Geode CLI ni el NDK, por lo que no se afirma una compilación Android local como resultado de esta entrega.

## Referencias oficiales

- [Geode Docs](https://docs.geode-sdk.org/)
- [Crear y compilar un mod](https://docs.geode-sdk.org/getting-started/create-mod/)
- [Configuración de `mod.json`](https://docs.geode-sdk.org/mods/configuring/)
- [Settings](https://docs.geode-sdk.org/mods/settings/)
- [Popups](https://docs.geode-sdk.org/tutorials/popup/)
- [Buttons](https://docs.geode-sdk.org/tutorials/buttons/)
- [Bindings oficiales](https://github.com/geode-sdk/bindings)
