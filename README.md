# AI Layout Studio

**AI Layout Studio** es un mod de Geode para Geometry Dash Android 2.2081. Añade un botón `AI` al editor que genera layouts por secciones musicales, conserva un backup en memoria y permite restaurar el nivel anterior.

> La generación es determinista: organiza el gameplay en frases de cuatro beats y no coloca objetos de forma aleatoria.

## Estado de la versión v0.4.0

La versión actual implementa patrones de gameplay por frases, plataformas contiguas, escalones, zonas de aterrizaje, spikes rítmicos y arcos con orbs. También incorpora Color y Pulse Triggers, selección automática de canción, localización visible al español y planificación opcional mediante OpenAI/ChatGPT, Google Gemini, Anthropic Claude o DeepSeek.

| Área | Implementado |
|---|---|
| Generación | Motivos por sección, estilo, dificultad y energía; evaluación estática de espaciado y variedad |
| Triggers | Color Trigger y Pulse Trigger sincronizados a frases; no usa Spawn, cámara ni física compleja |
| Canciones | Selección automática de pista oficial, reutilización de custom existente o uso de Song ID manual |
| Español | Botones, mensajes de intento, resultados y nombres oficiales conocidos renderizados en etiquetas Cocos2d |
| IA | Plan estructurado asíncrono con OpenAI/ChatGPT, Gemini, Claude, DeepSeek o fallback local |
| Modos | Cubo, nave, bola, UFO, wave, robot, araña y swing mediante portales seguros |
| Drops/decoración | Acentos de drop, energía por sección y decoración guiada por el plan |
| Seguridad | Backup en memoria, saneamiento de respuestas y restauración desde el popup; claves BYOK fuera del binario |

## Compatibilidad objetivo

| Elemento | Objetivo |
|---|---|
| Plataforma | Geometry Dash Android |
| Loader/SDK | Geode v5.9.0 |
| Juego | Geometry Dash 2.2081 |
| Arquitecturas | `android32` y `android64` |
| Toolchain | C++23, CMake, Android NDK y Geode CLI |
| Dependencia | `geode.node-ids >= v1.23.3` |

## Configuración de canción

El ajuste **Fuente de canción** controla el comportamiento del generador. El modo `0` automático usa el Song ID escrito en la configuración si es válido; si no existe, conserva una canción personalizada ya asignada al nivel; y, si tampoco hay una, selecciona una pista oficial. El modo `1` fuerza una pista oficial y el modo `2` requiere un Song ID personalizado válido.

El mod no descarga música ni consulta catálogos externos. La canción personalizada debe estar disponible en Geometry Dash para que pueda reproducirse durante el playtest.

## Configuración de IA y BYOK

El proveedor local es el valor predeterminado y no requiere conexión. Para usar un modelo remoto, selecciona el **Proveedor de IA**, introduce el identificador vigente en **Modelo de IA** y coloca tu propia clave en **Clave API de IA (BYOK)**. El endpoint puede dejarse vacío para usar el endpoint oficial o configurarse con un proxy HTTPS propio.

Las claves no están incluidas en el repositorio ni incrustadas en el binario. La petición se ejecuta de forma asíncrona; si no hay clave, el proveedor responde con un error o devuelve un plan inválido, el mod genera el layout localmente y conserva la copia de seguridad del nivel.

## Localización al español

La localización se aplica al texto visible que se renderiza mediante `CCLabelBMFont` y `CCLabelTTF`. Traduce cadenas conocidas de la interfaz sin alterar level strings, nombres creados por jugadores, descripciones, IDs ni contenido de otros mods. Esto evita corromper datos de niveles al ofrecer una interfaz en español.

## Uso

Instala el paquete `.geode` universal en la carpeta de mods de Geode, abre un nivel editable y pulsa el botón `AI`. Configura dificultad, estilo, densidad, sincronización, proveedor de IA, modelo, clave BYOK, fuente de canción y Song ID desde los ajustes del mod. `GENERAR NIVEL` solicita confirmación y crea una copia antes de reemplazar el layout; `RESTAURAR COPIA` recupera el estado previo en la sesión actual.

## Estructura

| Ruta | Responsabilidad |
|---|---|
| `src/Main.cpp` | Hook de `EditorUI` y botón de entrada |
| `src/GeneratorPopup.*` | Popup de generación y restauración |
| `src/AIPlanner.*` | Contrato JSON, peticiones multi-proveedor, validación y saneamiento |
| `src/PatternGenerator.*` | Gramática de gameplay, modos, drops, decoración y triggers |
| `src/LevelBuilder.*` | Creación de objetos, configuración de triggers y reporte |
| `src/SongSelector.*` | Selección oficial/custom de música |
| `src/SpanishLocalization.*` | Diccionario y sustitución de texto visible |
| `src/GameplayEvaluator.*` | Revisión estática de inputs y variedad |
| `src/BackupManager.*` | Backup/restauración del level string |

## Compilación Android

Consulta [ANDROID_BUILD.md](ANDROID_BUILD.md). La versión v0.4.0 se compiló en modo Release para Android32 y Android64 con los binarios Android de Geode, y se fusionó en un paquete universal. Consulta [CHANGELOG_v0.4.0.md](CHANGELOG_v0.4.0.md) para los detalles y limitaciones.

## Referencias

- [Geode Docs](https://docs.geode-sdk.org/)
- [Crear y compilar un mod](https://docs.geode-sdk.org/getting-started/create-mod/)
- [Configuración de `mod.json`](https://docs.geode-sdk.org/mods/configuring/)
- [Bindings oficiales](https://github.com/geode-sdk/bindings)
- [Geometry Dash Editor Guide](https://www.robtopgames.com/files/GDEditor.pdf)
