# Planes

## What it does

The planes subsystem drives every aircraft in the game from the moment a squadron is queued in a carrier or airfield hangar until it launches, flies, fights, lands, or crashes. It simulates flight physics (thrust, drag, dive acceleration, stall behaviour, control-surface response, ground rolling, catapult speed floor, and tumbling wrecks) using vehicle-class tables (`PlaneClass`) and `PlaneGlobals` tuning values from the game's Lua data files. It also animates propellers, hit-engine fire, landing gear, bomb-bay doors, and folding wings, and tracks nearby aircraft for target selection and friendly-fire avoidance.

At the group and base level, the subsystem manages squadrons of up to seven planes (`kMostPlanes = 7`), their orders, map-border exits, and homing behaviour. For carriers and airfields (`AirBase`, `Airfield`, `Holder`), it tracks aircraft stock and hangar menu slots (`Slot`), queues launches, coordinates runway/deck clearance and carrier elevators (`Spot`, `CarrierSpot`, `Elevator`), and sequences returning aircraft through holding circles onto final approach and arrestor wires.

## Main files and classes

| Path | Role |
|---|---|
| `src/x64/clean/own/planes/planes_types.h` | Core game-memory layouts: `PlaneClass`, `Plane`, `Squadron`, `Dynamics`, `FlightController`, `FlightRecord`, `ActuatorSet`, `PoseHistory`, `PilotInput`, `FlightState`, `Message` |
| `src/x64/clean/own/planes/planes_calls.h` | Game-object offsets (`kSea`, `kScoring`, `kPeersOfGame`) and call-group declarations for the plane modules |
| `src/x64/clean/own/planes/air_base.h` | Base and landing layouts: `AirBase`, `Slot`, `StockItem`, `Holder`, `Landing`, `QueuedSquadron`, and critical-section `Guard` |
| `src/x64/clean/own/planes/plane_step.cpp` | `planes_fixed`: 25 Hz per-plane simulation tick (`fixedStep`), input/ordnance/turbo updates, flight/roll/swim dispatch, ground checks, and `collide` |
| `src/x64/clean/own/planes/flight_model.cpp` | `planes_flight`: aerodynamic forces and integrator (`thrustOf`, `dragOf`, `response`, `startStep`, `moveStep`, `trialFlight`, `steepestClimb`, `leaderTurnRadius`) |
| `src/x64/clean/own/planes/flight_controller.cpp` | `planes_steering`: local/world velocity transforms (`updateSpeed`, `updateForward`, `changeParent`, `forwardSpeed`), interpolation (`showAhead`), save/net records (`writeRecord`, `applyRecord`), `tearDown` |
| `src/x64/clean/own/planes/plane_control.cpp` | `planes_control`: stick/throttle inputs, damage control shares (`setEngineShare`), turbo cut-off, and remote-plane input estimation (`Follower::step`) |
| `src/x64/clean/own/planes/plane_state.cpp` | `planes_state`: aircraft lifecycle states (`kInside` to `kFlying`), cockpit visibility, and `ActuatorSet` helpers (`gearIsDown`, `foldWings`, `spreadWings`) |
| `src/x64/clean/own/planes/plane_steps.cpp` | `planes_steps`: deck, hangar, runway, and map-exit transitions (`placeOnDeck`, `attachToSite`, `setStateFreely`, `leftMap`) and their network messages |
| `src/x64/clean/own/planes/arrest.h`, `arrest_core.h`, `arrest_wires.h`, `arrest_decks.h` | `[carrier] arrest`, `wires_visual` (22.12): tail hook and cross-deck pendants. `arrest_core.h` is pure math (deck layout scaled by length, hook against wire, constant run-out engine, barrier; offline test `tools/checks/arrest_check.py --selftest`); `arrest.h` starts a run at `attachToSite` on a carrier, decides the wire each ground-roll step and hands the deceleration to the flight law (`motion.cpp`, `plk::G_ARREST`, replaces the exe's wire), `arrest_wires.h` lays the wires as 2 m strips (the fire hose's effect) on the ship's model node, at the drawn deck's height of the class (`arrest_decks.h`, written by `tools/mod/arrest/deck_heights.py write` from the models; run it again when a carrier model changes). The renderer's debug lines (virtual 45) must not be used: the game never draws or empties that queue. Flight: `tools/win4060/flights/ARREST.sh` |
| `src/x64/clean/own/planes/plane_body.cpp` | `planes_body`: collision sweeps (`sweep`), model visual updates (`stepPicture`), fire trails (`FireTrail`), and drift (`Wanderer`) |
| `src/x64/clean/own/planes/engines.cpp` | `planes_engines`: visual engines and moving model parts (`Engine`, `Propeller`, `Engines`, `ControlSurface`, `turnAll`, `restartEngine`, `stopPropeller`) |
| `src/x64/clean/own/planes/neighbours.cpp` | `planes_neighbours`: spatial awareness (`Neighbours`, `friendInLineOfFire`, `findTarget`, `isWayBlocked`) |
| `src/x64/clean/own/planes/squadron.cpp` | `planes_squadron`: squadron membership and leader queries (`leaderOf`, `addPlane`, `setRole`, `shareRoles`, `setReleaseMode`) |
| `src/x64/clean/own/planes/squadron_orders.cpp` | `planes_orders`: order filtering (`knowsOrder`, `acceptsOrder`), hangar launch sequencing (`LaunchTask`, `sendNextFromHangar`), and map departure (`leaveMap`) |
| `src/x64/clean/own/planes/squadron_world.cpp` | `planes_flock`: world placement and lifecycle (`placePlanes`, `obey`, `findWayHome`, `removePlane`, `countLoss`, `step`) |
| `src/x64/clean/own/planes/air_base.cpp` | `planes_base`: carrier/airfield stock, hangar slots, and launch queues (`stepSlots`, `stepQueue`, `assignToSlot`, `consumeStock`, `queueSlot`) |
| `src/x64/clean/own/planes/airfield.cpp` | `planes_airfield`: land airfields (`Airfield`, `Hangar`, `RunwayBody`, `makeRunway`, `healthOf`, `step`) |
| `src/x64/clean/own/planes/air_traffic.cpp` | `planes_traffic`: runway geometry, holding circles, and landing queues (`LandingPlan`, `setback`, `isOverRunway`, `findLanding`, `leaveQueue`) |
| `src/x64/clean/own/planes/deck_spots.cpp` | `planes_spots`: carrier deck and runway traffic separation and lifts (`Spot`, `CarrierSpot`, `Elevator`, `isInTheWay`, `isClear`, `noteLanding`, `hasLanded`) |
| `src/x64/clean/own/planes/landing_order.cpp` | `planes_landing`: nearest landing site lookup (`nearestSite`), approach progress (`updateWay`, `isOnFinalWay`), and squadron creation/slot return (`buildSquadron`, `returnSlots`) |
| `src/x64/clean/own/generated_planes/` | 48 generated/hand-repaired `.cpp` units (20 `h*_01.cpp`, 28 `xplanes*_01.cpp`) with `_calls.h`/`_types.h`; 309 `auto_planes` rows tracked in `src/x64/clean/own/generated.tsv` |
| `src/x64/clean/own/lanec_planes/` | 11 machine-generated `xplanes*_01.cpp` units (`autocpp/gen.py`) plus `switches.tsv`; 154 `lanec_planes` rows tracked in `src/x64/clean/own/lanec.tsv` |
| `src/game/planes/` | Build-tree copy of 8 core `own/planes` modules (`squadron`, `squadron_orders`, `plane_state`, `plane_control`, `flight_model`, `flight_controller`, `air_base`, `air_traffic`) listed in `src/game/modules.json` |

