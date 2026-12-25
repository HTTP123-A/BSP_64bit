# Weapons

## What it does

The weapons subsystem handles everything a ship, submarine, plane, or fort fires, drops, or launches, from the moment an order is issued until a projectile hits water, terrain, or a target. It manages unit weapon orders and stances (the weapon director), player weapon-group selection, line-of-fire checks, AI gun/torpedo/depth-charge crews, turret traverse and firing arcs, barrel reload and recoil, and aircraft bomb/torpedo racks and shipboard plane catapults.

Once a round leaves a barrel, tube, or rack, the subsystem steps its motion in air or underwater-covering bullets, artillery shells, proximity-fuzed flak, bombs, depth charges, torpedoes, rockets, and guided missiles-sweeps each step for sea, sea-floor, beach-soldier, and unit collisions, and triggers explosions, visual effects, and damage reports.

## Main files and classes

| Path | Role |
|---|---|
| `src/x64/clean/own/weapon_cpp.cpp` | Generated registration table (`kRows`, `x64_keep_weapon_cpp`) wiring hot per-step `weapon_cpp::*` functions from top-level headers in `own/weapons/` into the runtime replacement table. |
| `src/x64/clean/own/weapons/game_types.h` | Fixed-layout views (`Entity`, `Unit`, `Gun`, `GunClass`, `Mount`, `Sector`, `Ammunition`, `ShotClass`, `ShotKind`, `Barrel`) verified against game memory offsets with `AT()`. |
| `src/x64/clean/own/weapons/aiming.h` | Lead and ballistic math (`meetingPoint`, `leadPoint`, `gravityArc`) for moving ships, turning planes, and gravity-drop shells. |
| `src/x64/clean/own/weapons/gun_path.h`, `shots/high_arc.h` | Which way a shell takes to a target on land (`[scale_fire] high_arc`): low arc, thrown over the slope, reduced charge, or none. `high_arc.h` is the rule without game memory; `gun_path.h` asks ground, mount and friends. |
| `src/x64/clean/own/weapons/gunners.h`, `torpedo_crew.h` | AI crew step loops (`bulletCrewStep`, `shellCrewStep`, `depthChargeCrewStep`, `spotCrewStep`, `torpedo_crew::step`) that pick aim points, add crew error, check friendly paths, and hold triggers. |
| `src/x64/clean/own/weapons/aa/ciws_rules.h`, `aa/ciws_state.h` | Fire control of the close-in weapons: danger order, bursts, magazine, rest (pure numbers); what each mount remembers, for its sisters and the HUD. `gunners.h` `ciwsStep` is their eyes and hands; `parts/weapon_groups.h` `isAutomaticGun` keeps them out of the player's groups. |
| `src/x64/clean/own/weapons/turret.h`, `gun.h`, `gun_fire.h` | Hot per-step turret traverse/fire checks (`mayTurnTo`, `mayFireAt`, `orderAngles`, `step`, `turnModel`), gun ticks/recoil/reload (`step`, `updateBarrels`, `canFire`), and shot firing/scatter (`fire`, `spawnShot`, `createShot`). |
| `src/x64/clean/own/weapons/shells.h`, `bombs.h`, `hit_test.h` | Hot per-step flight (`shellStep`, `flakStep`, `burst`, `bombStep`, `torpedoStep`, `steer`) and segment hit sweeping (`meetSea`, `testLines`, `test`) against water, sea floor, and entities. |
| `src/x64/clean/own/weapons/guns/` | Clean modules for gun setup (`gun_setup.cpp`), state between shots (`gun_state.cpp`), mount sectors (`mounts.cpp`, `Mount`, `Sector`), turret angles (`turrets.cpp`), and unit-wide gun queries (`unit_guns.cpp`). |
| `src/x64/clean/own/weapons/shots/` | Clean modules for projectile flight (`flight.cpp`: `Flight`, `Bullet`, `Bomb`), impacts/explosions/beach soldiers (`impact.cpp`: `Impact`, `passesNear`), aircraft ordnance (`plane_weapons.cpp`), and accuracy (`hit_accuracy.cpp`). |
| `src/x64/clean/own/weapons/racks/` | Bomb/torpedo/rocket racks (`racks.cpp`: `RackState`), shot and flying-bomb spawning (`launch.cpp`: `makeBomb`, `makeTorpedo`, `makeFlakShell`), and float-plane catapults (`catapult.cpp`: `CatapultState`). |
| `src/x64/clean/own/weapons/sight/sight.cpp` | Free line-of-fire checks (`LinePredicate`, `LineOfFire`), player gun and rocket aiming marks (`aimPoint`, `rocketImpact`), and lookout visibility (`Lookout`). |
| `src/x64/clean/own/weapons/director/` | Unit order queue (`director_queue.cpp`, `director_run.cpp`, `director_settings.cpp`): `Director`, `OrderSlot`, `OrderTarget` (queue of up to 10 orders plus override), stances, and fire targets. |
| `src/x64/clean/own/weapons/parts/` | Supporting modules (`births.cpp`, `devices.cpp`, `kinds.cpp`, `messages.cpp`, `movie.cpp`, `permissions.cpp`, `shot_values.cpp`, `turning.cpp`, `world_lists.cpp`) plus player weapon groups (`weapon_groups.cpp`, `weapon_groups.h`: `kGroups`, `GroupRow`). |
| `src/x64/clean/own/weapons/missiles/` | Rocket air step (`rocket_step.cpp`: `Rocket_AirStep`) and guided missile tracking/guidance (`missile_flight.cpp`, `missile_flight.h`: `launched`, `afterAirStep`, `missilesInFlight`). |
| `src/x64/clean/own/generated_weapons/` | 62 machine-generated C++ units (`xweapons*_01.cpp`, `h*_01.cpp`) replacing legacy weapon functions until handwritten C++ takes them over. |
| `src/x64/clean/own/lanec_weapons/` | 19 generator-produced units (`xweapons*_01.cpp`, `xshared540c80_lc5_01.cpp`) with `switches.tsv` keeping the module off by default while individual addresses can be toggled on. |

