# Roadmap técnico

## Fase 1 — Proyecto Geode Android mínimo

Completada en esta entrega: `mod.json`, `CMakeLists.txt`, hook de editor, settings y documentación de compilación.

## Fase 2 — Integración con el editor

Completada en esta entrega: botón `AI` dentro de `EditorUI`, popup Geode y confirmaciones no destructivas.

## Fase 3 — Creación básica de objetos

Completada parcialmente: bloques, spikes y orbs se crean con `LevelEditorLayer::createObject`, se actualiza el editor y se cuentan fallos de creación.

## Fase 4 — Generador de gameplay

Completada parcialmente: generación por secciones, patrones por energía, dificultad, estilo, densidad, sincronía, variedad y espaciado.

## Fase 5 — Análisis musical

Fallback incluido: timeline de beats, sub-beats, onsets aproximados, transitorios estructurales, drops y breakdowns. Pendiente: adaptador PCM/FFT para el archivo de audio completo en Android.

## Fase 6 — Sincronización avanzada

Pendiente: usar timestamps detectados del audio real y asociar cada evento persistido a un timestamp exacto; la interfaz `MusicTimeline` ya evita el error de acumular únicamente `beat += 60 / BPM`.

## Fase 7 — Evaluador de gameplay

Incluida una primera evaluación estática de sincronización temporal, espaciado, repetición y variedad. Pendiente: simulación de colisiones y validación específica de cube, ship, ball, UFO, wave, robot, spider y swing.

## Fase 8 — UI completa

Incluido el popup base y settings de Geode. Pendiente: sliders visuales dentro del popup, selección de canción, progreso por tareas y regeneración granular desde controles.

## Fase 9 — Optimización Android

La generación actual procesa secciones y limita un reintento, evitando loops indefinidos. Pendiente: `Task`/coroutines de Geode, cancelación cooperativa, caché de análisis y actualización de progreso sin bloquear el hilo principal.

## Fase 10 — Testing

Pendiente la prueba en dispositivos Android reales de 32/64 bits y con niveles/canciones de distintas duraciones. Deben conservarse logs de crashes, objetos omitidos, tiempos de generación y memoria.
