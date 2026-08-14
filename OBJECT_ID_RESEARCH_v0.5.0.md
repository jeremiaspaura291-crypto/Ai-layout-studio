# Hallazgos de gameplay para v0.5.0

## Fuentes consultadas

- Geometry Dash Wiki, página de portales: https://geometrydash.wiki.gg/wiki/Portals
- Geometry Dash Editor Guide: https://www.robtopgames.com/files/GDEditor.pdf
- Tabla de objetos de GD-Level-Generator: https://raw.githubusercontent.com/entity12208/GD-Level-Generator/main/README.md

## Datos verificados

La página de portales documenta que los portales de velocidad modifican la velocidad horizontal y que existen variantes lenta, normal, rápida, muy rápida y extremadamente rápida. El Editor Guide documenta que la velocidad inicial, el modo, BG/G/MG y los colores pueden configurarse desde los ajustes del nivel y también cambiarse durante el nivel mediante objetos y triggers.

La tabla de objetos de referencia confirma estos IDs de gameplay: bloque básico `1`, pad rosa `140`, pad azul `67`, orbe amarillo `36`, orbe azul `84`, mini portal `101`, portal de tamaño normal `99` y slope `289`.

El proyecto ya contiene IDs verificados para portal de cubo `12`, nave `13`, bola `47`, UFO `111`, wave `660`, robot `745`, araña `1331`, swing `1933`, Color Trigger `899` y Pulse Trigger `1006`.

## Diagnóstico inicial

`AudioAnalyzer::analyzeFallback` crea la primera sección desde `start = 0`. `PatternGenerator::generate` usa el mismo tiempo para el primer motivo y genera soportes desde `time = 0`. `LevelBuilder::generate` llama a `editor->posForTime(object.time)` y crea los objetos después de `removeAllObjects()`. Por tanto, el primer bloque se coloca en la posición de inicio del jugador y además el editor queda sin una pista de entrada independiente. La corrección debe separar una pista inicial segura de la primera sección de gameplay y prohibir spikes, pads, orbes, portales y decoraciones peligrosas durante esa ventana.

`LevelSettingsObject` en bindings Android 2.2081 expone `m_startMode`, `m_startSpeed`, `m_backgroundIndex`, `m_groundIndex`, `m_middleGroundIndex`, `m_groundLineIndex` y `m_level`. El enum `Speed` usa `Normal=0`, `Slow=1`, `Fast=2`, `Faster=3`, `Fastest=4`. `LevelEditorLayer` expone `m_levelSettings`, `m_showGround`, `levelSettingsUpdated()`, `updateGameObjects()` y `updateEditor(float)`.

## Decisión de implementación

La opción de quitar ground se implementará de forma segura como una preferencia de visualización/ground generado: se mantendrá una pista inicial protegida para no matar al jugador y se ocultará el ground del editor mediante la API disponible cuando corresponda. No se asumirá que un índice negativo de `m_groundIndex` sea válido sin confirmación del SDK, porque el ground visual y la colisión base de Geometry Dash son sistemas distintos.
El convertidor de referencia `json_to_gmd.py` copia la coordenada Y directamente a `kA4`; su ejemplo de bloque básico usa `pos: 0,0`. Esto respalda que `kGroundY = 105.f` no debe asumirse como altura segura. La implementación v0.5.0 debe probar la pista con una altura de suelo compatible y, sobre todo, evitar que el primer objeto peligroso coincida con el spawn.
