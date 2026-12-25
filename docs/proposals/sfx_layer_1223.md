# SFX_1223 - weapon sound layer (owner 23.12: "Dùng bản mới")

The owner listened to the A/B set of 23.12 (`D:\BSP_work\audio_1223\ab\README.txt`) and chose the NEW versions. They ship as a
separate data layer; no game file is overwritten.

## Licence (read first)

The pack in `E:\AUDIO\Basic sound effect files` comes from the owner's friend, with no licence. Its sound is PRIVATE: it may go into
the owner's local install through this layer, never into git, the web or a public package. The built layer lives in
`D:\BSP_work\audio_1223\sfx_layer\` (outside git). `tools/checks/privacy_check.py` refuses any tracked or staged audio file
(`.wav .fsb .fev .mp3 .ogg .flac .aif(f)`) and any `sound_layer/` path. Banks marked `source: recipe` in `layer_meta.json` hold only
the game's own waves (the "style recipe" learned from the pack).

## How it plays

- `<game>\sound_layer\<folder>\<bank>.fsb`: FSB4 PCM16 banks with the original's subsounds in the same order and with the same
  names (planes.fev plays bank + index), listed in `sound_layer\layer.tsv`. Mono originals stay mono (a stereo copy plays up to
  3 dB hotter in the mixer).
- `src/x64/imports/imp_fmod.cpp` `layer_*`: a bank opened by any path whose file name is listed is read from the layer.
  `boot\live.ini sfx_layer=1` (default) or `0`; the environment `G64_SFX_LAYER` wins. One log line: `sfx layer: ...`.
- Event alias `event~tag` (`fmod_events.h find_event`): an Effects row that needs its own sound plays e.g.
  `planes.fev:planes/muzzle/muzzle50calAA/muzzle_50calAA~t96`; every bank B of the event is read as `B~tag.fsb` from the layer.
  With the layer off, or a bank missing, the alias is the plain event (the row plays what it played before).
- The AA beds (aa_mix.h) are still made from the game's own waves (`B@game`), as they were tuned against Midway 1942.
- `aa_mix.h kLayerTrimDb`: extra trims while the layer is on (Bofors -1, Oerlikon -1, 5" -2.5 dB); off = the v3 numbers.

## What replaces what

`tools/sfx_layer/sfx_layer.py PLAN` (README table, verdict column). Modern pack sounds (CIWS, GAU-8, 30mm, BGM-109) only reach
aliases whose Effects rows are fired by post-1960 devices (`MODERN_DEVICES`); the check proves it with a plant.

| A/B | bank (layer file) | Effects rows |
|---|---|---|
| 01-02 Bofors | muzzle_bofors (pack) | all Bofors rows |
| 03 .50 | muzzle_50calaa~m2 (pack 12.5mm) | new 791 (Vickers .50 quad, device 342); 26 stays for the 1.1" quad |
| 13 Type 96 | muzzle_50calaa~t96 (recipe) | 747 |
| 21 Mk 38 | muzzle_50calaa~mk38 (pack 30mm) | 749 |
| 04-05 5"/38 | muzzle_5_inch, muzzle_5_inch2 (pack 127mm, 6 s, faster roll) | 5, 501 |
| 11 3"/50 | muzzle_5_inch~3in50 (recipe from our 5") | new 790 (devices 352, 361, 395, 690) |
| 06 6"/8" | muzzle_6_inch, _8_inch, _140mm (recipe + pack 155 MM -5 dB) | |
| 07-10 big guns | muzzle_12_inch, _14_inch, _1600, _jamato, _nagato (recipe heavy) | |
| 12 Oerlikon | muzzle_oerlikon (recipe aa20; loop EQ only, end -2 LU) | |
| 14 torpedo | muzzle_torpedolaunch_surface, _underwater (recipe; the MPEG source clips) | |
| 15 depth charge | release, splash, impact depthcharge under/surface (recipe) | |
| 16-18 aircraft guns | us_fighter_50cal, heavy_fightergun, jp_fighter (recipe air) | |
| 19 Phalanx | muzzle_us_20mm~ciws (pack 20MM CIWS) | 750 |
| 20 AK-630 | muzzle_jp_30mm~ak630 (pack GAU-8) | 751 |
| 23 missiles | muzzle_rocket_start~bgm109 (pack BGM-109) | 709, 737 (342 WW2 rockets keep theirs) |
| 24 big explosion | explosion_big_ship (recipe C; LFE kept) | |

Not done: 22 jet cannon (no post-war jets in the game); `muzzle_torpedotravel_underwater` (decoded, peak -1.3 dBFS, no clipping).

## Commands and checks

    python -B tools/sfx_layer/sfx_layer.py build      # D:\BSP_work\audio_1223\sfx_layer\overlay\sound_layer + layer_meta.json
    python -B tools/sfx_layer/sfx_layer.py check      # count/order/format, peak <= -1 dBFS, loudness +-1.5 LU, loop seams, era, aliases
    python -B tools/sfx_layer/sfx_layer.py tables <dir>   # appends Effects 790/791, the alias lines and 8 device lines (-- SFX_1223)
    python -B tools/sfx_layer/sfx_layer.py offcheck <old aa_render.exe> <new aa_render.exe>   # layer off = byte-identical renders
    AA_SFX_LAYER=<sound_layer> AA_SFX_ALIAS=muzzle_50calaa~t96 python -B tools/aa_audio/aa_ab.py check

Plants: one subsound dropped, a wave 12 dB hotter, the CIWS file mapped to the Oerlikon, the layer on in offcheck - all caught.
Layer off: aa_render renders byte-identical WAVs to the build before this change (both mixes, four scenes).
aa_ab.py check (23.12): PASS with the layer off and on. With the layer on the barrages are 0.2-1.8 LU quieter (fletcher -15.5
against -13.7 LUFS, tengo -13.1 against -11.6) and the limiter works as little as before (tengo > 1 dB 0.7 %, max 1.6 dB).
Found on the way: a stereo copy of a mono wave sums up to 3 dB hotter in the mixer (tengo limiter 4-5 %); shaped Oerlikon loops
and beds from the new waves blurred the v3 burst / plant checks - hence mono kept, loops EQ only, beds from the game's waves.

## GUNSND_1224 (owner 24.12): wrong sounds and the loudness ladder

- **Two playback routes were the cause of the uneven level.** Event sounds go through the distance curves and the family trims (the 5" got -10.5 dB). The direct banks
  (`muzzle_6_inch.fsb`, 140 mm, 5_inch2, 12, nagato, 1600) play flat: 2D, no distance, first wave only, +11.4 dB in our fold of `setSpeakerMix`. Every gun is on an event now;
  6", 12", 16" and 20" are aliases (`muzzle_8_inch~6in`, `muzzle_14_inch~12in`, `~16in`, `muzzle_jamato~1600`).
  The fold itself is unchanged: other 2D sounds use it and it was never measured against FMOD.
- **Mapping** by the real calibre (`gun_calibres.tsv`): `gun_table.py make` writes `scripts\datatables\autoload\zz_weapon_sound.lua` (runs last; new Effects rows 800-820 are copies of
  the old row with another Sample, so flash and shake stay). `sfx_layer.py tables <dir>` puts it into a staging folder. Full list: `gun_sounds_1224.tsv`.
- **Ladder**: `kLayerTrimDb` / `kLayerDuckDb` in `aa_mix.h` (layer off = byte-identical) and `level=` per bank in `sfx_layer.py`. The exe and the data belong together: ship both.
- **Whole batteries** (recorded in the game, 24.12): gun against gun was not enough. The massed-fire bed took neither the family trim nor the volume the game sets on
  its events (0.5), so a destroyer's 40 mm barrage was 1.7 dB over its 5" at 150 m and 6.9 dB at 400 m. Now the bed follows the event volume (`EventVol`, layer on or off) and
  `kLayerBedDb`; far big guns get `BigMakeup`. After: 5" 8.1 dB over at 150 m, 5.1 dB at 400 m. `aa_ab.py check` with the layer on holds it ("battery ladder", plant `bedloud`).
- **Check**: `tools/checks/gun_sound_ladder.py`, last step of `sfx_layer.py build`; meter `loudness.py`; barrage headroom `aa_ab.py check` (Ten-Go scene sets the level of the whole ladder).
- **In the game**: `tools/win4060/flights/GUNSOUND.sh`; `sound_log=1|2|3` (live.ini / launcher key, off) logs each started event and writes the mix to `sound_mix.wav` (private).
