# Mission redesign catalogue (brainstorm)

All single-player menu missions of the modded Battlestations Pacific, measured from the game files as they are installed today
(`C:\BSP\BSP_Source\out\game`, scenes dated 22.12 after the world_far install), with a redesign verdict for each.
Machine-readable data: [catalogue.tsv](catalogue.tsv) (one row per menu entry, ~75 columns). Re-run: `python -B docs/missions/catalogue_build.py`
(reads only; per-scene cache in `%TEMP%\missionkit_catalogue_cache.json`; `--detail IJN20,FINAL` prints every group with ship names).
The detailed Fiji plan is in [FIJI_REDESIGN.md](FIJI_REDESIGN.md) (written separately).

Owner's goal: the player must feel in control. Fewer and coherent groups, sensible task forces (about 4 CV + 6-8 DD + 1-2 CA/CL; extra ships
form a second CA/DD group that spawns next to and sails with the carrier force), big missions split into stages with waves, attackers start well
away from the enemy islands and close in, enemy bombers spawn where their heading makes sense. Defence / free / small missions stay as they are
unless broken. Historical basis and balance stay (Japanese-side missions must be winnable); the designated units must be exactly the fleet in the mission.

## 1. Method, units, verdict rules

**Sources.** Menu: `scripts/datatables/missiontree.lua`, `MissionTree["missionGroups"]` (same tokeniser as `tools/newmis/layer.py`):
155 entries in 7 groups = 141 playable missions + 14 training ranges. Multiplayer scenes (`multi/`) are not in the menu groups and are left out.
Scene: the entry's `sceneFile`, parsed with `world/wlib.parse_scene` (entity blocks, `localframe` row 4 = position, children in the parent's frame).
Script: the scene's `StageScript` (`scripts/missions/...lua`): `SetParty(this, ...)`, objective `["Text"]` strings (de-duplicated: some scripts
repeat the table), `table.insert(Mission.X, FindEntity/luaFindHidden(...))` group tables, `GenerateObject` calls, phase functions
(`luaMoveToPh2`, `luaPh3...`). Ship type and gun range per class: `world/cache/classes.json`. Original layout (before the 22.12 far/scale move):
`world/dump/<scene>.tsv`.

**Units.** All distances are ENGINE km (1000 engine m). Once the L1 metric is installed the HUD shows engine/500, so a displayed km is 500 engine m:
"spread 20 km" here is 40 km on the HUD. Gun ranges: "today" = the ranges in the game's bulletclasses.lua now (1.5-3.3 km), "new" = the
scale_ranges stage ranges (5-13 km).

**What is measured per mission.**
- Player side = the script's `SetParty(this, ...)`, else the menu key (`japanese` / `allied`).
- Ships at start per side (not `Hidden`), hidden ships per side (spawned later by script = reinforcements / waves), plane squadrons placed in the
  scene per side, command buildings per side (bases), airfields.
- Player groups: single-linkage clustering of the player's starting ships, ships within 3 km are one group. A *task group* (major group) has
  >= 3 ships; a lone submarine or a PT pair is counted in "all groups" only. When fewer than 3 player ships are visible at start (the script spawns
  the whole fleet in its first second) the hidden player ships are clustered instead (`fleet_from = spawned`).
- Spread = largest distance between task-group centres, engine km, now and in the original layout (`spread_orig_km`).
- Nearest enemy ship at start, ship pairs inside today's / the new gun range, nearest enemy base.
- Enemy planes placed in the scene (spawn templates included): the heading compared with the bearing to the nearest player ship or base. Flagged
  when it is more than 100 degrees off and the spawn is within 4 km of an enemy base ("spawns at its island and flies away"), or when the heading
  pointed at the player's fleet in the original layout but not now ("left behind by the 22.12 move"). Planes spawned by script from Lua
  coordinates are not checked (110 scripts have hand-written positions, see `world/dump/lua_scan.tsv`).
- Objective type from the menu primary objectives + script texts: capture / defense / escort / survive / convoy / strike / sortie, or free.
- Load = number of objective texts (the mod's usual set is 3 primary + 1 secondary + 1 hidden = 5), enemy spawns (hidden enemy ships +
  `GenerateObject` calls), script phases.

**Verdict rules** (`auto_verdict` in the script; hand review overrides 43 of them, marked in the table, everything else is "(auto)").
- **keep**: defensive / escape / no fixed objective (also when scattered: "optional regroup"), small fleet (<= 8 ships in <= 2 task groups),
  coherent, or long but already split into script phases.
- **regroup**: more than 8 ships and >= 3 task groups or task groups more than 10 km apart, objectives are fine (or already phased).
- **stage**: one long script phase with many objectives (>= 6, or >= 4 with >= 25 enemy spawns / >= 30 player ships).
- **rebuild**: scattered AND overloaded in one phase, or scattered plus a broken start (enemy in gun range, bomber spawns heading away).
- Spawn / start problems are listed in column `fix` (they are cheap to fix and do not by themselves need a rebuild). After review 5 are benign:
  wrecks in Pearl (IJN30), an intro cinematic Zero (USN06), a recon Emily (BSM08), fighters parked on an airfield (IJN03, JM05).

## 2. Summary

<!-- COUNTS START -->
| Verdict | All menu entries (155) | Without the 14 training ranges (141) |
|---|---|---|
| keep | 123 | 109 |
| regroup | 14 | 14 |
| stage | 5 | 5 |
| rebuild | 13 | 13 |

| Group | keep | regroup | stage | rebuild |
|---|---|---|---|---|
| Training grounds | 8 | 0 | 0 | 0 |
| IJN campaign | 19 | 4 | 2 | 5 |
| USN campaign | 26 | 2 | 1 | 1 |
| IJN DLC | 31 | 3 | 1 | 2 |
| USN DLC | 24 | 5 | 1 | 5 |
| Training ranges | 14 | 0 | 0 | 0 |
| Post-War Campaign | 1 | 0 | 0 | 0 |

Missions with a spawn / start-position fix listed (column `fix`): 11 (5 of them benign after review).
<!-- COUNTS END -->

"Training grounds" is the game's name for the challenge row (CHG01-CHG09); the 14 "Training ranges" are the real training scenes.

### Systemic findings (read these first)

1. **The 22.12 far move split coherent fleets.** `world_far.py` moved carrier groups (and the hidden carrier groups the scripts spawn) out to
   51.9 km median so that they start out of gun range. In 24 missions the player's task groups are now more than twice as far apart as before
   (`spread_orig_km` vs `spread_km`), in 23 missions a player task group sits at the map edge or corner (|x| or |z| >= 44 km).
   Examples: Prelude to Hawaii (IJN27) was one fleet within 4 km, now three groups 80 km apart; Okinawa (USN19) CV TF and transports 4 km -> 58 km;
   Port Moresby (IJN10) 4.5 -> 57 km; Fiji (IJN20) 28 -> 119 km; Final Battle (FINAL) 16 -> 106 km. Non-carrier groups (landing groups,
   bombardment groups) stayed near the islands, so the invasion force now starts alone next to the enemy while its carriers wait 40-60 km away.
   This is most of the "groups scattered in every direction" the owner sees. Fix in the move tool, not by hand: move the player's whole fleet as
   one rigid body (keep the relative offsets of all its groups), and pull it in along the approach axis instead of to a corner.
2. **Plane spawns were left behind.** Plane templates (hidden `PlaneSquadronGen`, spawned with `GenerateObject`) did not move with the fleets:
   their headings still point at the old fleet positions. Clear cases: North Solomons (IJN08, 12 US bombers over the island heading south to where
   the fleet was; it is now 55 km SE), Indian Ocean (IJN06, 12), South Pacific (USNCV, 10), Bull's Run (USNBR, 8). This is the owner's "bombers
   spawn next to the islands and fly away". AI fix: set the heading toward the target at spawn time (section 5).
3. **Enemy in gun range at start** with today's ranges: only JM12 (enemy PT 2.7 km from the landing group) and IJN30 (scripted wrecks, benign).
   With the new ranges 7 more missions start inside range (IJN03, IJN10, IJN20, JM08, JM12, PRCP03, USNFJ: column `pairs_in_gun_new`), all of
   them invasion or landing groups that stayed next to the island while the carriers were moved out.
4. **Already staged.** 92 of 141 scripts already have 2-7 phases (`luaMoveToPh2`...). Fiji (IJN20) has none: one phase with five objectives at once.
5. **Odd entries.** USN11 `sceneFile` ends in a space (`...usn_06_guadalcanal_2nd_battle.scn `), works on Windows only because Win32 drops
   trailing spaces. CRIJNE "Surabaya Escape" sits in the IJN DLC with a `japanese` menu key but the script plays the Dutch side
   (`SetParty(this, PARTY_ALLIED)`, the player is Abraham Crijnssen). No missing scenes or scripts.

## 3. Priority list (redesign order)

Ships are named as in the scene. "CV TF" = carrier task force, "TF2" = the second group that spawns next to the CV TF and follows it.
Stage = a script phase that ends on its objectives and brings the next wave from outside the player's sight.