## Data flow

```mermaid
flowchart TD
    Director["weapons/director/director_queue.cpp & director_run.cpp (Orders, targets, stances)"]
    Groups["weapons/parts/weapon_groups.cpp (Player group & sights)"]
    Sight["weapons/sight/sight.cpp (Aim point & line-of-fire)"]
    Gunners["weapons/gunners.h, aiming.h, torpedo_crew.h (Lead math & AI crews)"]
    Turret["weapons/turret.h & guns/mounts.cpp, turrets.cpp (Traverse/fire sectors)"]
    GunFire["weapons/gun.h & gun_fire.h (Reload, scatter, trigger)"]
    Racks["weapons/racks/racks.cpp, launch.cpp, catapult.cpp (Racks & shot spawning)"]
    Flight["weapons/shells.h, bombs.h & shots/flight.cpp (Ballistics & torpedo motion)"]
    Missiles["weapons/missiles/rocket_step.cpp & missile_flight.cpp (Rocket motor & guidance)"]
    Impact["weapons/hit_test.h & shots/impact.cpp (Water/object sweep & damage)"]
    Fallback["generated_weapons/ & lanec_weapons/ (Translated fallback routines)"]

    Director --> Gunners
    Groups --> Sight
    Groups --> GunFire
    Sight --> Gunners
    Gunners --> Turret
    Turret --> GunFire
    GunFire --> Racks
    Racks --> Flight
    Flight --> Missiles
    Flight --> Impact
    Missiles --> Impact
    Fallback -. "unported helpers" .-> GunFire
    Fallback -. "unported helpers" .-> Flight
```

## How it is tested

