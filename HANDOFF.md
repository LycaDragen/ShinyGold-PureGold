# ShinyGold: Pure Gold: handoff (20-dic-2026)

ROM hack de Oro/Plata sobre la decomp `pret/pokefirered` (ScoopDunk/ShinyGold, rama `PureGold`). La meta es que Johto se sienta como HeartGold/SoulSilver. La autora es **Lyca** (hace sprites y elige música). Este documento resume las versiones v29 a v33, lo pendiente, las decisiones tomadas y cómo seguir.

## Reglas del proyecto (no romperlas)
- **Compatibilidad de intercambio** con los juegos originales: no tocar datos de especies, objetos ni movimientos, ni el formato de guardado. La ROM sigue siendo `BPRE`.
- **Nunca distribuir la ROM** (ni la de FireRed ni la compilada). Solo se entregan **parches .bps** contra *Pokémon FireRed (USA) 1.0*.
- Antes de dar algo por bueno, enseñar a Lyca capturas, gifs o mp3 **del juego real**.
- Sacar un .bps solo cuando Lyca pide una versión.

## Ramas (en LycaDragen/ShinyGold-PureGold)
| Rama | Qué es |
|---|---|
| `release-v37` (= `release-v32`, rama de trabajo) | **La buena.** Lo que hay en la v37. Seguir trabajando en `release-v32`. `release-v33` = v33. |
| `partner-battle` | **Combate doble** Lance + tú contra Ariana + soldado (Base Rocket B2F). Funciona y está probado, pero Lyca lo dejó fuera de la v37. Sale de release-v32 en f317b093 (antes del tema de Cueva Unión). |
| `balance-chuck-debora` | Dificultad v30 (curva de niveles 28 a 41 entre Chuck y Débora, ejecutivos Rocket difíciles). Ya está fusionada en release. |
| `pegaso-johto` | Base anterior (v1 a v29): sprites de líderes, música HGSS, Pokédex de Johto, Apricorns, etc. |
| `hns-prueba` | Conversión de mapas de **Heart & Soul** (tramos 1 a 6) + radio. **No está en ninguna versión** (ver decisiones). |
| `pokegear-radio` | Radio del POKéGEAR (hilo del teléfono). El commit se pasó con cherry-pick a release como af002f3. |
| `Original`, `Fixed`, `PureGold` | Ramas originales del repo de ScoopDunk. |

Respaldo pendiente: Lyca quiere una copia de todas las ramas en **crisalidafirefly-blip/ShinyGold**. El push dio 403 porque la app de Claude no estaba instalada en esa cuenta. Cuando se instale: `git push https://github.com/crisalidafirefly-blip/ShinyGold.git <rama>` para cada rama de la tabla.

## Versiones
- **v29:** mapa de Johto en la Pokédex con zonas en rojo; Apricorns por árbol (500 pasos) con 7 iconos; menú de Kurt; Concurso de Bichos en el Parque Nacional; Honor Ball de regalo; sprites de Jasmine, Eusine, perros legendarios, Miltank, Ampharos y Kurt; menús sin tinte nocturno.
- **v30** (hilo de dificultad): niveles nuevos entre Chuck y Débora; ejecutivos Rocket con IVs altos e IA de líder; guardia del Concurso en la entrada; Monte Mortero con el tema de la Cueva Unión.
- **v31:** prueba con mapas de Heart & Soul. Lyca encontró texturas rotas y un bloqueo, así que **se descartó**.
- **v32:** vuelta a los gráficos originales. Radio del POKéGEAR; arreglo del bloqueo de la Ruta 29; chicas kimono (Kuni y Sayo); Suicune fijo en la Torre Campana; Petrel con sus dos disfraces y revelación; Ariana, Archer, Mento y Karen con sprites nuevos; Dragonite con Lance; Murkrow en la Base Rocket.
- **v37:** científicos con tema de encuentro genérico; radio solo con el tema Rocket durante la toma (flag 0x110A puesta y 0x10BD sin poner; hilo del teléfono); el falso director usa su propia flag (0x1CA4) y el director real vuelve al almacén del sótano (se reparan partidas afectadas); tienda de MT de Trigal según medallas; Torre Radio con el tema de Trigal fuera de la toma (`GetLocationMusic` en `src/overworld.c`); Proton en el 4.º piso; sprite de mapa de Mary (178); Dragonite junto a Lance en la Base Rocket; Archer con Crobat; Encinar y Monte Mortero con el tema de Cueva Unión de Heart & Soul.
- **v36:** arreglo del bloqueo después de nombrar al rival (escena del policía en `NewBarkTown_Interior3`, Trigger4/5/6). La misma causa que la v35: scripts de casilla (coord events) que terminan con `end` sin `releaseall` después de mover al jugador. Con un script (`/tmp/chk.py`, no guardado; es fácil de rehacer: recorrer los coord_events de cada map.json y seguir goto y goto_if hasta cada `end`) se encontraron 58 en 26 mapas de Johto, y a todos se les puso `releaseall` antes del `end`. No se tocaron el Coliseo ni el Centro de Intercambio (scripts originales de conexión). **Falta** una partida completa jugada de verdad hasta Ciudad Malva: se probó la intro, la escena del policía con el nombre del rival, la salida del laboratorio y el cruce de la Ruta 29 pasando el tutorial.
- **v35:** arreglo del bloqueo en la Ruta 29 al salir de Primavera con el inicial. El aviso del tutorial de captura (coord events en 54,9 y 54,10) terminaba con `end` sin `releaseall` cuando el tutorial se salta (flag 0x1025 sin poner, es decir, antes del huevo), y dejaba al jugador bloqueado. En la v32 solo se había probado con 0x1025 puesta y con un Pokémon de prueba en el equipo, por eso no salió. **Lección:** probar los arreglos con el estado real de una partida nueva (sin `TESTFLAGS` extra y sin el Pidgeotto de prueba de `new_game.c`).
- **v34:** tema de combate de HGSS para Raikou, Entei y Suicune (MIDI de Lyca), tanto errantes como el Suicune fijo de la Torre Campana (`MUS_HG_VS_BEASTS`: `GetBattleBGM` en `src/pokemon.c` y `StartLegendaryBattle` en `src/battle_setup.c`).
- **v33:** Lance campeón con el sprite retocado por Lyca y la clase "THE CHAMPION"; tema propio del campeón; tema de Eusine en sus escenas; el director real ya no aparece durante la toma de la Torre Radio.

