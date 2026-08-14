# Compilación de AI Layout Studio para Geode Android

## Requisitos

Se necesita Geode CLI, Android NDK, CMake/Ninja y una instalación de Geode SDK compatible. El objetivo de `mod.json` es Geometry Dash 2.2081 en Android.

## Procedimiento oficial

Desde la raíz del proyecto, instala los binarios Android del SDK de Geode:

```bash
geode sdk install-binaries -p android64
```

Para un teléfono de 32 bits, usa `android32`. Define `ANDROID_NDK_ROOT` apuntando al NDK instalado y `GEODE_SDK` apuntando al SDK utilizado por el CLI. Después compila:

```bash
geode build -p android64
```

El paquete `.geode` aparecerá en el directorio `build-android64`. Cópialo al directorio de mods de Geode Android:

```text
/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/
```

## Validación por fases

Primero debe compilar el proyecto sin cambios en la toolchain. Después debe comprobarse que el botón aparece solo dentro de `EditorUI`, que la generación aborta si no puede crear el backup y que `RESTORE BACKUP` devuelve el level string anterior. Finalmente deben probarse niveles cortos, niveles con objetos existentes, cancelación del popup, canción no disponible y memoria limitada.

## Limitación del entorno actual

El sandbox usado para preparar esta entrega no contiene el Geode CLI, CMake ni Android NDK. Se descargaron y revisaron el repositorio de ejemplo, el loader y los bindings oficiales para Geometry Dash 2.2081, pero no se inventó una compilación local simulada. La verificación final debe ejecutarse con el toolchain oficial de Geode Android.