- **Fault sim (`tools/faultsim/`)**: The pre-flight gate (`tools/faultsim/gate/gate.py`) runs `abi/abi_check.py --strict` for struct layout/ABI bugs and `abi/conv_check.py` for calling-convention mismatches against `assets/ref/bsp_hybrid.exe`, builds a static judge (`judge/build_judge.sh`, `judge/cov_build.sh`), checks uninitialized locals, runs `heapguard/regress_A.sh`, and executes guarded-heap equivalence sweeps comparing our C++ against the translated game code on both synthetic inputs and real flight captures. `tools/faultsim/faultsim.py` (`ingest`, `list`, `repro`) turns `guest64.log` faults/stops and `cap_*.bin` call captures into replayable offline test cases.
- **Linux host (`src/x64/clean/linux/`)**: `linux_sim.sh` builds `bsp_linux_sim.cpp` together with `own/weapon_cpp.cpp`, `own/weapons/shots/flight.cpp`, and other clean modules against real Lua vehicle/gun tables (`vehicleclasses.lua`, `shipglobals.lua`) and compares our code tick-for-tick against the translated executable. Weapons coverage includes the `gunnery` mode (ballistic range, speed, and time scale across ship guns), the `lead` mode (`aiming::leadPoint` and `turret::orderAngles`/`step`/`settle` across blind/fire mount sectors), and `snap`/`snapframe` mission-snapshot runs exercising `parts/target_pick.h` and `Director` fire targets. Module-level offline tests also live in `src/x64/clean/tests/writer/` (`guns_test.cpp`, `shots_test.cpp`, `impact_test.cpp`, `racks_test.cpp`, `sight_test.cpp`, `director_test.cpp`, `messages_test.cpp`), `tests/weapon_groups/weapon_groups_test.cpp`, and `tests/muzzle_flame/muzzle_flame_test.cpp`.
- **Short flights on a real PC**: Quick headless mission checks run with `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60` (logs under `out/run/test`), and full five-mission 60 s / 300 s verification runs via `python -B tools/_retired/old_build_20261219/gate.py` (or `package=1` for the packed build). Individual modules or functions can be toggled in `config/replace.ini` without rebuilding; current weapons toggle status is recorded in `src/x64/clean/own/weapons/switches.tsv`.

## Notes / gotchas

- **Shooting over a hill (`gun_path.h`, `[scale_fire] high_arc`)**: everybody who lays a gun (player's aim, state of his sight, crews of the computer) asks `gravityArc`, which asks `gun_path::decides` for a place **on land**; a place at sea never gets there. Order: low arc if it clears ground and own ships; else the throw of the game before flat fire (speed `sqrt(Range g)`, high root) if the mount lifts that far; else, only with `reduced_charge=1` and only for medium and heavy guns, a slower low arc; else "does not reach", as out of range. At the shot the **barrel** decides (`launchOver`): nothing is remembered between laying and firing. Callers that give a unit must give the place inside the gun itself (`&positionOf(gun)`).
- **Range limit of a flat shell counts from the line of sight**: `flat_fire::clampedPitch` alone holds a shell at the elevation of its Range on flat water (76 mm: 1.9 degrees), so everything fired at a place high up struck the slope below it. At a place on land use `high_arc::pitchOverSight`.
- **Addresses and limits (`own/CONVENTIONS.md`, `own/weapons/README.md`)**: Raw game addresses belong only in `src/game/exe/exe.tsv` (generated into `own/exe/addresses.h`), enforced by `python -B tools/build/exe_names.py check`. Hard caps (`kFlightLinesPerTest`, `kRacksPerPlane`, `kPlanesPerSquadron`, `kOrdersInQueue`, `kRoundsPerRack`, `kLaunchedPerShip`) live in `src/x64/clean/own/shared/limits.h`.
- **Generated and separately owned files**: Do not edit `own/weapon_cpp.cpp` by hand (`gui_gen.py` regenerates it from the top-level headers in `own/weapons/`). `own/weapons/parts/weapon_groups.cpp` is owned separately from the rest of the weapons lane (`own/weapons/README.md`).
- **Functions currently switched off (`STATE_WEAPONS.txt`, `weapons/switches.tsv`)**: Some functions remain off pending fixes or re-verification-including `0072D7E0` (gun init mode-0 mismatch), `00864880`, `009030C0` (shell crew angle mismatch), `008FC080`/`008FFA20` (NaN edge cases), and small `parts/` functions previously validated only by an invalidated generator judge.
- **Linux ABI caveat (`STATE_WEAPONS.txt`)**: Function `00957BD0` passes a `Vec3` by value, which works under MSVC but faults under `g++` on Linux (noted to change to `Vec3&`).
- **Coordinate and wave quirks (`weapons/README.md`, `hit_test.h`, `aiming.h`)**: Angles are radians in `(-pi, pi]` with yaw `0` along `+z` and `+y` up, but turrets count yaw in the opposite direction. `hit_test::meetSea` intentionally matches the original game by sampling wave height at `(x, y)` rather than `(x, z)`.
