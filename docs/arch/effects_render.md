# Effects and rendering

## What it does

This subsystem drives everything the player sees in a battle beyond raw ship and plane physics: explosions, smoke plumes, tracer streaks, splashes, lens flares, waving flags, moving ocean waves, drifting cloud puffs, thunderstorms with branching lightning, and raindrops sliding down the camera glass. Effect definitions come from the game's Lua `Effects` table and `.par` particle files, where each effect combines parts (particles, lights, sounds, camera shake, rumble, tracers, splashes, or weather) controlled by lifetime curves.

On the rendering side, the engine walks the scene tree for each camera (main view, shadows, and reflections), culls invisible nodes, picks LODs, and collects visible mesh sections into solid and transparent draw batches. Those batches are sorted, bound with per-pass shaders, textures, lights, and vertex buffers, and translated through an in-process Direct3D 9 facade into a compact command ring consumed by the 64-bit Direct3D 11 renderer (`bsp_r4.dll`), which replays the game's SM5 shaders and custom ocean/post passes on modern GPUs.

## Main files and classes

| Path | Role |
|---|---|
| `src/x64/clean/own/effects/effect_library.cpp` | Lazy-loads `EffectKind` and `PartKind` entries from the Lua `Effects` table (`readEffectKind`, `newPartKind`, `effectKind`) and tracks loaded particle files. |
| `src/x64/clean/own/effects/live_effects.cpp` | Manages active world effects (`LiveEffects`, `Effect`, `Part`): spawning (`createEffect`), deferred deletion, part lookup (`Effect::partNamed`), and stopping (`Effect::stopPart`, `Effect::end`). |
| `src/x64/clean/own/effects/part_kinds.cpp`, `effect_running_parts.cpp` | Implements effect part types (particles, tracers, flares, lights, splashes, storms, drops, camera shake, rumble) and their running lifecycle. |
| `src/x64/clean/own/effects/particle_model.h`, `particle_files.cpp`, `particle_text.cpp`, `curves.cpp` | Parses `.par` files into `SystemKind`, `LayerKind`, `EmitterKind`, and lifetime curves (`Const`/`Linear`/cubic); defines runtime `ParticleModel`, `EmitterPool`, `FlyingEmitter`, `Layer`, `ParticleStore`, and `Particle`. |
| `src/x64/clean/own/effects/particle_looks.cpp`, `particle_births.cpp`, `particle_states.cpp`, `particle_layers.cpp`, `particle_draw.cpp`, `particle_tracers.cpp` | Handles particle spawning (cone/sphere/area), state updates, depth sorting per layer, tracer setup, and quad emission (`FloatingCorner`, `SpriteCorner`, `drawFloating`, `drawAxial`). |
| `src/x64/clean/own/effects/clouds.h`, `clouds.cpp` | Drifting puff clouds (`Sky`, `CloudKind`, `Cloud`, `Puff`, `PuffCorner`): sun/ambient self-shadowing, directional puff sorting, and wind drift. |
| `src/x64/clean/own/effects/lightning.cpp` | Thunderstorm flashes and branching sky bolts (`LightningModel`, `LightningLook`, `FlashList`, `Flash`, `addFlash`, `addBolt`). |
| `src/x64/clean/own/effects/water_drops.cpp` | Camera-lens raindrops (`WaterDrops`, `Drop`): spawning, sticking, gravity slide, and camera-motion push (`start`, `step`, `draw`). |
| `src/x64/clean/own/effect_cpp.cpp` | Generated glue rows binding `effect::curve`, `effect::definitions`, `effect::emissions`, `effect::particles`, and `effect::parts` (including standing billboard sprite emission and per-frame particle stepping). |
| `src/x64/clean/own/fx/ship_wake.cpp`, `water_rounds.cpp` | Optional effects modules: streams ship pose/speed wake packets (`OP 0x1B2`) to the DX11 ocean pass and freezes gun-round tracelines at the water surface. |
| `src/x64/clean/own/hot_scene.cpp`, `hot_draw.cpp`, `hot_particle.cpp`, `hot_sea.cpp`, `hot_flag.cpp`, `hot_math.cpp` | Hot-path replacements: scene culling and `DrawEntry` emission (`boundsOf`, `sidesOf`, `sizeOnScreen`), batch drawing and shader constant upload (`MaterialPass`, `RegisterMap`, `Constants`), camera-facing sprites (`Curve`, `SpriteKind`), AVX2/SSE2 ocean wave spectrum (`SeaSpectrum`, `SeaField`, `bspo::advance`), cloth flags (`Flag`), and matrix/vector math. |
| `src/x64/clean/own/render_core.cpp` | Per-draw entry points wrapping `render_core::BindGeometryAndDrawLinear` and `render_core::ApplyStateAndDrawLinear`. |
| `src/x64/clean/own/render/scene_render.cpp`, `batches.cpp`, `order_check.cpp` | Frame pass orchestration (`SceneRenderer`, `Queue`, `Command`, `drawQueue`, `drawCommand`), batch sorting (`Batch`, `Entry`, `sortBatch`, `sortEntries`), cached device state binding, and optional sort-order verification (`OrderCheck`). |
| `src/x64/clean/own/render/card.h`, `card.cpp`, `passes.cpp`, `streams.cpp`, `buffers.cpp`, `geometry.cpp`, `lights.cpp`, `pools.cpp`, `slabs.cpp`, `service.cpp`, `vertices.cpp`, `debug_lines.cpp` | Engine renderer layer: `Device` and `KnownCard` state cache, `Pass` state pruning (`removeUnused`), `Section`/`Geometry`/`Material`/`VertexStream`/`IndexStream`, slab pools, scene lights, packed vertex decoding, and debug primitives. |
| `src/x64/clean/own/generated_effects/`, `src/x64/clean/own/generated_render/` | Per-address generated C++ replacements (231 files for effects, e.g. `LensFlare_PowResponse`; 279 files for render, e.g. `ShakeChannel_ShiftAndRedrawKeys`). |
| `src/x64/d3d9/facade.h`, `ring.h`, `packet.cpp`, `device.cpp`, `objects.cpp` | Direct3D 9 guest vtable facade (`x32::gfx::Dev`, `Obj`, `Tex`, `Buf`), `x32::ring` command encoder, and optional frame-packet fast path (`packet.cpp`). |
| `src/x64/renderer/r4dll.cpp`, `r4core.cpp`, `host_dx11/bsp_r4host.cpp` | In-process DX11 renderer DLL (`r4_init`, `r4_submit`, `r4_close`) replaying `r4_ipc.h` / `r7_ipc.h` records with SM5 shaders and `fxc.exe`-compiled `ocean_v5` shaders. |