1. **IJN20 Seizing the Fijis** (IJN, 12.8.1942) - **rebuild**, detailed plan in [FIJI_REDESIGN.md](FIJI_REDESIGN.md).
   56 ships in 5 groups at the map corners (119 km apart, 28 km before the move): Ryujo group (Ryujo, Takao, Oyodo, Niyodo, 4 DD, 2 LST, 2 PT, I-111)
   in the SE corner, Hakuryu/Sekiryu CV group (+ Chikuma, Maya, Atago, 4 DD) in the SW corner, north group (Senjo, Tone, LST, 4 DD, 4 PT), north-west
   group (Aoba, Miya, Katsura, 4 DD, 4 PT, LST), landing group (Hizen, Kii, Zao, 2 Maru, 6 DD) 4 km off the enemy anchorage. One phase, 5 objectives
   at once, 64 enemy ships. Direction: CV TF Hakuryu, Sekiryu, Ryujo + Tone, Chikuma + 8 DD; TF2 invasion/surface group Hizen, Kii, Zao, Senjo,
   Takao, Maya, Atago + LSTs/Maru + 6-8 DD, spawning beside the CV TF well out to sea; light units (Aoba/Miya/PT) as a later wave or cut.
   Stages: air strike (carriers, shipyards, airfield) -> landing and capture -> cargo hunt with the Essex counter-attack as the wave.
2. **IJN31 Breeze YT Invasion of Hawaii** (COTP-IJN/hawaii) - **rebuild**. 54 ships in 3 groups on the south edge 94 km apart: invasion group
   (Kii [SuperYamato], Amagi, Azuma, Yoshino, Azumaya, Washiba, Mitsumine, Mitsune, 4 Maru, 12 DD), battle group (Yamato, Musashi, Zao, Senjo,
   Hiruzen, Unzen, 12 DD) in the SE corner, CV group (Hakuryu, Kokuryu, Oryu, Zuiryu + 2 cruisers + 6 DD) in the SW corner. 69 US ships in 9 groups + 54 hidden (5 carrier groups).
   Regroup: CV TF = 4 Hakuryu + 2 CA + 8 DD; battle TF = Yamato, Musashi, Kii, Amagi + 4 Zao + 8 DD 6-8 km ahead on the same axis; TF2 = the
   Azuma-class cruisers + 4 Maru + 8 DD following the battle TF; all of it 60 km south of Oahu. Stages: (1) air strikes on the outer US groups and CAP against the first carrier waves; (2) surface battle with the Montana/Iowa
   groups; (3) harbour capture with the transports. The US carrier groups come as stage waves, spawning 40+ km out heading at the player.
3. **FINAL The Final Battle** (USN DLC, 7.12.1944) - **rebuild**. 56 ships in 4 groups, 106 km: battle line (Louisiana, Missouri, 2 Des Moines,
   16 DD), CV group A (Midway, 2 Independence, 2 Austin, 6 DD), CV group B (Yorktown, 2 Essex, 2 Austin, 6 DD), and the Alaska group (2 Alaska,
   8 DD) alone in the NE corner. 8 objectives, 90 hidden enemies (27-ship Yamato fleet in the SE corner). Regroup: CV TF Midway, Yorktown, 2 Essex
   + 2 Austin + 8 DD; TF2 Independence x2 + 2 Austin + 4 DD following the CV TF; battle line Louisiana, Missouri, 2 DM, 2 Alaska + 12 DD 8 km ahead
   toward Pearl. Stages already exist (4): keep the order air raid -> spotted TF -> main fleet -> airfields / submarines -> Zao at Pearl, but spawn
   each wave relative to the player's fleet.
4. **IJN28 The End Part I - Battle of Mamala Bay** (IJN, 2.7.1944) - **rebuild**. 32-ship main fleet (Yamato, Musashi, Adatara, 3 Kano,
   Hakuryu, Zuiryu, Oryu, Kokuryu, 17 DD)
   in the SE corner, 13-ship group (Kurama, 3 Ishizuchi, 4 Karasawa, 5 DD) 96 km west; the US fleet is spread over 10 small groups. One phase.
   Split the main fleet into CV TF (4 Hakuryu-class + 2 Kano + 8 DD) and battle TF (Yamato, Musashi, Adatara + 1 Kano + 8 DD) 6-8 km ahead; the Kurama group follows
   the battle TF as a third division (or arrives as the stage-2 reinforcement 30 km behind). Merge the 10 US groups into 3 waves (South Dakota
   group, Louisiana group, Midway carriers + Iowas).
5. **IJN27 Prelude to Hawaii** (IJN, 1.6.1944) - **rebuild**. Was one fleet within 4 km; now invasion group (Azuma, 4 Maru, 7 DD) 18 km off the
   base, CV TF (Taiho, Kaga, Chokai, Maya, 6 DD) in the SE corner, BB group (Amagi, Takao, Atago, 5 DD) on the east edge: 80 km. Restore one
   formation 40+ km out: CV TF + BB group together, invasion group 6-8 km behind the BB group, landing only after the strafing stage. The 5 script
   phases stay; the hidden Enterprise/Hornet group (21 ships at -20,-48) must come from ahead of the player, not from behind the carriers.
6. **IJN10 Invasion of Port Moresby** (IJN, 21.3.1942) - **rebuild**. Invasion group (6 Maru, Senjo + 2 CA, 6 DD) starts 5 km from the shipyards
   (inside the new gun range); the CV TF (Taiho, Shokaku, Shoho, Arashima, Takao, Maya, 8 DD) waits 57 km away in the SE corner (4.5 km before the
   move). 8 objectives, 105 enemy spawns. Invasion group starts with the CV TF 25+ km out and waits for its escorts; stages: (1) airfields and PT
   boats from the air, (2) landing and capture, (3) Lexington/Saratoga counter-attack; the escaping transports stay an optional objective.
7. **USNFJ New - Retaking the Fijis** (USN DLC, 3.1.1944) - **rebuild**, the US mirror of Fiji on the same map. LST + 11 PT start 4 km off the
   Japanese bases, CV TF (Reprisal, Shangri-La, Intrepid, Cleveland, 6 DD) 44 km NE, the battleship Maine alone; hidden invasion group (Montana,
   4 troop ships, 3 CA, 4 DD) next to the island. 68 Japanese ships in 6 groups. CV TF 3 Essex + Independence + 2 CL + 8 DD; TF2 Montana, Maine,
   3 CA, 4 DD + transports + LST + PT flotilla beside it 20+ km out. Stages: vanguard + Kaga/Tosa -> capture bases -> gun emplacements.
   Use the same AI work as Fiji.
8. **USNSS New - Solomons Strike** (USN DLC, 27.3.1944) - **rebuild**. 3 groups of 11 (two transport groups Alaska / Guam + 2 troop ships + 3
   Brooklyn + 5 DD each, the CV group Yorktown, Essex, Buffalo, 2 Cleveland, 6 DD in the NE corner, 53 km). 73 Japanese ships in 11 groups, one
   phase. Merge the two transport groups into one invasion group (2 CB, 4 troop, 6 CL, 10 DD) with the CV TF 8 km behind; stage by location
   (airfields -> locations 1-3 -> locations 4-6 + capital ships), enemy groups wake up per stage instead of all 11 at once.
9. **JM16 PRCP - Invasion of Hawaii** (IJN DLC, 1.1.1944) - **rebuild**. 42 ships (8 CV, 4 BB) in 3 groups along the south edge, 75 US ships
   in one 55-ship blob at Pearl, one phase. CV TF 1 = Akagi-class 01, Soryu-class 01, Kaga-class 01/02 + 2 Takao-class + 8 DD; battle TF =
   Yamato-class x2, Nagato, Yamashiro + Tone, Chikuma, Mogami, Suzuya + 8 DD ahead; CV TF 2 = Hiryu, Soryu, Unryu, Katsuragi + Agano, Kuma +
   6 DD following CV TF 1 (4 carriers per TF). Stages: Pearl strike
   -> remaining battleships -> find the 6 carriers (as a wave).
10. **USN19 PRCP - Battle of Okinawa** (USN, 1.4.1945) - **rebuild**. CV TF of 29 ships (7 CV, 4 BB) in the NW corner 58 km from the
    invasion group (8 transports, 4 LST, 4 DD) (4 km before the move); 11 objectives. CV TF Essex, Bunker Hill, Hancock, Bataan + 2 CA + 8 DD;
    fire-support TF New Jersey, South Dakota + CA/DD 5 km ahead of the transports; the other 3 carriers as TF2 behind the CV TF. Stages (3 exist):
    first kamikaze wave -> capture bases -> Ten-Go (Yamato group appears from the north) -> optional extras.
11. **USNCH New - Cruiser Hunters** (USN DLC) - **rebuild**. Three 8-ship groups (Alaska, Montana, Louisiana groups) strung 70 km along the south
    edge, Enterprise/Midway group hidden in the NW corner, a 63-ship enemy blob (45 cargo). One surface TF (Montana, Louisiana, Alaska, 2 DM,
    4 Buffalo, 8 DD) + cruiser screen (Cleveland x2, rest of DD) 5 km ahead; the CV group joins at the air-base stage, spawning beside the player.
