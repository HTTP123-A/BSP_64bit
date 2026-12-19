# Ship wake and bow wave with weight (design proposal, 15/12/2026)

Status: **design only**. Nothing built, nothing run, no existing source changed. All new features default OFF.
Reference pictures: `C:\BSP\CONTEXT\reference\ship_wakes\` (60-64 World of Warships, internal reference only; 65-67 real photos of Iowa and Arleigh Burke).

## Tóm tắt (cho chủ dự án)
- Hiện tại vệt tàu là **dải texture 2D** (`foamnew0x.dds`, `foamship2.dds`) do exe vẽ vào một texture nhìn từ trên (kênh "spray" của ShadowTexture), rồi shader biển chỉ **trộn màu trắng** vào. Không có độ cao, không có pháp tuyến, nên trông như dán lên mặt nước.
- Đề xuất 5 bước, mỗi bước bật/tắt riêng trong ini, mặc định TẮT:
  - **S0** gửi danh sách tàu (vị trí, hướng, tốc độ, dài, rộng) từ game sang renderer DX11.
  - **S1** (bước nhỏ nhất mà đã đẹp hơn rõ): trong shader biển V5, vẽ thêm bọt mũi tàu, bọt dày hai bên mạn, hai đường chữ V Kelvin (19,47°) bằng pháp tuyến + bọt. Chỉ sửa pixel shader, khoảng 0,1 ms.
  - **S2** nâng/hạ lưới nước thật: sóng mũi dựng lên, nước lõm quanh thân, sóng Kelvin có độ cao.
  - **S3** texture bọt "có trí nhớ" (bọt tồn tại, trôi và tan dần 20-40 s), thay dải texture cũ.
  - **S4** bụi nước ở mũi theo tốc độ và độ động của biển.
- Tổng chi phí mục tiêu ≤ 0,6 ms GPU trên laptop RTX (60 fps vẫn giữ được trong trận lớn).

---

## 1. How the wake is made today (findings)

### 1.1 Effect definitions (data)
- `out\game\scripts\datatables\autoload\effects.lua`: each ship class has `BowWave_<class>` and `SternWave_<class>` entries
  (e.g. `BowWave_fletcher` at line 25233, `BowWave_Cleveland` 18469, `BowWaveBig` 12501). Each one is a stack of components of
  `["Type"] = "WaterTracer"` with `TextureFile` `foamnew01/02/03.dds` or `foamship2.dds`, a `Width` curve over life, `Alpha` curve,
  `Lifetime` (~4 s), `StartSpeed`/`StopSpeed` (3 m/s), `HeightScale`, `FitToWater = true`. `Obsolete*BowWave` entries are unused.
- Textures: `out\game\effects\watertracer\foamnew01..03.dds, foamship2.dds, foamcurve02.dds`; ocean foam: `out\game\effects\foam\*.dds`.

### 1.2 Exe code (C++ port in our tree)
- Effect part type 4 (`kFoamPart`) = foam trail: `src\game\effects\effect\cpp\trails.h:132-200`
  (`startFoam`, `waitForSpeed`, `stopWhenSlow`, `updateFoam` at line 173). Registered in `src\game\effects\effect_cpp.cpp:193-196`
  over the exe rows `0x872790 RegisteredType4Effect_Update`, `0x872020 _Complete`, `0x872080 _SetAlpha`, `0xBA9A90 Tracer_SetWidthEndpoints`.
  The old exe patch **WAKE_STOP at 0x872B3F** (inside 0x872790, `PATCHES.tsv` line 117) stopped the trail breaking when a ship paused.
- Trail object: `FoamTrail` (0x7AC bytes) created by `0xBAD6F0`, stepped by `0xBAABB0 stepFoam(world, time, place, movement, strength, value)`
  (`src\game\effects\effect\cpp\game_calls.h:194-211`). Layout of the point ring: `src\game\animation\anim_cpp\water_trail.h`
  (`BSP_SkinedWaterTracer_*`: ring of `TrailPoint {x,z, direction, time, way, width L/R, alpha}`, new point every `pointDistance`).
- Speed and strength fed to the trail: `PointEffect::value050` (strength per speed), `value054` (speed), `movement`
  (`game_types.h:128-130`). The trail lies flat on the water: points are 2D (x, z).

### 1.3 Shaders (what the trail draws into)
- `out\game\shaderfx\ocean\watertracerskined.shfx` / `watertracerstatic.shfx`: skinned ribbon (40 bones in `BoneData0/1`: x, z, heading,
  width, time). PS writes **R = luminance, G = alpha** with `COLORWRITEENABLE = RED+GREEN` into the top-down **ShadowTexture** (projected
  with `cFunnyMatrix`). So the wake is a 2D picture in a render target.
- `oceanfoam.shfx`: procedural crest foam written to **B** of the same ShadowTexture (`COLORWRITEENABLE_BLUE`).
- `watertracerdisp.shfx`: a displacement variant (PipeID 1) that writes `G` and `A` additively (`H = cos(|U|*2.3*pi) * cDisplacementScale * fade`).
  It is **not referenced** by the current tracer data as far as found; it shows the original developers tried trail displacement. To verify.
- `ocean_vertexsampler.shfx` (the sea the game draws): projected grid, `Position = lerp(cCorner0..3, U, V)`, vertex displacement from
  `DisplacementTexture` sampled at grid (U,V) (the exe's 64x64 FFT, `B95xxx`: `kBuildSpectrum 0xB95750`, `OceanSpectrum_Advance 0xB95D30`,
  `src\game\ocean\ocean_types.h:174`). Grid size **128 x 256** vertices (`src\game\ocean\field_life.cpp:36`).
  Pixel shader: `Foam = ShadowTexture.b`, `FloatingPixel = ShadowTexture` at the displaced position, then
  `result = lerp(result, FloatingPixel.r * Shadow * cSprayTint, FloatingPixel.g); result += Foam * Shadow;`
  -> **the wake only changes colour**: no height, no normal, no lighting of its own. This is the "painted 2D" look.

### 1.4 Host DX11 ocean (what we control)
- `src\x64\renderer\src\host_dx11\bsp_r4host.cpp:387-392`: with `[v] ocean_v5=1` the PS of `ocean0F3/0T3` and
  `ocean_vertexsampler0F3/0T3` is replaced by `PS_OceanV5` (`ocean_v5\ocean_v5_game.hlsl`). The VS is still the game's (translated).
- `bsp_r4host.cpp:1322-1460` (`namespace v5`): extra inputs bound only for the ocean draw: `b2 = cbV5`, `t12` wave tile, `t13` slope/J/foam
  from `CS_SurfaceV5` with **ping-pong foam decay** (the same pattern we need for the foam history, S3).
- `ocean_v5_game.hlsl:33`: `T1 = ShadowTexture (a = shadow, b = wake/crest foam, rg = spray)`.
- Free slots: `b3`, `t14..t15`, `s13`.

### 1.5 Ship data the renderer would need (32-bit side, game addresses)
| Value | Where |
|---|---|
| Ship list | `game = [0xE188A8]`, `world = game+0x19CC`, `world+0x18` = 0x61 unit chains `{count, last, first}`, chain **6 = ships** (`src\game\ai\units.h:122-152`, `src\game\script\lua_cpp\game_types.h:196-203`). Node `{next, previous, unit}` |
| Controller | `ctrl = [unit+0x1018]` (`src\game\features\ship_law.h:33`) |
| Pose + position | `body = [ctrl+0x2C]`, `body+8` = 3x4 rows r0, r1 (up), r2 (forward), position (`ship_law.h:33-52`, `shk::Rec::body`) |
| Velocity, angular velocity | `mot = [body+4]`: `mot+0` v (3 floats), `mot+0xC` w (`ship_law.h:52`) |
| Class | `cls = [unit+0x538]`: length `+0xA0`, width (beam) `+0xA4`, height `+0xA8`, mass `+0xB0`, topSpeed `+0x500`, turnRate `+0x4F8` (`src\game\ships\ship_types.h:105-130`) |
| Ship top speed (with damage) | `unit+0x9C0`; power-up adjusted: `0x80FC30 topSpeedOf` (`src\game\ships\helm.cpp:96`) |
| Rudder (smoothed) | `ctrl+0x80` |
| Dead / submarine | `unit+0x5D` dead; `vcall(unit, 0x5C, 8)` = submarine (`ship_law.h:58-60`); submerged depth: `unit+0x100` hull Y |
| Sea state | wave height `[0x109FF00]`, choppiness `[0x109FF04]`, rain `[0x109FF08]` (`ship_law.h:110`) |
| Per-frame hook | `0x4C40A0 Game_UpdateInMissionSubsystems` (`src\game\script\lua_cpp.cpp:92`) or directly at the end of the render frame before the ring flush |

Draft is not in the class data; use `T = 0.33 * beam` (warships: Fletcher 4.2/12, Iowa 11/33).

---

## 2. Target look (from the references)
- Raised, white **bow wave** that climbs the stem and rolls off both sides (65 Iowa, 67 Burke).
- **Thick white band** along both sides for ~60 % of the length, breaking off at the shoulder (67).
- **Kelvin V**: two cusp lines at 19.47° half-angle (narrower at high Froude), short divergent crests on them, long transverse waves inside.
- **Hull in a trough**: water visibly lower amidships than at bow and stern.
- **Turbulent stern wash** of width ~ beam that widens and lasts tens of seconds (67, 61).
- **Spray** at the bow at speed or when pitching in a sea (65).

## 3. Physics used (simple, cheap)
- Kelvin half-angle: `alpha_K = asin(1/3) = 19.47°`. At high hull Froude number `Fr = v / sqrt(g L) > 0.5` the visible angle narrows about as `1/Fr`
  (Rabaud & Moisy 2013). Our warships at top speed: Fletcher L=110 m, 18.8 m/s -> Fr 0.57; Cleveland 180 m, 16.7 -> 0.40; Iowa 220 m, 17.0 -> 0.37.
  Use `alpha = min(19.47°, 0.20 / Fr rad)` (gives ~19.5° up to Fr 0.59, 17° at Fr 0.68: PT boats only).
- Transverse wavelength `lambda_t = 2 pi v^2 / g`: 10 m/s -> 64 m, 15 m/s -> 144 m, 18 m/s -> 207 m. Wave number `k = g / v^2`.
- Divergent waves on the cusp line travel at 35.26° to the track, wavelength `lambda_c = (2/3) lambda_t`.
- Amplitude decay with distance `x` behind the bow: transverse `~ x^-1/2`, cusp `~ x^-1/3`.
- Bow wave height (stagnation head scaled): `h_bow = min(0.18 * v^2 / (2g), 0.12 * B, 0.25 * hullHeight)`. Fletcher 18.8 m/s: min(3.2, 1.2, ..) = 1.2 m.
  Iowa 17 m/s: min(2.65, 3.96) = 2.65 m. Trough amidships `h_mid = -0.35 h_bow`, stern hump `+0.4 h_bow`.

All terms in ship space: `s` = along ship from stern (-1) to bow (+1) in half-lengths, `t` = across in half-beams, `x` = distance behind the bow (m).

---

## 4. Design

### S0. Ship records to the host (no visual change)
- New 32-bit module **`ship_wake`** in `MOD\agents\sub\autotrain_x\clean\own\fx\ship_wake.cpp` (+ `.h`), registered in `clean\modules.json`
  like `water_rounds` (`{"own": "fx/ship_wake.cpp", "tables": [], "inc": []}`), switch `[wake] enabled=0` (default off).
- Once per rendered frame (after `0x4C40A0`, main thread): walk chain 6, skip dead, submerged submarines and ships slower than 1 m/s with
  no foam left; sort by distance to the camera (`game+0x19FC` camera, position at `+0x120`); keep the **nearest 32**.
- Record (32 bytes, fixed-width, no pointers, same rule as `src\shared\frame_packet.h`):
  `{ float x, z, fwdX, fwdZ, speed (dot(v, r2)), yawRate (dot(w, r1)), length, beam }` plus one header `{count, waveHeight, choppy, time}`.
- Transport: a new r4 ring op `OP_SHIP_WAKE` (next free id after the particle ops `0x1B0/0x1B1` in `src\shared\particle_packet.h`), sent once
  per frame before the ocean draw; the host advertises a capability bit (`R4Header::reserved[r7s::kHostCapsIndex]`, like `kHostCapParticles = 64`).
  If the bit is missing the DLL sends nothing. Ring cost: < 1.1 KB per frame.
- Host debug: `[v] ocean_v5_debug=14` draws the hull footprints and wedges in flat colours.
- (Alternative for a quick prototype without the DLL: the host already sees every `watertracerskined` draw; `BoneData0` holds bone x, z,
  heading; bow and stern tracers of one ship give position, heading and length. Fragile; only to test the look.)

### S1. Pixel-shader wake: bow foam, side foam, Kelvin lines (smallest step that already looks better)
- Host: `[v] ocean_v5_wake=0|1` (default 0). When on and records exist, bind `cbWake : register(b3)` = up to **16** nearest ships that are
  in the view (CPU frustum + wedge test) with precomputed: inverse rotation, `L, B, v, k, alpha, h_bow, fade`.
- `PS_OceanV5` gains a function `wake(xz) -> {dh/dx, dh/dz, foam}` summed over ships, each with an early-out bounding test
  (point outside the wedge `x in [-0.1L, 8L]`, `|y| < x tan(alpha) + B` costs ~6 ALU).
  - **Bow foam**: gaussian at `s=+1`, radius `0.6 B + 0.02 v^2`, foam 1.0.
  - **Side foam band**: `|t| in [1.0, 1.0 + 0.5 + 0.05 v]`, `s in [-0.2, 1]`, broken with the existing V5 foam noise (`v5Foam2`, `vnoise`)
    so it is lacy like photo 67, not a stripe.
  - **Stern wash**: band of width `B * (1 + 0.04 x)` behind the stern, foam `exp(-x / (6 L))`.
  - **Kelvin**: normal perturbation only (no geometry yet): transverse `A_t cos(k x)` inside the wedge, cusp ridge
    `A_c exp(-((|y| - x tan alpha)/w)^2) cos(k_c (x cos 35.26° + |y| sin 35.26°))` with `w = 0.08 x + 0.3 B`, and thin foam on the
    first two cusp crests. Fade out over `6 L` and with camera distance > 3 km (where the grid normal is flat anyway, `far1k` in the shader).
  - Add the gradient to `N` before `R` and the Fresnel terms, add foam into the existing V5 foam path (same albedo, same SSS), so the wake is
    lit by the sun and reflects the sky: that is what removes the "painted" look even before geometry moves.
- Keep the game's trail but scale it: `[v] ocean_v5_wake_oldtrail=60` (% of `FloatingPixel.g`), so both do not double the white.
- Cost (laptop RTX 3060 / 4060 class, 1080p, sea ~50 % of the screen ~1 M pixels): bounding tests 16 x 6 ALU + ~60 ALU for the 1-3 ships that hit
  a pixel -> **~0.08-0.15 ms**. CPU: < 20 us.

### S2. Vertex displacement: bow hump, hull trough, Kelvin height
- Replace the ocean **VS** the same way the PS is replaced (`bsp_r4host.cpp:387`, stage 0, names `ocean_vertexsampler0F3/0T3`):
  translate the game VS (lines quoted in 1.3) to HLSL once, then `Position.y += wakeHeight(Position.xz)` (same `cbWake`).
  `FloatingPixelPos` and `ReflectionPos` follow automatically because they use the displaced position.
- Height field per ship (ship space):
  `h = h_bow * G(s - 0.95, t; 0.12, 0.9)` (bow hump, rides up the stem)
  `+ h_mid * E(s; -0.6..0.6) * H(t; 1.6)` (trough along the hull, `|h_mid| <= 0.6 m` so the hull bottom never shows)
  `+ 0.4 h_bow * G(s + 1.05, t; 0.15, 1.2)` (stern wave)
  `+ Kelvin heights` from S1 with amplitudes `A_t = 0.15 h_bow (x/L)^-1/2`, `A_c = 0.25 h_bow (x/L)^-1/3`, clamped at 1.5 m.
- The PS must use the analytic gradient of the very same `h` (S1 already does): the game's normal map knows nothing about our displacement.
- Grid limit: the projected grid has 128 x 256 vertices over the whole view; near the player ship one cell is ~1-4 m, far away 20-50 m.
  The bow hump (width ~B) and Kelvin waves (>= 60 m) are resolved near the camera; far ships keep the normal-only look of S1 (blend the
  vertex term out by grid cell size, computed from `ddx/ddy` of world xz is not available in the VS -> use camera distance, `> 1.5 km` -> 0).
- Physics is not touched: buoyancy and shell splashes still use `0x78CF20` (game heights). The difference is at most ~1-2 m next to hulls.
- Cost: 32 k vertices x 16 ships, ~0.02 ms. Total S1+S2 ~0.1-0.17 ms.

### S3. Foam history render target (foam that stays, drifts and fades)
- Two camera-centred top-down targets, `R16G16_FLOAT` (foam, "age/thickness"), world-aligned, moved in whole texels (clipmap snap, as Crest's
  LOD data): **near 512 x 512 at 0.5 m (256 m)**, **far 1024 x 1024 at 2 m (2 km)**. Ping-pong per target, like `surfSrv[cur]` in `namespace v5`.
- Each frame, one compute pass per target:
  1. **Scroll** by the snapped camera offset (read with offset, outside = 0).
  2. **Advect** by the surface drift (wind direction from the wave spectrum, 0.2-0.5 m/s) plus a small outward push in the ship wedge.
  3. **Diffuse** a 5-tap blur weighted 0.05 (foam spreads), then **fade** `foam *= exp(-dt / tau)`, `tau = 25 s` (stern wash), 8 s for thin
     cusp foam (stored in G as a decay class).
  4. **Seed**: one oriented quad per ship (rasterized or evaluated in the same CS by tile list) writes `max(foam, seed)` with the S1 terms
     (bow, sides, stern wash, cusp crests), scaled by `dt * v`.
- Ocean PS samples both (near overrides far), multiplies by the V5 foam noise for breakup, and drops the analytic side/stern foam of S1 (they now
  come from the history, which keeps the shape of a curved course: a turning ship leaves a curved white band, as in WoWs picture 62/64).
- The game trail (`ShadowTexture.rg`) can then be set to 0-30 % (`ocean_v5_wake_oldtrail`).
- Cost: (512^2 + 1024^2) x (read 9 taps + write) ~ 1.3 M texels -> **~0.10-0.15 ms**; memory 2 x 2 x (1 + 4) MB = 10 MB.

### S4. Bow spray particles
- Host-side GPU particles (instanced quads with the game's `waterspray.shfx` look; texture from `out\game\particles` / `effects\foam`), so no
  change to the exe effect system and no new `.pes` file is needed for the first version. Later a `.pes` (e.g. `bow_spray_<size>.pes`
  modelled on `waterspray`) can be attached by the DLL through the game's effect system if we want it in the 32-bit renderer too.
- Emission per ship at the stem, both sides: `rate = k1 * max(0, v - 6 m/s)^2 * B` plus bursts when the bow pitches down into a crest
  (`pitch rate = dot(w, r0)` < -0.05 rad/s, needs one more float in the S0 record) scaled by `waveHeight` (`0x109FF00`).
  Initial velocity `0.6 v` outward/up, life 1.2-2 s, gravity, size grows. Cap 4,000 particles total, 400 per ship, distance cull 2 km.
- Cost: simulation CS ~0.02 ms; drawing is overdraw-bound: ~0.1 ms typical, up to ~0.4 ms with the camera at the bow. Cap by screen area.

### S5. Tuning and LOD
- Per-class overrides from the S0 record are enough; no new data tables. Quality preset: `[v] ocean_v5_wake=1` (S1), `2` (+S2), `3` (+S3), `4` (+S4).

## 5. Cost summary (target 60 fps = 16.7 ms, big battle 40-60 ships)
| Step | GPU (laptop RTX 3060/4060, 1080p) | CPU | Memory |
|---|---|---|---|
| S0 records | 0 | ~10 us (32-bit main thread) | 1.1 KB / frame ring |
| S1 PS wake | 0.08-0.15 ms | < 20 us | 1 cbuffer (16 x 64 B) |
| S2 VS displacement | ~0.02 ms | 0 | 0 |
| S3 foam history | 0.10-0.15 ms | 0 | ~10 MB |
| S4 spray | 0.1-0.4 ms | 0 | 4 k particles x 32 B |
| **Total** | **~0.3-0.7 ms** | | |
Cost grows with pixels, not with ship count: only the 16 nearest visible ships are evaluated per pixel; far ships keep the game trail.
Measure with the host perf overlay (`bsp_r4host_perf.inl`, GPU timestamps around the ocean pass) on the Lenovo, mission with the largest fleets.

## 6. Order of work
1. **S0** records + debug view 14 (check positions/headings against the ships, check `speed` in knots in the log). Lenovo only.
2. **S1** (smallest step that looks better): bow foam + side foam + Kelvin normals in `PS_OceanV5`. Compare screenshots with 65 and 67.
3. **S2** VS translation + heights. Check the hull does not show its bottom in the trough and the bow wave does not cover the forecastle.
4. **S3** foam history; then lower the old trail.
5. **S4** spray.
Each step: switch in ini, default 0; old path untouched when 0; log one line at start with the settings, like the V5 pass does.

## 7. Risks
- Grid resolution (S2) near the camera is fine, far away coarse: covered by fading the vertex term with distance.
- Ships in harbours / docked: speed < 1 m/s -> no wake terms, only S3 foam that is already there fades.
- Submarines at periscope depth: keep the game's `TracerPeriscopeWake`; skip records when hull Y < -2 m.
- Shore: wake terms are multiplied by the existing shore fade (`ShoreFadeFactor` / `T6` depth) so no foam on land.
- Multiplayer: visual only, no effect on the simulation.

## 8. References (ideas only, no code copied)
- Kelvin wake pattern (angle, wavelengths): https://en.wikipedia.org/wiki/Kelvin_wake_pattern
- Rabaud & Moisy, "Ship wakes: Kelvin or Mach angle?", Phys. Rev. Lett. 110 (2013) (narrowing at high Froude): https://arxiv.org/abs/1304.2653
- "Sea Surface Visualization in World of Warships" (SIGGRAPH talk entry): https://history.siggraph.org/?p=87572
- Crest Ocean System (MIT licence; camera-centred LOD data, dynamic waves, foam sim): https://github.com/wave-harmonic/crest ;
  talk "Crest: Novel Ocean Rendering Techniques in an Open Source Framework", SIGGRAPH 2017 Advances: https://advances.realtimerendering.com/s2017/
- Tessendorf, "Simulating Ocean Water": https://jtessen.people.clemson.edu/reports/papers_files/simdoc.pdf
- GPU Gems ch. 1, "Effective Water Simulation from Physical Models": https://developer.nvidia.com/gpugems/gpugems/part-i-natural-effects/chapter-1-effective-water-simulation-physical-models
- Screen-space foam (WSCG 2013): https://cg.informatik.uni-freiburg.de/publications/2013_WSCG_screenSpaceFoamRendering.pdf
- Real-time Kelvin/Michell wakes in UE5 (master thesis, Liège): https://matheo.uliege.be/handle/2268.2/25042
- NVIDIA Triton (commercial, feature list only: Kelvin wake + propeller backwash in one pass): https://developer.nvidia.com/triton-ocean-sdk