## Data flow

```mermaid
flowchart TD
    A["Lua Effects table & *.par files"] --> B["own/effects/effect_library.cpp & particle_files.cpp"]
    B --> C["own/effects/live_effects.cpp & effect_cpp.cpp"]
    C --> D["own/hot_particle.cpp, particle_draw.cpp & hot_sea.cpp"]
    C --> E["own/effects/clouds.cpp, lightning.cpp & water_drops.cpp"]
    D --> F["own/hot_scene.cpp (cull & build DrawEntry)"]
    E --> F
    F --> G["own/render/scene_render.cpp & batches.cpp (sort passes)"]
    G --> H["own/hot_draw.cpp & own/render_core.cpp (Bind & Apply)"]
    H --> I["src/x64/d3d9/ (facade, packet & ring)"]
    I --> J["src/x64/renderer/r4dll.cpp -> host_dx11/bsp_r4host.cpp (DX11)"]
```

## How it is tested

- **Fault simulator (`tools/faultsim`)**: `tools/faultsim/faultsim.py` ingests flight logs (`guest64.log`, `probe.txt` (generated at run time)) and call captures (`cap_*.bin` produced via `src/x64/clean/capture_calls.cpp`) into `fs_cases.tsv` (generated at run time), then replays failing chains under a guarded-heap oracle judge. Static checks in `tools/faultsim/abi/abi_check.py`, `regargs_check.py`, and `conv_check.py` (invoked by `build.py` alongside `tools/build/exe_names.py check`) catch 64-bit struct-layout and calling-convention mismatches before runtime.
- **Linux host and oracle tests (`src/x64/clean/linux`, `src/x64/clean/tests`)**: `src/x64/clean/linux/r4null.cpp` is a headless null renderer that consumes `r4_ipc.h` / `r7_ipc.h` record streams (unpacked by `trace_unpack.py`), validates bound shaders, declarations, streams, render states, and index bounds, and hashes the per-frame draw list with no GPU. Function-level parity tests under `src/x64/clean/tests/writer/` (`effects_*_test.cpp`, `render_test.cpp`, `render_more_test.cpp`, `scene_render_test.cpp`, `card_test.cpp`, `geometry_test.cpp`, `streams_test.cpp`) and `src/x64/clean/tests/hottest.cpp` link via `src/x64/clean/tests/linux/effects.mk` against the translated game functions; branch coverage is tracked under `src/x64/clean/tests/writer/coverage/`.
- **Short flights on Windows (`tools/_retired/old_build_20261219/run.py`, `tools/_retired/old_build_20261219/gate.py`)**: `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60` runs a headless mission slice (with `picture=1` enabling `bsp_r4.dll` screenshot capture), while `python -B tools/_retired/old_build_20261219/gate.py` runs five missions (`IJN01`, `IJN15`, `IJN30`, `USN15`, `USN20`) for 60 s and 300 s at 2x speed, requiring clean exit code 0 and no modifications to guarded game folders. `src/x64/renderer/tests/r4test.cpp` smoke-tests DX11 `r4_init`/`r4_close`/`r4_reset` on a hidden window.

