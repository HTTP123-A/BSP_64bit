# Missiles and Guided Weapons

## What it does

This subsystem handles everything that steers itself after leaving a ship, submarine, or aircraft: anti-ship and surface-to-air missiles, ship- and air-launched torpedoes, homing and unguided aircraft rockets, and the launchers and racks that carry and release them. For players, it adds dedicated Anti-Ship (group 6, key `5`) and SAM (group 7, key `6`) weapon groups alongside stock gun and torpedo groups, supports cycling missile types (`G` or repeating the group key) and crosshair target selection (`X`), and tracks active missile shots for HUD/map icons, air-defence targeting, and Lua scripts.

Under the hood, guided `Missile` shots reuse the engine's `Rocket` entity (`ShotKind` 20) instead of spawning fake kamikaze aircraft, running the C++ port of `smartweapons.lua` guidance right after each rocket air step. Torpedoes combine AI tube fire-control (lead calculation, firing sectors, friendly-fire clearance, and submarine depth limits) with in-water steering, wave/depth holding, and acoustic homing against submarines. All clean C++ for this subsystem lives under `src/x64/clean/own/weapons/` plus shared guidance headers in `src/shared/`; `src/x64/clean/own/scene/` has no missile/torpedo code, and `src/x64/clean/own/units/land.cpp` only calls the game's torpedo damage roll helper.

## Main files and classes

| Path | Role |
|---|---|
| `src/x64/clean/own/weapons/missile_kind.h` | Defines `kMissileShot` (`20`), `"MISSILE"` name, `RocketClass` extension (`kVehicleAt`, `kVehicleFields`), and `missileCrewOf()` mapping launcher `Function` to `Crew`. |
| `src/x64/clean/own/weapons/missiles/missile_flight.h`, `.cpp` | `missile_flight` module: tracks up to `kMissilesInFlight` (`128`) `InFlight` shots, bridges `RocketBody` + `A51` Lua 5.1 adapter in `launched()` / `afterAirStep()`, and exposes `missilesInFlight()`, `luaMissilesInFlight()`, `luaShotPosition()`, `luaShotKill()`. |
| `src/x64/clean/own/weapons/missiles/missile_host.h` | Template `ShotHost<A, Body>`, `Launch`, `launchTick()`, and `stepShot()`: connects `msl::MissileTick` and the `SmartShots` Lua table to a `RocketBody`. |
| `src/x64/clean/own/weapons/missiles/rocket_step.cpp` | `missile_rocket_step` module: `Rocket_AirStep()` (motor burn, aircraft-rocket lead homing, proximity fuze against planes) followed by `weapons::missile::afterAirStep()`. |
| `src/shared/msl_core.h`, `msl_step.h`, `msl_sam.h`, `msl_aam.h`, `msl_torp.h` | Shared C++ guidance laws (`GuideCfg`, `GuideState`, `MissileTick`, `SamProfile`/`SamAirburst`, `AamStepBody`, `TorpKind`/`TorpLeadTime`) transliterated from `smartweapons.lua`. |
| `src/x64/clean/own/weapons/parts/weapon_group_ids.h`, `weapon_groups.h`, `weapon_groups.cpp` | `weapon_groups` module: table-driven groups 0-7 (`WeaponGroup`, `kGroups`, `Screen`), missile vehicle lists (`kAntiShipMissiles`, `kSamMissiles`, `kAirMissiles`), `cycleType()`, `applyMissileAim()`, `missileAccepts()`, `samTarget()`, and `missileHudText()`. |
| `src/x64/clean/own/weapons/parts/target_pick.h` | Key `X` target selection (`pickUnderCrosshair()`, `OrderRecord`) feeding the unit's `WeaponDirector` fire target used by crews and missile groups. |
| `src/x64/clean/own/weapons/gun.h`, `gun_fire.h` (`weapon_cpp.cpp`) | `weapon_cpp` module: launcher crew lookup (`crewFor()`, `missileCrewFor()`), `torpedoDepth()`, `fire()`, `spawnShot()`, `createShot()` (calls `weapons::missile::launched()`), and `readShotOrder()`. |
| `src/x64/clean/own/weapons/torpedo_crew.h`, `.inc` (`weapon_cpp.cpp`) | AI torpedo fire control (`step()`, `findCourse()`, `runOf()`, `isWaterFree()`, `aimAndLaunch()`, `launchAlong()`). |
| `src/x64/clean/own/weapons/bombs.h`, `.inc` (`weapon_cpp.cpp`) | Per-step ordnance motion: `bombStep()`, `torpedoStep()`, `steer()`, `searchTarget()` (submarine homing), `holdDepth()`, and `swim()`. |
| `src/x64/clean/own/weapons/racks/launch.cpp` | `weapon_launch` module: `loadClass()` / `kShotKinds` (loads `"Missile"` with `readVehicle()` and `showAsMissile()`), `makeTorpedo()`, `makeFlyingBomb()`, `stepFlyingBomb()`, and `createSquadron()`. |
| `src/x64/clean/own/weapons/racks/racks.cpp` | `weapon_racks` module: under-wing racks and ship rails (`init()`, `stepRack()`, `reloadRack()`, `fireIfReady()`, `rackHandlesMessage()`). |
| `src/x64/clean/own/weapons/shots/flight.cpp` | `weapon_flight` module: `deriveRange()`, `deriveTorpedoRange()`, `secondsToRange()`, `setHomingTarget()`, `startMotor()`, `settleTorpedo()`, `placeTorpedo()`, and `showTrails()`. |
| `src/x64/clean/own/weapons/shots/plane_weapons.cpp` | `weapon_planes` module: aircraft rocket/torpedo queries (`carriesDroppedRockets()`, `rocketsLeft()`, `rocketToAim()`, `dropBeforeIgnition()`, `rocketDistanceIndex()`, `leastTorpedoValue()`). |
| `src/x64/clean/own/weapons/shots/impact.cpp` | `weapon_impact` module: `finish()`, `explode()`, soldiers hit on a beach. The step with water entry and exit (84BF00) is `generated_weapons/xweapons84bf00y_01.cpp`. |
| `src/x64/clean/own/weapons/parts/kinds.cpp`, `shot_values.cpp`, `guns/unit_guns.cpp` | Kind checks (`rocketClassIs()`, `rocketIs()`, `torpedoIs()`), `shotKindName()`/`shotKindNamed()`, `rocketLeaves()`, `torpedoReach()`, and ship tube/stock helpers (`allTorpedoTubes()`, `readyTorpedoTubes()`, `setTorpedoStock()`, `torpedoHitsToSink()`). |

