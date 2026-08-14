# Plan de APIs verificado para v0.3.0

## Localización visible

Las cabeceras de Cocos2d incluidas con el SDK exponen las sobrecargas virtuales `CCLabelBMFont::setString(const char*)`, `CCLabelBMFont::setString(const char*, bool)` y `CCLabelTTF::setString(const char*)`. Se puede implementar una capa de traducción mediante hooks que sustituya cadenas conocidas antes de que se dibujen. Esta estrategia cubre títulos, botones, mensajes de intento, resultados de victoria/derrota y nombres oficiales que lleguen a esos componentes, sin alterar los datos guardados de niveles ajenos.

La primera versión no pretende traducir de forma automática texto creado por usuarios ni cadenas de terceros. Usará un diccionario explícito para evitar traducir nombres propios, IDs y datos técnicos por accidente.

## Música

`GJGameLevel` expone `m_audioTrack` para la pista oficial y `m_songID` para canción personalizada. `SongInfoObject` incluye `m_duration` y `m_BPM` cuando la canción está disponible, aunque la creación local no garantiza disponer de esos metadatos sin descargar/consultar la canción. El selector puede respetar un `song-id` numérico como canción personalizada y, si está vacío, seleccionar una pista oficial de una paleta conservadora en función de estilo y dificultad.

## Triggers

`LevelEditorLayer::createObject`, `addToGroup`, `dirtifyTriggers`, `updateGameObjects` y `updateEditor` están disponibles para crear y refrescar objetos del editor. El binding histórico confirma los IDs 899 para Color Trigger y 1006 para Pulse Trigger. `EffectGameObject` expone duración, color objetivo, fases de pulso y grupo objetivo; `GameObject` expone `m_targetColor` como propiedad 23 y `GJSpriteColor` describe los canales de color de un objeto.

La implementación inicial debe limitarse a Color y Pulse Triggers generados en posiciones de frase, con grupos únicos y sin activar mecánicas sensibles como Spawn, Toggle, Song o cámaras. Esto aporta estructura visual y sincronía sin fabricar configuraciones complejas no verificadas.

## Fuentes

- `/home/ubuntu/geode-bindings/bindings/2.2081/GeometryDash.bro`
- `/home/ubuntu/toolchain/geode-sdk/loader/include/Geode/cocos/label_nodes/CCLabelBMFont.h`
- https://www.robtopgames.com/files/GDEditor.pdf
- https://geode-sdk.org/mods/lil2kki.main-levels-config?version=1.0.0-beta.3
