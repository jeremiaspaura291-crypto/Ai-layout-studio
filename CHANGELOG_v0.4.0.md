# AI Layout Studio v0.4.0

## Resumen

La versión **0.4.0** incorpora planificación de niveles mediante modelos de IA reales y mantiene un generador local determinista como fallback. El modelo no escribe objetos directamente en Geometry Dash: devuelve un plan estructurado que el mod valida, sanea y convierte en gameplay mediante APIs verificadas de Geode para Geometry Dash Android 2.2081.

## Novedades principales

### Planificación IA multi-proveedor

Se añadió una abstracción común para **OpenAI/ChatGPT, Google Gemini, Anthropic Claude y DeepSeek**. El proveedor, el modelo, el endpoint HTTPS y la clave se configuran desde los ajustes de Geode. La petición solicita exclusivamente un JSON estructurado con título, estrategia de canción y secciones musicales.

La respuesta se procesa de manera asíncrona para no bloquear el editor. El popup muestra el resultado de la generación y, si la petición falla, devuelve automáticamente una generación local sin dejar el nivel en un estado parcialmente modificado.

### Modos de juego y transiciones

El planificador puede seleccionar transiciones entre **cubo, nave, bola, UFO, wave, robot, araña y swing**. Cada transición se materializa mediante el portal correspondiente y se reserva espacio de seguridad alrededor del cambio para evitar concatenaciones arbitrarias.

Los motivos de gameplay siguen una gramática musical validada, con patrones como pasos suaves, plataformas bajas, escaleras, saltos con hueco, arcos de orbes, stabs sincronizados, ritmos de pinchos, acentos y plataformas de recuperación. La IA elige el motivo; el generador local conserva el control de las posiciones, las distancias y las reglas de seguridad.

### Drops y energía musical

Las secciones pueden marcarse como **drop**. En esas secciones el generador aumenta los acentos y la energía de la frase sin eliminar superficies de aterrizaje esenciales. Las transiciones se mantienen en límites de frase y las decisiones se combinan con el análisis local de BPM, duración, secciones y energía.

### Decoración y triggers

El campo `decorate` del plan controla la generación de decoración acompañante. También se conservan los triggers de color y pulso para reforzar cambios de sección, acentos y drops sin convertir la decoración en una sustitución del gameplay.

### Selección automática de canción

El plan IA puede solicitar conservar la canción actual, elegir una canción oficial o usar una canción personalizada. La configuración del usuario sigue teniendo prioridad cuando se selecciona explícitamente una fuente. En modo automático se conserva una canción custom válida cuando está disponible y, de lo contrario, se utiliza una opción oficial compatible.

### Seguridad y recuperación

Antes de modificar el editor se mantiene la copia de seguridad en memoria y la opción de restauración. Los valores devueltos por el proveedor se limitan a enumeraciones, rangos y cantidades seguras antes de crear objetos. Una respuesta HTTP inválida, JSON incompleto, proveedor no configurado o clave ausente activa el generador local.

Las claves API se proporcionan mediante **BYOK (Bring Your Own Key)** en los ajustes de Geode. No hay claves incrustadas en el binario. El endpoint permite utilizar un proxy propio, opción recomendada cuando se desea controlar el transporte y la exposición de credenciales.

### Interfaz y localización

Los textos de configuración y el flujo visible del generador se presentan en español, junto con la localización existente de etiquetas de Geometry Dash. El informe final muestra objetos creados, objetos omitidos, secciones, triggers, puntuación de evaluación y fuente de audio.

## Compatibilidad

| Componente | Versión |
| --- | --- |
| Geometry Dash Android | 2.2081 |
| Geode SDK | 5.9.0 |
| C++ | C++23 |
| Arquitecturas | Android32 y Android64 |

## Notas de configuración

El proveedor local es el valor predeterminado y no necesita conexión ni clave. Para usar un modelo remoto, selecciona el proveedor, introduce el identificador de modelo vigente, proporciona la clave correspondiente y deja vacío el endpoint para usar el endpoint oficial. El mod no valida el saldo, permisos o límites de la cuenta del proveedor; esos errores se muestran como fallo de planificación y activan el fallback local.

## Migración desde v0.3.0

La actualización conserva los ajustes de generación existentes. Los nuevos campos `ai-provider`, `ai-model`, `ai-endpoint` y `ai-api-key` se crean con valores seguros: fallback local, modelo predeterminado, endpoint vacío y clave vacía. Los niveles no se generan automáticamente al actualizar; la generación solo comienza cuando el usuario pulsa el botón correspondiente.

## Validación de publicación

La versión se compila para Android32 y Android64 con el SDK de Geode 5.9.0. Los paquetes de ambas arquitecturas se fusionan en un único archivo `.geode` universal y el código fuente se entrega también como ZIP para uso sin conexión.