## Data flow

```mermaid
flowchart TD
    Base["air_base.cpp / airfield.cpp (AirBase, Slot, Airfield)"]
    Spots["deck_spots.cpp (Spot, CarrierSpot, Elevator)"]
    Squad["squadron.cpp / squadron_orders.cpp / squadron_world.cpp (Squadron, LaunchTask)"]
    Steps["plane_steps.cpp (placeOnDeck, attachToSite, leftMap)"]
    Step["plane_step.cpp (fixedStep, 25 Hz)"]
    Ctrl["plane_control.cpp / plane_state.cpp (PilotInput, ActuatorSet)"]
    Flight["flight_model.cpp / flight_controller.cpp (Dynamics, FlightController)"]
    Body["plane_body.cpp / engines.cpp (sweep, Engines, ControlSurface)"]
    Neigh["neighbours.cpp (Neighbours, findTarget, isWayBlocked)"]
    Traffic["air_traffic.cpp / landing_order.cpp (Holder, LandingPlan, nearestSite)"]

    Base -->|"queueSlot / buildSquadron"| Squad
    Base -->|"deck & runway state"| Spots
    Squad -->|"sendNextFromHangar / obey"| Steps
    Squad -->|"findWayHome"| Traffic
    Spots -->|"deck & lift clearance"| Steps
    Step -->|"keepInput / useCommand"| Ctrl
    Ctrl -->|"PilotInput & FlightState"| Flight
    Step -->|"flyStep / rollStep / swimStep"| Flight
    Step -->|"stepEffects / sweep"| Body
    Neigh -->|"friendInLineOfFire / isWayBlocked"| Step
    Flight -->|"pose & velocity"| Steps
    Traffic -->|"holding circle & final approach"| Spots
    Traffic -->|"nearestSite / returnSlots"| Base
```

