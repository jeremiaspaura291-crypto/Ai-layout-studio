# Changelog v0.6.0 — AI-Pal

## El compañero de Geometry Dash

AI Layout Studio incorpora **AI-Pal**, un compañero conversacional integrado en el editor y en la pantalla de pausa del gameplay. Desde el editor, el botón `AI-PAL` abre una conversación; durante una partida pausada aparece otro botón `AI-PAL` para pedir ayuda sin alterar la física ni tomar el control del nivel.

AI-Pal puede conversar en español sobre Geometry Dash y también sobre temas generales. El modo local ofrece respuestas básicas integradas. Con una clave BYOK de OpenAI/ChatGPT, Gemini, Claude o DeepSeek puede mantener una conversación más amplia utilizando el contexto que el juego expone al mod.

## Consejos y contexto de gameplay

El hook de `PlayLayer::destroyPlayer` registra la última muerte sin abrir ventanas automáticamente. AI-Pal conserva el nombre del nivel, progreso aproximado, tiempo de intento, saltos registrados y el ID del objeto asociado a la colisión cuando el juego lo proporciona. El botón `CONSEJO` usa ese contexto para sugerir práctica segmentada, ajustes de velocidad, observación de inputs y estrategias de memoria.

La opción `ai-pal-auto-tip` queda desactivada por defecto. Cuando se activa, registra el evento para el compañero, pero no interrumpe ni pausa la partida por sí sola; el jugador decide cuándo abrir la conversación.

## Ayuda para crear niveles

El botón `CREAR NIVEL` de AI-Pal abre el generador musical existente. Desde allí se pueden elegir Song ID, modo de canción, velocidad inicial, cambios de velocidad, pads, orbes, drops, decoración, colores, ground visual y proveedor IA. El backup y la restauración siguen siendo obligatorios para proteger el nivel original.

## IA y seguridad

Las peticiones remotas solo se realizan cuando el usuario envía un mensaje o pide un consejo. No hay polling continuo, automatización de clicks ni control autónomo del jugador. Los callbacks usan referencias débiles para que cerrar el popup cancele de forma segura la respuesta pendiente.

Las claves son BYOK: no se incluyen en el binario ni se publican en GitHub. Si no existe una clave, el proveedor está en Local o la petición falla, AI-Pal usa su respuesta local y el juego continúa funcionando.

## Compatibilidad

- Geometry Dash Android 2.2081.
- Geode SDK v5.9.0.
- Android32 y Android64.
- C++23, CMake y NDK Android.
- Se conservaron el generador de layouts v0.5.0, la localización al español, el sistema de backups y la selección de canciones.
