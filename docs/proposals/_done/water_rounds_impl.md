<!-- status: done (archived 2026-12-22, finished work) -->
# water_rounds: gun rounds that meet the water (implementation, 15/12/2026)

Status: written and compiled alone (MSVC with the tree's own flags, no errors), **not built into a package, not run**. Default OFF.
Follows `underwater_streaks.md`. Reference: `C:\BSP\CONTEXT\reference\underwater_streaks\`.

## Files
- `MOD\agents\sub\autotrain_x\clean\own\fx\water_rounds.cpp` and `water_rounds.h` (new, not yet committed: `port.py lib` leaves out
  own modules that are not in git, so ad7c must `git add` both files).
- One registration line in `clean\modules.json`, line 307, right after `net_offline`:
  ` "water_rounds": {"own": "fx/water_rounds.cpp", "tables": [], "inc": []},`
- Keep symbol: `x64_keep_water_rounds`.

## Correction to underwater_streaks.md
The rounds themselves do **not** fly on under water. Every gun-round class in the data (arcade and realistic: Bullet, Artillery, Flak) has
`ExplWaterHit = true`. Shot vtable slot 12 (0x6E2580) returns class +74h, so 0x84BF00 ends the round at the water: it kills the round and spawns
`ExplWaterEfx`. Only class 197 (the invisible submarine helper) swims.
The streaks come from the **tracer particle** (Effects[80] / [23], `Type="Tracer"`). 0xB0A110 (`moveTracer`) flies it along its own speed curve
and adds its place to the line through 0xAF2630, whether or not the round still lives. This goes on for up to `BulletLifeTime = 2` s at
800 m/s, with no water test. The traceline shader has no fog and no water clip.

## What is hooked (REPLACE-first rows, module "water_rounds")
| Address | Function | Change |
|---|---|---|
| 0x00AF2630 | NativeTraceline_SetPoint (thiscall line, Vec3*, float; ret 8) | When the newest ring point is above the waves (wave height = 0x78CF20 on `[[E188A8]+19F0]`, as the shell hit test uses) and the new point is more than 0.25 m below: add the surface crossing point through 0xAF22B0, then set the frozen flag +194h (the flag the exe sets when a trace's owner is released). The line ends at the splash and ages out (SegmentLifeTime). It also records the cut for bubbles. Covers particle tracers and EffectTraceLine. |
| 0x006E65F0 | Projectile_ApplyWaterDrag (thiscall bullet, float s; ret 4) | The exe does `v -= v*s` (~560 m run). Now `v *= exp(-k s)`, k = speed/stop. Stop distance: 8 m if class +20h NoGravity (MG/AA/flak), else 10 + DamageMax(+B0h)/20 m, held to 15..40 m. Below 0.5 m/s it rests. Class +4Ch Mass is not used: the data gives artillery 25 or 225 regardless of calibre. Only swimming shells reach this function, so in today's data it is a safety net. Torpedoes and bombs use other functions (0x6E1510 / 0x857480) and are not touched. |
| 0x0084B8C0 | Weapon_ShowImpact (fastcall surface, class; movement, place, along; ret 0Ch) | Same effect choice as the exe, byte for byte (disassembly checked). After a **water** splash it also starts one bubble puff for each trace cut since the last splash, 1.5 m along the round's way below the surface. Limits: at most 24 a second, and a 64-entry queue. The puffs are started on the game thread, never on a particle job. |

Bubble effect: `Effects[63]` "BigBubbles" = `out\game\particles\prop_bubbles.pes` (UnderWater; 0.1 s emitter, rising bubbles that live
1-3 s). It is loaded because bullet class 197 refers to it, but only in **arcade**. In realistic mode effect 63 is not loaded and the puffs
are skipped (retried every 10 s). Another candidate is `splash_underw_bubl_small.pes`, but no effect uses it alone: Effects[53] also has a
depth-charge splash and a ripple.

## Switches (`bin\clean\replace.ini` of the package; no line means off)
- `water_rounds=1` turns all three on. `water_rounds=0` or no line keeps the exe behaviour.
- To turn one part off: `00AF2630=0` (trace clip), `006E65F0=0` (drag), `0084B8C0=0` (bubbles; the cut queue then just fills up and stops).
- `water_rounds_bubbles=N` sets the effect number for the puff. 0 means no puffs. Default 63.

## Test on the Lenovo (owner runs it; not on the main PC)
1. Mission: Pearl Harbor, US side (PT-23; the mission id was not checked), the scene in `pearl_usa_1.webp`. Get the camera under water (dive under a wave or sink),
   and wait for the Kate attack while the ships fire AA. Second check, from above the water: any battle where MG/20 mm fire hits the sea
   (IJN11 works).
2. A/B: play once with no `water_rounds` line (or `=0`), then once with `water_rounds=1`. Screenshot the same view.
3. Expected with 1: no long straight lines under water. Each tracer ends at its splash and fades within ~2 s. A small white bubble puff
   rises under each splash (arcade). Tracers above the water, hits on ships and the splash columns look the same as with 0.
4. Watch for: tracers that vanish too early in very rough sea (then raise kSurfaceMargin in `water_rounds.h`); AA tracers missing after a
   few minutes (line slot reuse, see Risks in underwater_streaks.md); any crash in 0xAF2630/0x84B8C0 (turn that address off and report).
   Frame time should not change: the wave is only sampled for points below 40 m.

## Not done / open
- The tracer's glowing head (`ShowBullet`) is drawn by the line node. After the cut it may stay at the splash point until it fades
  (BulletFadeBegin 1.6 s). If it shows, the next step is to also set the line's +195h/+1A8h end flags (as endTracer 0xB0A840 does). This was
  left out untested because +195h also hides the line.
- No full build, no install (ad7c includes the module in B10.6).
