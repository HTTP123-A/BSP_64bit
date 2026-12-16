# own/ships - ships, submarines, forts and bases

This folder is readable C++ for the units that sit on the water or on land. It covers:

* steering: helm, turning, motion;
* the hull body and its parts, hits, damage, leaks, fire and repair;
* failures, life and death, sight and reports;
* landing ships, mother ships and shipyards, buildings.

There is one module per file (`ship_*` in `../../modules.json`, switches in `switches.tsv`). Work notes are in `STATE.txt`.

## Names

* `ship_calls.h` holds every game function and variable that ships call and that `script/calls.h` does not have.
* Their addresses come from `src/game/exe/exe.tsv` through `../exe/addresses.h` (`::game::exe::fn / var / vtable`).
* The only raw addresses left are the rows of the replacement tables (`{0x..., "ship_x", ...}`).
* Names come from three places, in this order:
  1. the name of the wrapper that calls the function;
  2. the decompile (`generated.tsv`, `lanec.tsv`): these rows have the note "name from the decompile";
  3. given by hand.

  A name with "?" in its note is a guess from a single use.
* Base-class tables of the ship kinds are named `Kind`, `Kind_at010` ... `Kind_at72C`, after the field of the object they stand in. This covers Submarine, Battleship, Cargo, Cruiser, Destroyer, LandingShip, MotherShip, Shipyard and Fort (`struct Tables`).
* Message tables are named after the message (for example `HelmMessage`, `DeathMessage`, `RepairPointsMessage`).

## Limits

These are in `../shared/limits.h`, and each one says why it is fixed:

| name | value | what |
|---|---|---|
| `kHelmOrders` | 10 | ring of steering orders |
| `kFireEffects` | 20 | fire and smoke effects of one ship |
| `kRepairKinds` | 6 | kinds of repair work |
| `kLaunchSlots` | 10 | squadrons launched; the same list as `kLaunchedPerShip` |
| `kShipContacts` | 8 | contacts one ship tracks |
| `kSides` | 3 | sides that see |
| `kSightCategories` | 97 | unit categories a sensor tells apart |

## Proof of the naming (16/12)

* The object code of all 42 ship, physics and AI-ship modules is identical to before. So are the 7 modules that include their headers: motion, ship_wake and the ai captain and path modules.
* `exe_names.py check` passes.

## Water, engine and rudder (hydro.cpp, heel.cpp; 16/12)

`hydro.cpp` (module `ship_hydro`) is the one C++ path for:

| address | function | what |
|---|---|---|
| 0x9329C0 | `waterForces` | buoyancy and drag of every hull element, water in the hull, lean and wave roll |
| 0x937440 | `torpedoBoatForces` | the lean into a turn, then `waterForces` |
| 0x936DC0 | `submarineForces` | `waterForces`, then the dive to the depth of its level |
| 0x937630 | `landingShipForces` | `waterForces`, or held still at the beach |
| 0x92D300 | `drive` | the engine: speed along the hull towards the one wanted (turn loss: `[turnloss] enabled=1`) |
| 0x92E8C0 | `applySteering` | the rudder follows the helm, the turn rate follows the rudder |

`heel.cpp` (module `ship_heel`, no rows) holds the laws of the lean: the first one of the exe patch HEEL, HEEL2 (`[heel] model=1`, the player's
setting) and the wave roll of the exe patch WAVEROLL. Their numbers are named constants; the patches stay in the exe file (WAVEROLL is used
outside 0x9329C0 too). `hydro.h` has the hull element, the water drag table of the settings and the per-ship memory of the laws.

Proof: `tests/ships/hydro_test.cpp` on the Ubuntu machine (`bash tests/ships/hydro_ub.sh "./t hydro"`): all six against the exe, 1000 made-up
ships each, x87 at 24 and 53 bits: equal within 1e-4 (force and torque of the body as size and direction). `./t replay` (TRACE=a part of a
recording of the game, shipphys shadow mode 08/12): 3,876 of 4,000 records as the game within 1e-3; the other 124 (torque only) are not
reproduced by the exe's own code at the game's x87 setting either (123 of them the same records).

Replaced and still in the tree until the battle test on the Lenovo: `own/motion.cpp` rows `motion_ships` (replace.ini `motion_ships=0`), BSP_Source
`modules/physics` (`[shipphys] enabled=0`, replace.ini `shipphys=0`), `x64/shipphys.inc`, `x64/turnloss.inc`, `x64/turnloss_rule.h` (now `turn_loss.h`).

## Still in BSP_Source (vendor), to be ported

* `modules/physics` (hook `shipphys.cpp`): replaced by `hydro.cpp` (see above); removed after the Lenovo battle.
* `modules/ai/hook/shipdrive.cpp`: the AI drive of a ship (0x9F3F80).
  * It has shadow mode.
  * It has the `[shipdrive]` switch, and `[shipstuck]` works against it.
