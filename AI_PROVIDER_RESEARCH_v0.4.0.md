# Investigación de proveedores y arquitectura IA v0.4.0

## Requisitos de la integración

El mod necesita devolver un plan de nivel validable, no código ni texto libre. El modelo debe elegir enums cerrados para modo, estilo, segmentos, decoración y triggers; el mod local debe validar límites, IDs y posiciones antes de crear objetos. Las llamadas deben ejecutarse fuera del hilo de render y la UI debe actualizarse solo en el hilo principal.

Geode ofrece `web::WebRequest` para peticiones HTTP asíncronas sobre Android. La guía oficial indica que usa `curl_multi`, no bloquea la UI, acepta headers, cuerpos JSON, timeouts y devuelve un `WebFuture` que debe mantenerse en un `TaskHolder` o escucharse mediante una tarea. Fuentes: https://geode-sdk-docs.mintlify.app/tutorials/fetch y https://docs.geode-sdk.org/tutorials/tasks/.

## OpenAI

La API de Responses soporta Structured Outputs con JSON Schema estricto; la documentación oficial afirma que la salida se ajusta al esquema entregado. También ofrece function calling con herramientas descritas mediante JSON Schema. La documentación actual muestra modelos recientes como `gpt-5.6` y recomienda Structured Outputs frente a JSON mode cuando sea posible. Fuentes: https://developers.openai.com/api/docs/guides/structured-outputs y https://developers.openai.com/api/docs/guides/function-calling.

OpenAI es el candidato principal para el primer backend por combinar salida estructurada estricta, function calling, un endpoint bien documentado y capacidad de razonamiento. La clave no debe compilarse dentro del `.geode`; debe residir en un backend/proxy o ser introducida por el usuario como BYOK local.

## Gemini

La API oficial de Gemini ofrece structured output con JSON Schema y function calling. Fuentes: https://ai.google.dev/gemini-api/docs/structured-output y https://ai.google.dev/gemini-api/docs/function-calling.

Gemini debe exponerse como proveedor alternativo mediante el mismo contrato lógico, pero su payload no debe asumirse idéntico al de OpenAI.

## Claude

La API de Claude ofrece JSON outputs mediante `output_config.format` con `type: json_schema` y strict tool use. Su documentación especifica que devuelve JSON válido conforme al esquema y que los tool calls se ejecutan del lado de la aplicación. Fuentes: https://platform.claude.com/docs/en/build-with-claude/structured-outputs y https://platform.claude.com/docs/en/agents-and-tools/tool-use/overview.

Claude es un proveedor alternativo viable para planificación compleja, pero requiere su propio adaptador HTTP y headers `x-api-key` y `anthropic-version`.

## DeepSeek

La API de DeepSeek es compatible con el estilo OpenAI. JSON Output usa `response_format: {"type":"json_object"}`, pero su documentación advierte que puede devolver contenido vacío ocasionalmente. Tool Calls permiten strict mode beta con JSON Schema, usando el endpoint beta. Fuentes: https://api-docs.deepseek.com/guides/json_mode y https://api-docs.deepseek.com/guides/tool_calls.

DeepSeek conviene como alternativa de coste/latencia, pero el adaptador debe detectar respuestas vacías, validar JSON y reintentar o volver al generador local.

## Decisión de arquitectura

| Opción | Ventaja | Riesgo |
|---|---|---|
| OpenAI como proveedor principal + adaptadores Gemini/Claude/DeepSeek | Contrato único de plan, calidad alta y selector de proveedor | Requiere proxy o BYOK y mantener adaptadores |
| Solo OpenAI | Implementación más rápida y contrato estricto | Sin cambio real entre proveedores |
| Multi-proveedor directo desde Android | Elección del usuario | Expone claves si no se añade almacenamiento seguro y cada API tiene payload distinto |

La implementación recomendada es un contrato común `LevelPlan` con OpenAI como adaptador principal, endpoints alternativos para Gemini/Claude/DeepSeek y fallback determinista local. El modelo solo planifica; el mod sigue siendo responsable de crear objetos, triggers, cambios de modo y decoración.

## Modos de juego y portales

Antes de permitir cambios de modo, los IDs deben mantenerse en una tabla verificada y el plan de IA solo puede elegir enums internos. Las fuentes de referencia consultadas para documentar portales y modos son:
- https://geometrydash.wiki.gg/wiki/Portals
- https://geometrydash.wiki.gg/wiki/Triggers
- https://www.robtopgames.com/files/GDEditor.pdf

La implementación debe separar el modo lógico del ID físico del portal: el modelo devuelve `cube`, `ship`, `ball`, `ufo`, `wave`, `robot`, `spider` o `swing`; el adaptador local traduce ese enum a un objeto conocido y descarta cualquier valor no permitido. Los cambios deben limitarse a transiciones de modo en puntos de frase y dejar una zona de seguridad antes y después.