12. **IJN08 Invasion of the North Solomons** (IJN, 15.3.1942) - **rebuild**. The player starts with 3 submarines; the main fleet (Kongo,
    Haruna, 5 CA, 14 DD, 2 Maru, 1 CV) is spawned 55 km SE (was 11 km south). The US strike (6 TBD + 6 SBD) still spawns over the island heading
    south, toward the old fleet position, and flies away from the real fleet. Spawn the fleet 25-30 km south of the island, aim the strike at it;
    stages: convoy -> installations -> HQ capture.
13. **IJN15 Battle of Midway** (IJN, 15.5.1942) - **stage**. 48 ships in 3 groups only 12 km apart (fine) but 8 objectives and 141 enemy spawns.
    CV TF = Hakuryu, Oryu, Kokuryu, Zuiryu + Tone, Myoko + 8 DD; move Amagi, Kii and the rest of the CV group to the Musashi battle group; invasion
    group (Yamato, Kitakami, 2 Ibuki, 6 DD, 6 Maru) behind. Make the 3 script phases 4: airfields -> US carriers (wave) -> landing and caps ->
    convoy / oil tanks / Nimitz.
14. **PRCP03 PRCP - Invasion of Tarawa** (USN DLC, 20.11.1943) - **stage**. 55 ships, 36 of them Higgins boats; the groups are the historical
    fire-support layout. 10 objectives, mostly "keep X afloat". Stage them, and fix the Japanese bomber templates (Betty, Judy, Jill, Mavis 5-9 km
    from Betio with headings 0-180 that do not point at the fleet).
15. **IJN02 Attack on Force Z** (IJN, 10.12.1941) - **regroup**. The player's 10 PT boats start in the SE corner, 72 km from the 9 transports they
    protect; the battleship groups appear later. PTs start with the transports; Amagi/Tosa group as wave 2.
16. **USNCV New - Battle of the South Pacific** (USN DLC, 20.4.1944) - **rebuild**. The script spawns all 91 player ships at start in 4 groups
    (27 + 27 + 21 + 16, 39 km apart), 216 enemy spawns, 8 objectives ("Wait for Task Force 58" already hints at waves), and 10 Japanese strike
    templates point at where the fleet was before the move. Start with one CV TF + one battle TF (about 25 ships), bring Task Force 58 as the
    stage-2 wave, aim the strike templates at the fleet.
17. Quick regroups (same pattern, about an hour each once the tool exists): **YAMA** (the 9 cargo ships to protect start 57 km from Yamato:
    start them with the Yamato group), **IJN09** (CV TF and invasion group 28 km apart), **JM05** (invasion group 3 km off Port Moresby, carriers
    45 km south), **USN04** / **USN07** (US carrier TFs 27 / 62 km apart; historically about 10 nm), **USNIJ**, **PRCP04**, **USNOS**.

## 4. Full table

Columns: Ships / Hidden / Planes = player/enemy at start / spawned later / placed planes; Bases = command buildings player/enemy; Groups =
player task groups (>= 3 ships) / all clusters; Spread = engine km between task-group centres now (before the 22.12 move); Near. enemy = engine
km to the nearest enemy ship at start; Ph = script phases. Verdicts without "(auto)" were reviewed by hand.

<!-- TABLE START (generated by catalogue_build.py, do not edit by hand) -->

### Training grounds (8)

| ID | Name | Side | Ships P/E | Hidden P/E | Planes P/E | Bases P/E | Groups maj/all | Spread km now (orig) | Near. enemy km | Objective | Ph | Verdict | Reason; fix |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| CHG06 | Attack on Force Z | Jap | 0/5 | 0/0 | 0/0 | 0/0 | 0/0 | 0.0 (0.0) |  | strike | 1 | **keep** (auto) | small fleet: 0 ships (spawned) in 0 task groups, spread 0.0 km |
| CHG07 | Crucial Cargo | All | 1/18 | 0/0 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) | 22.17 | convoy,survive,escort | 1 | **keep** (auto) | small fleet: 1 ships (spawned) in 0 task groups, spread 0.0 km |
| CHG08 | Periscopes Threatening | Jap | 2/5 | 0/1 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) | 23.33 | survive | 1 | **keep** (auto) | defensive mission; 2 ships (spawned) in 0 task groups, spread 0.0 km |
| CHG01 | Strike on the Monster | Jap | 1/0 | 1/22 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) |  | survive,escort,strike | 1 | **keep** (auto) | defensive mission; 2 ships (spawned) in 0 task groups, spread 21.2 km |
| CHG02 | Battle of the Java Sea | Jap | 5/0 | 0/7 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | escort,strike | 1 | **keep** (auto) | small fleet: 5 ships (start) in 1 task groups, spread 0.0 km |
| CHG05 | Saving Tulagi | Jap | 0/0 | 3/4 | 0/0 | 0/0 | 0/0 | 0.0 (0.0) |  | strike | 1 | **keep** (auto) | defensive mission; 3 ships (spawned) in 0 task groups, spread 5.9 km |
| CHG09 | Coup de Grace | Jap | 3/7 | 0/0 | 0/2 | 0/0 | 0/2 | 26.5 (6.9) | 34.04 | strike | 1 | **keep** (auto) | small fleet: 3 ships (start) in 0 task groups, spread 26.5 km |
| CHG04 | Might of Yamato | Jap | 4/12 | 0/1 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 49.26 | escort,survive | 1 | **keep** (auto) | small fleet: 4 ships (start) in 1 task groups, spread 0.0 km |

### IJN campaign (30)