## Data flow

```mermaid
flowchart TD
    Input["Player keys 5/6/G/X and HUD (parts/weapon_groups.cpp, target_pick.h)"]
    TorpCrew["AI torpedo fire control (torpedo_crew.h / weapon_cpp)"]
    GunFire["Launcher fire and spread (gun.h, gun_fire.h / weapon_cpp)"]
    Launch["Shot class load and spawn (racks/launch.cpp, racks/racks.cpp)"]
    RocketStep["Rocket motor, homing and fuze (missiles/rocket_step.cpp)"]
    MslFlight["In-flight missile list and bridge (missiles/missile_flight.cpp, missile_host.h)"]
    MslLaw["Shared guidance laws (src/shared/msl_step.h, msl_core.h)"]
    LuaWorld["Lua SmartMissile and SmartShots tables"]
    TorpStep["Torpedo steering, depth and thrust (bombs.h, shots/flight.cpp)"]
    Impact["Hit sweep, water transition and blast (shots/impact.cpp)"]

    Input --> GunFire
    TorpCrew --> GunFire
    GunFire --> Launch
    GunFire -->|"kMissileShot: launched()"| MslFlight
    Launch -->|"Rocket / Missile"| RocketStep
    Launch -->|"Torpedo"| TorpStep
    RocketStep -->|"afterAirStep()"| MslFlight
    MslFlight <--> MslLaw
    MslFlight <--> LuaWorld
    RocketStep --> Impact
    MslFlight -->|"fuze / ShotKill"| Impact
    TorpStep --> Impact
```

## How it is tested

