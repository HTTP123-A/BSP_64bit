# own/physics - the rigid-body library of the game

This folder is readable C++ for the physics library that the game links (0xC3xxxx-0xC5xxxx). It covers:

* the world and its broad phase;
* shapes: ball, brick, cylinder, convex hull, terrain;
* contacts, the solver, rays and traces;
* creation of bodies and broken parts;
* the convex files.

There is one module per file (`physics_*` in `../../modules.json`). `CHANGES.md` lists where this code differs from the exe on purpose.

## Names

* `physics_calls.h` holds the few engine functions and globals the C++ still calls.
* Their addresses come from `src/game/exe/exe.tsv` through `../exe/addresses.h` (`::game::exe::fn::physics::*`, `var::physics::*`).
* Shape and world tables are named by kind: `vtable::Ball`, `Brick`, `Hull`, `Terrain`, ...
* The only raw addresses left are the rows of the replacement tables.

## Limits

These are local to the library and are not hard limits of the game, so they stay next to their code:

| name | value | file | what |
|---|---|---|---|
| `kStepsBeforeSleep` | 20 | `world.cpp` | |
| `kMostPoints` | 8 | `touch_terrain.cpp` | `Touches::points[8]` |
| `kMostTries` | 64 | `convex.cpp` | |
| `kMostSteps` | 64 | `ray.cpp` | |
| `kPairsAtStart` | 1000 | `creation.cpp` | |

`Touches::points[8]` is fixed by the layout the game's contact callbacks read.

## Proof of the naming (16/12)

* Object code identical for every physics module.
* `exe_names.py check` passes.