| ID | Name | Side | Ships P/E | Hidden P/E | Planes P/E | Bases P/E | Groups maj/all | Spread km now (orig) | Near. enemy km | Objective | Ph | Verdict | Reason; fix |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| IJN01 | Attack on Pearl Harbor | Jap | 0/45 | 2/0 | 0/2 | 0/0 | 0/0 | 0.0 (0.0) |  | strike | 3 | **keep** (auto) | small fleet: 2 ships (spawned) in 0 task groups, spread 0.0 km |
| IJN02 | Attack on Force Z | Jap | 19/13 | 18/14 | 7/0 | 0/2 | 2/2 | 71.6 (0.0) | 38.09 | escort,strike | 2 | **regroup** | player PT flotilla starts in the SE corner 72 km from the transports it must protect -> PTs with the transports, BB group as wave 2 |
| IJN03 | Invasion of the Philippines | Jap | 6/15 | 12/44 | 0/3 | 0/2 | 2/2 | 14.6 (14.6) | 4.16 | escort,strike | 3 | **keep** | small start fleet + reinforcements, 3 phases; flagged Warhawks are parked/taking off on the airfield; FIX: benign (see reason): enemy plane spawns head away from the player (2 at their island, 1 pointed at the fleet before the 22.12 move) |
| IJN04 | Battle of the Java Sea | Jap | 0/7 | 61/78 | 16/0 | 0/1 | 0/0 | 0.0 (0.0) |  | strike,escort,survive,convoy | 2 | **keep** (auto) | already phased: 5 objectives, 217 enemy spawns, 2 script phase(s); 61 ships (spawned) in 1 task groups, spread 0.0 km |
| IJN05 | Invasion of the Andaman Islands | Jap | 24/32 | 0/19 | 0/0 | 0/2 | 1/1 | 0.0 (0.0) | 55.02 | escort,capture,strike,convoy | 2 | **keep** (auto) | already phased: 6 objectives, 40 enemy spawns, 2 script phase(s); 24 ships (start) in 1 task groups, spread 0.0 km |
| IJN06 | Battle of the Indian Ocean | Jap | 24/0 | 2/44 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | escort,strike,sortie | 3 | **stage** | 24-ship CV fleet in one group (fine); 12 British plane templates point at the old fleet position; long single fight -> fix spawns, 3 stages; FIX: enemy plane spawns head away from the player (0 at their island, 12 pointed at the fleet before the 22.12 move) |
| IJN07 | Meet the Germans | Jap | 7/2 | 0/61 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 38.43 | sortie,convoy,strike,escort | 1 | **keep** (auto) | small fleet: 7 ships (start) in 1 task groups, spread 0.0 km |
| IJN08 | Invasion of the North Solomons | Jap | 3/16 | 26/25 | 0/0 | 0/1 | 1/1 | 0.0 (0.0) | 20.74 | convoy,escort,capture,strike | 2 | **rebuild** | US strike planes spawn over the island heading south to where the IJN fleet was before the move (fleet now 55 km SE); 6 objectives; FIX: enemy plane spawns head away from the player (12 at their island, 12 pointed at the fleet before the 22.12 move) |
| IJN09 | Battle of the Coral Sea | Jap | 33/17 | 0/31 | 0/0 | 0/0 | 2/2 | 28.0 (9.5) | 22.26 | escort,survive,convoy,strike | 1 | **regroup** | CV TF and invasion group 28 km apart (9.5 km before the move), one phase -> invasion group 6-8 km ahead of the CV TF |
| IJN10 | Invasion of Port Moresby | Jap | 29/20 | 9/36 | 0/0 | 0/3 | 2/2 | 56.8 (4.5) | 4.81 | escort,capture,strike,convoy,sortie | 2 | **rebuild** | invasion group 5 km off Port Moresby while the CV TF waits 57 km away in the SE corner (4.5 km before the move), 8 objectives |
| IJN11 | Operation TO | Jap | 11/36 | 0/30 | 1/0 | 0/1 | 1/1 | 0.0 (0.0) | 53.85 | strike,survive,escort,capture | 3 | **keep** (auto) | already phased: 7 objectives, 60 enemy spawns, 3 script phase(s); 11 ships (start) in 1 task groups, spread 0.0 km |
| IJN12 | Attack on the Panama Canal | Jap | 3/44 | 17/18 | 0/5 | 0/0 | 0/2 | 70.5 (0.0) | 51.68 | survive,convoy,strike | 3 | **keep** (auto) | defensive mission; 3 ships (start) in 0 task groups, spread 70.5 km |
| IJN13 | Hunt for the Yorktown | Jap | 5/13 | 5/24 | 0/0 | 0/0 | 1/2 | 0.0 (0.0) | 27.08 | convoy,strike | 3 | **keep** (auto) | small fleet: 5 ships (start) in 1 task groups, spread 0.0 km |
| IJN14 | Prelude to Midway | Jap | 0/23 | 12/12 | 11/5 | 0/0 | 0/0 | 0.0 (0.0) |  | escort,strike,convoy | 3 | **keep** (auto) | already phased: 7 objectives, 60 enemy spawns, 3 script phase(s); 12 ships (spawned) in 1 task groups, spread 0.0 km |
| IJN15 | Battle of Midway | Jap | 48/8 | 0/66 | 0/3 | 0/2 | 3/3 | 12.5 (0.0) | 23.37 | capture,strike,escort,convoy | 3 | **stage** | 48 ships in 3 groups only 12 km apart (fine), but 8 objectives and 141 enemy spawns: trim CV TF to 4 CV, move Amagi/Kii to the BB group, 4 stages |
| IJN16 | Taking the Aleutians | Jap | 5/39 | 38/41 | 5/0 | 0/5 | 1/1 | 0.0 (0.0) | 42.57 | escort,capture,strike | 2 | **keep** (auto) | small fleet: 5 ships (start) in 1 task groups, spread 0.0 km |
| IJN17 | Invasion of Guadalcanal | Jap | 4/5 | 31/53 | 3/0 | 0/4 | 0/2 | 94.2 (16.0) | 46.62 | sortie,escort,capture,strike | 3 | **keep** (auto) | small fleet: 4 ships (start) in 0 task groups, spread 94.2 km |
| IJN18 | Attack on the Solomons | Jap | 8/21 | 25/46 | 0/2 | 0/0 | 0/6 | 54.1 (0.0) | 16.98 | survive,defense,strike,convoy | 3 | **keep** (auto) | defensive mission; 8 ships (start) in 0 task groups, spread 54.1 km |
| IJN19 | Second Battle of Coral Sea | Jap | 0/0 | 38/39 | 0/0 | 2/0 | 0/0 | 0.0 (0.0) |  | strike | 4 | **keep** | defensive (protect installations), already 4 phases; fleet spawned in 3 groups 25 km apart: optional regroup |
| IJN20 | Seizing the Fijis | Jap | 56/64 | 0/13 | 3/0 | 0/4 | 5/5 | 119.1 (27.9) | 4.07 | capture,escort,strike,convoy | 1 | **rebuild** | Fiji: 56 ships in 5 groups at the map corners (119 km), landing group alone 4 km off the enemy island, one script phase -> 2 TFs + 3 stages, see FIJI_REDESIGN.md |
| IJN21 | Battle of Tarawa | Jap | 19/4 | 28/52 | 0/0 | 1/0 | 1/5 | 0.0 (5.2) | 19.0 | escort,defense,strike | 3 | **keep** (auto) | already phased: 5 objectives, 53 enemy spawns, 3 script phase(s); 19 ships (start) in 1 task groups, spread 0.0 km |
| IJN22 | Saving the Zuiryu | Jap | 19/5 | 13/13 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 15.61 | escort,strike,convoy | 2 | **keep** (auto) | defensive mission; 19 ships (start) in 1 task groups, spread 0.0 km |
| IJN23 | Defense of the Fijis | Jap | 34/0 | 0/33 | 0/5 | 4/0 | 4/6 | 38.9 (8.3) |  | strike,defense,convoy | 3 | **keep** (auto) | defensive mission (groups scattered: optional regroup); 34 ships (start) in 4 task groups, spread 38.9 km |
| IJN24 | Defense of Guadalcanal | Jap | 14/9 | 1/36 | 0/0 | 4/0 | 2/2 | 56.0 (19.3) | 44.92 | defense,survive,convoy,strike | 3 | **keep** (auto) | defensive mission (groups scattered: optional regroup); 14 ships (start) in 2 task groups, spread 56.0 km |
| IJN25 | Battle of the Bismarck Sea | Jap | 0/12 | 48/0 | 0/0 | 0/0 | 0/0 | 0.0 (0.0) |  | strike | 2 | **regroup** | 48 spawned battleline ships in 4 groups of 12 (18 km) -> 2 battle divisions in line, the 3 US waves already exist |
| IJN26 | Kantai Kessen | Jap | 12/8 | 45/47 | 1/0 | 0/0 | 1/1 | 0.0 (0.0) | 33.37 | strike,escort | 3 | **keep** (auto) | already phased: 5 objectives, 53 enemy spawns, 3 script phase(s); 12 ships (start) in 1 task groups, spread 0.0 km |
| IJN27 | Prelude to Hawaii | Jap | 30/13 | 0/53 | 6/0 | 0/1 | 3/3 | 79.9 (0.0) | 17.64 | capture,strike,convoy,escort | 5 | **rebuild** | 3 groups 80 km apart (invasion 18 km off the base, CV TF and BB group at the east edge), 7 objectives -> 2 TFs sailing together |
| IJN28 | The End Part I - Battle of Mamala Bay | Jap | 46/53 | 0/32 | 5/0 | 0/0 | 2/3 | 96.0 (25.1) | 27.36 | strike | 1 | **rebuild** | 46 ships: 32-ship main fleet in the SE corner, 13-ship group 96 km W, enemy split in 10 groups, one phase -> CV TF + BB TF, waves |
| IJN29 | The End Part II - Invasion of Hawaii | Jap | 33/34 | 0/1 | 0/0 | 0/4 | 3/3 | 22.9 (10.0) | 24.31 | strike,escort | 3 | **regroup** | 3 groups within 23 km (BB, 4-CV group, cruisers) and 7 objectives, already 3 phases -> 2 TFs |
| IJN30 | The End Part III - Resolution at Pearl Harbor | Jap | 5/9 | 28/17 | 0/0 | 0/0 | 1/2 | 0.0 (0.0) | 0.25 | strike,escort | 3 | **keep** | enemy ships next to the player at start are scripted burning wrecks in Pearl (DisablePhysics); finale already phased; FIX: benign (see reason): enemy in gun range at start (PHKara2-SD at 0.25 km) |

### USN campaign (30)