- **Fault simulation (`tools/faultsim/`)**: `tools/faultsim/gate/gate.py` runs ABI and calling-convention checks (`abi/abi_check.py`, `abi/conv_check.py`), builds a guarded-heap judge (`judge/build_judge.sh`, `judge/cov_build.sh`), sweeps active replacement rows, and replays captured calls. `tools/faultsim/faultsim.py` ingests `guest64.log` and `cap_*.bin` captures (`src/x64/clean/capture_calls.cpp`) to reproduce `STOP` or guest faults against the translated exe.
- **Linux host (`src/x64/clean/linux/`)**: `src/x64/clean/linux/linux_sim.sh` compiles the same clean C++ files (including `own/weapon_cpp.cpp` and `own/weapons/shots/flight.cpp`) with `bsp_linux_sim.cpp` and runs `ships`, `captain`, `gunnery`, `integrate`, `lead`, `snap`, and `snapframe` against the translated exe, plus `msl_step` comparing `smartweapons.lua` against `src/shared/msl_*.h` for missiles, SAMs, AAMs, and torpedoes.
- **Subsystem offline tests (`tools/msl_groups/`, `src/x64/clean/tests/`)**: `tools/msl_groups/msl_step_gate.sh` checks `src/shared/msl_*.h` parity with `vendor/bsp_src/src/shared/` and runs `tools/msl_groups/shot_test.cpp` (comparing `weapons::missile::stepShot()` against `smartweapons.lua` over 40 cases). `src/x64/clean/tests/weapon_groups/run.py` builds `weapon_groups_test.cpp` against asset tables and `bsp_hybrid.exe` strings. `src/x64/clean/tests/writer/` contains offline tests listed in `weapons/README.md`: `guns_test`, `shots_test`, `impact_test`, `racks_test`, `sight_test`, `director_test`, and `messages_test`.
- **Short flights on a real PC (`tools/_retired/old_build_20261219/run.py`, `tools/_retired/old_build_20261219/gate.py`)**: `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60` runs a headless mission from `out/bin`; `python -B tools/_retired/old_build_20261219/gate.py` runs five missions (`IJN01`, `IJN15`, `IJN30`, `USN15`, `USN20`) for 60 s and 300 s each, checking clean exit and no `STOP` lines.

## Notes / gotchas

- **Ground in the way (`src/shared/msl_terrain.h`, 25.12)**: every ship missile goes OVER land, none goes round. Anti-ship and land attack: `TerrainAhead` (pop-up up to 35 deg). SAM: `SamSteer` (the least slope that clears all ground up to the aim point, up to 75 deg, steeper = straight up), then onto the aircraft. Before the launch `gun.h` `missileClearsGround` asks `LaunchClears` (anti-ship) or `SamWay` (SAM: the way over the hill against its reach), for crews and for the player's shot (`Refusal::LandInTheWay`). The Lua hosts of msl_sam.h have no ground (`HasSamGround`), so the parity test is unchanged. Not gated: the SmartAuto salvos of the Lua side.

