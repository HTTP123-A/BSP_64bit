# missionkit: look at a mission, rebuild it, compile it to game files

One JSON file describes a mission (FORMAT.md): units, groups, stages, waves, orders, objectives, texts. The tools draw it, check it, compare it
with the mission as it is, compile it to the files the game loads (`.scn`, `.lua`, `.lan`) and run its logic without the game. Nothing here installs
anything or writes into the game folder.

```
mission as it is --extract--> orig.json --new--> missions/<name>.json (you edit this) --compile--> scratch stage --mock--> win / loss / idle
                                   \--view, diff--/          \--validate                                  \--flights/MISSIONKIT.sh--> in the game
```

Needs: Python 3 with numpy and Pillow, the game data at `BSP_GAME` (default `C:/BSP/BSP_Source/out/game`), a Lua 5.1 (the game's own VM:
`MK_LUA`, default `D:/BSP_work/missionkit/lua/lua_vm64.exe`; without one the mock does not run and C1 says so). All commands from this folder.
On the main PC run them through `bash /d/BSP_work/ops/max/heavy.sh ...`: compile and validate take about a minute each on a quiet PC.

## Build a mission in eight steps

The example is River Plate, a mission made by `tools/newmis` (own scene, own script), which exists only in a data stage, so every command starts
with `--from STAGE` (the stage folder with `overlay/`). For a stock mission leave `--from` out.

```
S=D:/BSP_work/b2011/data_B2011
python -B mk.py --from $S extract newmis/ww2_river_plate                       # 1  missions/orig/newmis__ww2_river_plate.orig.json
python -B mk.py view missions/orig/newmis__ww2_river_plate.orig.json --png     # 2  out/*.html: map, ranges, groups, timeline
python -B mk.py --from $S new newmis/ww2_river_plate ww2_river_plate           # 3  missions/ww2_river_plate.json
#                                                                                4  edit that JSON (next section)
python -B mk.py --from $S validate missions/ww2_river_plate.json               # 5  V1-V7
python -B mk.py --from $S compile missions/ww2_river_plate.json --src $S --out D:/BSP_work/missionkit/rp      # 6  C1-C7
python -B mk.py --from $S mock missions/ww2_river_plate.json --stage D:/BSP_work/missionkit/rp                 # 7  logic, offline
python -B mk.py view missions/orig/newmis__ww2_river_plate.orig.json --compare missions/ww2_river_plate.json   # 8  before / after; `diff` = as text
```

`tests/test_newmis.py` does exactly this, with a real edit: HMS Cumberland joins from the south in a second stage. Read its `edit()`: it is the
shortest complete example of a new unit, a path, a wave, a stage and texts in 5 languages.

### Three ways to start (step 3)

| `new ...` | the mission script | use it when |
|---|---|---|
| (default) adapter | unchanged; stages, waves, orders and texts of the JSON run beside it, it keeps its own objectives, win and loss | newmis missions, stock missions whose objectives are fine |
| `--data-only` | unchanged | only positions, headings, paths or the fleet change |
| `--own-script` | a copy in `lua/<name>.lua` that you rewrite; objectives, win and loss go through the stages | the mission's logic changes (Fiji, `missions/ijn_20_fiji.json`) |

An own script is half the game's text, so git holds a recipe: `mk.py script pack <json>` after each change (`lua/<name>.lua` itself is ignored).

### What to edit (step 4)

- **Units**: `x`, `z`, `hdg` (engine metres, east / north, 0 = north, 90 = east), `hidden: true` for a wave, `removed: true`. A new unit is a copy
  of one of the same class: all its fields + `"copy_of": "<name>"`.
- **Groups**: `leader`, `units`, `path` (the leader sails it, the others keep formation), `spawn: "start" | "wave"`, `follow` another group by an order.
- **Stages**: `start`, `end`, `waves`, `orders`, `texts`. Times count from the stage's start. Give every `when` end a time as a second way out
  (`{"any": [{"when": ...}, {"t": 900}]}`), else a player who does something else waits for ever.
- **Pace, checkpoints, effects** (a large map with quiet phases): `pace` / `quiet` / `checkpoint` on a stage, `effects` at the top level, hooks `save` / `load` / `units` in the
  script. FORMAT.md says what a contact is and what a checkpoint does not put back; `tests/test_pace.py` holds the shortest complete example (mission and script).
- **Texts**: a key in `strings` with `en, ja, zh-TW, th, vi`; Thai with `|` between words. A missing language is an error.
- **unit_select**: one row per class with the real count, `designated` (fixed) or `changeable`. It must equal the player's fleet, waves included.

Rules from the owner (docs/missions/MISSION_REDESIGN.md): few groups that sail together, e.g. 3-4 CV + 6-8 DD + 1-2 CA; an attacking fleet starts
well away from enemy islands and transports wait for their escort (`wait_for`); a plane starts on its way to its target, never beside an island;
the Japanese side must be able to win; defence missions and small fleets stay as they are.