| ID | Name | Side | Ships P/E | Hidden P/E | Planes P/E | Bases P/E | Groups maj/all | Spread km now (orig) | Near. enemy km | Objective | Ph | Verdict | Reason; fix |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| BSM01 | Stationed at Pearl | All | 30/0 | 2/17 | 2/0 | 0/0 | 1/1 | 0.0 (0.0) |  | survive,strike,escort | 4 | **keep** (auto) | defensive mission; 30 ships (start) in 1 task groups, spread 0.0 km |
| BSM02 | Defence of the Philippines | All | 8/0 | 1/11 | 1/0 | 0/0 | 1/1 | 0.0 (0.0) |  | convoy,strike | 4 | **keep** (auto) | defensive mission; 8 ships (start) in 1 task groups, spread 0.0 km |
| BSM03 | Running the Palawan Passage | All | 1/17 | 0/1 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) | 14.96 | survive,strike,escort,convoy | 2 | **keep** (auto) | defensive mission; 1 ships (spawned) in 0 task groups, spread 0.0 km |
| BSM04 | Vengance at Luzon | All | 0/14 | 2/3 | 3/0 | 0/0 | 0/0 | 0.0 (0.0) |  | escort,defense,strike,survive,convoy | 3 | **keep** (auto) | small fleet: 2 ships (spawned) in 0 task groups, spread 0.0 km |
| BSM05 | Raid on Balikpapan | All | 2/10 | 0/7 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) | 15.52 | convoy,escort,strike | 2 | **keep** (auto) | small fleet: 2 ships (spawned) in 0 task groups, spread 0.0 km |
| USN01 | New - Marshall Islands Raid | All | 7/7 | 0/0 | 0/5 | 0/1 | 2/2 | 24.9 (11.1) | 15.68 | convoy,defense,strike | 3 | **keep** (auto) | small fleet: 7 ships (start) in 2 task groups, spread 24.9 km |
| BSM06 | Holding the Lombok Strait | All | 2/0 | 0/14 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) |  | defense,escort,strike,capture,convoy | 2 | **keep** (auto) | defensive mission; 2 ships (spawned) in 0 task groups, spread 0.0 km |
| BSM07 | Rendezvous at the Java Sea | All | 3/0 | 4/8 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | strike,escort | 3 | **keep** (auto) | small fleet: 3 ships (start) in 1 task groups, spread 0.0 km |
| USN03 | LOMP - Holding out at Ceylon | All | 11/21 | 29/0 | 0/0 | 1/0 | 1/2 | 0.0 (0.0) | 43.8 | strike,escort,defense,survive | 1 | **keep** (auto) | defensive mission; 11 ships (start) in 1 task groups, spread 0.0 km |
| BSM08 | Strike on Tulagi | All | 3/16 | 6/3 | 1/0 | 0/0 | 1/1 | 0.0 (0.0) | 40.2 | strike,escort,convoy | 2 | **keep** | small fleet; the plane flagged at the island is a recon Emily; FIX: benign (see reason): enemy plane spawns head away from the player (1 at their island, 0 pointed at the fleet before the 22.12 move) |
| BSM09 | Battle of the Coral Sea | All | 5/6 | 0/0 | 2/2 | 0/0 | 1/1 | 0.0 (0.0) | 21.3 | strike | 1 | **keep** (auto) | small fleet: 5 ships (start) in 1 task groups, spread 0.0 km |
| BSM10 | Turning Point at Midway | All | 9/0 | 3/12 | 1/8 | 0/0 | 1/1 | 0.0 (0.0) |  | convoy,strike,escort | 3 | **keep** (auto) | already phased: 5 objectives, 35 enemy spawns, 3 script phase(s); 9 ships (start) in 1 task groups, spread 0.0 km |
| BSM11 | Endgame at Midway | All | 5/8 | 0/4 | 2/0 | 0/0 | 1/1 | 0.0 (0.0) | 55.2 | survive,sortie,strike | 1 | **keep** (auto) | defensive mission; 5 ships (start) in 1 task groups, spread 0.0 km |
| USN06 | New - Attack on Guadalcanal | All | 30/10 | 0/7 | 10/1 | 0/1 | 2/2 | 8.2 (6.0) | 16.05 | strike,escort,convoy | 3 | **keep** | 30 ships in 2 groups 8 km apart, coherent; the plane flagged at the island is the intro cinematic Zero; FIX: benign (see reason): enemy plane spawns head away from the player (1 at their island, 0 pointed at the fleet before the 22.12 move) |
| USN07 | PRCP - Battle of the Eastern Solomons | All | 0/4 | 13/15 | 1/0 | 0/0 | 0/0 | 0.0 (0.0) |  | strike,escort,survive | 4 | **regroup** | Enterprise and Saratoga TFs spawned 62 km apart -> 8-10 km, historical TF16/TF11 |
| USN08 | New - Battle of Cape Esperance | All | 9/11 | 0/0 | 0/0 | 0/0 | 1/2 | 0.0 (0.0) | 22.53 | strike,convoy,survive,escort | 3 | **keep** (auto) | coherent: 9 ships (start) in 1 task groups, spread 0.0 km |
| USN09 | New - Battle of Santa Cruz | All | 17/12 | 4/31 | 0/0 | 0/0 | 1/1 | 0.0 (6.1) | 25.8 | strike,defense | 2 | **keep** (auto) | already phased: 5 objectives, 66 enemy spawns, 2 script phase(s); 17 ships (start) in 1 task groups, spread 0.0 km |
| USN10 | PRCP - 1st Naval battle of Guadalcanal | All | 8/11 | 4/13 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 26.99 | strike | 1 | **keep** (auto) | small fleet: 8 ships (start) in 1 task groups, spread 0.0 km |
| USN11 | PRCP - 2nd Battle of Guadalcanal | All | 1/3 | 12/35 | 0/0 | 3/1 | 0/1 | 0.0 (0.0) | 22.83 | strike,escort,survive | 4 | **keep** (auto) | already phased: 9 objectives, 70 enemy spawns, 4 script phase(s); 13 ships (spawned) in 2 task groups, spread 9.3 km |
| USN12 | New - Battle of Empress Augusta Bay | All | 12/3 | 0/7 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 24.67 | strike,survive | 3 | **keep** (auto) | coherent: 12 ships (start) in 1 task groups, spread 0.0 km |
| USN13 | New - Raid on Truk | All | 42/62 | 10/0 | 0/0 | 0/3 | 1/1 | 0.0 (0.0) | 60.15 | defense,strike,convoy | 3 | **keep** (auto) | defensive mission; 42 ships (start) in 1 task groups, spread 0.0 km |
| USN14 | New - Battle of the Philippine Sea | All | 57/38 | 1/0 | 0/0 | 0/0 | 3/4 | 19.2 (19.0) | 25.53 | defense,strike | 2 | **keep** | Philippine Sea: 3 carrier TGs 19 km apart is the historical TF58 layout; defensive objectives |
| USN21 | New - Battle of the Sibuyan Sea | All | 2/32 | 30/0 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) | 29.7 | strike | 4 | **keep** (auto) | already phased: 7 objectives, 20 enemy spawns, 4 script phase(s); 32 ships (spawned) in 1 task groups, spread 0.0 km |
| USN15 | CCP - Battle of Surigao Strait | All | 43/0 | 0/17 | 0/0 | 0/0 | 1/2 | 0.0 (0.0) |  | strike | 1 | **keep** (auto) | coherent: 43 ships (start) in 1 task groups, spread 0.0 km |
| USN16 | LOMP - Taffy 3's Stand | All | 13/0 | 0/23 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | sortie,defense,strike | 1 | **keep** (auto) | defensive mission; 13 ships (start) in 1 task groups, spread 0.0 km |
| USN17 | New - Battle off Cape Engano | All | 41/24 | 0/0 | 0/0 | 0/0 | 3/3 | 20.5 (9.4) | 40.57 | strike,escort,survive,convoy | 3 | **regroup** | Engano: TF34 BB group + 2 carrier TGs (41 ships) 20 km apart -> keep TF34 as the second group, merge the CV TGs into one TF (4 CV + 2 CL + 8 DD), extra CVs stay as TG 2 |
| USN22 | New - Battle of Ormoc Bay | All | 0/13 | 9/11 | 1/0 | 0/0 | 0/0 | 0.0 (0.0) |  | strike,escort,survive,convoy,defense | 4 | **keep** (auto) | already phased: 8 objectives, 36 enemy spawns, 4 script phase(s); 9 ships (spawned) in 2 task groups, spread 7.4 km |
| USN18 | PRCP - Invading Iwo Jima | All | 56/0 | 0/0 | 12/0 | 0/1 | 3/3 | 16.2 (11.2) |  | strike,escort | 4 | **stage** | Iwo Jima: 3 sensible TFs (transports, CV, BB) 16 km apart, 8 objectives -> keep groups, stage the objectives |
| USN19 | PRCP - Battle of Okinawa | All | 45/6 | 0/10 | 0/0 | 0/3 | 2/2 | 58.2 (0.0) | 60.08 | capture,strike,sortie,survive,escort | 3 | **rebuild** | CV TF (29 ships, 7 CV) in the NW corner 58 km from the invasion group, 11 objectives -> CV TF 4 CV + BB group + invasion group close |
| USN20 | PRCP - Endgame at Kure | All | 34/23 | 15/0 | 0/0 | 0/3 | 1/1 | 0.0 (0.0) | 32.32 | sortie,strike | 3 | **keep** (auto) | already phased: 5 objectives, 1 enemy spawns, 3 script phase(s); 34 ships (start) in 1 task groups, spread 0.0 km |

### IJN DLC (37)

