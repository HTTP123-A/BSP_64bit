<!-- status: done (archived 2026-12-22, finished work) -->
# Proposal: thin bright streaks under water (Pearl Harbor, US, PT-23 camera under water)

Status: proposal only, nothing built or run. Written 15/12/2026.
Reference: `C:\BSP\CONTEXT\reference\underwater_streaks\pearl_usa_1.webp`, `pearl_usa_2.webp`, `NOTES.md`.

## 1. What the pictures show

There are dozens of 1-2 px, perfectly straight, bright white/blue lines. Several of them fan out from a few points
(near the distant ships on the right and above the camera). They run below the seabed horizon and down to the
bottom of the frame. The game draws a line in that place only if it is **below the camera's own height, so under
water**. A depth-test bug would change which lines are hidden, not where they are drawn. The lines are not fogged,
while the seabed and the hulls are strongly fogged.

Not caustics or light shafts: the ocean code (`src/game/effects/ocean/*`, `src/game/ocean/*`) has no caustic or
god-ray pass (grep `caustic|godray|shaft`: nothing). The sand caustics in the pictures are the seabed texture, and they
look different (soft, curved).

## 2. Most likely cause: projectile trace lines keep getting points after the projectile goes under the water

Evidence chain:

1. **What draws a straight, thin, bright, unfogged line:** the `traceline` shader pair
   (`out/game/bin/renderer/analysis/shaders_sm5/traceline0F3.vso.hlsl`, `.pso.hlsl`, reported IDENTICAL to DX9 in
   `shfx_report.csv`).
   - The VS builds a camera-facing ribbon: `width = C[80].x * v3.x + C[85].x`.
   - Its only fade is by the viewing angle: `1 - dot(dir, view)^4`.
   - There is **no fog term and no water clip** in either stage. At distance, a 0.3 m wide ribbon is a 1-pixel line.
2. **Who feeds it:** `NativeTraceline` (ring of 20-byte points `{x, y, z, width, time}`). Its points are added by
   `0xAF2630 NativeTraceline_SetPoint`, which tail-calls `0xAF22B0 AppendPoint`. That function fills straight segments
   of `desc+0x24` metres (layout: `assets/src32/src/modules/world_geo/src/wgeo_trace.h:13-16, 28-112`).
   - `AppendPoint` has **no height test**. It only stops when `+0x194` (frozen, `RibbonModel::mayEnd`) or `+0x195`
     (hidden) is set.
   - Callers:
     - `TraceLineEffectInstance_Update 0x8585D0` = `effect::trails::updateTraceLine`
       (`src/game/effects/effect/cpp/trails.h:85-91`). Every frame it adds the **owner node's world place**
       (`addTracePoint(line, &at, dt)`, `game_calls.h:188`) until the owner is released.
     - `NativeParticleTracer_Update 0xB0A110` (lifted, call to SetPoint at 0xB0A3DF; comments in
       `assets/src32/src/modules/effect/src/fx_lifted.h:45943-46193`). It only integrates its parameters
       (IntegrateLinear/Hermite) and calls SetPoint, with **no water test** either.
3. **The projectiles do go under water:**
   - `src/game/features/weapon64_flight.h:62-68`: at a water crossing, a shell whose class says it does not stop
     at the water (`Virtual(shot, 0x30) == 0`) gets `Virtual(shot, 0x28)` = "goes into the water" instead of a
     splash. Same in `src/game/weapons/hit_test.h:33-39`.
   - In the water (`bullet_flight.h:14-16`, `weapon64_flight.h:81-85`): **no gravity, straight line**, and the speed
     only decays by `v -= v*dt` (time constant 1 s). A 20 mm round at V0 = 800 m/s with FlyTime 1.2 s
     (`out/game/scripts/datatables/classtables/arcade/bulletclasses.lua:1209-1226`, `NoGravity=true`) runs
     800*(1-e^-1.2) ~ **560 m straight under water** before it dies.
   - The bullet's travel effect keeps adding trace points all the way, because the effect follows the shell node.
4. **The trace is long and long-lived:**
   - `Effects[80]` "RED 20mm/25mm" (`out/game/scripts/datatables/autoload/effects.lua:120200+`): `Type=Tracer`,
     `MaxSegmentNum=250`, `MinSegmentLength=20`, `SegmentLifeTime=2`.
   - `Effects[23]` "MachineGunBulletTracer" (`effects.lua:905-946`): `MinSegmentLength=11.34`,
     `BulletLifeTime=2`.
   - So each round that enters the water leaves a straight line of up to several hundred metres that stays 2 s.
   - At Pearl Harbor many AA guns fire at low torpedo bombers (the "2xB5N Kate 1.4 km" marker in both pictures). Many
     rounds miss low and enter the water, and the result is a "net" of lines, fanning out from the firing ships.
