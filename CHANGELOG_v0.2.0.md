# AI Layout Studio v0.2.0

## Generador de gameplay renovado

La versión 0.2.0 sustituye la colocación aislada de bloques por una gramática de frases de cuatro beats. Cada frase crea una plataforma de salida, un desarrollo con cambios de altura y una zona de aterrizaje; los spikes y orbs se añaden como acentos de gameplay sobre apoyos existentes en vez de aparecer como objetos desconectados.

| Sección musical | Motivos generados |
|---|---|
| Intro | Escalón suave y plataforma baja |
| Verse | Escaleras, salto con hueco y carrera de aterrizaje |
| Build-up | Escaleras crecientes, arco con orb y stabs sincronizados |
| Drop | Ritmo de spikes, arco con orb, descenso y hueco acentuado |
| Breakdown | Plataforma de recuperación y flow ligero |

La selección es determinista y rota según sección, compás, estilo y dificultad. La evaluación ya no confunde una plataforma continua con repetición: ahora examina soporte por frase, espaciado de inputs y variedad de motivos.

> La versión conserva el fallback temporal de 120 BPM. Por tanto, la variedad de gameplay mejora inmediatamente, mientras que la detección de BPM/onsets reales continúa siendo una mejora independiente pendiente.