| ID | Name | Side | Ships P/E | Hidden P/E | Planes P/E | Bases P/E | Groups maj/all | Spread km now (orig) | Near. enemy km | Objective | Ph | Verdict | Reason; fix |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| WW2DMST | Battle of the Denmark Strait | Jap | 2/4 | 0/0 | 0/0 | 0/0 | 0/1 | 0.0 (-) | 12.42 | free | 1 | **keep** (auto) | new mission 22.12 (new_missions_1222.md), built coherent |
| JM02 | PRCP - Attack on Force Z | Jap | 0/0 | 0/6 | 5/0 | 0/0 | 0/0 | 0.0 (0.0) |  | sortie,strike,escort | 3 | **keep** (auto) | small fleet: 0 ships (spawned) in 0 task groups, spread 0.0 km |
| JM03 | Vanilla - Battle of the Java Sea | Jap | 23/16 | 0/0 | 0/0 | 0/0 | 2/2 | 8.4 (4.7) | 25.82 | free | 7 | **keep** (auto) | no fixed objective mission; 23 ships (start) in 2 task groups, spread 8.4 km |
| CRIJNE | Surabaya Escape | All | 1/13 | 0/0 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) | 21.53 | survive,sortie | 1 | **keep** (auto) | defensive mission; 1 ships (spawned) in 0 task groups, spread 0.0 km |
| ALT01 | Non-Canon Coral Sea | Jap | 19/11 | 11/18 | 0/0 | 0/0 | 1/3 | 0.0 (0.0) | 28.69 | escort,strike | 3 | **keep** (auto) | already phased: 7 objectives, 57 enemy spawns, 3 script phase(s); 19 ships (start) in 1 task groups, spread 0.0 km |
| EMPFL | New - Empires Fall | Jap | 22/15 | 20/24 | 0/0 | 0/2 | 1/1 | 0.0 (0.0) | 57.84 | capture,strike | 2 | **keep** (auto) | already phased: 5 objectives, 25 enemy spawns, 2 script phase(s); 22 ships (start) in 1 task groups, spread 0.0 km |
| ESMP01 | ESMP - Battle of the Coral Sea | Jap | 25/2 | 0/19 | 0/0 | 0/0 | 2/2 | 30.1 (20.8) | 26.43 | strike,escort | 1 | **keep** | historical: MO Main Force (Shoho + cruisers) and the Carrier Striking Force really sailed apart; 2 groups only |
| JM04 | PRCP - Saving the Shoho | Jap | 6/2 | 8/10 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 29.19 | survive,strike | 2 | **keep** (auto) | defensive mission; 6 ships (start) in 1 task groups, spread 0.0 km |
| JM05 | PRCP - Invasion of Port Moresby | Jap | 24/21 | 4/6 | 1/6 | 0/3 | 2/2 | 45.1 (6.4) | 9.98 | strike,survive | 1 | **regroup** | invasion group starts 3 km off Port Moresby, Shokaku/Zuikaku 45 km south -> invasion group starts with the CV TF; CAP spawns on the airfield are fine; FIX: benign (see reason): enemy plane spawns head away from the player (2 at their island, 0 pointed at the fleet before the 22.12 move) |
| JM06 | PRCP - Hunt for the Hornet | Jap | 6/14 | 6/14 | 0/1 | 0/0 | 1/1 | 0.0 (0.0) | 10.08 | free | 1 | **keep** (auto) | no fixed objective mission; 6 ships (start) in 1 task groups, spread 0.0 km |
| JM07 | PRCP - Invasion of Midway | Jap | 15/1 | 5/19 | 0/0 | 0/2 | 1/1 | 0.0 (0.0) | 73.39 | strike,capture | 2 | **keep** (auto) | coherent: 15 ships (start) in 1 task groups, spread 0.0 km |
| ESMP02 | ESMP - Operation MI | Jap | 21/0 | 1/28 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | escort,strike | 3 | **keep** (auto) | already phased: 9 objectives, 33 enemy spawns, 3 script phase(s); 21 ships (start) in 1 task groups, spread 0.0 km |
| WW2SAVO | Battle of Savo Island | Jap | 8/11 | 0/0 | 0/0 | 0/0 | 1/1 | 0.0 (-) | 11.0 | free | 1 | **keep** (auto) | new mission 22.12 (new_missions_1222.md), built coherent |
| ESMP03 | ESMP - Battle of the South Pacific | Jap | 12/11 | 32/15 | 2/3 | 0/0 | 1/1 | 0.0 (0.0) | 29.09 | strike,sortie | 1 | **keep** | Santa Cruz: 12 ships in one group; the 9 texts are mostly optional/hidden objectives |
| JM08 | PRCP - Defense of Gaudalcanal | Jap | 1/19 | 4/5 | 6/0 | 1/0 | 0/1 | 0.0 (0.0) | 6.4 | strike | 2 | **keep** (auto) | defensive mission; 5 ships (spawned) in 1 task groups, spread 0.0 km |
| JM09 | PRCP - Solomons Skirmish | Jap | 3/7 | 8/16 | 0/1 | 0/0 | 0/2 | 21.8 (0.0) | 35.23 | survive,strike,escort | 4 | **keep** (auto) | defensive mission; 3 ships (start) in 0 task groups, spread 21.8 km |
| ESMP04 | ESMP - Battle of the Solomon Sea | Jap | 10/6 | 5/0 | 0/0 | 0/1 | 2/4 | 31.4 (14.9) | 16.81 | free | 1 | **keep** (auto) | no fixed objective mission (groups scattered: optional regroup); 10 ships (start) in 2 task groups, spread 31.4 km |
| WW2TASS | Battle of Tassafaronga | Jap | 8/11 | 0/0 | 0/0 | 0/0 | 1/1 | 0.0 (-) | 19.43 | free | 1 | **keep** (auto) | new mission 22.12 (new_missions_1222.md), built coherent |
| JM11 | PRCP - Strike on the Monster | Jap | 1/0 | 1/19 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) |  | survive,escort | 1 | **keep** (auto) | defensive mission; 2 ships (spawned) in 0 task groups, spread 7.1 km |
| JM12 | PRCP - Seizing the Fijis | Jap | 16/23 | 2/57 | 0/4 | 0/4 | 1/1 | 0.0 (0.0) | 2.69 | escort,capture,strike,convoy | 1 | **stage** | PRCP Fiji: one 16-ship group (fine), enemy PT 2.7 km away at start, 57 enemy spawns, Swordfish/PBY spawns at the island heading away -> fix + stages; FIX: enemy in gun range at start (Akizuki-class 02-PT Boat 80' Elco 05 at 2.69 km); enemy plane spawns head away from the player (4 at their island, 0 pointed at the fleet before the 22.12 move) |
| JM13 | PRCP - Ambushed at Wake Island | Jap | 2/0 | 0/20 | 0/0 | 1/0 | 0/1 | 0.0 (0.0) |  | escort,strike | 3 | **keep** (auto) | small fleet: 2 ships (spawned) in 0 task groups, spread 0.0 km |
| JM14 | PRCP - Meet ze Germans | Jap | 2/0 | 5/44 | 1/0 | 0/0 | 0/2 | 17.2 (8.5) |  | convoy,escort,survive,strike | 5 | **keep** (auto) | small fleet: 7 ships (spawned) in 1 task groups, spread 0.0 km |
| JM15 | PRCP - Road to Hawaii | Jap | 24/14 | 0/32 | 3/0 | 0/1 | 1/1 | 0.0 (0.0) | 43.33 | strike,convoy | 5 | **keep** (auto) | already phased: 7 objectives, 64 enemy spawns, 5 script phase(s); 24 ships (start) in 1 task groups, spread 0.0 km |
| IJN31 | Breeze YT Invasion of Hawaii | Jap | 54/69 | 8/54 | 3/3 | 0/4 | 3/3 | 93.8 (12.0) | 35.25 | capture,escort,strike | 2 | **rebuild** | 54 ships in 3 groups on the south edge 94 km apart, 116 enemy spawns, 2 phases -> CV TF + invasion/surface TF, 3 stages |
| JM16 | PRCP - Invasion of Hawaii | Jap | 42/75 | 5/15 | 6/0 | 0/0 | 3/3 | 19.0 (10.0) | 45.13 | strike | 1 | **rebuild** | 42 ships (8 CV, 4 BB) in 3 groups on the south edge, 75 enemy ships in one blob, one phase -> CV TF x2 + surface TF, 3 stages |
| ESMP05 | ESMP - Operation A-Go | Jap | 48/0 | 0/76 | 0/0 | 0/0 | 2/2 | 9.5 (0.0) |  | strike | 1 | **keep** | A-Go: 48 ships in 2 groups 9.5 km apart (Van and Main force, historical); waves come to the player |
| IJN36 | Sibuyan Sea Storm | Jap | 30/0 | 0/44 | 0/0 | 0/0 | 2/2 | 12.2 (0.0) |  | survive,strike,escort | 2 | **keep** (auto) | defensive mission (groups scattered: optional regroup); 30 ships (start) in 2 task groups, spread 12.2 km |
| IJN37 | Surigao Strait Charge | Jap | 17/109 | 0/0 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 27.25 | survive,escort,strike | 3 | **keep** (auto) | defensive mission; 17 ships (start) in 1 task groups, spread 0.0 km |
| ESMP06 | ESMP - Sibuyan Sea Dash | Jap | 32/0 | 0/0 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | survive,strike,escort | 2 | **keep** (auto) | defensive mission; 32 ships (start) in 1 task groups, spread 0.0 km |
| ESMP07 | ESMP - Battleships in Surigao Strait | Jap | 7/23 | 10/39 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 23.92 | survive | 1 | **keep** (auto) | defensive mission; 7 ships (start) in 1 task groups, spread 0.0 km |
| IJN38 | Carrier Counterstrike | Jap | 25/30 | 10/24 | 0/0 | 0/0 | 2/2 | 11.2 (0.0) | 48.63 | strike,convoy | 3 | **regroup** | 2 groups 11 km + a third group 42 km away, already 3 phases -> merge the far group into wave 2 |
| ESMP08 | ESMP - Battle off Cape Engano | Jap | 17/15 | 0/0 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 60.15 | strike,survive | 1 | **keep** (auto) | coherent: 17 ships (start) in 1 task groups, spread 0.0 km |
| ESMP09 | ESMP - Battle off Samar | Jap | 23/13 | 0/11 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 56.29 | strike,escort | 1 | **keep** (auto) | coherent: 23 ships (start) in 1 task groups, spread 0.0 km |
| ESMP10 | ESMP - Operation REI | Jap | 8/3 | 0/0 | 0/3 | 0/1 | 1/1 | 0.0 (0.0) | 21.65 | strike,escort | 1 | **keep** (auto) | small fleet: 8 ships (start) in 1 task groups, spread 0.0 km |
| HRV | Midway's Cut - HRVSoldier's Mission | Jap | 4/10 | 50/52 | 0/3 | 1/3 | 1/1 | 0.0 (0.0) | 94.71 | strike | 3 | **keep** (auto) | small fleet: 4 ships (start) in 1 task groups, spread 0.0 km |
| YAMA | Yamato Anniversary Mission | Jap | 19/0 | 10/53 | 0/0 | 1/0 | 4/4 | 61.1 (16.6) |  | escort,strike,convoy | 3 | **regroup** | escort mission: the 9 cargo ships to protect start 57 km from Yamato in 3 groups -> start the cargo with the Yamato group |
| ESMP11 | ESMP - Operation Ten-Go | Jap | 14/1 | 0/6 | 0/1 | 0/0 | 1/1 | 0.0 (0.0) | 21.82 | survive,escort,strike | 1 | **keep** (auto) | defensive mission; 14 ships (start) in 1 task groups, spread 0.0 km |

### USN DLC (35)

| ID | Name | Side | Ships P/E | Hidden P/E | Planes P/E | Bases P/E | Groups maj/all | Spread km now (orig) | Near. enemy km | Objective | Ph | Verdict | Reason; fix |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| WW2RPLT | Battle of the River Plate | All | 3/1 | 0/0 | 0/0 | 0/0 | 0/2 | 8.0 (-) | 12.97 | free | 1 | **keep** (auto) | new mission 22.12 (new_missions_1222.md), built coherent |
| USNRM01 | New - ''Sunday the Seventh'' | All | 43/0 | 3/0 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | defense,strike | 3 | **keep** (auto) | defensive mission; 43 ships (start) in 1 task groups, spread 0.0 km |
| LOMP01 | LOMP - Saving Force Z | All | 6/0 | 3/0 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | survive,escort | 1 | **keep** (auto) | defensive mission; 6 ships (start) in 1 task groups, spread 0.0 km |
| USNSY | New - Defense of Sydney | All | 38/23 | 21/21 | 0/0 | 1/0 | 1/1 | 0.0 (0.0) | 47.56 | strike | 3 | **keep** (auto) | defensive mission; 38 ships (start) in 1 task groups, spread 0.0 km |
| USN02 | New - Battle of the Java Sea | All | 14/14 | 0/4 | 0/0 | 0/0 | 3/3 | 15.2 (0.0) | 26.47 | strike,survive | 2 | **regroup** (auto) | 14 ships (start) in 3 task groups, spread 15.2 km; 4 objectives, 8 enemy spawns, 2 script phase(s) |
| USN04 | CCP - Battle of the Coral Sea | All | 18/0 | 3/30 | 0/1 | 0/0 | 2/2 | 27.2 (25.9) |  | escort,strike,convoy | 3 | **regroup** | Lexington and Yorktown TFs 27 km apart (historically TF11/TF17 ~10 nm) -> 8-10 km |
| USN05 | New - Battle of Midway | All | 0/0 | 27/22 | 0/0 | 2/0 | 0/0 | 0.0 (0.0) |  | defense,strike | 4 | **keep** (auto) | defensive mission; 27 ships (spawned) in 2 task groups, spread 5.2 km |
| LOMP03 | LOMP - Defending Midway | All | 0/0 | 27/40 | 0/0 | 2/0 | 0/0 | 0.0 (0.0) |  | defense,strike,escort | 1 | **keep** (auto) | defensive mission; 27 ships (spawned) in 2 task groups, spread 5.2 km |
| USNMD | New - Midway Anniversary Mission | All | 24/0 | 18/48 | 0/0 | 2/0 | 2/3 | 42.3 (19.5) |  | defense,strike,convoy | 2 | **keep** (auto) | defensive mission (groups scattered: optional regroup); 24 ships (start) in 2 task groups, spread 42.3 km |
| USDA | New - Defense of the Aleutians | All | 6/48 | 49/0 | 0/3 | 1/1 | 1/1 | 0.0 (0.0) | 39.38 | defense,strike,escort | 2 | **keep** (auto) | defensive mission; 6 ships (start) in 1 task groups, spread 0.0 km |
| LOMP04 | LOMP - Hunt for the Cruiser | All | 3/0 | 0/7 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) |  | sortie,strike,escort | 1 | **keep** (auto) | small fleet: 3 ships (start) in 1 task groups, spread 0.0 km |
| PRCP01 | Vanilla - Battle of Santa Cruz | All | 5/0 | 11/18 | 1/9 | 0/0 | 1/2 | 0.0 (0.0) |  | free | 5 | **keep** (auto) | no fixed objective mission; 5 ships (start) in 1 task groups, spread 0.0 km |
| LOMP05 | LOMP - Battle of Santa Cruz | All | 8/25 | 14/16 | 0/2 | 0/0 | 1/1 | 0.0 (0.0) | 50.63 | escort,strike | 1 | **keep** (auto) | small fleet: 8 ships (start) in 1 task groups, spread 0.0 km |
| PRCP02 | PRCP - Defense of Henderson Field | All | 0/0 | 2/25 | 0/0 | 1/0 | 0/0 | 0.0 (0.0) |  | defense,strike,escort | 5 | **keep** (auto) | defensive mission; 2 ships (spawned) in 0 task groups, spread 0.0 km |
| LOMP06 | LOMP - Crucial Cargo | All | 1/18 | 0/0 | 0/0 | 0/0 | 0/1 | 0.0 (0.0) | 22.17 | convoy,escort | 1 | **keep** (auto) | small fleet: 1 ships (spawned) in 0 task groups, spread 0.0 km |
| USNC2 | New - Convoy Chase | All | 21/19 | 1/0 | 0/0 | 1/0 | 5/5 | 52.9 (21.1) | 57.38 | defense,survive,strike | 1 | **keep** (auto) | defensive mission (groups scattered: optional regroup); 21 ships (start) in 5 task groups, spread 52.9 km |
| USNAS | New - Silent Strike | All | 11/5 | 2/8 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 16.46 | escort,strike,convoy | 3 | **keep** (auto) | already phased: 6 objectives, 23 enemy spawns, 3 script phase(s); 11 ships (start) in 1 task groups, spread 0.0 km |
| LOMP07 | LOMP - Battle of the Komandorski Islands | All | 6/12 | 0/0 | 0/0 | 2/0 | 1/1 | 0.0 (0.0) | 22.69 | convoy,escort,strike | 1 | **keep** (auto) | small fleet: 6 ships (start) in 1 task groups, spread 0.0 km |
| LOMP08 | LOMP - Lightning Strike | All | 9/7 | 0/0 | 0/0 | 0/0 | 1/3 | 0.0 (0.0) | 13.62 | strike,survive,escort,convoy | 1 | **keep** | Yamamoto interception: an air mission, one group of 9 planes/ships, objectives are one chain |
| USNCH | New - Cruiser Hunters | All | 24/12 | 7/71 | 0/0 | 0/2 | 3/3 | 69.6 (10.0) | 38.73 | strike,convoy,escort | 3 | **rebuild** | 3 x 8-ship groups strung 70 km along the south edge, CV group hidden in the NW corner, 63-ship enemy blob -> one surface TF + CV TF |
| PRCP03 | PRCP - Invasion of Tarawa | All | 55/2 | 15/0 | 1/3 | 0/1 | 3/4 | 23.1 (11.8) | 2.79 | escort,strike,convoy | 4 | **stage** | Tarawa: 55 ships but 36 are landing craft; groups 23 km apart are the historical fire-support layout; 10 objectives -> stages; fix the bomber spawns |
| USNFJ | New - Retaking the Fijis | All | 23/68 | 20/4 | 4/0 | 0/4 | 2/3 | 44.2 (0.0) | 4.41 | capture,strike | 2 | **rebuild** | US mirror of Fiji: LST + 11 PT 4 km off the Japanese bases, CV TF 44 km NE, Maine alone; 68 enemy ships in 6 groups |
| USNSS | New - Solomons Strike | All | 33/73 | 0/10 | 0/0 | 0/2 | 3/3 | 52.7 (11.0) | 18.41 | escort,strike,capture | 1 | **rebuild** | 3 groups of 11 (2 transport groups + CV group in the NE corner, 53 km), 73 enemy ships in 11 groups, one phase |
| USNCV | New - Battle of the South Pacific | All | 0/21 | 91/57 | 0/0 | 0/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 4 | **rebuild** | 91 player ships spawned in 4 groups (39 km), 216 enemy spawns, 8 objectives, 10 Japanese plane templates point at the old fleet position; FIX: enemy plane spawns head away from the player (0 at their island, 10 pointed at the fleet before the 22.12 move) |
| PRCP04 | PRCP - Battle of the Philippine Sea | All | 26/0 | 5/34 | 2/0 | 0/0 | 3/5 | 26.0 (11.5) |  | strike | 2 | **regroup** | 3 x 8-ship groups 26 km apart -> one CV TF + one BB/screen group |
| USNBR | Bonus - Bull's Run | All | 13/20 | 0/0 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 29.37 | strike,survive | 2 | **keep** | 13-ship surface group, coherent; 8 kamikaze templates point where the fleet started before the move (spawn fix only); FIX: enemy plane spawns head away from the player (0 at their island, 8 pointed at the fleet before the 22.12 move) |
| PRCP05 | PRCP - Divine Winds of Leyte | All | 13/1 | 0/25 | 0/11 | 0/0 | 1/1 | 0.0 (0.0) | 12.19 | strike | 5 | **keep** | Taffy-3 style defence, 5 phases; kamikaze/Betty templates at the island heading away (spawn fix only); FIX: enemy plane spawns head away from the player (4 at their island, 1 pointed at the fleet before the 22.12 move) |
| PRCP06 | PRCP - Battle of Cape Engano | All | 5/11 | 11/16 | 0/0 | 0/0 | 1/1 | 0.0 (0.0) | 53.47 | strike,escort,convoy | 2 | **keep** (auto) | small fleet: 5 ships (start) in 1 task groups, spread 0.0 km |
| PRCP07 | PRCP - Black Cats | All | 0/10 | 23/19 | 2/0 | 0/0 | 0/0 | 0.0 (0.0) |  | convoy,strike,defense | 4 | **keep** (auto) | already phased: 8 objectives, 48 enemy spawns, 4 script phase(s); 23 ships (spawned) in 2 task groups, spread 9.4 km |
| FINAL | New - The Final Battle | All | 56/9 | 0/90 | 0/1 | 0/0 | 4/4 | 105.9 (16.0) | 33.47 | strike,capture | 4 | **rebuild** | 56 ships in 4 groups (BB, 2 CV, Alaska group alone in the NE corner, 106 km), 8 objectives -> 2 TFs, 4 stages |
| LOMP10 | LOMP - San Jose Skirmish | All | 3/8 | 0/0 | 3/0 | 1/0 | 0/2 | 10.2 (0.0) | 21.65 | escort | 1 | **keep** (auto) | small fleet: 3 ships (start) in 0 task groups, spread 10.2 km |
| PRCP08 | Vanilla - Air raid on Indochina | All | 0/18 | 0/0 | 4/0 | 0/0 | 0/0 | 0.0 (0.0) |  | free | 4 | **keep** (auto) | no fixed objective mission; 0 ships (spawned) in 0 task groups, spread 0.0 km |
| USNIJ | New - Battle of Iwo Jima | All | 28/28 | 30/16 | 0/0 | 0/1 | 2/2 | 37.2 (6.0) | 32.51 | strike | 2 | **regroup** | 2 groups 37 km apart (6 km before the move) -> back within 8-10 km |
| LOMP11 | LOMP - Onslaught | All | 3/0 | 0/0 | 0/12 | 0/0 | 1/1 | 0.0 (0.0) |  | survive,escort,defense | 1 | **keep** (auto) | defensive mission; 3 ships (start) in 1 task groups, spread 0.0 km |
| USNOS | New - Battle of the Osumi Islands | All | 35/38 | 9/30 | 3/0 | 0/3 | 2/2 | 19.7 (15.3) | 39.39 | escort,capture,strike,convoy | 2 | **regroup** | CV group (6 CV) and invasion group 20 km apart, 8 objectives already phased -> CV TF 4 CV, 2 extra CV + escorts as second group following |