- **What a ship missile is fired at (`missiles/target_rule.h`, 25.12)**: one table for every place a target enters. SAMs (973, 997, 998): planes, squadrons and incoming missiles, never a ship. Anti-ship (970, 980, 981, 983): ships and surfaced submarines. Land attack (972 and the plane-released 1000, 1001, 1013-1015): ships and land. Callers: `gun.h` `crewAcceptsTarget`, `gun_fire.h` `missileTargetOf` / `shipHolds` / `playersShotRefused`, `parts/weapon_groups.h` `playersAim`, `missile_host.h` `samLaunchTick` (by the class's Lua `Type`: `luaStandardGetPlane` returns whatever is not a squadron as if it were a plane). A player's shot that may not go is not fired: `rule::tellPlayer` leaves the reason, `missile_flight.cpp` `sayRefusal` shows it on the Lua thread.
- **The arm launcher (`missiles/rail_arm.h`, `rail_arm_nodes.h`, 25.12)**: a device whose name begins with "Mk 13 GMLS", and every missile launcher standing on the same spot (the Perry's Harpoon), fires in two steps. `gun_fire.h` `fire`, behind every gate, gives `rail_arms::takes` the shot: it becomes an order (one per launcher). `gun.h` `step` (the fixed step; `turret.h` `step` runs in every picture) calls `rail_arms::drive`: the arm trains to the target (astern no further than 145 deg, lifted 70), and when it is within 1 deg the gun that ordered fires in its own step, along the rail and from the place of the missile drawn on it. Then the arm stands up and the next missile rises: SM-1 every 10 s, Harpoon every 22 s (`Gun::barrelPause` = `secondsToReady`, so crews, a waiting press and the HUD need no rule of their own). The target gone or a gate shut meanwhile: the order is dropped, the missile stays. Choosing weapon 5 / 6 already changes the missile on the rail. Model: nodes `rail_msl_v<vehicle class>` below the pitch node; without them the arm works and nothing is hidden. Log: `MSL arm s<id>: yaw pitch` = the rail as drawn at the shot. Test: `tests/rail_arm`.
- **Which target the player's missile takes (`parts/weapon_groups.h` `playersAim`, 25.12)**: (1) the one he chose, while it lives; a kind the missile cannot hit is refused, never swapped (a SAM still takes the aircraft he points at); (2) none chosen or gone before the launch: the enemy under the crosshair; (3) nothing there: an anti-ship missile is not fired, a SAM takes the ship's own pick (air only). "Chosen" = `director/state/settings.h` `TargetRule::isPrimary`: the ship's automatic search writes the same fireTarget. In flight the target never changes; when it is gone the policy of `src/shared/msl_policy.h` holds (Harpoon climbs and bursts, datalink missiles are given another). The steered ship's crew launches no anti-ship missile, its SmartAuto salvos wait (`missiles/player_shot.h` `keepsAntiShip`). The key T searches wider when the game's pick has no enemy (`parts/target_pick.h` `nearCrosshair`).
- **Whose the missiles are (`missiles/player_shot.h` `MissilesSelected`, 25.12)**: while group 6 / 7 is chosen, the player's only (`gun_fire.h` `fire` is the one gate: crews and Lua salvos pass it). Written every frame by `weapon_groups.cpp` `holdMissiles`, given back by `release()`, and valid only while the player object is the same. Another weapon chosen: the crew fires SAMs, `leavesOneBack` keeps one loaded cell on ships with several. A press while loading waits `kPressKept` = 2 s; `secondsToReady` gives the HUD line its seconds.

- **Ownership and address conventions**: `src/x64/clean/own/weapons/README.md` marks `parts/weapon_groups.cpp` as owned by the `msl_groups` lane. All game addresses in `weapons/` must come from `src/game/exe/exe.tsv` via `own/exe/addresses.h`; `python -B tools/build/exe_names.py check` enforces the no-raw-numbers ratchet (`src/x64/clean/own/CONVENTIONS.md`).
- **Network and capacity limits**: Gun-aim message `0x79` allocates 3 bits for the weapon group (`kMaxWeaponGroups = 8`), and role-transfer message `0x4B` uses all 9 role bits, so groups 6 (`AntiShip`) and 7 (`Sam`) have `roleBits = 0` and stay local in multiplayer (`parts/weapon_group_ids.h`, `shared/limits.h`). `kMissilesInFlight` is `128`; additional launches fly unguided and log `"MSL shots full"`.
- **Unfinished missile-shot paths**: `missiles/missile_host.h` and `missile_flight.cpp` note that shots not announced by `gun_fire.h` `createShot()` (plane racks, peer shots) fly as plain rockets, and fire-control channels, submarine launches, booster flame overrides, and target re-acquisition (`FindTarget` returns `0`) are not yet wired into `ShotHost`.
- **Active switches**: `config/replace.ini` and `src/x64/clean/own/weapons/switches.tsv` control which C++ functions replace translated code (`0` / `off` falls back to the exe). Core weapon modules (`weapon_cpp`, `weapon_flight`, `weapon_impact`, `weapon_launch`, `weapon_racks`, `weapon_planes`, `weapon_unit_guns`) and torpedo crew `008FFF20` are `on`, while many rows in `weapon_groups`, `weapon_kinds`, and `weapon_values` remain `off` because the older generator judge compared integers/pointers with float tolerance (`src/x64/STATE.txt`, `weapons/switches.tsv`).
