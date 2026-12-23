# Ocean and ship wake

## What it does

The ocean subsystem drives everything the player sees and floats on at sea: the animated 64x64 wave surface, wind and weather presets per mission, wave damping near islands, coastal surf lines, sky colour strips, splash rings, and underwater light shafts and suspended dust. It also answers wave height and slope queries for ship buoyancy, planes, and shell impacts, and prepares the reflection, refraction, height, and shadow textures that the sea shaders read.

On top of the base sea, two optional effects modules in `own/fx` improve wakes and gun impacts. `ship_wake` streams living, moving ships to the Direct3D 11 renderer so the V5 ocean pass can displace bow waves, hull troughs, and Kelvin wakes and maintain a drifting foam-history texture while hiding the game's older flat `BowWave_*` / `SternWave_*` ribbons. `water_rounds` clips projectile tracer ribbons at the water surface (eliminating bright unfogged streaks when the camera dives underwater), increases underwater drag on swimming shells, and spawns rising bubble puffs below water splashes.

## Main files and classes

| Path | Role |
|---|---|
| `src/x64/clean/own/ocean/ocean_types.h` | Shared layouts: `Spectrum`, `WaveField`, `HeightGenerator`, `Ring`, `Coverage`, `FoamLook`, `Beams`, `Dust` (`kGrid = 64`). Also mirrored under `src/game/ocean/`. |
| `src/x64/clean/own/ocean/spectrum.cpp` | Frequency-domain waves (`strengthOf`, `transform`, `transformLine`), wind/amplitude setters (`setWind`, `setAmplitude`), and CPU height/slope sampling (`sampleGrid`, `sampleSlopePart`). |
| `src/x64/clean/own/hot_sea.cpp` | Fast `advance` (`0xB95D30`) and `refreshTexture` (`0xB9D7B0`) replacements; calls SIMD `bspo::advance` (`src/game/effects/ocean/include/bsp_ocean.h`) and builds mip levels (`fillFirstLevel`, `halve`). |
| `src/x64/clean/own/ocean/field.cpp` | Per-frame `WaveField` step (`update`), screen-corner ray projection (`computeCorners`), reflection/refraction matrices (`computeProjections`), shader parameters (`tellShaders`), and splash rings (`addRing`, `removeRing`, `updateRings`). |
| `src/x64/clean/own/ocean/field_life.cpp` | `WaveField` construction/destruction, projected grid mesh (`128x256` or `32x32` simple in `setQuality`), half-float height upload (`uploadHeights`), and `OceanShadowRenderCamera` setup (`makeShadowCamera`). |
| `src/x64/clean/own/ocean/field_settings.cpp` | Mission sea setters: tints, wind (`setWind`), patch size (`setPatch`), detail layers (`setLayers`), foam (`setFoam`), underwater fog (`setUnderWaterFog`), and target allocation (`createPictures`). |
| `src/x64/clean/own/ocean/heights.cpp` | `HeightGenerator` multi-pass rendering (`render`, `resize`, `readBack`) producing wave, height, vertex-height, and blurred slope textures around the camera. |
| `src/x64/clean/own/ocean/coverage.cpp` | Coastal wave damping: scans terrain meshes with `oceanwavedamp` (`dampsWaves`, `addTerrain`, `removeTerrain`), reads greyscale masks (`readMask`), and evaluates damping (`coverageAt`). |
| `src/x64/clean/own/ocean/coast.cpp` | Links loose shore surf pieces (`Coast`, `findNeighbour`, `findStart`) and prepares the game's skinned ship foam ribbon (`Trail`, `tellCurve`, `drawTrail`, capped at `kTrailPoints = 40`). |
| `src/x64/clean/own/ocean/sky.cpp` | Procedural texture factories (`CausticsTextureSource`, `ShoreWaveTextureSource0..2`), sky colour strip interpolation (`sampleStrip`, `mix`), and `WeatherObject` / `LayerSet` drawing (`drawLayers`). |
| `src/x64/clean/own/ocean/environment.cpp` | Mission `Environment` and `SeaSettings` loader (`applySettings`, `applyWaves`, `applyFog`, `applyColours`). |
| `src/x64/clean/own/ocean/under_water.cpp` | Underwater light shafts (`Beams`, `updateBeams`, `initializeBeams`) refracted by surface height/slope, and floating dust box (`Dust`, `updateDust`, `writeDust`). |
| `src/x64/clean/own/generated_ocean/` | 27 generated C++ ocean units (e.g. `h93d2d0_01.cpp` `MapScene_SetupOceanMaterials`) plus 9 units in `src/x64/clean/own/lanec_ocean/` covering functions not yet rewritten by hand. |
| `src/x64/clean/own/fx/ship_wake.cpp` & `.h` | Wraps `0x4C40A0` (`ship_wake_install`) to gather up to `wake::kMaxShips` (64) living moving ships (`shipOf`, `turnRate`) into `OP_SHIP_WAKE` (`0x1B2`) and hides game `BowWave_*` / `SternWave_*` trails (`foamWrapped`, `alphaWrapped`). |
| `src/x64/renderer/src/host_dx11/bsp_r4host_wake.inl` | DX11 wake receiver (`wakeh::onRecord`, `prepShip`, `patchVs`) using `ship_wake_packet.h` (`wake::Head`, `Ship`, `Ship2`), `ocean_v5/wake_s2.hlsli`, `ocean_v5/wake_foam_cs.hlsl` (`CS_WakeFoam`, 768x768 foam history), and `ocean_v5/ocean_v5_game.hlsl` (`PS_OceanV5`). |
| `src/x64/clean/own/fx/water_rounds.cpp` & `.h` | Hooks `0xAF2630` (`setPoint` clips `TraceLine` at `seaHeight`), `0x6E65F0` (`slowDownInWater` exponential drag), and `0x84B8C0` (`showImpact` + `spawnBubbles`, default `Effects[63]`). |
| `docs/proposals/` | Design and test notes: `ship_wake_design.md`, `ship_wake_s1_test.md`, `underwater_streaks.md`, and `water_rounds_impl.md`. |

