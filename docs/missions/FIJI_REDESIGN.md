# Fiji (IJN20, "Seizing the Fijis"): the redesign

Data: `tools/missionkit/missions/ijn_20_fiji.json` + `lua/ijn_20_fiji.luarecipe` (tools/missionkit, README.md there). Distances are engine metres
(the HUD shows twice that). No ship was added or removed: the same 56 Japanese and 53 Allied warships and transports, 24 cargo ships and
9 planes in the air as before; what changed is where they start, with whom they sail and when they come.

| before | after |
|---|---|
| ![before](img/fiji_before.png) | ![after](img/fiji_after.png) |

Both maps have the same scale (`mk.py view`; red = Japanese, blue = Allied, outlined = comes later as a wave, circles = gun range).

## What was wrong, what it is now

| owner's words | before | after |
|---|---|---|
| groups scattered in every direction | 5 Japanese surface groups, up to 119 km apart: north (-23.8, 47.6), west (-30.8, -4.7), south-east (47.4, -48.0), south-west (-40.8, -47.6) and one already at the islands (-3.0, -9.4) | 3 groups in one column west of the islands, 5-6 km apart: carriers, surface force, invasion force |
| sensible task forces (about 4 CV + 6-8 DD + 1-2 CA) | 1 CV here, 2 CV there | **Kido Butai**: Hakuryu, Sekiryu, Ryujo (the mission has 3 CV) + Tone, Chikuma + 8 DD |
| the other ships form a CA/DD group that sails with the carriers | cruisers in 5 places | **Sentai**: 5 CA + 2 CL + 8 DD, 5.2 km south of the carriers, follows them in stage 1 |
| attackers start well away and wait for their escort | the 2 battleships and 2 transports started 5.8 km from an enemy base | nearest enemy base 18-19 km. **Invasion**: 2 BB, 1 CA, 2 CL, 6 DD, 4 landing ships, 2 transports; in stage 2 it stays 1.5 km behind the Sentai and stops when it gets ahead |
| G4M must not start next to islands and fly away from them | 2 G4M + J7W at (14.8, -7.9), 14.8 km from the nearest base, heading 270 across the enemy fleet | 13 km west of AirField 01, heading 90 straight at it: they are the first strike |
| stages with waves | everything on the map at once: 40 Allied warships at start | 26 at start (they guard the islands), 22 in 4 waves + 5 torpedo boats from the shipyards |

## Stages

| | begins | what the player does | what comes | ends |
|---|---|---|---|---|
| 1 Strike | start | carrier strike on the north-west airfield and 3 shipyards (secondary); transports wait | 420 s (even if the stage is already over): 2 light carriers + 4 DD from the south-east | installations destroyed, or a base taken, or a transport within 9 km of a base, or 900 s |
| 2 Landing | 5 s later | Sentai and invasion force go in; take the 4 bases | 30 s: 10 Japanese torpedo boats at the invasion force; 600 s or 2 bases: 4 DD from the north-east; 720 s or 2 bases: 4 more (not on easy) | 3 bases taken |
| 3 Carrier battle | 5 s later | sink the 3 Essex, take the last base | at once: 3 CV + 1 CL + 4 DD from the north-east, 24 km out | all 4 bases and the 3 carriers |

A wave does not appear within 14 km of a Japanese ship: it waits up to 300 s (Essex 240 s). A group the player has selected gets no scripted order.
Win: 4 bases + 3 carriers. Loss: the last transport is lost before the 4th base, or (new) no Japanese ship is left; before, the mission could
then never end.

## Can the Japanese side win?

By numbers the forces are as before, but the player no longer meets them at once: stage 1 is 3 CV and 46 ships against 26 dispersed defenders with
one strike target within reach, the relief destroyers come 10 minutes into the landing, the fleet carriers after the third base. Stages 1 and 2
also end or bring their waves by time, so nothing can stall. On easy the second destroyer wave does not come. **Not tested in the game (CHƯA THỬ):**
how strong the Allied AI is against this order of battle, and how long a normal player needs. If it is too hard, the numbers to turn are the
wave times and `difficulty` in the JSON, not the fleet.

## Other corrections

- Unit selection: the menu listed Akizuki x14 (the scene has Shimakaze x14), one Zao of two and five classes that are not in the mission. Now it is
  the fleet: torpedo boats, landing ships, transports, the 3 carriers and the land planes are fixed, the warships may be swapped.
- The hidden objective said 25 cargo ships; there are 24.
- The secondary objective (installations) was given at the end even when they still stood; now it fails.
- All new texts in 5 languages.

## Checked so far (24.12, offline)

| check | result |
|---|---|
| `validate` V1-V7 | no FAIL; 8 WARN: 7 cargo ships moored 127-214 m from land (as in the original), 5 torpedo boats spawned by the script, not by a stage. 20 of 20 planted faults caught |
| `compile` C1-C7 on the B2011 data | PASS, 11 of 11 planted faults caught |
| `mock`: the compiled script in the game's own Lua, engine functions simulated | win, loss (transports), loss (whole fleet), nobody does anything: PASS on 3 difficulties; 9 runs with over 100 random losses each: PASS; no Lua error; 6 of 6 planted faults caught |
| layer `missionkit` on a scratch copy of the stage files | PASS, 8 of 8 planted faults caught; revert gives the stage back byte for byte |
| flight script, rehearsed in the mock | win, loss, soak: PASS |

Found by the mock and fixed: the invasion force could wait for its escort for ever, 3.4 km from the base; the light carriers never came when the
installations were destroyed within 7 minutes.

**Not flown yet (CHƯA THỬ), Windows and Linux:** everything the mock does not know: whether landing ships take the command buildings when ordered by
the script, how formations sail through each other at the start of stage 2, frame rate, balance, time to win.
