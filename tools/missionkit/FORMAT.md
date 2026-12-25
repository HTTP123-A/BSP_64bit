# missionkit mission description — format "missionkit/1" (shared contract of all missionkit parts)

One JSON file per mission: `tools/missionkit/missions/<scene_id_with_underscores>.orig.json` (extracted from the game, never hand-edited)
and `tools/missionkit/missions/<id>.json` (a redesign: same format, hand-edited / generated, input of the compiler).
All distances are ENGINE METRES (x east, z north, heading degrees 0 = +z north, 90 = +x east), as wlib / scn localframe.

```jsonc
{
  "format": "missionkit/1",
  "id": "ijn/ijn_20_fiji",                 // scene path under universe/scenes/missions without .scn
  "title": "Invasion of the Fijis (IJN)",
  "player_party": "Japanese",              // Japanese | Allied
  "kind": "capture",                       // capture | strike | defense | escort | convoy | sortie | free | training (catalogue verdicts)
  "source": {"scn": "universe/scenes/missions/ijn/ijn_20_fiji.scn",
             "nav": "universe/scenes/missions/ijn/ijn_20_fiji.nav",
             "lua": "scripts/missions/ijn/ijn_20_fiji.lua"},
  "map": {"border_x": 30000, "border_y": 30000, "nav_half": 12000,
          "landscapes": [{"name": "jm_11_fi/invasion_of_fiji_islands", "x": 1200, "z": -1500}]},
  "units": [ {                              // every ship / sub / plane / ground unit entity of the scene
      "name": "Ryujo", "side": "Japanese", "class": "Ryujo", "class_id": 0, "type": "MotherShip",   // type = VehicleClass Type
      "kind": "MotherShipGen",            // scn entity kind
      "x": 11500, "z": -8000, "hdg": 270, "hidden": false,
      "group": "SouthEastGrp",            // missionkit group id or null
      "designated": true,                 // part of the player's fixed fleet (unit-select: designated, not swappable)
      "ai_only": true,                    // optional: an own ship (group role convoy) or squadron only the script steers: neither designated nor in the unit select
      "equip": 1,                         // optional, squadrons: Equipments[n] of the class in the scene (without it guns only); the mock drops its bombs
      "upgradeable": false,               // player may swap / upgrade it on the unit-select screen
      "ranges": {"gun": 4588, "radar": 0, "air": 0},   // engine m (gun = new scale range of wlib), 0 = none / unknown
      "removed": false                    // redesign only: unit deleted from the scene
  } ],
  "bases":  [ {"name": "HQ1", "side": "Allied", "type": "CommandBuilding", "x": -4483, "z": 1819, "capturable": true} ],
  "paths":  [ {"name": "CVPath", "points": [[x, z], ...]} ],
  "points": [ {"name": "HarborEntrance", "x": 0, "z": 0} ],
  "groups": [ {
      "id": "KidoButai", "side": "Japanese",
      "role": "carrier_tf",               // carrier_tf | surface | invasion | escort | patrol | reinforcement | static | convoy
      "leader": "Hakuryu", "units": ["Hakuryu", "..."],
      "stage": 1,                          // stage it belongs to (null = whole mission)
      "spawn": "start",                    // start | wave (spawned later, see stages[].waves)
      "path": "CVPath",                    // path the leader sails on (or null)
      "lua_table": "Mission.HiddenCV"      // Lua table that holds it in the original script (extract only)
  } ],
  "objectives": [ {"level": "primary", "n": 1, "id": "AK", "text": "Protect your transports!",
                   "kind": "protect", "targets": ["SB1", "..."], "stage": 1} ],
  "stages": [ {
      "n": 1, "title": "mk_ijn20_s1_title",          // string key (see strings)
      "start": {"t": 0},                              // {"t": s} | {"after": n} | {"when": "<lua expression on Mission.*>"}
      "end":   {"when": "<lua expression>"},
      "objectives": ["primary/1"],                     // level/n refs into objectives
      "waves": [ {"group": "EssexGang", "side": "Allied", "at": {"t": 600} | {"when": "..."},
                  "how": "GenerateObject", "text": "mk_ijn20_w1"} ]
  } ],
  "timeline": [ {"t": 0, "event": "INTRO dialog", "trigger": "luaIn", "src": "lua:1111"} ],   // t in s, null when trigger-based
  "strings": { "mk_ijn20_s1_title": {"en": "...", "ja": "...", "zh-TW": "...", "th": "...", "vi": "..."} },
  "notes": ["free text"]
}
```

Compiler block `"mk"` (redesign files only; `mk.py new` writes it):

