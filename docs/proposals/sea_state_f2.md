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
   3 km of the camera, at most 16 at a time. Effect: its own Effects row 952 "SeaSprayBow" (feature range of kept_effects.h, a kKeptEffects line;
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

## Decisions 22/12 (B20.6, finishing F2)
- **One sea = the sea the picture shows.** The picture of a scene is its spectrum: Hs_seen ~ 0.117 x sqrt(WaveHeight) x HeightScale (263 scenes,
  log error 6 %); F1 reads WaveHeight x sqrt(choppiness) and never HeightScale (0.5..4, set by the scene makers for the look). Hs_seen / Hs_F1 spans
  0.75..10 (median 2.8): no single sea_hs and no clamp the look allows (0.5..2) can bring every picture to F1. Raising sea_hs to ~3 would break F1's
  Beaufort bands (WaveHeight 500 rain: Hs 17 m). So: sea_hs stays 1.2 (F1's realistic aim, Hs 0.5..2.5 m in usual scenes); [ocean] sea_match pulls
  the picture towards it within 0.5..2 of its own look, field.cpp tells what it then shows (sea_state.h shownHs) and heel.cpp moves the ships by
  that (feltOf). The ships feel Hs 0.48..4.5 m over all scenes (median 1.7, WMO sea states 2-5); in 90 scenes the picture reaches F1 within 25 %.
  sea_table now checks: ships' Hs within 25 % of the picture in every scene and in 0.2..6 m; plants: amplitude x3 after the match, ships by F1.
- **Spray: an irregular sea.** One sine made a Fletcher spray on every encounter (4.05 s). Each plunge now has a Rayleigh size r (Longuet-Higgins
  1952; Ochi 1964 used the same law for slamming / deck wetness per encounter), mean square 1 since F1's sine is a typical wave (slope 0.6 of the
  steepest, near the rms 0.71 of a sine); spray when r x v_b > 1.5 m/s. Fletcher 30 kn into Hs 3 m: every 8.1 s (9 hulls 6.4..11.1 s), Iowa 0,
  beam 0. The 5-15 s band is unchanged. Plant 3: every plunge as hard as the sine.

## B20.8: on by default, and the spray seen in a game (22/12)
- [heel] sea=1, spray=1 and [ocean] sea_match=1 are ON by default since B20.8 (owner: ships pitch and roll in rough seas). This changes play:
  ships heel and pitch with the sea they show, and a fast ship into a head sea throws bow spray (Effects[952]).
- "hydro: sea spray summary at <t> s" (every 60 s) says what the rule met. Flight SPRAY_B208 (win4060, IJN23 Fiji, Hs felt 4.50 m, four
  Mutsuki at 34 kn into the waves from 30 s, tools/win4060/flights/SPRAY.sh): 944 plunges in 240 s, 136 of them fast into a head sea, 101 asks,
  51 sprays started (50 more were farther than 3 km from the player's unit), 0 over the cap; frame time 17.2 ms mean, worst 10 s 20.1 ms.
- Why SEA2 (B20.6) saw none: in the first 60 s of IJN23 the 216 plunges were all of ships slower than 8 m/s or not heading into the sea
  (the summary says "0 of them"); the rule only fires for a fast ship into a head or bow sea, as meant.
