# New features (22/12): waves, physics, weapons, own effect slots

Plan row E "Tính năng mới (sóng, vật lý, vũ khí, slot effect riêng)". Sources: ROADMAP.md item 6 ("tên lửa thành phím khác, vũ khí mới, rẽ sóng nước, vật lý đẹp"),
POST_PORT_PLAN.md §3, owner 12/12 (no borrowed effect or slot; every feature owns its own), owner 21-22/12 (realistic inertia, ranges, shells).
Already done and not planned again: missile groups 6 (anti-ship) and 7 (SAM) with a cycle key (weapons/parts/weapon_group_ids.h), wake v8 (fx/ship_wake.cpp),
the kept-effects registry (effects/kept_effects.h + tools/checks/kept_effects.py, 20/12). Rule for every feature: behind its own switch, one path, an automatic check with one plant.
Machines: main PC builds and runs offline checks only; Lenovo flies (hidden, 2-3x); win4060 smoke only, hidden; A40 Linux sim for ship logic without pictures.

## Waves (sóng)
**F2 Sea state you can see: swell and bow spray** (after F1 flies)
- Player: the sea of a rough mission looks as rough as the ships move; a destroyer driving into a head sea throws spray over the bow.
- Exists: ocean spectrum (ocean/spectrum.cpp setAll/setAmplitude), WaveHeight/WindDirection of each scene (50..250, three at 500), sea_motion.h Hs/Tp table (F1).
- Steps: (1) one sea table: the spectrum amplitude and longest wave from the same Hs/Tp as F1, so picture and motion agree; (2) spray: when the bow pitches
  down faster than X and speed > 15 kn, start an own Effects row "SeaSprayBow" (kept_effects.h line, id in the F7 range); (3) check: table bands + plant.
- Effort 8-10 agent-h. Risk medium (looks; ocean_v5 shader reads the spectrum). Test: Lenovo IJN01 + USN15 pictures, owner looks. No 2b needed.

## Physics (vật lý)
**F1 Roll and pitch by hull, heading and sea (built 22/12, branch feat1)**
- Player: destroyers roll 5-10 degrees in a heavy beam sea and pitch into a head sea, battleships stay steady, PT boats bounce in short chop; nothing rolls in a flat sea;
  pause and 2x speed act on it (game clock).
- Was: exe patch WAVEROLL: one 8 s roll and 6.3 s pitch for every ship, from the computer's clock, torque x mass, no heading, no hull size.
- Now: [heel] sea=1 (needs model=1, HEEL2): own/ships/sea_motion.h (Pierson-Moskowitz Hs/Tp from the scene's WaveHeight and choppiness, encounter frequency,
  hull beam/length against wave length, heading to the waves from the ocean wind) drives a roll angle added to HEEL2's phi_c (own IMO period) and a pitch
  torque from the hull's own buoyancy (period 0.5 sqrt(L)). Only + - * / sqrt. Check: tests/ships/sea_motion.py in player.py (bands of the war; plant: every hull the
  bare slope, caught by 3 checks). Default sea=0 until flight SEA1.
- Effort 6 agent-h (done) + flight. Risk low-medium (a wrong sign shows at once as a ship tipping; the switch is off by default). No 2b needed.

**F4 Acceleration and stopping by displacement and shaft power** (owner 22/12)
- Player: Yamato (65,000 t, 150,000 shp) takes minutes to reach 27 kn and coasts long; a Fletcher (2,500 t, 60,000 shp) jumps; reversing is slower than ahead.
- Exists: drive 0x92D300 in own/ships/hydro.cpp (accel/retard per class), turn_loss.h, scale_cpp speed tables (k = 0.62).
- Steps: (1) data: tonnes, shp, top speed per class (historical table beside ranges.tsv); (2) a = (P eta / v - R(v)) / (m (1 + added mass 0.1)), R from top speed;
  compressed by the scale factor so a battle stays playable; (3) check: time to 90 % speed per class in historical order + plant (swapped tonnes).
- Effort 8-12 agent-h. Risk medium (AI formation keeping uses speed). Start the data now; code after scale_cpp merges. No 2b needed.

## Weapons (vũ khí)
**F5 Shell kinds in play: AP / HE / SAP / APHE with hull zones** (needs 2b: weapons go 64-bit there)
- Player: a key cycles the shell kind of the main guns; AP goes through belts, HE starts fires on light ships; the HUD shows the kind.
- Exists: branch scale_cpp 81f85c118 (shell kinds, flat fire, shown km behind [scale_fire]), branch damage_model dba233496 (zones, 205 armour rows, ricochet/overpen).
- Steps: merge both after 2b; own hit effects per kind (F7 rows, no borrowed bullet effect); HUD letter; check per kind against the armour table + plant.
- Effort 12-16 agent-h. Risk high (damage balance). Test: Lenovo USN15, IJN30 (big gun missions).

**F6 Hedgehog / K-gun anti-submarine weapons** (needs 2b)
- Player: US destroyers and DEs from 1943 throw a 24-bomb Hedgehog ring ahead (contact fused), K-guns throw charges to the sides.
- Exists: shot kinds table (kShotKindCount 21, missile 0x14), depth charges of the game. Steps: shot kind 0x15, class rows, own splash effects (F7), AI use.
- Effort 12 agent-h. Risk medium. Test: Lenovo submarine missions (USN11, IJN10).

## Own effect slots (slot effect riêng)
**F7 Own-slot rule (code done 22/12, feat1; data step waits for B20 in main)**
- Player: nothing visible, except an AAM that hits the ground now shows a small ground blast instead of a cockpit tick. A feature's effect no longer
  hangs on an unrelated bullet (the Midway boost exit(1) of 12/12).
- Done: kept_effects.h kFeatureEffectFirst..Last = 950..999 for new feature rows + kOlderFeatureEffects {714, 716, 724, 900-903}; kept_effects.py
  fails on a class field that names a feature effect or is a preload in disguise (comment), and on a feature-range row that is not kept; the 23 borrows
  from before (bullets 82, 176, 184, 186, 188, 194, 197, 203, 1008, 1009; all their effects are kept) are listed in kept_effects_borrows.tsv with their fix.
  Plants: 716 in a class field, a preload comment, an unkept row 960. Sounds: features play sounds only through effects (Sample parts): same list.
- Left: `python -B tools/checks/kept_effects.py --fix C:/BSP/BSP_Source/assets/tables` once the build that packs those assets has kept_effects.h
  (BSP_Source is on mslfix 18/12, without it: there the borrows still load the AAM tones and the afterburner), then empty the tsv. Dry run on a copy: 23 of 23, line ends kept.
- Test: offline check (done); one Lenovo F-14/F-15 mission after the data step (lock tone, afterburner flame, AAM into the ground).

## Order
F1 (done, fly SEA1) -> F7 (code done, data step) -> F2 (design: sea_state_f2.md) -> F4 (data now, code after scale_cpp) -> after 2b: F5, F6.
Flight SEA1 (Lenovo, hidden, 2x): [heel] sea=1; IJN01 (calm-usual sea) and ijn_23_def_fiji (WaveHeight 500, the roughest scene) 300 s each; look: destroyers roll more than battleships,
no ship tips or shakes, submarines dive normally; log line "hydro: sea by hull". Pass -> sea=1 by default.