```jsonc
"mk": {
  "script": "lua/ijn_20_fiji.lua",         // own version of the mission script (kept in git as a recipe, see mk_script.py); null = the source script unchanged
  "runtime": "runtime/mk_stages.lua",      // null = data only: positions, paths, fleet
  "adapter": {"think": "luaPlate_think", "ready": "Mission.Started"},   // with script null: stages, waves, orders and texts run beside the unchanged
                                           // script; it keeps its own objectives, win and loss. ready = when stage 1 may start (Lua expression)
  "key_prefix": "mk_ijn20_", "log_id": "ijn_20_fiji", "think": "lua_Think", "tick": "luaCheckObjectives",
  "hooks": {"setup": "fn(unit, side, group)", "wave": "fn(group, units)", "enemies": "fn(side)", "say": "fn(key)", "status": "fn()",   // all optional
            "next_unit": "fn(lost)"},   // the unit the player goes on with when his own is lost (the engine gives him none); the runtime gives it the role and selects it. A mission
                                        // without it does that itself: simulator check M7
  "mock": {"want": {"idle": "lost"}, "skip": ["loss_fleet"], "capture_from": 1200}   // offline run: other wanted ends, scenarios without a meaning here
           // "plants": {"win": "<own scenario>", "<plant>": "<own scenario>"}: where the plants are tried when the ready-made scenario does not end as wanted without a plant;
           //   "<plant>": false: nothing in this mission can show it (hits_ignored where no rule reads a hull)
           // "landing": {"range", "hit", "gun_range", "guns": "<Lua pattern of the fort names>", "sand", "harm": {"<class type>": hull per min}}: landing craft, columns on a
           //   ring road, SpawnNew; a scenario then takes "bot": seconds a player needs (tests/mock_engine.lua, LAND.bot, lists the fields)
           // "random": "damage" = the random runs hit instead of sinking at one blow (a duel of a few ships);
           // "scenarios": {"win_port": {"want": "won", "hits": [{"unit", "from": s, "per_min": 0.1, "floor": 0.5}], "go": [{"unit", "at": s, "to": name | [x, z], "stop": m}]}}
           //   "sink": [30, 300] = seconds at which the unit the player holds is lost
           //   own scenarios: hull lost per minute from second `from` down to `floor` (0 = sunk), and courses; for rules that read the hull
  "flight": {"stand": 4500, "retire": 0.25, "prio": ["Exeter"], "prio_until": "ExeterOut", "go": {"stage": 3, "to": "OpenSea"}}   // optional: how the
           // flight tail plays a mission without bases (flights/mk_tail.lua): distance, hull at which a ship leaves, first target until Mission.<field>, the way out
},
"rules": {"fields": {"SpeeHp": "text for the reader"}, "break_off_hull": 0.65, "spee_band": [5500, 8000]},   // optional: every entry but "fields" goes into the
           // script as MK.rules.<name>; C3 fails when the script reads one that is not here, or never reads one that is
"release": true,                            // mk_stage.py (layer missionkit) puts this mission into the release data; mk_compile.py writes LoadMessageMap("mkdlg", N) into its script, N = its place among the released ones (never by hand)
"briefing": {"hiddenHints": [{"en": "...", ...}], "hints": [...]}   // optional; the objective lines come from "objectives"
```

An order is given once, when its stage starts: a group that comes as a wave of that stage or a later one is not there yet and needs its own `path` and `mode` (V3 `order_before_wave`).
Stage orders and waves beyond the example above: `orders: [{"group", "path", "mode": "circle"|"simple"} | {"group", "follow", "offset": [dx, dz]} |
{"group", "path", "wait_for": escort group, "margin": m, "max_hold": 900, "text"}]`; waves take `difficulty: [1, 2]`, `min_enemy_dist`, `max_delay`, `on_spawn`;
a wave still comes at its time when its stage ended earlier, unless the stage has `"call_off": true`: then its waves that have not come when it ends stay away (log
`wave <g> skipped (stage over)`, also after a load), but for a wave with `"after_end": true`. A battle before a quiet stage needs one or the other: simulator check M8;
conditions `{"t"}`, `{"after", "delay"}`, `{"when"}`, `{"any": []}`, `{"all": []}` (runtime/mk_stages.lua, head comment).

### Pace, checkpoints, effects (all optional; a mission without them compiles to the same data as before)

```jsonc
"stages": [ { "n": 2, "pace": "quiet",                                   // "battle" | "quiet"
              "quiet": {"factor": 4, "contact_range": 9000, "calm_s": 15, "safety": 2500},   // factor 1.5-8; safety optional (2500 m), scout_range optional
              "end": {"any": [{"when": "Mission.SubSunk"}, {"t": 900}]},  // a quiet stage must also end by time
              "checkpoint": 1 } ],                                        // saved when this stage starts; numbers ascend over the stages
"effects": [ {"id": "aa",   "what": "text for the reader", "count_dead": ["Fort1", "Fort2"], "apply": "luaOkinEffectAA"},   // each time the count grows
             {"id": "fuel", "what": "...", "when_dead": ["Depot1", "Depot2"], "apply": "luaOkinEffectFuel"} ],              // once, when all are dead
"mk": {"hooks": {"units": "fn(group, names)", "save": "fn()", "load": "fn(data, stage)", "busy": "fn(stage)"},
       "mock": {"recon": {"ship": 10000, "plane": 12000, "sub": 1500},    // mock only: from how far a unit is on the recon list
                "idle_max_s": 240}}                                       // mock only: more seconds of real time without a stage, wave, contact, text or objective are a fault (M9)
```