5. **Why nobody noticed before:** from above, the ocean surface hides everything under it. The lines show only
   with the camera under water. There they are also not fogged (point 1), so they look much brighter than the fogged
   seabed.

This is game logic that runs as lifted original code (0xAF2630, 0xB0A110 and the shot vtables). **So the original
32-bit game very probably shows the same lines.** It is not a 64-bit rendering bug. The 64-bit DX11 converter keeps
the D3D9 user clip planes (`g_clip` in the VS), so a water clip plane that the original set would still work.

Secondary candidates, ranked lower:
- (b) A 64-bit regression in `Virtual(shot,0x30)` / `+0x74 ExplWaterHit` (read at
  `src/game/weapons/weapon/src/weapon_more5_f.h:199`). This would make far more rounds go under water than in the
  original. It is checked by the count in step 3.2 below.
- (c) Tracer *particles* (`Type="Tracer"` emitters in `explosion_ship_*.pes`, `splash_*_main.pes`) whose heads fly on
  their own after the shell is gone. These are short, so they are an unlikely source of 500 m lines.

## 3. How to confirm on the Lenovo (owner runs it, the agent does not)

1. **Original vs 64-bit, same view.** Original 32-bit BSP (vanilla exe), Pearl Harbor, US side, take PT-23 and let the
   camera go under water (dive under a wave at full speed, or sink). Wait for the Kate attack with ships firing AA. Take
   a screenshot from the same place with the 64-bit build.
   - Lines in both: original game behaviour, so the fix below is an improvement, not a regression fix.
   - Lines only in 64-bit: candidate (b). Check step 3.2 first.
2. **Count water entries** (64-bit, a temporary log, or BSPCHECK in the fix below): count `Virtual(shot, 0x28)` calls
   in `HitTest` (weapon64_flight.h:68) per shot class over one minute of the same scene. Hundreds of 20 mm / MG
   entries per minute means rounds really go under water, so candidate (a) is confirmed.
3. **Data A/B, no code** (in a scratch copy of `effects.lua`, not committed): set `Effects[80]` and `Effects[23]`
   `SegmentLifeTime=0.2` / `BulletLifeTime=0.2`. If the under-water lines turn into short dashes, they are these trace
   lines.
4. With the fix: the same view shows no under-water lines. The tracers above the water look unchanged, and each round
   ends at the water surface where its splash (ExplWaterEfx) is.

## 4. Proposed fix: stop the trace at the waterline (visual only, gameplay unchanged)

Keep the shell's under-water flight, because under-water hull hits are a gameplay feature. Only stop its **trace**
when it crosses the surface. Clamp the crossing point to the surface and freeze the ribbon. Old points then age out
as usual, so the line ends at the splash and fades.

There is one hook point for every trace line: `0xAF2630 NativeTraceline_SetPoint` (thiscall(line)(const Vec3* p,
float t), ret 8). It covers both the projectile EffectTraceLine and the particle tracers.