## Data flow

```mermaid
flowchart TD
    env["own/ocean/environment.cpp<br/>SeaSettings -> applySettings"] --> spec["own/ocean/spectrum.cpp<br/>Spectrum frequencies & sampling"]
    env --> field["own/ocean/field.cpp<br/>WaveField::update"]
    cov["own/ocean/coverage.cpp<br/>oceanwavedamp masks"] --> field
    hot["own/hot_sea.cpp + bsp_ocean.h<br/>SIMD advance & mip halve"] --> field
    spec --> hot
    field --> heights["own/ocean/heights.cpp<br/>HeightGenerator passes"]
    field --> uw["own/ocean/under_water.cpp<br/>Beams & Dust"]
    field --> wr["own/fx/water_rounds.cpp<br/>TraceLine clip, drag & bubbles"]
    sw["own/fx/ship_wake.cpp<br/>Ship chain -> OP_SHIP_WAKE 0x1B2"] --> r4wake["host_dx11/bsp_r4host_wake.inl<br/>cbWake + patchVs"]
    heights --> oceanv5["ocean_v5/ocean_v5_game.hlsl<br/>PS_OceanV5 + patched sea VS"]
    r4wake --> foamcs["ocean_v5/wake_foam_cs.hlsl<br/>CS_WakeFoam 768x768 history"]
    foamcs --> oceanv5
```

## How it is tested