**Pace.** While every running stage is quiet and nothing is in contact, the runtime calls the engine's `SetTimeCompression(factor)`. A contact sets it back to 1; after
`calm_s` seconds without one (also at the start of the stage, so that its texts can be read) it is on again. About every half second of real time it looks for, in this order:

| contact | what it is | log kind |
|---|---|---|
| hit | a ship or submarine of the player's side has less hull than at the last look, or is gone. A ship that burns or floods keeps the clock at x1 | `hit` |
| seen | a living enemy ship, submarine or plane on the side's own recon list (`recon[side].enemy`) within `contact_range` of a ship, submarine or plane of the player's side. Forts, buildings and vehicles are no contact. With `scout_range` a plane or submarine of the player's side counts only that near: a scout that finds the enemy fleet far from the ships does not slow the clock | `ship` `sub` `plane` |
| near | an enemy ship or plane within `safety` of one, seen or not | `ship` `plane` |
| busy | none of these, but the hook `busy(stage)` answers true: the player has work the runtime cannot see (guns on land to shell, men to take aboard) | `busy` (unit `mission`) |

*An enemy submarine that is not on the recon list never counts, however near she is*: a clock that slows down would tell the player that she is there. The price: her first
torpedo runs at the faster clock, so the player has factor times less time to turn away; the hit then sets x1. Choose a small factor for a submarine search.
The look comes with `MK_Tick`: call it at least every `factor` seconds (slower than 2 x factor + 1 s is an error line). Without the native: one line `timecomp none`, x1.

**Checkpoints** need an own script (no adapter) and the hooks `save` and `load`. `MK_Start()` looks for a saved one, puts the world back and goes on in its stage; it returns
the stage number then, else nil. `MK_HasCheckpoint()` tells the number before that (skip the intro). `MK_Time()` is the mission clock, which goes on across a load.
Do not call the game's checkpoint functions yourself. `save` returns plain values (numbers, strings, booleans, tables of them; a unit = its name).

| put back by | what |
|---|---|
| the game (`luaLoadCheckpoint`) | states of the objectives, power-ups, hints, plane stocks of airfields and carriers, `Mission.MissionPhase`; side and death of airfields, forts, shipyards, vehicles |
| the runtime | mission clock, stages, waves, texts already said, objectives with their markers, last orders, effects; ships and submarines: place, heading, hull, torpedoes, depth, formation; ships that were dead are removed; buildings: hull, side |
| the script (`load`) | everything it keeps in `Mission.*`; kill listeners (add them after `MK_Start`) |
| **nobody** | planes in the air (back in the stock; a plane wave that still lived starts again at its place in the scene), fires, floods, broken guns and engines, ammunition other than torpedoes, wrecks, targets and courses the player gave, speed, ships made by the script (`SpawnNew`, shipyards) |

A unit's name must be unique, also among the forts that belong to a landscape: the game compares names, and of two forts with one name a dead one comes back. A wave the load
made again calls the hooks as at its start, `wave(group, units, true)` and `on_spawn(units, group, true)`: do not count it twice. A save of a mission with other groups, stages, waves,
orders or effects is left alone (`checkpoint n ignored`).

**Effects.** `apply(id, dead, total)` returns a short text for the log. It must set the strength from dead / total, not take a step off what is there: after a load it is called
once with the restored count. A target counts when it is dead, or when it was not the player's and is now (a base that was taken). `units(group, names)` lets an effect
make a wave smaller: it returns the names that come (`{}` = the wave is called off).

Log lines, `t` = mission clock in s: `MK <id> pace <battle|quiet> stage <n> t <s>`, `timecomp x<f> on calm`, `timecomp x1 off <contact|stage|end|engine>`, `timecomp none`,
`contact <unit> <kind> <m>`, `checkpoint <n> saved|loaded stage <s>`, `effect <id> <dead>/<total> <answer>`, after a load `restored ...` and `not restored <unit>`.

Rules: names are scene entity names (unique). Redesign files may only (a) move / re-head / hide / unhide / remove existing units,
(b) add paths and points, (c) regroup, (d) add stages, waves, objectives, strings. New unit entities = copies of an existing entity
of the same class (`"copy_of": "<name>"`) so the compiler can clone the scene block.