Notas detalladas para Lyca de cada versión: `novedades_v*.md` en la carpeta del proyecto `shinygold/`.

## Decisiones y por qué
- **Gráficos originales en vez de Heart & Soul:** los tilesets de H&S usan otro reparto de paletas y metatiles (primario más grande que en FireRed). Al convertirlos salieron tiles y paletas fuera de sitio (Trigal, Rutas 29 y 30, Cerezo, Iris) y un bloqueo al salir de Primavera. Lyca prefirió quedarse con los gráficos originales. La conversión queda en `hns-prueba` por si se retoma.
- **Suicune no errante:** como en Cristal, después de vencer a Eusine en Orquídea (`VAR_EUSINE_CIANWOOD == 1`) espera en la Torre Campana planta baja (`EcruteakCity_Interior8`) a nivel 40. Si huyes, sigue ahí. Lo eligió Lyca.
- **Bug de Rugido/Remolino con los errantes:** ya estaba arreglado en `battle_main.c`; el perro sigue errante y conserva el daño.
- **Tema del campeón:** el MIDI de Lyca usaba ondas cuadradas tipo 8 bits. Como ella pidió que sonara "súper épico", se cambiaron los instrumentos: trompeta (56) en la melodía, cuerdas (48) en las segundas voces, bajo sintetizado (39) y sierra (81) en el arpegio. A Lyca le gustó.
- **Clase "THE CHAMPION":** se reutilizó `TRAINER_CLASS_MAGMA_LEADER`, que no usaba nadie. Tiene música propia (`MUS_HG_VS_CHAMPION`), el dinero de los campeones, la amistad de los combates de Liga y el evento de Alto Mando del registro. `TRAINER_CLASS_RIVAL_LATE` ya se muestra como "CHAMPION", pero el texto pone el nombre del rival, así que no sirve.
- **Huecos de sprites de combate reutilizados:** Mento usa `ELITE_FOUR_LORELEI`, Karen `ELITE_FOUR_LANCE`, Lance campeón `CUE_BALL`, Petrel `ELITE_FOUR_DRAKE`, Ariana `AQUA_GRUNT_F` y Archer `ELITE_FOUR_SIDNEY`. Varias paletas de `front_pic_tables.h` están **compartidas**: nunca editar una .pal compartida; crear `gTrainerPalette_PGxxx` (en `src/data/graphics/trainers.h` y `include/graphics.h`).
- **Gráficos de mapa nuevos:** MURKROW 170, WILL 171, GIOVANNI_HAT 172, DRAGONITE 173, PETREL 174, KAREN 175, ARIANA 176, ARCHER 177 (paletas 0x1132 a 0x1139, slot `PALSLOT_NPC_SPECIAL` dinámico). La receta completa está en `guia_pegaso_y_musica.md`, sección 2, e incluye la regla de `spritesheet_rules.mk`.
- **Flags nuevas** (`include/constants/gold_legendaries.h`): 0x1CA0 a 0x1CA3 (Suicune en la torre, Petrel en B3F y en la Torre Radio, Dragonite en la tienda) y 0x1236 (Suicune vencido o capturado).
- **Tema de Cueva Unión de Heart & Soul (v37):** es `mus_hg_union_cave.mid` de H&S tal cual, con sus instrumentos: voicegroup201 (copia de los programas 0, 3, 5, 9, 10, 23, 34 del voicegroup229 de H&S; el 73 se sale de ese grupo y en H&S cae en el voicegroup230, índice 18, coro de tenores, así que se copió ese), subgrupos `voicegroup_hnsuc_*`, tablas `KeySplitTableHNSUC*` y 22 muestras `hnsuc_*.wav` convertidas desde sus .bin (cabecera idéntica al rehacerlas con wav2agb). Script: `/tmp/ucport/port.py` (no guardado). Sigue usando el id `MUS_HG_ILEX_FOREST`.
- **Combate doble (rama `partner-battle`):** port del compañero de Esmeralda sobre la lógica MULTI de FireRed (`BATTLE_TYPE_INGAME_PARTNER` 1<<21 y `TWO_OPPONENTS` 1<<20, `src/partner_battle.c`, `src/battle_controller_player_partner.c`). Jugadores falsos en `gLinkPlayers` con `id` = battler. El equipo del jugador se guarda durante el combate en el buffer de script de Regalo Misterioso (`ramScript`), porque la EWRAM está llena (quedan unos 20 bytes), y se borra al acabar. Hubo que arreglar el intro del rival en multi (`battle_controller_opponent.c`: cada rival espera solo a su propio Pokémon). Para meterlo: fusionar `partner-battle` en release.
- **Música:** conversión con `tools/puregold/johto_mid.py` (loop L/E, escala la modulación a 0–12 porque valores altos distorsionan, mapa de instrumentos). Casi todo usa el voicegroup 196. Mezclador a 8 canales (`src/m4a.c`) para que no se corten notas.