```diff
--- a/src/game/effects/effect/cpp/trails.h
+++ b/src/game/effects/effect/cpp/trails.h
@@ -57,6 +57,30 @@
 }
 
 // ---- trace line of a projectile
+// 0xAF2630 NativeTraceline_SetPoint (thiscall line, p, t): the exe tail-calls AppendPoint 0xAF22B0 (fastcall ECX line, EDX p, stack t).
+// Added: a line that goes from above the water to below it ends at the surface and takes no more points (mayEnd = +194h, the
+// same flag AppendPoint checks): rounds that dive keep flying (hits below the waterline), their trace no longer runs 500 m under water.
+// A line that starts under water (nothing does today) is left alone. [effects] trace_water_clip=0 turns it off.
+inline float seaHeight(float x, float z) {   // the wave field the shell hit test asks (weapon64_flight.h:17, 0x78CF20 thiscall(field, x, z))
+    const uint32_t field = global<uint32_t>(global<uint32_t>(0xE188A8) + 0x19F0);
+    return field != 0 ? thiscall<float, 0x78CF20>(field, x, z) : 0.0f;
+}
+inline void __fastcall addTracePointAboveWater(RibbonModel* line, Edx, const Vec3* at, float t) {
+    const int32_t n = line->count, ring = line->ribbon->capacity;
+    if (n > 0 && ring > 0 && !line->mayEnd) {
+        const RibbonPoint& last = line->points[(line->first + n - 1) % ring];
+        const float seaAt = seaHeight(at->x, at->z), seaLast = seaHeight(last.at.x, last.at.z);
+        if (last.at.y >= seaLast && at->y < seaAt - 0.25f) {                 // crosses the surface in this step
+            const float k = (last.at.y - seaLast) / ((last.at.y - seaLast) - (at->y - seaAt));
+            const Vec3 cut{last.at.x + (at->x - last.at.x) * k, seaAt, last.at.z + (at->z - last.at.z) * k};
+            fastcall<void, 0xAF22B0>(line, &cut, t);                          // the last point on the surface
+            line->mayEnd = 1;                                                // no more points: the ring ages out
+            return;
+        }
+    }
+    fastcall<void, 0xAF22B0>(line, at, t);                                    // = the exe's SetPoint
+}
 inline TraceLineInstance* __fastcall createTraceLine(const TraceLineDefinition* definition, PointEffect* effect) {
```
```diff
--- a/src/game/effects/effect_cpp.cpp
+++ b/src/game/effects/effect_cpp.cpp
@@ -183,5 +183,6 @@
     X64_GUI_ROW(0xA8A290, CC_FASTCALL, effect::sounds::setChannelPlace, "SpatialSoundChannel_SetAttributes", 0, 0x00),
     X64_GUI_ROW(0xAF1EB0, CC_FASTCALL, effect::trails::updateRibbon, "NativeParticleSubmodel_Update", 0, 0x00),
+    X64_GUI_ROW(0xAF2630, CC_FASTCALL, effect::trails::addTracePointAboveWater, "NativeTraceline_SetPoint", 0, 0x00),
     X64_GUI_ROW(0x859240, CC_FASTCALL, effect::trails::createTraceLine, "EffectTraceLine_CreateInstance", 0, 0x00),
     X64_GUI_ROW(0x859370, CC_FASTCALL, effect::trails::createTraceLineThroughBase, "EffectTraceLine_CreateInstanceSlot", 0, 0x00),
```
Notes for whoever builds it:
- `RibbonModel` (game_types.h:354-366) already maps `ribbon` +184, `points` +188, `first` +18C, `count` +190,
  `mayEnd` +194. `Ribbon::capacity` is +20, the ring size that AppendPoint uses (wgeo_trace.h:13).
- Use whatever `global<>` / `thiscall<>` / `fastcall<>` spelling `effect/cpp/game_calls.h` already uses. `fastcall` with
  (ptr, ptr, float) matches 0xAF22B0's shape (`wgeo_game32.cpp:5`: "AppendPoint really takes EDX").
- Check that `updateTraceLine` (trails.h:85) still calls `addTracePoint` -> 0xAF2630 through the exe address, so it
  reaches the new row. It does today (`thiscall<void, 0xAF2630>`).
- The ocean is `mode=replace` (bsp_ultra.ini [ocean]). If 0x78CF20 does not return the host ocean height, use
  `seaHeight = 0.0f` (sea level is y = 0, see `weapons/gun.h:24`). The 0.25 m margin keeps traces that skim the wave
  crests.
- Optional, same place: count the clips and log a `BSPCHECK trace_water_clips=N` line for step 3.4.

Extra splash: none needed. The shell that dives already triggers its water-entry effect through `Virtual(shot,0x28)`.
If the owner wants one more column of water and foam where the trace ends, call the shell class `ExplWaterEfx` at
`cut`. That belongs in the shell code (weapon64_flight.h:68), not in the trace code. Keep it as a separate change.

Option B (renderer only, if the owner prefers not to touch game code): in `bsp_r4host.cpp`, when the camera is under
water (`WaveField::isUnderWater`, ocean_types.h:107 +0xCC), skip draws that use the `traceline` pixel shader, or
multiply their alpha by the under-water fog. This is simpler, but it also hides tracers that are really above the
water and visible from below, and it does nothing for shallow clear water seen from above.

## 5. Risks

- If a particle-tracer line object is reused without reconstruction, a frozen `mayEnd` would stop the next tracer.
  `NativeTraceline_Construct 0x858260` runs for every new slot (`AllocateSlot` 0xAF3430 then Construct), so this
  should not happen. Check on the Lenovo that AA tracers still show after a few minutes.
- Torpedo and ship foam wakes use `SkinedWaterTracer` / `WaterTracer` (0xBAA670, 0xBADC70), not NativeTraceline, so
  they are not affected.
- Depth-charge / hedgehog splash tracers (`splash_*_main.pes`) whose particles fly downwards from the surface would be
  cut at the surface. That is correct visually.