### Training ranges (14)

| ID | Name | Side | Ships P/E | Hidden P/E | Planes P/E | Bases P/E | Groups maj/all | Spread km now (orig) | Near. enemy km | Objective | Ph | Verdict | Reason; fix |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| TRN1 | FE.mtree_trn01_name | Jap | 0/6 | 0/0 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | defense,strike | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN2 | IJN Sea Training - Real Ships | Jap | 0/6 | 0/3 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN5 | IJN Sea Training - Paper/Late War Ships (1/2) | Jap | 0/6 | 0/3 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN5_2 | IJN Sea Training - Paper/Late War Ships (2/2) | Jap | 0/6 | 0/3 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN5F | IJN Sea Training - Paper/Late War Ships (all) | Jap | 0/6 | 0/3 | 1/0 | 1/0 | 0/0 | 0.0 (-) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN3 | FE.mtree_trn03_name | All | 0/6 | 0/0 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | defense,strike | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN4 | USN Sea Training - Real Ships (1/2) | All | 0/6 | 0/0 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN4_2 | USN Sea Training - Real Ships (2/2) | All | 0/6 | 0/0 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN4F | USN Sea Training - Real Ships (all) | All | 0/6 | 0/0 | 1/0 | 1/0 | 0/0 | 0.0 (-) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN6 | USN Sea Training - Paper/Late War Ships | All | 0/6 | 0/0 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN7 | Ship Mods - Axis (Italy/Germany) | Jap | 0/6 | 0/3 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN8 | Ship Mods - Allied (France) | All | 0/6 | 0/0 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN9 | Community Ships - Allied (Carol & Random) | All | 0/6 | 0/0 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |
| TRN10 | Community Ships - Japan (Carol & Random) | Jap | 0/6 | 0/3 | 1/0 | 1/0 | 0/0 | 0.0 (0.0) |  | strike,survive | 1 | **keep** (auto) | training range (player ship spawned by the range script) |

