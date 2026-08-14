# AI Layout Studio v0.3.0

## Localización visible al español

Esta versión incorpora una capa de traducción para las etiquetas visibles que Geometry Dash renderiza con `CCLabelBMFont` y `CCLabelTTF`. Traduce controles frecuentes, mensajes de intento, resultados de victoria y derrota, y una selección de nombres de niveles principales. La traducción no modifica el texto guardado de niveles, nombres creados por usuarios, IDs ni contenido de otros mods.

## Generación con triggers

El generador añade una transición de color por frase musical y, cuando la sincronización musical está configurada en 4 o más, añade un Pulse Trigger en el acento central de la frase. Los efectos se limitan a Color Trigger (ID 899) y Pulse Trigger (ID 1006), con colores y duraciones deterministas. No usa Spawn, Toggle, cámara, triggers de canción ni cambios de física que puedan romper el layout.

## Selección de canción

Se añadió el ajuste **Fuente de canción**. En modo automático, el mod prioriza un Song ID escrito en sus ajustes; si no existe, conserva una canción personalizada ya asignada al nivel; en caso contrario, elige una pista oficial compatible con el estilo, dificultad y tamaño de la generación. El modo oficial fuerza una pista oficial y el modo personalizado requiere un Song ID válido.

## Validación

La versión se compiló en modo Release para Android32 y Android64 con Geode 5.9.0 y Geometry Dash Android 2.2081. El paquete universal resultante contiene ambos binarios y fue validado con `unzip -t`.

## Limitaciones conocidas

La capa de idioma usa un diccionario de cadenas conocidas, por lo que no equivale a una localización oficial exhaustiva de todos los textos dinámicos de Geometry Dash. La selección de canciones personalizadas no descarga ni consulta catálogos externos: utiliza solamente el ID proporcionado o el que el nivel ya tenía. Los triggers generados están orientados a color y pulso visual; no constituyen todavía un sistema completo de efectos, cámara o animación.
