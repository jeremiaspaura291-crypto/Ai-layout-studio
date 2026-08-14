# AI Layout Studio

**AI Layout Studio** es un mod de Geode para Geometry Dash Android 2.2081. Añade un botón con estilo del editor al nivel y genera layouts musicales deterministas con backup, restauración, planificación IA opcional y generación de objetos mediante APIs compatibles con Geode Android.

## Estado de la versión v0.5.0

La v0.5.0 corrige el problema crítico de las versiones anteriores: el generador colocaba los primeros bloques en la altura del spawn del jugador. Ahora la pista empieza con una **ventana de entrada segura**, una base jugable en la coordenada de suelo compatible y ningún spike, pad, orb, portal o decoración peligrosa durante ese tramo inicial.

| Área | Implementado en v0.5.0 |
|---|---|
| Spawn seguro | Pista de entrada protegida de 1,05 segundos; los objetos peligrosos no se crean encima del jugador al comenzar |
| Gameplay | Bloques, spikes, plataformas, escalones, gaps, orbes y pads con motivos musicales estructurados |
| Pads | Pad amarillo `35`, pad rosa `140` y pad azul `67`, colocados sobre aterrizajes preparados |
| Orbes | Orbe amarillo `36`, rosa `84` y rojo `1022` en entradas sincronizadas y filtradas por dificultad |
| Velocidad | Velocidad inicial normal, lenta, rápida, más rápida o máxima; portales de velocidad opcionales por sección, drop o frase |
| Canción | Campo editable de **Song ID** directamente en el popup, además del ajuste del mod; admite pista oficial o canción custom según la fuente elegida |
| Decoración | Estilos Minimalista, Clásico, Moderno, Glow, Tech, Orgánico y Mixto |
| Efectos | Color Triggers para BG/G/MG, Pulse Triggers y cambios visuales sincronizados |
| Colores | Fondo, suelo y middleground mediante colores hexadecimales configurables |
| Ground | Opción **Quitar ground visual** para ocultar las capas del ground en el editor; la pista segura se conserva para evitar muertes instantáneas |
| IA | OpenAI/ChatGPT, Gemini, Claude y DeepSeek mediante BYOK; fallback local automático si no hay clave o red |
| Seguridad | Backup antes de generar, saneamiento del plan IA, filtrado de la ventana inicial y restauración en memoria |

## Configuración

Los ajustes visibles del mod están en español. **Fuente de canción** usa `0` para modo automático, `1` para pista oficial y `2` para canción custom. El campo **Song ID** acepta un ID numérico y también puede editarse desde el popup `AI` antes de generar. En modo automático, el ID indicado tiene prioridad sobre la canción existente; si no hay ID válido, se conserva una custom existente o se elige una pista oficial.

**Velocidad inicial** controla `LevelSettingsObject::m_startSpeed` antes de calcular las posiciones temporales, por lo que la generación ya toma en cuenta la velocidad elegida desde el comienzo. **Cambios de velocidad** puede dejarse en ninguno, aplicarse por sección, únicamente durante drops o en cada frase.

Los colores se introducen como valores hexadecimales de siete caracteres, por ejemplo `#132033`. La opción de ground controla la visualización de las capas del editor y la política de soportes generados; no se fuerza un índice negativo no documentado del juego, porque la colisión base del ground y su representación visual son sistemas diferentes en Geometry Dash.

## IA y BYOK

La IA no crea objetos directamente. `AIPlanner` envía el análisis de BPM, beats, energía y secciones al proveedor elegido y recibe un plan JSON con modos, motivos, drops, decoración y estrategia de canción. El mod valida y sanea ese plan antes de que `PatternGenerator` lo convierta en objetos permitidos.

Las claves API **no están incrustadas en el binario**. Cada usuario debe configurar su propia clave en los ajustes de Geode. Si el proveedor falla, la clave está vacía o no hay conexión, el generador usa automáticamente el planificador local y deja un reporte en español.

## Compatibilidad objetivo

| Elemento | Objetivo |
|---|---|
| Plataforma | Geometry Dash Android |
| Loader/SDK | Geode v5.9.0 |
| Juego | Geometry Dash 2.2081 |
| Arquitecturas | `android32` y `android64` |
| Toolchain | C++23, CMake, Android NDK y Geode CLI |
| Dependencia | `geode.node-ids >= v1.23.3` |

## Uso

Instala el `.geode` universal en la carpeta de mods de Geode, abre un nivel editable y pulsa el botón `AI`. Configura los controles del mod o introduce el Song ID en el popup. Pulsa **GENERAR NIVEL**, confirma el backup y espera el informe. **RESTAURAR COPIA** devuelve el level string anterior mientras la sesión siga activa.

La canción custom debe estar disponible en Geometry Dash para que pueda reproducirse durante el playtest. El mod no descarga música ni incorpora claves privadas.

## Estructura principal

| Ruta | Responsabilidad |
|---|---|
| `src/Main.cpp` | Hook de `EditorUI` y botón de entrada |
| `src/GeneratorPopup.*` | Popup, Song ID, generación asíncrona y restauración |
| `src/GeneratorSettings.hpp` | Ajustes de gameplay, decoración, velocidad, colores y IA |
| `src/AIPlanner.*` | Adaptadores OpenAI, Gemini, Claude, DeepSeek y fallback |
| `src/PatternGenerator.*` | Motivos, pads, orbes, portales, triggers y pista segura |
| `src/LevelBuilder.*` | Backup, aplicación de settings, creación de objetos y reporte |
| `src/SongSelector.*` | Selección oficial/custom de música |
| `src/GameplayEvaluator.*` | Revisión estática de spacing, soporte y variedad |
| `src/BackupManager.*` | Backup/restauración del level string |
| `src/SpanishLocalization.*` | Traducción visible de etiquetas conocidas |

## Compilación Android

```bash
cd /home/ubuntu/ai-layout-studio
export PATH=/home/ubuntu/.local/bin:$PATH
export GEODE_SDK=/home/ubuntu/toolchain/geode-sdk
export ANDROID_NDK_ROOT=/home/ubuntu/toolchain/android-ndk-r29
export CPM_SOURCE_CACHE=/home/ubuntu/toolchain/cpm
geode build -p android32 --config Release --ninja
geode build -p android64 --config Release --ninja
```

Después de compilar ambas arquitecturas, fusiona los paquetes con `geode package merge` para producir el universal.

## Referencias

- [Geode Docs](https://docs.geode-sdk.org/)
- [Configurar un mod de Geode](https://docs.geode-sdk.org/mods/configuring/)
- [Bindings oficiales](https://github.com/geode-sdk/bindings)
- [Geometry Dash Editor Guide](https://www.robtopgames.com/files/GDEditor.pdf)
- [Investigación de IDs y coordenadas de v0.5.0](OBJECT_ID_RESEARCH_v0.5.0.md)
