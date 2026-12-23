# Ships and physics

## What it does

This subsystem drives everything that floats, dives, steers, takes hits, floods, breaks apart, or collides on the water and seabed. The ship layer handles helm orders, engine thrust, rudder response, hull buoyancy and water drag across multiple hull points, rolling in waves, leaning in turns, submarine depth control, and landing ships holding on a beach. When a shell, bomb, or torpedo lands, it computes armour penetration and splash damage, knocks off hull parts, triggers fires, leaks, and system jams (engine, steering, periscope), lets the crew prioritise repairs, and sinks or splits destroyed ships.

Underneath sits the game's rigid-body physics library, which keeps track of every movable and static body in the battle. Each simulation step integrates forces and torques into velocity and orientation, finds overlapping bounding boxes, generates contact points against balls, boxes, cylinders, convex hulls, and terrain heightfields, solves contacts and friction in connected groups, and provides ray/trace queries for shots and line of sight.

## Main files and classes

| Path | Role |
|---|---|
| `src/x64/clean/own/ships/ship_types.h` | Core game-memory layouts: `Ship`, `Submarine`, `HullBody`, `Helm`, `Leaks`, `Repair`, `BuildingClass`, `Hit`, `WaterDrag`, `Settings`. |
| `src/x64/clean/own/ships/motion.cpp` | Per-tick ship step (`stepShip`): timers, helm stepping, `drive` (engine throttle, torpedo boat `boost`, hull controller step), and wreck `sink`. |
| `src/x64/clean/own/ships/helm.cpp` | Ring buffer of steering orders (`Helm`, `HelmOrder`, `giveOrder`, `stepHelm`) with lever slewing rates. |
| `src/x64/clean/own/ships/turning.cpp` | Speed-dependent turning curve (`turnRadius`, `radiusFactor`, `yawRateOf`, `speedAhead`, `heightOfKeel`). |
| `src/x64/clean/own/ships/hydro.h`, `src/x64/clean/own/ships/hydro.cpp` | Module `ship_hydro`: `HullElement` buoyancy/drag, `waterForces`, `torpedoBoatForces`, `submarineForces`, `landingShipForces`, `flood`, engine `drive`, and `applySteering`. |
| `src/x64/clean/own/ships/heel.cpp` | Turn heel and wave roll torques (`oldHeel`, `[heel] model=1` `heel2`, `waveRoll`) called from `hydro.cpp`. |
| `src/x64/clean/own/ships/turn_loss.h` | Deterministic turn speed-loss rule (`turn_loss::Tune`, `ShipOf`, `Step`, `Target`), enabled via `[turnloss] enabled=1` in `hydro.cpp`. |
| `src/x64/clean/own/ships/body.cpp` | Physics hull bridge: collision group masks (`setSolid`), clearing sunk shapes (`clearShape`), detaching hull parts (`detachAll`), periscope breakage, wreck bubbles. |
| `src/x64/clean/own/ships/hits.cpp` | Hit entry point (`takeHit`, `hitHull`, `hitParts`): underwater vs surface armour, `rollFromTorpedo`, `burnOrLeak`, component failures, impact effects. |
| `src/x64/clean/own/ships/damage.cpp` | Damage/armour math (`hullDamage`, `partDamage`), health updates (`setHealth`, `applyDamage`, `repairBy`), and `clampToHull`. |
| `src/x64/clean/own/ships/leaks.cpp` | Flooding simulation (`Leaks`, `stepLeaks`, `torqueOfWater`, `floodedShare`, `addLeakAt`) across hull leak points. |
| `src/x64/clean/own/ships/repair.cpp`, `src/x64/clean/own/ships/failures.cpp` | Crew repair priorities (`repairHull`, `repairWeapons`, `repairFailures`) and named failures (`EngineJam`, `SteeringJam`, `Explosion`, `Periscope`). |
| `src/x64/clean/own/ships/submarine.cpp`, `src/x64/clean/own/ships/ship_life.cpp` | Submarine depth levels and visibility (`setDepthLevel`, `canSeeAndShoot`, `visibilityOf`); ship placement, formation wake, breaking, sinking. |
| `src/x64/clean/own/ships/switches.tsv` | Module switches (`ship_*`) and test-parity status for each hand-written ship module. |
| `src/x64/clean/own/physics/physics_types.h`, `src/x64/clean/own/physics/physics.h` | Physics structs (`World`, `Body`, `Motion`, `Shape`, `Ball`, `Brick`, `Cylinder`, `Hull`, `Terrain`, `Manifold`, `BroadPhase`, `CollisionSystem`, `ContactGroups`). |
| `src/x64/clean/own/physics/world.cpp` | Simulation loop (`simulate`, `oneStep`), body lifecycle (`createBody`, `leave`), and proxy bounding-box updates (`updateBox`). |
| `src/x64/clean/own/physics/integrate.cpp` | Velocity and pose integrators (`moveSpeedsOf`, `movePlaceOf`) with `Fpu` rounding to match x87 24-bit and 53-bit precision. |
| `src/x64/clean/own/physics/broad_phase.cpp` | Three-axis sweep-and-prune (`addProxy`, `moveProxy`, `sortProxies`) maintaining overlapping `Pair` entries. |
| `src/x64/clean/own/physics/collide.cpp`, `src/x64/clean/own/physics/touch_*.cpp` | Narrow-phase collision (`collide`, `collidePairs`, `touchBalls`, `touchBrickBall`, `touchBricks`, `touchConvex`, `touchTerrain`) and `ContactListener` dispatch. |
| `src/x64/clean/own/physics/contacts.cpp`, `groups.cpp`, `solver.cpp` | Persistent 4-point `Manifold` cache (`manifoldOf`, `refreshAll`), island grouping (`makeGroups`, `sleepGroups`), and Gauss-Seidel `GroupSolver` (`solveGroup`). |
| `src/x64/clean/own/physics/ray.cpp`, `trace.cpp`, `broken_part.cpp` | Shape raycasts (`hitByRay`), battle shot/LOS tracing, and spawning detached physics bodies (`Thing`, `Break`) when a ship breaks in two. |
| `src/x64/clean/own/generated_ships/`, `src/x64/clean/own/generated_physics/` | Machine-assisted C++ replacements (`auto_ships`, 627 files; `auto_physics`, 63 files) covering functions not yet rewritten by hand. |
| `docs/proposals/_done/turn_speed_loss.md` | Design proposal and tuning table for losing forward speed in hard turns (the rule implemented in `turn_loss.h` and `hydro.cpp`). |