## Notes / gotchas

- **Batch sorting and `render_scene`**: Per `src/x64/clean/own/render/CHANGES.md` and `STATE.txt`, `batches.cpp` keeps equal-key entries in arrival order (`std::stable_sort`) instead of shuffling long lists like the original game. `scene_render.cpp` (`render_scene`) sorts each solid/clear list once per command instead of re-sorting before every pass on worker threads; it defaults to `off` in `own/render/switches.tsv` until `order_check.cpp` (`render_scene_check`) confirms zero key/order mismatches in battle.
- **Intentional fixes in effects and render**: `src/x64/clean/changes/effects_clean.tsv` and `own/render/CHANGES.md` document deliberate safety fixes over the original executable-including bounds checks on `.par` counts and water-particle vertex buffers, exact puff depth sorting in `clouds.cpp`, correct removal of expired lightning flashes/bolts, fixing `endTracer` (`00B0A840`) to call delete slot 0 instead of slot 1, and fixing packed vertex reads in `vertices.cpp`. `card.cpp` (`setGammaRamp`) can differ by `1/65535` due to modern `pow` (tested within `8/65535`).
- **Lua `Effects=nil` and untested switches**: After mission load, the original game clears the Lua `Effects` table; `effect_library.cpp` now logs and returns no effect on uncached lookups instead of triggering a Lua error (`src/x64/STATE_effects.txt`). Two functions in `own/effects/switches.tsv` remain `off` without tests: `00B003A0` (`trimPool`) and `00AF5850` (`loadText`).
- **Generated modules**: `src/x64/STATE_effects.txt` and `src/x64/STATE.txt` note that earlier generator "equal" verdicts for `generated_effects` / `generated_render` were invalidated by a judge bug comparing integers/pointers with float tolerance and require re-running with the repaired judge.
- **DX11 DLL loading**: `bsp_r4host.cpp` and `README.md` restrict `d3d11.dll` and `D3DCompiler_47.dll` loading to `System32` so a community DXVK `dxgi.dll` in the game folder is not loaded by mistake; `ocean_v5_game.hlsl` is compiled at build time with `fxc.exe`.
