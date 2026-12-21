# F2 design: the sea you see is the sea the ships feel, and bow spray (22/12)

Part of NEW_FEATURES_1222.md. Build only after flight SEA1 has passed F1 ([heel] sea=1). Waves heading; no 2b needed.

## Today
- Picture: a Phillips spectrum on a 64x64 grid (own/ocean/spectrum.cpp strengthOf: amplitude x edges x wind alignment / k^4), one patch of the
  scene's layer size (about 125 m), tiled; ocean_v5 adds detail in the shader. The scene's WaveHeight (50..500) is the spectrum amplitude, not metres.
- Ships: the game's buoyancy samples that field at the hull elements (small heights: ships hardly move by it), plus F1 (sea_motion.h: Hs, Tp,
  slope from WaveHeight and choppiness; direction from the spectrum wind via ocean/sea_state.h).
- So picture and motion come from the same two scene numbers through two unrelated formulas. Nothing sprays at the bow in a head sea.

## Steps
1. One sea. ocean/sea_state.h gets `Sea now()` (sea_motion.h seaOf(sizeOf(...)) + direction); heel.cpp and the new parts read only that.
2. Measure before changing. Offline, from the game's own spectrum for every scene (the A40 sim already builds it: bsp_linux_sim SEA=<scene>):
   Hs_seen = 4 x std. deviation of the 64x64 heights x heightScale, longest wave = patch size. Table: scene, WaveHeight, choppiness, Hs_seen, Hs of F1.
3. Match, behind [ocean] sea_match=1 (default 0): one scale on setAmplitude so Hs_seen = Hs of F1, limited to 0.5..2x of today's picture
   (the owner judges the look). Longer swell (Tp 7-10 s means 76-156 m waves) needs a patch of at least 1.2 wave lengths: setPatch, its own
   switch sea_patch=1, only if the tiling does not show. When the field gets taller the game's buoyancy moves the ships more by itself:
   F1's sea_scale is then lowered by the same check (step 5) so the sum stays in the F1 bands.
4. Bow spray, behind [heel] spray=1: from F1's pitch state each step, bow speed into the water v_b = -pitch rate x L/2;
   spray when v_b > 1.5 m/s, forward speed > 8 m/s and a head or bow sea (cos mu < -0.3); at most one per ship every 2 s, only ships within
   3 km of the camera, at most 16 at a time. Effect: its own Effects row 950 "SeaSprayBow" (feature range of kept_effects.h, a kKeptEffects line;
   the particle file may be an existing splash .pes: a file is data, the row and number are the feature's own). Started at the bow
   (front x 0.45 L, up to the deck) the way aam_lock.cpp play() starts its tone.
   Thread: hydro.cpp runs in the physics jobs; the start is queued and made on the main step as fx/water_rounds.cpp does with its bubbles (check
   that path first; never start an effect from a worker).
5. Checks (one plant each): sea_motion_test.cpp: spray bands (Fletcher at 30 kn into Hs 3 m sprays every 5-15 s, Iowa at 25 kn rarely, beam sea
   never; plant: spray without the heading term); a sea table check on the step 2 table (Hs_seen within 25 % of F1 with sea_match=1;
   plant: amplitude x3); kept_effects.py already fails a feature row 950 that is not kept.

## Effort, risk, test
- 8-10 agent-hours: step 1-2 2 h, step 3 2 h, step 4 3 h, checks 2 h.
- Risk: medium. The look of the sea (owner decides), shader tiling with a larger patch, effect cost in a big battle (caps above).
- Flight SEA2 (Lenovo, hidden): IJN01 and ijn_23_def_fiji with sea=1, sea_match=1, spray=1; pictures of a destroyer in a head sea at full speed
  from the ship camera and from 1 km; frame time against SEA1. win4060: smoke only.
