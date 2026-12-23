# AA gunfire sound (AAMIX_1222): what real AA sounds like, why ours was harsh, what changed

Owner's request (22.12): the guns still sound harsh and chaotic when many types fire together, worst on ships with a lot of AA. Learn what massed AA really sounds like, then make it pleasant and believable.

Branch `aaaudio` (from `b20rel`). Code: `src/x64/imports/audio/aa_mix.h` (all the decisions), `src/x64/imports/fmod_events.h` (applies them in the game), `src/x64/imports/audio/au_engine.cpp` (AA bus node, beds), `src/x64/imports/audio/au_limiter.h` (master limiter from `l20_1`/`linux_m1` `e365f05a3`, with a new meter). Offline A/B: `tools/aa_audio/` (`aa_render.cpp`, `aa_ab.py`, `fev.py`).

## 1. How real WWII AA sounds (research)

No recording or sample was copied. The bed is made from the game's own waves, so there are no third-party sound credits.

| gun | rate (one barrel) | character | how to reproduce it |
|---|---|---|---|
| 40 mm Bofors (US twin/quad, RN) | ~120 rpm cyclic, 80-90 practical, clips of 4 | a slow, even **thump-thump** with a hard low "pom", a short crack and a long rolling tail. The IWM film catalogue describes it as slower and more regular than the Vickers pom-pom. | the rhythm must stay audible: transient per shot, tails shared |
| 2-pdr Vickers "pom-pom" (RN octuple) | ~96-115 rpm | the name comes from its "pom-pom" sound: a lighter, busier chug, 8 barrels interleaved | like the Bofors, with denser shots |
| 20 mm Oerlikon | 450 cyclic, 250-320 practical, 60-round drum | a fast, dry **rattle-crack**, bright up close, then bursts and pauses for drum changes | loop while firing + end tail; bursts |
| 25 mm Type 96 (IJN) | 200-260 cyclic, ~110-120 practical, 15-round magazine | rattly and harsh, with heavy blast and vibration (crews disliked it); short bursts and frequent magazine pauses | as the Oerlikon, with shorter bursts |
| 1.1"/75 "Chicago piano" | ~150 cyclic, ~100 practical | a medium-rate hammering, between the 20 mm rattle and the Bofors thump | (no own wave in the game) |
| 5"/38 DP, 12.7 cm Type 89 | 15-22 rounds a minute | a heavy **boom** with pressure you feel, then a long rumble off the sea | big-gun family, ducks the AA |
| 12.7 mm MG | 450-600 | thin, fast chatter, low level next to cannon | - |

Rates come from navweaps, gathered in `tools/gun_sound/AA_RATES.md`.

**Distance.** Air absorbs high frequencies roughly in proportion to range (ISO 9613-1). At 20 °C and 50 % RH it is about 5 dB/km at 1 kHz, a few tens of dB/km around 4 kHz and about 160 dB/km at 10 kHz. Beyond a few hundred metres a gun loses its crack and keeps its thump. The sea surface and other hulls add early reflections (tens to a few hundred ms of path difference) and a rolling tail. Cracks dominate up close; booms and rumble dominate far away.

**Massed AA, as heard in film and newsreel footage (Midway 2019, Greyhound 2020, wartime newsreels, ship museum firing days).** Mixes rebuilt from these present a **rumbling bed** of overlapping fire. On top of it sit a few **distinct close guns**, the ones near the camera, whose rhythm you can follow. Mixers keep big-gun booms clear by pulling the AA down for a moment. Nobody plays every barrel at full level: at around four close voices per gun type the ear stops hearing more as louder and starts hearing them as noise.

**Game-audio practice.** A weapon sound is layered: transient, body, distance layer, tail. Tails and distance layers are handled separately from the shot. Voice limits come with priorities: near and new voices win, and old tails hand over. Dense fire is a loop or bed whose level follows the amount of fire, not N copies of one sample. Splice describes layering in "How to design a weapon sound for video games" and dynamic mix design in "How to design a dynamic game audio mix". Audiokinetic covers voice design.