## How it is tested

- **Function-level oracle and branch coverage (`src/x64/clean/tests/planes/`, `src/x64/clean/tests/writer/planes*`)**: `linux.sh` builds `own/planes` against the translated game binary on Linux using the synthetic world in `planes_world.h` and `planes_edges.h` (three planes, a squadron, ship, slots, holders, and deck spots). `planes_test.cpp` compares return values, outgoing calls, and modified memory against the original executable; `branches.py` instruments branch-side coverage, and `switches.py` writes `src/x64/clean/own/planes/switches.tsv`, disabling functions that differ or fall below 80% branch-side coverage.
- **Fault simulation pre-flight gate (`tools/faultsim/gate/gate.py`, `tools/faultsim/faultsim.py`)**: checks struct layout/ABI (`abi/abi_check.py`) and calling conventions (`abi/conv_check.py`), sweeps active replacement rows under a guarded heap, and ingests `guest64.log` failure chains plus `cap_*.bin` flight captures to replay failing rows from captured states before a fix is accepted.
- **Linux test host (`src/x64/clean/linux/linux_sim.sh`, `bsp_linux_sim.cpp`, `snapshot.cpp`)**: its `gate` mode runs `snapframe` (25 frames of the full fixed step `0x875BB0` from a game snapshot covering ships, planes, AI, and weapons), and `LH_EXTRA="own/planes"` supports compiling `own/planes` directly into the host binary.
- **Real-PC mission flights (`tools/_retired/old_build_20261219/run.py`, `tools/_retired/old_build_20261219/gate.py`)**: runs headless mission flights on Windows (e.g., `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60`) and the five-mission gate (`IJN01`, `IJN15`, `IJN30`, `USN15`, `USN20` for 60 s and 300 s at 2x speed), requiring clean exit code 0 with no `STOP` and no writes to guarded game folders.

## Notes / gotchas

- **Current switch status (`src/x64/clean/own/planes/STATE.txt`, `switches.tsv`)**: `own/planes` covers 398 functions across 17 modules, with 382 on and 16 off. `007C71E0` (`attachToSite`) is off due to a mismatch in 17 of 900 test cases (`setWire` length differs); `007D8020` (`updateSpeed`) is off because it intentionally avoids dividing by zero at speed 0; the remaining 14 off functions match the executable but reach fewer than 80% of branch sides.
- **Active build switches (`config/replace.ini`)**: enables 8 core `planes_*` modules from `src/game/planes/` (`planes_squadron`, `planes_orders`, `planes_state`, `planes_control`, `planes_flight`, `planes_steering`, `planes_base`, `planes_traffic`) with `007EE8B0=0` (`hasLeftTheMap` disabled). `src/x64/clean/own/lanec_planes/switches.tsv` keeps `lanec_planes` off by default, enabling individual generated functions by address.
- **Test-harness caveats (`src/x64/clean/own/planes/STATE.txt`)**: Windows critical-section locks (`Guard` in `air_base.h`) are no-ops in the Linux unit harness, and the harness treats any two pointers outside its synthetic world as equal ("elsewhere").
- **Intentional safety fixes (`src/x64/clean/MOD_CHANGES.tsv`, `docs/BEHAVIOUR_CHANGES.md`)**: clean plane code guards zero-division in `updateSpeed` and zero-hangar `Airfield::healthOf`, refuses an eighth plane in `addPlane`, avoids out-of-bounds/null reads in `engines.cpp`, `air_base.cpp`, `landing_order.cpp`, and `squadron.cpp`, and zero-initializes network records in `plane_control.cpp`. Plain float arithmetic is used across threads, so positions and speeds may differ in the last digits from the original executable's mixed x87 precision.
