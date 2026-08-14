# Gramática de gameplay v0.2.0

El generador deja de interpretar cada beat como un bloque aislado. Cada sección de ocho segundos se divide en frases de un compás y cada frase elige un motivo determinista según sección musical, estilo y dificultad. Los bloques de soporte se emiten como plataformas contiguas, mientras que spikes y orbs se tratan como acentos de input colocados sobre una plataforma o antes de un aterrizaje seguro.

| Sección | Motivos base | Intención |
|---|---|---|
| Intro | `gentle-step`, `low-platform` | Presentar ritmo y alturas sin presión |
| Verse | `stairs`, `jump-gap`, `landing-run` | Alternar ascensos, saltos y aterrizajes legibles |
| Build-up | `rising-stairs`, `orb-arc`, `sync-stabs` | Incrementar altura, densidad y anticipación |
| Drop | `spike-rhythm`, `orb-arc`, `step-down`, `accent-gap` | Aplicar frases técnicas con apoyos cercanos |
| Breakdown | `low-flow`, `recovery-platform` | Reducir exigencia y recuperar lectura |

Cada motivo reserva una plataforma de salida, una ventana de input cuando corresponde y una plataforma de aterrizaje. Los valores de dificultad controlan el número de hazards, la frecuencia de orbs, las variaciones de altura y los espacios de reacción; nunca se limitan a aumentar el número bruto de objetos.

> El generador sigue siendo determinista. La variedad se consigue con una rotación de motivos basada en la sección, el compás y el preset de estilo, no con posiciones aleatorias.