Sources:
- [navweaps](https://navweaps.com/) (see AA_RATES.md)
- [Bofors 40 mm (Wikipedia)](https://en.wikipedia.com/wiki/4_cm_Flak_28)
- [IWM film: Bofors guns in action](https://film.iwmcollections.org.uk/record/23693)
- [ISO 9613-1](https://www.iso.org/standard/17426.html)
- [Atmospheric absorption demo](https://dougjam.github.io/demos/atmospheric-absorption/)
- [Splice: weapon sound design](https://splice.com/blog/design-weapon-sound-video-games/)
- [Splice: dynamic game audio mix](https://splice.com/blog/dynamic-game-audio-mix/)
- [Audiokinetic: voice design](https://audiokinetic.com/en/a-speed-run-through-the-world-of-voice-design)

## 2. How our mix worked, and why it was harsh (measured)

Path: the AA effects rows (`effects.lua`, GUNSND_1217) use FMOD **events** in `sound\events\planes.fev`. Our event system (`fmod_events.h`) plays them on the 64-bit mixer (`au_engine`, miniaudio). The chain then runs the System compressor from `soundsetup.lua` (-2 dB, 15 ms attack) and the master limiter (instant attack, 150 ms release).

- Every **shot of every barrel** is a new event instance with a full voice. `muzzle_bofors` waves are 2.7-3.6 s long (crack + tail). `maxPlay 30` per event is shared by all ships, so one quad Bofors mount fills the 30 voices alone (`gun_sound.py check`: "saturated by ONE mount"). The rest are **stolen**: 1741 voice cuts in 30 s of the Fletcher scene, 2624 in the Bofors scene. These cuts are part of the "chaotic" feel.
- Loop guns (Oerlikon / Type 96, `muzzle_oerlikon`): one looping voice per mount at full level, 30 at a time. Yamato's 24 triple mounts plus escorts reach the cap.
- **Same step, same sample**: barrels of a mount fire in the same 0.05 s logic step and start on the same sample. This gives +6 dB and comb filtering (a phasey, metallic edge).
- **No distance EQ** for events: the event curves only lower the level, so an 800 m Bofors is as bright as one at 50 m. The `Distance1..4` groups in `soundsetup.lua` (20/15/10/8 kHz) never apply to events.
- **Limiter pumping**: the sum sits far above full scale (peaks 2.4-2.9). The limiter is down 2.5-3 dB on average and up to 9 dB, **99 % of the time**. Everything, AA included, pumps and flattens: crest factor 9 dB, loudness -7.7 to -7.9 LUFS. This matches the in-game meter on big (IJN11 night battle peaks 2.6-2.9, `e365f05a3`).
- The 5-inch / 12.7 cm booms alone drive the limiter 96-99 % of the time in the Fletcher and Ten-Go scenes (16 to 18 mounts firing, 30 voices of long booms).

Measurement: `tools/aa_audio/aa_render.cpp` drives the **real engine** (`au_engine.cpp` + miniaudio, nrt), the System compressor and the master limiter. It uses the game's own banks (read only) and reads `planes.fev` the way `fmod_events.h` does: group per instance, max-playback stealing, level, pitch and distance-curve rules. The new mix is the same `aa_mix.h` the game uses. The scenes are fixed: the camera sits 170 m behind and 45 m above own ship; shots follow the rates in AA_RATES.md, quantised to the 0.05 s logic step. Loop guns fire in 2.5-5.5 s bursts.

### Before / after (30 s each, `python -B tools/aa_audio/aa_ab.py ab 30`)

| scene | mix | LUFS-I | peak before limiter | limiter active | > 1 dB down | mean / max GR | crest | voice cuts (max playbacks) |
|---|---|---|---|---|---|---|---|---|
| Fletcher (3 DD + land 25 mm) | old | -7.9 | 2.66 (+8.5 dBFS) | 99.4 % | 89.0 % | 2.5 / 8.5 dB | 9.4 dB | 1741 |
| | **new** | -14.6 | 1.09 (+0.8) | 1.4 % | 0.0 % | 0.2 / 0.8 dB | 16.0 dB | 0 |
| Ten-Go (Yamato + 4 escorts) | old | -7.7 | 2.88 (+9.2) | 99.0 % | 97.2 % | 3.1 / 9.2 dB | 9.0 dB | 271 |
| | **new** | -12.9 | 1.13 (+1.1) | 13.4 % | 0.0 % | 0.1 / 1.1 dB | 14.2 dB | 92 (loops: muted ones) |
| 17 quad Bofors | old | -10.3 | 1.30 (+2.3) | 76.7 % | 3.0 % | 0.2 / 2.3 dB | 11.2 dB | 2624 |
| | **new** | -17.0 | 0.64 (-3.9) | 0 % | 0 % | 0 | 13.8 dB | 3 |

Spectrum (octave bands relative to the whole mix, `aa_ab.py spectrum`). Low end unchanged; 4 kHz -2..-4 dB; 8 kHz -6..-8 dB; 16 kHz about -13 dB; share above 2 kHz 1.6-3 dB lower:

| file | 63 | 125 | 250 | 500 | 1k | 2k | 4k | 8k | 16k | >2k |
|---|---|---|---|---|---|---|---|---|---|---|
| fletcher_old | -4.8 | -4.2 | -9.7 | -11.0 | -13.1 | -17.5 | -22.8 | -30.7 | -38.2 | -18.9 |
| fletcher_new | -4.9 | -3.7 | -10.0 | -11.3 | -14.0 | -19.1 | -26.3 | -38.9 | -52.2 | -21.9 |
| tengo_old | -4.6 | -4.7 | -9.8 | -11.7 | -13.8 | -18.4 | -24.1 | -31.3 | -39.9 | -20.0 |
| tengo_new | -4.5 | -4.1 | -9.9 | -11.8 | -14.1 | -19.0 | -25.9 | -37.2 | -50.4 | -21.6 |
| bofors_old | -4.4 | -4.0 | -10.7 | -14.7 | -16.9 | -20.0 | -24.1 | -29.9 | -41.6 | -20.6 |
| bofors_new | -3.9 | -4.7 | -10.9 | -15.1 | -17.7 | -21.6 | -26.8 | -36.9 | -53.7 | -23.1 |

The new mix is 5-7 LU quieter in integrated loudness, because the old one was crushed against the limiter. To compare fairly, listen to `*_old_loudness_matched.wav` (the old mix turned down to the new one's LUFS).

## 3. The fix (aa_mix.h, applied in fmod_events.h)

1. **Voice pool per gun family per ship.** A "cluster" is instances of one family within 120 m of each other.
   - One-shots: at most `aa_voices` (4) audible at a time. A new shot hands the oldest voice over with a 70 ms fade; its tail is carried by the bed.
   - Shots within 25 ms of the previous one in the same cluster **merge** into it (+1 dB, at most +3 dB). This removes the same-sample stacking and the comb.
   - Across all ships: at most 3 x cap one-shots per family. The farthest settled voice goes, or the new shot if it is the farthest.
   - Loops: the nearest `aa_voices` loops of a cluster sound (2 x cap for the whole family). The others run at gain 0 with an 80 ms fade and are counted for the bed.
   - Big guns (5", 8", 14", Yamato, bombardment) use the same pool: the two barrels of a turret in one step make one voice.
2. **Massed-fire bed.** One looped channel per busy cluster, placed at the cluster.
   - Level `BedLevel(guns firing)` = 0.3 x (1 - e^(-guns/4)): zero with no guns, monotonic, saturating. Smoothed with 0.25 s attack and 0.8 s release.
   - "Guns firing" = shots in the last 1.2 s divided by the per-gun rate (one-shots), or the number of live loops.
   - The bed wave is made at load from the family's **own game waves** (`SynthBed`): 6 s, 9-20 shots/s, each shot with its own pitch (±7 %) and level (0 to -9 dB), wrapped so the loop has no seam, low-passed at 1.4-2.2 kHz and set to -18 dBFS RMS.
   - No new files and no changed game files: the game folder is untouched.
3. **Distance EQ.** Each voice and each bed gets a LowpassSimple filter (the FMOD "simple" low-pass the game already uses) at `DistCutoff(d)` = 22 kHz x (60/d)^0.8, kept between 0.9 and 22 kHz. That gives full band below 60 m, 13 kHz at 100 m, 5.5 kHz at 300 m, 2.1 kHz at 1 km and 1.2 kHz at 2 km.
4. **AA bus** (`au_engine` FxNode type 1001; AA voices and beds pass through it, big guns do not):
   - a first-order high shelf of -4 dB above 4.5 kHz, which softens the cracks;
   - a short two-tap **sea echo** (95 ms and 230 ms, crossed L/R, low-passed at 1.8 kHz, wet 0.16);
   - **ducking**: -5 dB while a big gun fires within 2.5 km (0.25-0.4 s hold, 10 ms attack, 250 ms release, smoothed in the audio thread).
5. **Headroom.** Trims: one-shot AA -4 dB, loop AA -7 dB, 5" -8 dB, 8" -4 dB, heavier guns -3 dB. These come on top of what the pool removes. The limiter now works rarely and lightly (table above).

Randomisation was already there: the event's whole-semitone random pitch, ±7 % per wave, and a random choice among 2-3 waves. Merging and handover remove the machine-gun effect of identical, phase-aligned starts.

## 4. Keys and checks

`boot\live.ini` (lines `key=number`, may sit under an `[audio]` header). The environment wins, for tests.

| key | env | default | meaning |
|---|---|---|---|
| `aa_mix` | `G64_AA_MIX` | 1 | 0 = the old mix, bit for bit (nothing of AAMIX runs) |
| `aa_voices` | `G64_AA_VOICES` | 4 | voices per gun family per ship (1..16) |
| `aa_bed` | `G64_AA_BED` | 1 | massed-fire bed |
| `distance_eq` | `G64_DISTANCE_EQ` | 1 | distance low-pass |

The log line `AA mix: aa_mix=1 aa_voices=4 aa_bed=1 distance_eq=1` appears on the first AA event.

`python -B tools/aa_audio/aa_ab.py build && python -B tools/aa_audio/aa_ab.py check` gives **AAMIX CHECK PASS**:
- **Voice cap** respected in all three scenes (max audible per cluster = 4). Plant `G64_AA_PLANT=unlimited`: max audible 30, **CAUGHT**.
- **Limiter** in the barrages: more than 1 dB down < 1 % of the time and max < 3 dB. Measured: 0 / 0 / 0.05 %, max 0 / 0 / 1.1 dB. Plant `hot` (AA +12 dB): 92.5 %, max 6.8 dB, **CAUGHT**.
- **No clipping**: peak after the limiter ≤ 1.0 and frames over full scale before it < 0.1 %. Measured: 0 / 0 / 0.003 %.
- **Bed monotonic** with guns firing: 0, 0.066, 0.118, 0.189, 0.259, 0.294, 0.299 for 0-32 guns. Plant `bed` (falls with guns), **CAUGHT**.

A/B files (16-bit 48 kHz stereo, 30 s) in `C:\BSP\w\aaaudio\out\ab\`, not in git:
- `fletcher_old.wav`, `fletcher_new.wav`, `fletcher_old_loudness_matched.wav`
- `tengo_old.wav`, `tengo_new.wav`, `tengo_old_loudness_matched.wav`
- `bofors_old.wav`, `bofors_new.wav`, `bofors_old_loudness_matched.wav`

## 5. Open points

- Not flown in the game yet. Next: a hidden flight with `sound=2` (meter: peak before the limiter, limited frames) on Lenovo or big, IJN11 or Ten-Go, `aa_mix` 0 against 1.
- Plain-sound big guns (6", 12", 140 mm, 16" FSB rows, not events) are not pooled and do not duck the AA yet. They would need a hook on `System::playSound` by bank name.
- The 1.1" and Type 96 share the Oerlikon waves (GUNSND_1217); no own wave was made. A Type 96 "rattle" variant (faster, shorter bursts, more mid-range) could be made offline from the same waves later.
- Tuning numbers (trims, cutoff curve, bed base, echo) were set by measurement and the reasoning above, not by ear on speakers. The owner's listening decides; every number sits in `aa_mix.h` / the bus defaults.

## 6. Revision v2 (22.12 evening, after the owner listened: "background MGs quiet now, still a bit like a rain shower")

Root cause of the rain: the v1 bed scattered 9-20 shots/s at random (Poisson) and low-passed them twice at 1.4-2.2 kHz; the distance
low-pass (2.1 kHz at 1 km) took the cracks off the real voices too. Random onsets + no transients = rain.
- **Bed with cadence** (`SynthBed`, stereo): 3-4 virtual mounts per family, each panned (-0.8..0.8) and at its own distance, firing
  **bursts at the gun's real rate** (Bofors 2 rds/s a barrel, twin, clips of 4 + 0.4-1.2 s pauses; Oerlikon / Type 96 7.5 rds/s in 1.2-3 s
  bursts; 25 mm single shots 3/s a barrel; quad MG 12/s), +-3 % per mount, +-4 % shot to shot; each shot cut to 0.28-0.7 s (no washing
  tails); one light low-pass at 5.5-6.5 kHz. Loop guns use their single-shot (end) wave, not the multi-shot loop. Normalised to -8 dBFS RMS.
- **Distance low-pass lighter**: 22 kHz x (60/d)^0.6, floor 1.5 kHz: 300 m 8.4 kHz, 1 km 4.0 kHz, 2 km 2.7 kHz.
- **Background louder**: `DistMakeup` +0..+5 dB for AA voices and beds between 200 and 800 m (close guns unchanged: they set the limiter);
  loop trim -5 dB; the nearest 3 x cap loops of a family sound. Bed base 1.0.
- Result (20 s): distant scene -28.0 LUFS (v1) -> -19.5 (v2; old -19.7) with rhythm; Fletcher -13.7, Ten-Go -11.5 LUFS, limiter
  more than 1 dB down at most 0.1-0.4 % of the time.
- **Cadence check** (`aa_ab.py check`): envelope autocorrelation of each bed peaks at the gun's period (Bofors 0.19 of best 0.21, Oerlikon
  0.25/0.25, 25 mm 0.46/0.46: PASS); plant `G64_AA_PLANT=rain` (the v1 bed): CAUGHT for all three. AAMIX CHECK PASS.
- Listening pack: `out\listen\` (README.txt): 3 scenes x old / v1 / v2, loudness-matched to -18 LUFS, and the bed waves alone.
  Reference recordings: candidates in `out\ref\CANDIDATES.txt` (public domain / CC only), waiting for the owner's OK to download.

### v2b: compared with real fire (22.12, owner OK'd the download)
Reference: John Ford, "The Battle of Midway" (US Navy 1942, public domain, archive.org; NARA 80-MN-1433), 4 clips of 8-10 s picked by
measurement (`tools/aa_audio/mp3wav.cpp`, `ref_cut.py`), in `out\ref\` with `credits.txt`; compared with `ref_compare.py`:

| clip | 2 kHz | 4 kHz | 8 kHz (dB re 1 kHz octave) | contrast | onsets/s |
|---|---|---|---|---|---|
| Midway refs (4) | -3.3..+5.7 | -8.7..+0.3 | -21..-13 | 4.9-15.9 dB | 5-8 |
| distant v2 (first) | -5.9 | -16.1 | -29.5 | 9.7 dB | 6.9 |
| distant v2b | -4.0 | -11.8 | -23.8 | 9.5 dB | 7.3 |

Rhythm and contrast are in the range of the real fire; ours is still darker at 2-8 kHz (the 1942 track adds hiss, so part of that is the
film). v2b: distance low-pass (60/d)^0.5 with a 2.5 kHz floor (1 km 5.4 kHz), bed low-pass 9 kHz, AA bus shelf only -2 dB above 6.5 kHz,
presence +6 dB on 2.2-7 kHz. Most of what is left comes from the waves themselves: AASOUND_1216 (16.12) cut them at 3.2 kHz / 5 kHz /
12 kHz; restoring the originals (backup in `_backup_KK_original\pre_AASOUND_20261216`) is a separate decision for the owner.

## 7. v3: decisive bursts (22.12 night, owner: "the real fire sometimes stops cleanly - ours rains on")
- **Bed follows the game's firing state**: a family's bed of a ship sounds only while its guns really fire (a loop running, or a shot
  within 1.5 shot intervals), 60 ms on / 100 ms off (was 0.25 / 0.8 s smear).
- **Bed wave in runs**: the virtual mounts share engagement windows (1.5-4 s, a plane's pass; open up within 0.3 s, stop within 0.25 s,
  15 % sit a run out), 0.6-2.5 s of real silence between runs; magazines inside a run (Oerlikon 60-round drum, 3-5 s change; Bofors
  4-round clips, 0.3-0.6 s loader pause; 25 mm 15-round magazines, 2-3 s; MG belts none). 12 s loop.
- **Transient shaping**: the game's AA waves are flat after the 16.12 processing (crack and 0.3 s of tail within 4 dB), so shots closer
  than their length ran together; each bed shot now decays with tau = shotLen / 5 (Bofors 140 ms, Oerlikon 56 ms).
- The renderer fires a ship's light AA in runs too (2-5 s, 1-3.5 s quiet, 85 % of mounts), as the game does with a target in range.
- Fix found on the way: a dead cluster slot was reused while long tails still pointed at it (5 voices counted in one cluster, Ten-Go).
- **Check** (`aa_ab.py check`): silence share 7-30 % and gap p90 0.25-1.2 s in the distant and Fletcher scenes (refs: 3-24 %, 0.26-0.72 s):
  distant 12.9 % / 0.84 s, Fletcher 17.9 % / 0.43 s PASS; plant `continuous` (the v2 bed, slow release) distant 5.2 % CAUGHT. Cadence
  check now listens to one mount with the envelope's run structure removed: Bofors 0.20 (best 0.26), Oerlikon 0.76, 25 mm 0.65 PASS;
  plant rain CAUGHT. All earlier checks PASS. Brightness as v2b (16.12 waves untouched, owner 22.12).
- Listening pack `out\listen\` D_v3 (with A_old, B_v1, C_v2b, refs); modern reference candidates (DVIDS, public domain, need a DVIDS
  login): `out\ref\CANDIDATES_modern.txt`.