## Créditos de assets (ponerlos en los créditos del hack)
- **Heart & Soul** (PokemonHnS-Development): sprites de combate de Petrel, Ariana, Archer, Mento y Karen; sprites de mapa de Petrel, Giovanni con sombrero, Murkrow y Dragonite. Sus tilesets (solo en `hns-prueba`) son de Crystal Advance (Kertra), Ekat99, TheDeadHeroAlistair y Johto Redrawn Team.
- **aveontrainer:** hoja de mapa de Petrel.
- **Heart & Soul:** tema de Cueva Unión con sus muestras de instrumentos; sprite de mapa de Kurt (Lyca lo sacó de ahí).
- **ChaSXG98:** sprite de espaldas de Lance (combate doble).
- **Lyca:** sprites de mapa de Mento, Karen, Ariana, Archer y Mary; Lance campeón; MIDIs de Eusine, campeón, perros legendarios y Cueva Unión.

## Pendiente
1. **Combate doble con Lance:** hecho en `partner-battle`, falta que Lyca diga si entra en una versión.
2. **Mapas de Heart & Soul** (si se retoma): rehacer la conversión con las paletas bien mapeadas y probar zona por zona en el emulador. Problemas vistos en la v31: sombras y árboles negros en Trigal, bloques de roca y agua cambiados en las Rutas 29 y 30, tejados mezclados con agua en Cerezo, bordes rotos en Iris, bordes con zonas sin convertir. Solo Johto; Kanto más adelante.
3. **Eventos de Heart & Soul** (confirmar con Lyca, algunos necesitan sus mapas): Blanca en la Torre Radio; caída en la Torre Quemada con los tres perros.
4. **Pokémon que te sigue** como en HGSS: idea para el futuro, es un trabajo grande (251 sprites de mapa y código).
5. **Rutas 47 y 48:** por hacer (preguntar a Lyca cómo las quiere).
6. Sprites de los entrenadores genéricos que quedan y tema de encuentro por clase de entrenador.
7. Exterior de la Torre Quemada para que parezca quemada; estilo japonés en algunas casas (esperar a que Lyca diga cómo).
8. Colita de Ampharos cortada en algún frame del Faro.

## Cómo compilar
Linux o WSL con `build-essential git libpng-dev binutils-arm-none-eabi gcc-arm-none-eabi`. Además hay que instalar agbcc (`git clone https://github.com/pret/agbcc && ./build.sh && ./install.sh <repo>`). Luego `make tools` y `make -j8`. Sale `pokefirered.gba`.

## Cómo sacar una versión
1. `make -j8` y copiar `pokefirered.gba` como vNN.gba.
2. Descomentar `#define PUREGOLD_TEST` en `include/config.h`, compilar y copiar como vNN_test.gba (versión TESTEO). Después `git checkout include/config.h`.
3. Crear los parches contra FireRed USA 1.0 con `tools/puregold/bps.py` (`bps.make(src, target)`), y comprobar con `bps.apply` que dan el mismo archivo.
4. Entregar `ShinyGold_PureGold_vNN.bps`, `_TESTEO.bps` y `novedades_vNN.md`, y borrar los parches de la versión anterior.

## Herramientas (`tools/puregold/`)
- `bps.py`: crea y aplica parches BPS.
- `johto_mid.py` (+ `midi_pre.py`, `loopfind.py`): convierte un MIDI al formato del juego con bucle e instrumentos.
- `scene_example.sh`: ejemplo de cómo se probaron escenas. Necesita un árbol de pruebas con `TESTMAP/TESTX/TESTY/TESTFLAGS` en `src/new_game.c` y un emulador sin pantalla (`/tmp/emu/run`, basado en mGBA). No forman parte del repo; hay que rehacerlos.