### What the checks mean

| | |
|---|---|
| V1-V7 `validate` | units and names, water under every spawn, conditions that can come true, objectives that can be completed, unit-select = fleet, 5 languages, distances. WARN = look at it; FAIL = fix it |
| C1-C7 `compile` | Lua syntax, every name the script uses exists, stage data complete, texts in all language files, no other change in the scene than yours, land and ranges, fleet rows |
| M1-M5 `mock` | no Lua error, the wanted end exactly once, stages and waves in order, objectives' final states, no group that waits for ever |
| M6 `mock` | missions with pace / checkpoint / effects: the clock against the mock's own list of contacts; every checkpoint loaded by a fresh start that has the saved world and plays on to the wanted end; effects once per count |
| M7 `mock` | the player holds a living unit: never none for more than 2 s of real time while there is one he may take, and with none left the mission ends. In every run, and in three every mission gets (`--scenario hold`): second_loss (also from every checkpoint), units_lost, map_open |
| M8, M9 `mock` | no wave of a stage that is over comes in a quiet stage; no stretch over 240 s of real time with nothing new (a warning; a fault with `mk.mock.idle_max_s`) |

`--plants` (validate, mock) and `--check` (compile) also plant one fault per rule and show that it is caught. The mock has no guns, damage or AI
and says nothing about balance or time to win: that needs a flight.

## In the game

`flights/MISSIONKIT.sh PACKAGE STAGE IJN20` flies `loss`, `win` and a 10-minute `soak` on a Windows test PC (queue rules: D:/BSP_work/ops/TRAIN.md).
In `win` and `loss` the flight tail helps the wanted side: they prove the logic, `soak` is fair play. Linux: `DRY=1` builds the package, the train's
Linux runner flies it, `JUDGE=<engine.log>` gives the same verdict. Offline rehearsal of the tail: `mk.py mock ... --flight DIR`.
A mission without bases (a gun duel) is played fairly in `win` too, as `mk.flight` in the JSON says; `flights/mk_linux.sh STAGE "WW2RPLT WW2RPLS" RUN`
flies missions of the newmis files on the Linux test machine and judges them the same way.

Example of a duel: `missions/ww2_river_plate.json` and `ww2_river_plate_spee.json` (both sides of the River Plate battle), all their offline checks in
`tests/test_river_plate.py STAGE WORKDIR`; `tests/duel_river_plate.py` estimates the gun battle from the stage's tables to choose the first `rules`.

Example of a landing in stages: `missions/ww2_normandy.json` (craft the script brings, columns on roads, a change of role on one key), checks in
`tests/test_normandy.py STAGE WORKDIR [--quick]`, balance estimate in `tests/estimate_normandy.py`. It brings its own bot, `flights/bot_ww2_normandy.lua`: the modes
`careful`, `average`, `careless` of `MISSIONKIT.sh`, `mk_linux.sh` and (as `kit:careful` ..) `tools/bigmap/fly/a40_fly.sh` play the whole mission by orders and by what the Enter key calls (a press from a script reaches no input listener).

Example of a base reduced step by step: `missions/ww2_truk.json` (seven stages; the player chooses the main target with one key and what falls first changes the later stages; a submarine,
fighters, bombers, a battleship and a destroyer in turn; a search by reported bearings, rafts to stop beside), checks in `tests/test_truk.py STAGE WORKDIR [--quick]`, balance estimate in
`tests/estimate_truk.py STAGE` (the flight's bot in four styles with the rough fight of `tests/fight_truk.lua`; `--plan` = its order of targets, `--set rule=value` = another rule for a trial).

## Into the release

`"release": true` in the JSON. The layer `missionkit` (`tools/scale_release_stage/missionkit_layer.py`, code in `mk_stage.py`) compiles every released
mission onto the data stage, writes its rows and briefing texts in `missiontree.lua` and hands the translations to the loc layer. Try it on a copy:
`python -B mk.py stage --stage COPY_OF_A_STAGE`, `--check --plant`, `--revert`.

## Limits

- The land under the paths is checked against the stock height maps. A mission on open sea has none: nothing to check, nothing to draw.
- A wave can only be a unit the unchanged script does not look up itself (C3 says so): add a new unit instead.
- The kit does not create a scene. A mission from nothing starts in `tools/newmis` (`missions.py`), then comes here. Its data there and the JSON here
  are two descriptions: after `new`, unit positions and waves belong in the JSON; a later change in `missions.py` does not reach it by itself. Run
  `extract` again and look at the `diff`.
- newmis missions carry their own menu entry. This kit rewrites objective lines there only when the objectives' texts are JSON strings.
- Quiet phases and checkpoints are proven in the mock only until a flight has shown them: the mock moves ships and compares names, places and hulls, it does not know how the
  engine's PutTo, Kill and AddDamage behave right after a scene is loaded.
- Mission triggers in code (not Lua), cutscene cameras and sounds are not in the JSON.
