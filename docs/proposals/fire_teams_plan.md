# Fire teams: rollout plan (owner 23.12)

> "Fletcher first, then plan for the other ships; bigger ships get a few more hoses."

Status 23.12: branch `fireteam` (from `crewaa` 05f5c2e8f); rollout rows 2-12 on `fireteam2` (from `b20_9`). The Fletcher family is done (VehicleClass 23, 48, 353, 381). Two classes came almost
for free and are in the table too: Northampton (19, heavy cruiser) and Hornet (2, Yorktown-class carrier). The build is compile-only. It has
not been flown yet: it rides B20.9.

## What is in place (the same for every class, no per-class code)

- **Rules:** `src/x64/clean/own/ships/fire_team.h`. Plain C++, tested offline by `src/x64/clean/tests/fire_team/run.py --plant` (9 rule
  plants and 3 site plants).
- **Game side:** `own/ships/deck_crew.cpp` (module `ship_deckcrew`) handles the posts, the hoses, the effects and the frame check.
  `own/ships/repair.cpp` notes where the game hangs a section fire.
- **Data:** `own/ships/fire_team_classes.h` is written from each ship's model by `tools/mod/fire_team/stations.py`. That script holds one row
  per class (VehicleClass id, model, kind) and an `OVERRIDES` table for hand fixes. It picks:
  - stations: plugs on the main deck at both sides, flat and open;
  - fire points: the model's own aux `fire` / `explosion` points;
  - the best plugs for each fire point, with the hose run checked against the deck;
  - idle points, used for the frame check.
  `stations.py check` fails when the header and the models disagree. `--png DIR` draws a top and a side preview. These previews stay
  private and are not committed.
- **Looks:** Effects 1170 `FireHoseSegment` and 1171 `FireHoseSpray` (block 1170-1179; B20.9 moved them off fire_fx's reserved 1131-1139) come from `tools/fx/fireteam/fireteam_layer.py` (stage / check /
  plants: 8 plants). Rows 1172-1179 are still free for fire teams.
- **Performance cap, global for all ships:** hoses only on the `fire_ships` (2) nearest burning ships within `fire_cull_m` (600 m). At most
  `fire_hoses_most` (6) hoses per ship. The plan runs every 0.5 s per burning ship in the table, and nothing runs per frame.

## Hoses and teams by ship size

One hose = one team of two men: a nozzleman and a plugman at the hydrant. The real ships had more men per hose (a 2.5 in line had 3-4 men on
it), but the game's figures cannot kneel or hold a hose, so two standing figures are enough to read as a team.

| kind | hoses at once | stations (auto) | posts per class (2 ships x hoses x 2) | basis |
|---|---|---|---|---|
| destroyer / escort | 2 | 8 | 8 | 3 repair parties (I forward, II amidships / engineering, III aft) |
| light cruiser | 3 | 10 | 12 | 3-4 repair parties plus engineering |
| heavy cruiser | 4 | 10 (+ added for unreached fires) | 16 | 4-5 repair parties |
| carrier | 5 | 14 | 20 | Repair I-V, Repair VII (gallery deck / island), hangar deck fire parties |
| battleship | 6 | 14 | 24 | Repair I-V and engineering repair |

Sources for the size of the damage-control organisation:
- The destroyer battle bills (BuPers *Destroyers, Enlisted Billet Descriptions*, ch. 3 "Typical Battle, Watch, and Routine Bills", complements
  of 14 July 1945) give three parties, Damage Control Repair Party No. I, II and III. The 1630-ton bill has 22 billets across them, the
  2100-ton (Fletcher) 23, the 2200-ton 24. https://ibiblio.org/hyperwar/USN/ref/DD-Billets/DD-Billets-3.html
- A Navy damage-control rate training manual (DC 3&2; postwar, but the same Repair I / II / III numbering) has carriers also manning
  Repair VII (gallery decks, island) and hangar-deck parties, and splits Repair V on large ships. https://tpub.com/dc32/11.htm,
  https://tpub.com/dc32/13.htm