### Post-War Campaign (1)

| ID | Name | Side | Ships P/E | Hidden P/E | Planes P/E | Bases P/E | Groups maj/all | Spread km now (orig) | Near. enemy km | Objective | Ph | Verdict | Reason; fix |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| PW02 | Chumonchin Chan | All | 3/12 | 0/0 | 0/0 | 0/0 | 1/1 | 0.0 (-) | 9.48 | free | 1 | **keep** (auto) | new mission 22.12 (new_missions_1222.md), built coherent |
<!-- TABLE END -->

## 5. Notes for the AI code

What the redesigned missions need from the AI / script library (existing helpers: `JoinFormation`, `luaSpawnAndJoinGroup` in ijn_20_fiji.lua,
`NavigatorMoveToRange`, `luaDelay`):

1. **Group follows group.** A second group (TF2) keeps station on the CV TF leader at a fixed offset (e.g. 5-8 km ahead or 3-5 km astern on the
   leader's course), matches the slowest ship's speed, and re-forms after combat. Today `JoinFormation` only builds one formation around one
   leader; a 25-ship formation is unmanageable, so a "follow group at offset" order is needed.
2. **Wait for escorts.** A group (transports, invasion group) holds or circles at its waypoint until N escorts are within R km, then sails on;
   the same order for "do not enter the target area until stage N is done".
3. **Attack-move toward a base / island.** Move toward a target base, engage targets of opportunity on the way, stop at a stand-off distance
   (about 0.9 x own gun range) to bombard, landing ships go to the landing point only after the area is suppressed.
4. **Spawn relative to the player.** Waves and reinforcements spawn at a bearing and distance relative to the player's fleet centre (or the
   objective), outside sight and gun range, heading at their target. Fixed scene coordinates broke when the 22.12 move shifted the fleets.
5. **Plane strikes: heading at spawn.** A spawned strike gets its heading (and first waypoint) toward its target at spawn time, and spawns from
   its carrier / airfield or out of sight on the line base -> target, never over its island pointing elsewhere.
6. **Carrier stand-off.** The AI CV TF keeps a minimum distance from enemy surface groups (more than the new gun range) and turns away when one
   closes; the escorting TF2 places itself between the carriers and the threat.
7. **Stages in the HUD.** Stage objectives replace the 5-at-once list; the next stage's objectives appear when the current ones are done,
   with a short pause before the next wave arrives (time to rearm planes, regroup).
8. **One fleet, many groups in the move tool.** world_far / world_move must move the player's whole fleet (visible + hidden, plus its plane
   templates) as one rigid body; same for each enemy fleet. Re-run after the redesign so the new layouts keep their shape.
9. **Designated units = the fleet.** Each mission's `allunitsid` / `allunitsnum` in missiontree.lua must list exactly the classes / numbers of
   the regrouped fleet (`catalogue_build.py --detail <ID>` prints the ship classes per group).
10. **Balance check for Japanese missions.** After regrouping, compare the player's stage-1 force with the enemy's stage-1 force (ships and
    planes in range); the Japanese side must not face the whole US fleet at once (Fiji: 64 Allied ships at start today).