- **Unit comparisons against the original exe**: `src/x64/clean/tests/writer/ocean_test.cpp` and `ocean_more_test.cpp` test spectrum transforms, height/slope sampling, `WaveField`, `HeightGenerator`, `Coast`, `Trail`, `sky`, and `Environment` functions directly against `bsp_hybrid.exe` using a mock renderer (`render_world.h`).
- **Fault sim (`tools/faultsim`)**: `tools/faultsim/gate/gate.py` runs `abi/abi_check.py --strict`, `abi/conv_check.py`, guarded-heap sweeps across enabled rows, and replay of captured flight calls (`faultsim.py ingest` / `list` / `repro`) before builds fly.
- **Linux test host (`src/x64/clean/linux`)**: `linux_sim.sh` compiles `own/ocean/spectrum.cpp`, `coverage.cpp`, `field.cpp`, and `heights.cpp` into `bsp_linux_sim` and runs `ships`, `captain`, `gunnery`, `integrate`, `lead`, `snap`, and `r4null` against the exe.
- **Short flights on a real PC**: `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60` and `python -B tools/_retired/old_build_20261219/gate.py` (five missions, 60 s and 300 s) verify end-to-end stability; `docs/proposals/_done/ship_wake_s1_test.md` and `docs/proposals/_done/water_rounds_impl.md` describe visual A/B runs (including `ocean_v5_debug=14` footprints and underwater camera checks).

## Notes / gotchas

- **Intentional differences from the original game** (`src/x64/clean/own/ocean/CHANGES.md`): `coverage.cpp` uses the real locked row pitch and moves the last mask into place on terrain removal; `under_water.cpp` skips light beams if the wave field is gone instead of dereferencing null; `spectrum.cpp` returns `0` for height and slope when wave lists are empty; `coast.cpp` caps ship trail shader points at `40` (preventing out-of-bounds writes) and bounds `findStart` by piece count so closed surf rings cannot loop forever.
- **Module coupling**: `config/replace.ini` and `src/x64/clean/replace.ini` note that `ocean_heights` belongs with `ocean_field` and `ocean_life` and must be switched together.
- **Opt-in `own/fx` switches**: Both `ship_wake` (`[ship_wake] enabled=1` in `clean/replace.ini`, plus `[v] ocean_v5=1` and `ocean_v5_wake=1` in the renderer) and `water_rounds` (`water_rounds=1` in `clean/replace.ini`, with per-address overrides `00AF2630=0`, `006E65F0=0`, `0084B8C0=0` and `water_rounds_bubbles=N`) are off by default.
- **Bubble effect availability** (`docs/proposals/_done/water_rounds_impl.md`): `Effects[63]` (`prop_bubbles.pes`) is loaded via bullet class 197 in arcade mode; in realistic mode it is not loaded, so `spawnBubbles` skips puffs and retries every 10 s.
- **Wake installation order** (`docs/proposals/_done/ship_wake_s1_test.md`): `ship_wake_install()` wraps `0x4C40A0` via `wrap_fn` after `replace_install()` finishes, rather than registering a replacement row, so it coexists with `lua_cpp`.
- **Wake v8 (20/12, owner on B10.42)**: (1) the concentric "contour rings" round slow ships and behind carriers were v7's `wkStreakFixed(xz, th, fpx, 0.3 - 0.2 * age)`: a per-pixel stretch times world coordinates (km from the origin) turned the foam-age gradient into ~0.6 m bands; now `wkStreakAged` blends two fixed stretches. Rule: never scale world coordinates by a value that varies per pixel. (2) Froude gate `smooth01(0.06, 0.18, Fr)` on the wash, churn and slick (`prepShip`): almost nothing at a stop, v7 at cruise. (3) Readable V: arm half-angle from the host (`wkH.x`, Kelvin 19.47 deg, Rabaud-Moisy 0.2/Fr rad above Fr 0.59), arm crests with real height 0.25 h_bow (VS + normal), foam on the crest line only, arms gone by 8 L; the Kelvin field e-folds in 5 L. (4) Bow ridge x1.4 taller, x0.7 narrower; history foam from slopes only within ~0.6 B of the side, bow-wave foam within ~0.75 B (no beige stain). (5) Past the 1.5 km foam history the stern wash comes from `wkFarWash` (analytic, same seed/decay/spread), so the wake shows from 1-2 km. The open-sea whitecap flakes are the base ocean foam (`v5Foam`), not the wake.
