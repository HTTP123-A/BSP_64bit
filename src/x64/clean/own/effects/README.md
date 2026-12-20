# own/effects - particles, effects, weather

One module per file (`particle_*`, `effect_*`, `weather_*` in `../modules.json`, switches in `switches.tsv`). `camera_particles.cpp` (module `hot_particle`) is the particle that faces the camera (was own/hot_particle.cpp). The vendor effect C++ adapter `effect_cpp.cpp` stays in own/ beside gui_cpp/anim_cpp/lua_cpp: gui_gen.py writes all four there. Gun rounds in the water and the ship wake are the feature modules of `../fx`.

| file | module | what |
|---|---|---|
| `camera_particles.cpp` | `hot_particle` | one particle that always faces the camera: where it is by now, how it looks, and its four corners in the vertex buffer. |
| `curves.cpp` | `particle_curves` | see curves.h: reading the points of a curve, making its pieces, and looking values up. |
| `curve_pool.h`, `curve_pool.cpp` | `particle_curves_native` | `CurvePool` + `EffectsOwner` (S4, 20.12): the pool of the particle curves (the exe's Pool128x16 at F8D344) as a native 64-bit pool: its book (blocks, free stack, room, a generation per place) in owner memory, the 12-byte curves still in the game's heap below 4 GB. `curves.cpp` holds the rows and `effects::bridge`; `tools/checks/retired_ranges.tsv` lists F8D344 as retired. |
| `curve_pool_twin.cpp` | `particle_curves_twin` | the twin judge's import and export of that pool (the exe's pool object and the free stack of each block) for the 38 rows that reach the pool; never run by the game. |
| `particle_text.cpp` | `particle_text` | see particle_text.h. |
| `particle_files.cpp` | `particle_files` | reading of a particle file: the system, its layers, and the emitters in each other. The words of the files are explained in particle_kinds.h. |
| `particle_looks.cpp` | `particle_looks` | the kinds of particles that are seen, as the particle files describe them: what all have in common, then sprites, streaks (axial), floating ones, models, tracer |
| `particle_states.cpp` | `particle_states` | the life of one particle, by its kind: its chance values at birth, the way it flies, how large it is, its end. |
| `particle_draw.cpp` | `particle_draw` | streaks and pictures on the water: four corners each in the vertex buffer of the model. Standing pictures are drawn by the module effect_cpp. |
| `particle_births.cpp` | `particle_births` | where and how fast new particles and emitters begin (cone, sphere, area), and the pool of a model's flying emitters. |
| `particle_layers.cpp` | `particle_layers` | the particles of a model, layer by layer: their places, their order from far to near, and what a model gives back at its end. |
| `live_effects.cpp` | `effect_list` | the list of all effects in the world, how an effect is made, and how its parts are found and stopped. |
| `part_kinds.cpp` | `effect_part_kinds` | the kinds of parts an effect can have: their beginning, their end, and the parts they make. |
| `effect_running_parts.cpp` | `effect_running_parts` | the running parts of an effect: how each begins, goes on and ends. Models, sounds and trace lines are mostly in the module effect_cpp. |
| `particle_tracers.cpp` | `particle_tracers` | how a tracer begins: a bullet with a glowing tail, chosen by chance from what its kind allows. |
| `effect_library.cpp` | `effect_library` | the kinds of effects, read from the Lua table "Effects" when they are first wanted, and the particle files that stay loaded. |
| `lightning.cpp` | `weather_lightning` | thunderstorms: a storm shows one of seven ready-made models of a flash now and then, with a light that flickers (Storm); |
| `clouds.cpp` | `weather_clouds` | the exe's rows of the clouds (a kind's puffs, a cloud, the sky), the owners' bridge to the 32-bit game, how clouds drift with the wind. |
| `cloud_puffs.h`, `cloud_puffs.cpp` | `weather_clouds_native` | `CloudPuffs`, a native 64-bit object (S3b): the list of puffs of one kind of cloud, in owner memory with plain indices; adding, scattering, sorting (the game's own qsort), lighting, writing quads and indices, ending. `tools/native64/types/CloudPuffs.tsv` is its type table. |
| `water_drops.cpp` | `weather_drops` | drops of water on the glass of the camera: they sit still, lose hold, run down and are pushed aside when the camera moves. |

## One text per address (17/12, lane E2)

Where a readable row of this folder and a generated text (auto_*, lanec_*) take over the same function, config/game/replace.ini pins one of them off.
The readable one is used for these, by the fault-sim judge (equal on 40 cases or all the cases there are; section "two texts: the readable one is used" of the ini):

* 0xB01350 loadPictures (particle_looks)
* 0xBC4D20 sortForCamera (clouds)
* 0xBC66B0 writeFlash (lightning)
* 0xAFE1A0 begin (particle_births: only the opacity starts at 1, as the exe; constructEmitter sets the three shares) (batch 2)
* 0xAFB3A0 findPiece (curves: slopes from the handle points in the exe order and roundings) (batch 2)
* 0xAF9F00 addEmitter (particle_files) - differs on purpose, an overflow guard: the exe stores emitters[count] without a check into a 4-slot array (+3Ch); a 5th child emitter overwrites the count (+4Ch), then the shares and the particle list. Here the 5th is let go. Up to 4 (every shipped file) the result is the exe's; the judge's 5 of 40 differing cases start with counts of 7 that the game cannot reach without that overflow (batch 2)
* 0xB05550 drawStore (particle_layers: the game's own quicksort 0xB05420 so equal depths keep the game's order; the space as the whole 4x4 product, made for every particle; the count written once) (batch 3)

The readable rows that the judge still finds different stay off (section "two texts: the generated one is used"); the list is in MOD/agents/sub/laneC_status.txt (17.12 03:0x E2).