## Data flow

```mermaid
flowchart TD
    Helm["own/ships/helm.cpp (Helm orders & levers)"] --> Motion["own/ships/motion.cpp (stepShip, drive)"]
    Hits["own/ships/hits.cpp & damage.cpp (takeHit, applyDamage)"] --> Leaks["own/ships/leaks.cpp & repair.cpp (flooding, failures, repair)"]
    Hits --> BodyBridge["own/ships/body.cpp (detach parts, collision groups)"]
    Leaks --> Hydro["own/ships/hydro.cpp (waterForces, drive, applySteering)"]
    Motion --> Hydro
    Turning["own/ships/turning.cpp & turn_loss.h (yawRateOf, turn loss)"] --> Hydro
    Heel["own/ships/heel.cpp (oldHeel, heel2, waveRoll)"] --> Hydro
    Hydro --> World["own/physics/world.cpp (simulate, oneStep)"]
    BodyBridge --> World
    World --> Integrate["own/physics/integrate.cpp (moveSpeeds, movePlaces)"]
    World --> Broad["own/physics/broad_phase.cpp (sortProxies)"]
    Broad --> Collide["own/physics/collide.cpp & touch_*.cpp (Manifold, listeners)"]
    Collide --> Solver["own/physics/groups.cpp & solver.cpp (GroupSolver)"]
    Solver --> Integrate
```