- For how fires were fought, see the BuShips War Damage Reports: the destroyer report on gunfire, bomb and kamikaze damage
  (https://history.navy.mil/research/library/online-reading-room/title-list-alphabetically/w/war-damage-reports/destroyer-report-gunfire-bomb-kamikaze-damage.html)
  and the index at https://ibiblio.org/hyperwar/USN/rep/WDR/index.html. Also "You Can't Beat 'Em If You Can't Sink 'Em", USNI
  *Proceedings*, March 1946.
- I have not found a WWII source giving a fixed count of repair parties for battleships and carriers. The 5-6 hoses are scaled from the
  destroyer figure (3 parties, 2 hoses shown) and the bigger ship's longer deck. **This needs a check against a BB / CV battle bill.**

The table's `hoses` per class can be changed in `stations.py` KIND, or per class in CLASSES, without touching any C++.

## Rollout order (by mission count)

Mission counts are the number of `.scn` scenes under `assets/universe/scenes/missions` that place the template. The scenes include package
copies, so only the order matters.

| # | template (missions) | VehicleClass / model | kind | state | est. hours |
|---|---|---|---|---|---|
| 1 | Fletcher-class (98) | 23 fletcher, 48 erben, 353 kidd, 381 pringle | DD | **done** | - |
| 2 | Fubuki-class (100) | 73 fubuki | DD (IJN posts: JPMatroz) | **in the table** (8 plugs, all 7 fires reached) | - |
| 3 | Northampton-class (65) | 19 NorthamptonREAL | CA | **in the table** (one fire point on the bridge top, aloft: no plug reaches it) | 0.5 to check |
| 4 | Yorktown-class (53) | 2 Hornet (also 890 yorktown) | CV | **in the table** (Hornet; 890: 16 plugs, island top aloft) | - |
| 5 | Mogami-class (65) | 67 mogami | CA | **in the table** (10 plugs, all reached) | - |
| 6 | Yamato-class (70) | 59 musashi, 255 yamma45, 388 a150 | BB | **in the table** (16-18 plugs; tower fires aloft, 388 one on the aft superstructure) | - |
| 7 | Kuma-class (59) | 70 kuma | CL | **in the table** (10 plugs, all reached) | - |
| 8 | Farragut-class (54) | 288 Farragut | DD | **in the table** (6 plugs: no open deck amidships; bridge roof aloft) | - |
| 9 | Bogue-class (54) | 24 bogue | CVE (as CV, 3 hoses) | **in the table** (14 plugs, 3 moved off gun tubs by OVERRIDES) | - |
| 10 | Tone / Takao (52 / 51) | 68 tone, 69 Takao | CA | **in the table** (10 plugs each, all reached) | - |
| 11 | Clemson-class (51) | 25 clemson | DD | **in the table** (8 plugs, all 6 reached) | - |
| 12 | Cleveland / Atlanta / Agano (44 / 42 / 43) | 18 Cleveland, 17 atlanta, 71 agano | CL | **in the table** (bridge tops of 18 / 17 aloft) | - |
| 13 | Akizuki (41), New York (37), Essex (34), Fuso, Kaga, Zuiho, Hakuryu (33 each) | 14 akizuki2, 13 texas (New York), 256 Essex, 61 fuso, 51 kaga, 57 zuiho, 291 hakuryu | DD / BB / CV | **in the table** (fireteam3: Akizuki 8 plugs all 8 fires; New York 14, 1 deep + 1 aloft unreached; Essex 18, 3 aloft; Fuso 17, 1 deep + 1 aloft; Kaga 16 all; Zuiho 14 all, 4 hoses; Hakuryu 17, 3 plugs by OVERRIDES on the flight deck, all reached) | - |
| 14 | Extra, same templates place them: Kagero (276), Gearing (308), Iowa 1944 / 1945 (15 / 940), South Dakota (7), Nagato (254), Zuikaku = Shokaku class (257) | 276 kagero, 308 gearing, 15 iowa, 940 Iowa45, 7 uss_south_dakota, 254 nagato, 257 Zuikaku | DD / BB / CV | **in the table** (Kagero 8, Gearing 8: all reached; Iowa 18 (1 deep, 2 aloft), Iowa 1945 17 (1 unreached, model has no idle points), South Dakota 16 (1 aloft), Nagato 18 (2 aloft), Zuikaku 17 (1 unreached)) | - |
| - | transports, PT boats, submarines | | | not planned (no damage-control parties of this kind; Elco too small) | - |

Template and VehicleClass are not the same thing: a scene entity names a template (`Japan\SEA\Fubuki-class`) and its own class
(`Type = E ShipClasses : Kagero`, ids in `universe/library/global.enums`). Counted over all mission scenes, each template above places its
own class most often (Fubuki-class 206 Fubuki, Mogami-class 83 Mogami, Kuma-class 49, Bogue-class 55 + 23 Bogue, Farragut-class 26,
Clemson-class 106, Tone-class 56, Takao-class 59, Cleveland-class 56, Atlanta-class 61, Agano-class 53), but the same templates also place
Kagero, Essex, Fletcher, Gearing and many others. The table is keyed by the class id, so those get no teams until they have their own row.

Rules added 23.12 (fireteam2): many models (all the IJN ones, Clemson, Farragut) merge their aerials and wires into the superstructure mesh,
so `stations.py` leaves thin things more than 3 m above the main deck out of what stands in a hose's way (a solid body up there, such as a
carrier island, still counts); a fire point more than 6 m above the main deck under it (bridge roof, tower) is *aloft* and may go unreached
on any ship; `OVERRIDES` now places a plug on the nearest open deck cell to its (x, z) and can add plugs; a class row may carry its own
hose count (Bogue 3: scaled by length like the big ships, no CVE battle bill found yet - check).

Hours per class: about 0.3 h to add the row, run `stations.py write --png` and look at the two views. Then 0.2-0.7 h for `OVERRIDES` where
the model is unusual: cut-up hulls like Northampton's bow, flight decks, IJN deckhouses that cover the whole beam. Each class also needs
one flight check in a mission where it burns. The checks batch into one flight per B20.x, so they add no separate cost.

Before each Japanese class, map template to VehicleClass id: the table is keyed by id (class + 70h), not by template name. For example,
the "Yorktown-class" template places Hornet (2). Check it with the flight log line
`deck_crew: fire teams: class ... (VehicleClass N ...) gets ...`.

## Open points for the B20.9 flight

1. **`fire_axis`.** Which effect-frame row the cone emitter / axial strip follows (2 = front by default). If the hose strips stand
   upright, set `fire_axis=1`.
2. **Section fire places.** Check that they really sit in the model frame. They come from `effectPlace` of the class's DamageSection, and
   the log shows each fire snapping to a table point. A class whose own posts are not on its model idle points gets no teams (logged).
3. **The spray.** It is white jets and drops plus mist, at most 2 hoses x 2 ships. Check the look on the 3080, and that the stream does
   not show through the superstructure. Stream lengths are 9-12 m from the nozzle.
4. **Data layer.** `fireteam_layer.py stage` must go into the B20.9 data overlay, like `fire_layer.py`. Without it the men still come and
   the log says once that the rows are not loaded. Until then, `tools/checks/kept_effects.py` reports the 2 new kept names as missing in
   effects.lua, the same way fire_fx did before its layer was staged.
5. **`fire_spray_cut`.** It stays 0. Above 0, a sprayed fire burns down faster. That changes the damage model, is flagged in the log, and
   is not for MP.
