# AI (Captains, Formations, Commands, Planner, Tasks)

## What it does

The AI subsystem runs the computer's side of a battle from top-level strategy down to individual rudders, throttles, and aircraft maneuvers. In skirmish modes (Island Capture, Duel, Escort, Siege, and Competitive), a party commander periodically reviews the map, groups nearby friendly units under a strongest leader, picks targets, buys reinforcements, triggers party powerups, and assigns each group a high-level command such as moving, patrolling, defending, retreating, or attacking while holding block or wedge formations.

Below group commands, unit-level brains carry out orders every tick. Ship captains navigate around forbidden zones and neighbouring ships, choose courses in a 60-heading gun-fight ring, handle amphibious landings and submarine torpedo passes, and translate desired headings into rudder and throttle helm levers. Aircraft squadrons filter and pick targets via their order director, while pilot task routines execute takeoffs, movement, dogfights, dive-bombing, and torpedo runs.

## Main files and classes

The clean C++ AI sources live under `src/x64/clean/own/` (with the corresponding game build modules mirrored under `src/game/ai/` and wired by `src/game/modules.json` and `config/replace.ini`).

| Path | Role |
| --- | --- |
| `src/x64/clean/own/ai/ai_objects.h`, `units.h`, `ai_calls.h`, `switches.tsv` | Shared game-memory structs (`Group`, `Command`, `Planner`, `PartyBrain`, `CommanderTuning`, `ScoreList`, `UnitValue`, `PowerupClass`), game call wrappers, and switch notes (`ai_rules`, `ai_ships`, `ai_ship_drive`, `ai_targets`). |
| `src/x64/clean/own/ai/party_brain.cpp` | Per-party scheduler (`PartyBrain`, `PartyMood`, `updateParties`, `constructBrain`, `wantsToThink`) choosing which planner slots run for each game mode every 3-5 s or immediately on news. |
| `src/x64/clean/own/ai/planners.cpp`, `planners.h` | Planner lifecycle and group ownership (`Planner`, `CapturePlanner`, `PlannerSlot` for Defend/Attack/Sell/Capture/Duel/Escort/Siege/Competitive, `newPlanner`, `claimGroup`, `releaseGroup`). |
| `src/x64/clean/own/ai/group.cpp`, `group.h`, `group_orders.cpp`, `score_list.cpp` | Unit grouping, merging/splitting, leader selection (`Group`, `addMember`, `removeMember`, `mergeGroups`, `setCommand`), and target score history (`ScoreList`, `ScoreEntry`). |
| `src/x64/clean/own/ai/commands.cpp`, `commands.h`, `command_ticks.cpp` | Group order objects (`MoveCommand`, `CautiousMoveCommand`, `AttackCommand`, `CautiousAttackCommand`, `Route`) and periodic command ticks (`tickMoveTo`, `tickRegroupingMove`, `tickMoveToAttack`, `tickDefendPosition`, `tickPatrolTo`, `tickRetreat`). |
| `src/x64/clean/own/ai/formation.cpp` | Keeping group members together, releasing stragglers, placing ships in block or wedge formations, and routing around danger (`followLeader`, `standInBlock`, `standInWedge`, `releaseStragglers`, `runRoute`). |
| `src/x64/clean/own/ai/judgement.cpp`, `judgement.h`, `unit_values.cpp`, `unit_values.h`, `spawn_choice.cpp`, `powerup_choice.cpp` | Unit value weighting from `HighLvlAIGlobals.lua`, danger estimation, unit purchase selection, and party powerup triggers (`considerPowerups`). |
| `src/x64/clean/own/ai/captain_moves.cpp`, `captain_attacks.cpp`, `captain_landing.cpp`, `submarine_attack.cpp` | Ship captain states (`ShipBrain`, `CaptainState`): cruising, following, stopping, ramming/depth charges, beach landings (`enterLand`, `stepLand`), and submarine attack passes (`preparePeriscope`, `stepApproach`). |
| `src/x64/clean/own/ai/gun_ring.cpp`, `gun_ring.h`, `captain_gun_fight.cpp` | 60-slot heading evaluation for gun fights (`GunRing`, `RingSlot`, `GunFightState`, `scoreGuns`, `scoreDistance`, `scoreThreats`, `scoreCourse`, `roomAhead`, `turnTo`). |
| `src/x64/clean/own/ai/path_nodes.cpp`, `ship_neighbours.cpp`, `ship_steering.cpp`, `ship_navigation.h` | Waypoint forks around forbidden zones (`PathPlan`, `PathNode`), neighbour passing circles (`Neighbour`, `passingPoint`), and 65-step throttle pricing (`Navigation`, `ThrottlePrices`, `chooseThrottle`). |
| `src/x64/clean/own/ai/ship_drive.cpp` | Final per-tick ship helm step (`drive` at `0x9F3F80`, switch `ai_ship_drive`): maps wanted heading, `DriveSector` blockages, crowding, and `DriveRules` onto rudder and throttle levers. |
| `src/x64/clean/own/ai/squadron_targets.cpp`, `director.h` | Unit order director helpers (`Director`, `addOrder`, `endOrder`) and autonomous squadron target filtering/selection (`SquadronTargets`, `Filter`, `GuardFilter`, `Picker`, `chooseTarget`, `isAllowed`). |
| `src/x64/clean/own/ai_planner.cpp` | Adapter registering 96 ported planner functions (`aiplanner` switch, `x64_keep_ai_planner`) from `src/game/ai/ai/planner/ports_ai.h` and `ai_hook_table.inc`. |
| `src/x64/clean/own/ai_tasks.cpp` | Adapter registering 40 ported pilot task functions (`a3tasks` switch: divebomb, torpedo, dogfight, takeoff, moveto, states, attack) and two coordinator passes (`a4s2`: `compose_a2e720`, `party_think_a181a0`). |
| `src/x64/clean/own/generated_ai/` | 214 generator-produced C++ files (`auto_ai` switch), covering AI support routines such as `BotStateRegistry_ReadCurrent`, avoid-zone geometry, and HUD formation updates. |
| `src/x64/clean/own/lanec_ai/` | 32 lane-C generated C++ files (`lanec_ai` switch, off by default in `switches.tsv`; individual functions enabled by address). |