## How it is tested

- **Per-function parity tests (`src/x64/clean/tests/ships/`)**: `ships_test.cpp` (with `make_cases.py` and `cases_gen.h`) runs hand-written `own/ships` functions against the original exe on randomized objects, comparing changed memory words and calls. `hydro_test.cpp` (via `hydro_ub.sh`) checks all six `hydro.cpp` functions against the exe across 1,000 generated ships each at both 24-bit and 53-bit x87 precision, plus a replay trace from a game recording.
- **Linux test host (`src/x64/clean/linux/`)**: `linux_sim.sh` builds `bsp_linux_sim.cpp` with `own/physics`, `own/ships/hydro.cpp`, `heel.cpp`, `helm.cpp`, `turning.cpp`, and `motion.cpp` against real Lua vehicle and ship-global tables (`assets.cpp`). Its `gate` mode runs `ships`, `captain`, `gunnery`, `integrate`, `lead`, `snap`, and `snapframe` comparisons against the translated exe.
- **Fault simulation and pre-flight gate (`tools/faultsim/`)**: `tools/faultsim/gate/gate.py` runs ABI layout checks (`abi/abi_check.py`), calling-convention checks (`abi/conv_check.py`), guarded-heap sweeps (`heapguard/`, `shard/`), replay of real flight captures (`faultsim.py`), and the Linux host `gate` stage.
- **Short flights on a real PC**: `tools/_retired/old_build_20261219/run.py` runs a single headless mission (for example `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60`), `tools/_retired/old_build_20261219/gate.py` runs five missions for 60 s and 300 s, and `src/x64/tests/phys/phys.py` tests ship sinking and breaking (`sink` / `break`) with periodic screenshots. `tools/build/exe_names.py check` enforces address and constant naming conventions (`src/x64/clean/own/CONVENTIONS.md`).

## Notes / gotchas

- **Intentional physics differences (`src/x64/clean/own/physics/CHANGES.md`)**: Convex overlap separation uses the best three of 26 start directions (fixing exe wrong-sign/missing contacts), zero-mass/inertia bodies stay at rest instead of getting infinite velocity, broad-phase pair ordering differs (affecting last digits of stacked bodies), the unused second solver and stopwatches are omitted, and the physics engine runs single-threaded without locks.
- **Intentional ship differences (`src/x64/clean/own/ships/STATE.txt`, `switches.tsv`)**: The `"Periscope"` failure applies only to submarines; `00955420` (`initModel`) remains switched off because it could not be tested on generated objects.
- **Heel, wave roll, and turn loss (`src/x64/clean/own/ships/README.md`, `docs/proposals/_done/turn_speed_loss.md`)**: `heel.cpp` reimplements both the original `HEEL` patch and `[heel] model=1` (`HEEL2`) plus `WAVEROLL`, while `WAVEROLL` stays patched in the exe because other sites still call it. `[heel] sea=1` (F1, `sea_motion.h`, default off until flight SEA1) replaces `waveRoll` in the water forces: roll added to HEEL2's commanded angle and a pitch torque, by hull, heading and the scene's sea, on game time; checked by `tests/ships/sea_motion.py`. Turn speed loss (`turn_loss.h` in `hydro.cpp` `drive`) is default off (`[turnloss] enabled=0`) and uses only basic float ops (no `exp`) for cross-machine determinism.
- **Precision**: `integrate.cpp` emulates x87 24-bit and 53-bit rounding via `Fpu` to match the exe bit-for-bit, whereas `hydro.cpp` uses plain floats (tested within `1e-4` of the exe).
- **Whole-module physics switch (`src/x64/STATE.md`)**: Physics replacements are switched on or off as a unit (`physics=1` or `0`), not per function, and `Touches::points[8]` plus the `own/shared/limits.h` caps (`kHelmOrders = 10`, `kFireEffects = 20`, `kShipContacts = 8`) are fixed by game layouts.
