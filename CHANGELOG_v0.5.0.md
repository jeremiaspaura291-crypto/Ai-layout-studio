# Changelog v0.5.0

## Corrección crítica de jugabilidad

- Corregida la altura de los soportes base que hacía que el primer bloque coincidiera con la posición del jugador y provocara muerte instantánea.
- Añadida una pista inicial segura de 1,05 segundos.
- Los spikes, pads, orbes, portales de modo, portales de velocidad y objetos decorativos se bloquean durante la ventana de spawn.
- Los Color Triggers iniciales sí pueden ejecutarse durante esa ventana porque no tienen colisión.
- El backup continúa ejecutándose antes de eliminar objetos del editor.

## Gameplay musical

- Añadidos pads amarillos, rosas y azules con posiciones de aterrizaje preparadas.
- Añadidos orbes amarillos, rosas y rojos en motivos sincronizados.
- Los drops IA pueden intensificar el patrón mediante Spike Rhythm y acentos de soporte.
- Los objetos continúan generándose de forma determinista: no se usa colocación aleatoria.
- Los reintentos de evaluación conservan el plan IA original en lugar de volver accidentalmente al plan local.

## Velocidad

- Nuevo ajuste de velocidad inicial: Normal, Lenta, Rápida, Más rápida y Máxima.
- La velocidad inicial se aplica a `LevelSettingsObject::m_startSpeed` antes de convertir tiempos musicales a posiciones.
- Nuevo ajuste de cambios de velocidad: Ninguno, Cada sección, Solo drops y Cada frase.
- Añadidos portales de velocidad para cambios musicales estructurados.

## Canción por ID

- Añadido campo de entrada de Song ID dentro del popup del botón `AI`.
- El valor se guarda también en el setting `song-id` de Geode.
- Se conservan los modos Automático, Oficial y Custom.
- Los IDs inválidos se ignoran y no interrumpen la generación.

## Decoración y efectos

- Nuevo estilo de decoración: Minimalista, Clásico, Moderno, Glow, Tech, Orgánico y Mixto.
- Añadidos Color Triggers para los canales BG, G, MG y Pulse Triggers para acentos rítmicos.
- Los colores configurables aceptan valores hexadecimales con fallback seguro.
- La decoración está separada del ajuste de efectos, de modo que puede utilizarse una sin obligar a la otra.

## Ground y colores

- Añadidos controles para color de fondo, suelo y middleground.
- Añadida opción `Quitar ground visual`, que oculta las capas del ground en el editor y evita depender de suelo generado fuera de la pista segura.
- La implementación no usa índices negativos no documentados para no corromper la configuración interna de Geometry Dash.

## IA y seguridad

- La planificación remota continúa soportando OpenAI/ChatGPT, Google Gemini, Anthropic Claude y DeepSeek.
- La respuesta IA se valida, sanea y convierte a objetos permitidos antes de tocar el editor.
- Si no existe clave, no hay red o el proveedor devuelve una respuesta inválida, se utiliza el fallback local.
- Las claves API siguen siendo BYOK y no están embebidas en el binario.

## Compatibilidad

- Compilado para Geode SDK v5.9.0 y Geometry Dash Android 2.2081.
- Arquitecturas: Android32 y Android64.
