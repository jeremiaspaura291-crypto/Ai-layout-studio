# Informe de compilación Android64

La compilación se realizó el 14 de agosto de 2026 con **Geode CLI 3.8.0**, **Geode SDK 5.9.0**, binarios Android64 de Geode y **Android NDK r29**. La configuración CMake y la fase de enlace finalizaron correctamente con `geode build -p android64 --config Release --ninja`.

| Elemento | Resultado |
|---|---|
| Objetivo del mod | Geometry Dash Android 2.2081 |
| SDK de Geode | 5.9.0 |
| Plataforma del binario | Android64 / AArch64 |
| Tipo de compilación | Release |
| Paquete generado | `manus.ai-layout-studio.geode` |
| Integridad ZIP | Validada con `unzip -t` |
| SHA-256 del paquete final | `1255409d9740b6618d2b5ed23790023664b30bac18dd6f4719bdc1f755946c59` |

El paquete contiene `mod.json`, `about.md`, el binario nativo `manus.ai-layout-studio.android64.so` y la caché de metadatos. La inspección ELF confirmó una biblioteca compartida de 64 bits para **ARM AArch64**.

> La compilación y la estructura del paquete están verificadas. La instalación y prueba de comportamiento dentro de Geometry Dash en un dispositivo Android físico siguen siendo necesarias antes de distribuirlo a usuarios finales.