## Data flow

```mermaid
flowchart TD
    PB["party_brain.cpp (PartyBrain)"] --> PL["planners.cpp & ai_planner.cpp (Planner)"]
    JUD["judgement.cpp, unit_values.cpp, spawn_choice.cpp, powerup_choice.cpp"] --> PL
    PL --> GRP["group.cpp & group_orders.cpp (Group)"]
    GRP --> CMD["commands.cpp & command_ticks.cpp (Command)"]
    CMD --> FORM["formation.cpp (Block / Wedge / Route)"]
    CMD --> DIR["director.h (Director orders)"]
    DIR --> SQ["squadron_targets.cpp & ai_tasks.cpp (a3tasks)"]
    DIR --> CAP["captain_moves.cpp, captain_attacks.cpp, submarine_attack.cpp, captain_landing.cpp"]
    CAP --> RING["gun_ring.cpp & captain_gun_fight.cpp (GunRing)"]
    CAP --> NAV["path_nodes.cpp, ship_neighbours.cpp, ship_steering.cpp (Navigation)"]
    RING --> NAV
    NAV --> DRV["ship_drive.cpp (drive -> HelmOrder)"]
```

## How it is tested

- **AI oracle and made-up battle suites (`src/x64/clean/tests/ai_linux.py`, `src/x64/clean/tests/ai/`)**: builds `own/ai/*.cpp` with `tests/ai/linux.mk` and compares outputs against the translated original binary across scripted battle groups (`ai_test.cpp`, `captain_test.cpp`, `drive_test.cpp`, `ring_test.cpp`, `ship_test.cpp`, `submarine_test.cpp`, `targets_test.cpp`, `value_test.cpp`) via `stage`, plus randomized state runs via `test` (`--tol 1e-5`).
- **Pre-flight fault sim (`tools/faultsim/`)**: `tools/faultsim/gate/gate.py` enforces ABI/struct layout checks (`abi/abi_check.py --strict`), call-convention checks against `bsp_hybrid.exe` (`abi/conv_check.py`), guarded-heap sweeps across enabled rows, and replay of real captured flight calls ingested from `guest64.log` and `cap_*.bin` (`tools/faultsim/faultsim.py ingest` / `repro`).
- **Linux simulation host (`src/x64/clean/linux/`)**: `linux_sim.sh gate` (and `nightly`) compiles `bsp_linux_sim.cpp` with `own/ai/{ship_drive,ship_steering,ship_neighbours,path_nodes}.cpp` and real Lua datatables (`vehicleclasses.lua`, `shipglobals.lua`), running multi-tick `captain` routes (1,200 ticks in `gate`, 2,400 in `nightly`) and whole-step `snapframe` checks against the translated game.
- **Short flights on a real PC (`tools/_retired/old_build_20261219/run.py`, `tools/_retired/old_build_20261219/gate.py`)**: `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60` runs a single 60 s headless mission; `python -B tools/_retired/old_build_20261219/gate.py` runs five missions (`IJN01`, `IJN15`, `IJN30`, `USN15`, `USN20`) for 60 s and 300 s at 2x speed, requiring exit code 0 and no `STOP:` line.

## Notes / gotchas

- **Porting status (`docs/TRANSLATED.md`)**: AI is 30% replaced (1,411 functions / 113,978 instructions still translated). Major functions still translated include `Ai_LoadHighLevelGlobals`, `PilotBot_AvoidTerrain`, `BotStateFollow_SteerGeometry`, and `ShipAi_ControlsStep`.
- **Campaign flights do not exercise skirmish planners (`src/x64/STATE_AI.txt`, `src/x64/clean/own/ai/switches.tsv`)**: recorded campaign missions (`USN15`, `IJN11`, `IJN01`) made no calls into `ai_rules`; skirmish modes (Island Capture, Siege, etc.) are needed to test planners in-game.
- **Switches and per-address overrides (`config/replace.ini`, `src/x64/clean/own/lanec_ai/switches.tsv`)**: `ai_rules`, `ai_ships`, `ai_ship_drive`, `ai_targets`, `aiplanner`, `a3tasks`, and `a4s2` are on in `config/replace.ini` with specific addresses disabled individually (including `009E9BC0`, `009F7010`, `009F7480`, and several `ai_rules` addresses). `ai_ship_drive` replaces the older `shipdrive=0` module, and `lanec_ai` remains off by default.
- **Intentional safety fixes (`docs/BEHAVIOUR_CHANGES.md`, `src/x64/clean/changes/ai_*.tsv`)**: clean AI avoids several crashes and hangs present in the original executable, such as wrapping headings near north in `turnTo`, clamping `ScoreList` to 128 entries and block formations past 24 ships, skipping empty member/sighting slots, and avoiding divide-by-zero when a ship sits on its target.
- **Address and constant rules (`src/x64/clean/own/CONVENTIONS.md`)**: game addresses are defined only in `src/game/exe/exe.tsv` (generated to `own/exe/addresses.h`), struct layouts are verified with `AT(...)`, and `tools/build/exe_names.py check` blocks new raw hex constants.
