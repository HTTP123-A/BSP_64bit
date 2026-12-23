# attack_ctl - own attack-flying rules for bombers and torpedo planes (design, offline prototype)

Branch attack_ctl (from attack_ai ebf34fe82). Nothing installed; no game run. Tools: tools/attack_ctl/. Outputs: E:\BSP_wt\attack_ctl_out.

## 1. Approach: per-class rule controller, parameters tuned offline in a historical box

Chosen: a fixed-rule state machine per role (dive/glide bomb, torpedo) whose few numbers per class (dive angle, release
height window, dive speed, aim tolerance; drop height, drop speed, release range window, descent slope) come from a table.
The table is searched offline (small evolution strategy, diagonal CMA-like) inside a box of historical figures (bounds.tsv,
one source per row), then frozen.

Why not fuzzy: the decisions are crisp windows (release when the predicted impact is on the ship and the height is inside the
window; drop when level, low, slow enough and in range). The smoothness a fuzzy layer would add already comes from the plane's
own pitch/turn rate limits. Fuzzy would add many membership numbers with no history to anchor them.
Why not a genetic/neural pilot: it would need the flight model to be exact and gives numbers nobody can check against history;
the rule controller has 4-5 numbers per class, each with a historical meaning, and the search only picks inside that box.

What the controller must never do (project rules): no weapon guidance - bombs and torpedoes stay unguided, only the plane's flight
and the release moment change; every change behind a replace.ini key; declared in MOD_CHANGES.

## 2. Simulator (tools/attack_ctl/sim.py) and its check against ATK_REF2 (tools/attack_ctl/validate.py)

- Plane: point mass; flight-path pitch rate limited by the class PitchSpd (nose-down x NegativePitchRatio) and PitchAccel, pitch
  floor -1.02 rad, turn rate v / TurnCircleRadius, speed from throttle / gravity / drag / brakes (brake x (1 + 28 DragPitchRatio)),
  all class numbers read from vehicleclasses.lua (classes.py).
- Bomb: the exe's fall time (7BCC80, u = vy - 3), throw x 0.75 (fitted: the recorded SBD release), robots.lua aim errors,
  1 % slant dispersion (assumed). Torpedo: the game's aircraft torpedo (51.444 m/s, 60 s, breaks above MaxFall 50/60 m).
- Ship: 4 hull sizes, 0-12 m/s, 70 % turn hard (1.5-4 deg/s) inside 1500 m and comb torpedoes 3.5-5 s before impact.
- Flak proxy: hazard 0.02 x exp(-slant / 800 m) per s (relative only). Pilot's estimate of the ship's speed/course off by 1.5 m/s / 5 deg.
- Score = mean(hit x survival at release) - 0.5 x crash rate.

Validation on flight ATK_REF2 (12 planes, 3247 samples at 0.2 s): see RESULTS below.

## 3. Results

Validation (validate.py, ATK_REF2):
- kinematics, 92 windows of 20 s: horizontal error median 5.4 m / p90 12.8 m, height median 7.1 m / p90 19.1 m (pass: < 30 / < 25 m);
- pitch rate limits: recorded maximum 0.74-1.00 x PitchSpd on all 12 planes (the sim never exceeds PitchSpd); dive floor -1.02/-1.04 rad;
- original-logic surrogate flown from each recorded start: height-vs-range RMS median 24 m (10-71 m) over 10 attacks, and it releases /
  keeps the weapon exactly as the flight did on 10 of 10 (SBD, Val release; Catalina / Mavis / Emily dives keep their bombs under the
  exe ceiling; TBF, Mavis, Emily torpedoes release; Catalina, Kate keep them).
The surrogate's release window is fitted to the recorded gate openings (the exe's anchor point is not modelled), so the exe hit rates
below are estimates; the sensitivity row b20_aim25 (the dive_gate.py aim test) gives 29-48 % instead of 32-39 % for the fast divers.

Test: 1000 scenarios per class (seed 99), tuned on 200 others (seed 11); hit = weapon inside the hull. Full table: results.tsv,
parameters with box and source: params.tsv (tools/attack_ctl/).

| role | plane | exe hit / released | B20 hit / released | new hit / released | new release h / range (m) | survival exe -> new |
|---|---|---|---|---|---|---|
| dive | SB2C | 32 % / 100 % | 32 % / 100 % | 65 % / 86 % | 205 / 111 | 0.84 -> 0.81 |
| dive | SBD | 37 % / 98 % | 37 % / 98 % | 64 % / 84 % | 216 / 108 | 0.83 -> 0.80 |
| dive | TBF | 33 % / 99 % | 33 % / 99 % | 77 % / 100 % | 266 / 207 | 0.84 -> 0.83 |
| dive | B-25 | 32 % / 69 % | 32 % / 69 % | 80 % / 100 % | 181 / 167 | 0.79 -> 0.81 |
| dive | PBY | 1 % / 3 % | 28 % / 72 % | 81 % / 100 % | 152 / 158 | 0.74 -> 0.80 |
| dive | D3A | 39 % / 97 % | 39 % / 97 % | 56 % / 77 % | 198 / 108 | 0.83 -> 0.80 |
| dive | D4Y | 33 % / 100 % | 33 % / 100 % | 66 % / 86 % | 205 / 112 | 0.84 -> 0.82 |
| dive | B5N | 37 % / 98 % | 37 % / 98 % | 74 % / 100 % | 280 / 220 | 0.83 -> 0.82 |
| dive | G4M | 6 % / 11 % | 35 % / 86 % | 74 % / 100 % | 233 / 211 | 0.72 -> 0.79 |
| dive | H6K | 0 % / 1 % | 18 % / 55 % | 74 % / 100 % | 220 / 213 | 0.74 -> 0.80 |
| dive | H8K | 0 % / 0 % | 16 % / 49 % | 75 % / 100 % | 253 / 239 | 0.75 -> 0.81 |
| torpedo | TBD | 81 % / 82 % | - | 91 % / 100 % | 29 / 516 | 0.80 -> 0.74 |
| torpedo | TBF | 98 % / 100 % | - | 93 % / 100 % | 25 / 482 | 0.81 -> 0.76 |
| torpedo | PBY | 0 % / 0 % | - | 92 % / 100 % | 10 / 516 | 0.73 -> 0.75 |
| torpedo | B5N | 0 % / 0 % | - | 94 % / 100 % | 20 / 446 | 0.73 -> 0.78 |
| torpedo | B6N | 81 % / 82 % | - | 94 % / 100 % | 21 / 438 | 0.80 -> 0.78 |
| torpedo | G3M | 0 % / 0 % | - | 92 % / 100 % | 28 / 496 | 0.71 -> 0.77 |
| torpedo | G4M | 0 % / 0 % | - | 93 % / 100 % | 32 / 504 | 0.71 -> 0.76 |
| torpedo | H6K | 90 % / 100 % | - | 94 % / 100 % | 33 / 439 | 0.78 -> 0.78 |
| torpedo | H8K | 91 % / 100 % | - | 94 % / 100 % | 31 / 439 | 0.78 -> 0.78 |

Reading:
- Flying boats and Betty as bombers: the exe dives them at 58 deg and keeps the bombs (0-6 % hits); B20's 450 m ceiling gives 16-35 %;
  the rule controller flies a historical <= 26 deg glide and gets 74-81 %, release 100 %.
- Fast dive bombers (SBD, SB2C, Val, Judy): 32-39 % -> 56-66 %. The historical release floor (no release under 180 m = 360 m real)
  costs 14-23 % releases; without the floor the same controller reached 77-81 % (first tuning run) at 150 m release height.
- Torpedo: where the exe works (TBF, Mavis, Emily) the new run is equal or slightly lower in score (TBF 0.87 -> 0.80) because the
  Mk13 speed limit (<= 62 m/s) lengthens the run; where the exe holds 77-95 m (Catalina, Kate; Nell/Betty by extrapolation of the
  default hold) it goes from 0 % to 92-94 %.
- The arcade torpedo (51 m/s) makes any correct drop a 90+ % hit; the weak point is getting low and slow inside the window, not aim.

## 4. How it plugs into the game (steps 1-3 built; step 1 flown in ATK_B20)

Key: `attack_ctl=0|1` in config/replace.ini and config/game/replace.ini (1; 0 = the exe / B20 behaviour, for comparison flights).
Table: src/x64/clean/own/ai/attack_ctl.tsv + attack_ctl_table.h, written by tools/attack_ctl/table_check.py --write from params.tsv /
results.tsv / scale.tsv; a class not in the table keeps the exe logic. The owner allows our own states (21.12): no exact port first.

Step 1 - glide (own 9C5180, ctlTick): with attack_ctl=1 and the plane's class in the table:
  a. pitch command `-min(LOS to Q, cap)`, cap = the steeper of gamma and the LOS at the glide's start (<= 1.02);
  b. brake / throttle words (steering 2A8 / 278, as bot_attack_run_ticks.cpp) toward v_dive x kSpeedScale;
  c. release test: predicted impact (fall time 7BCC80, throw x kThrowShare = sim.THROW_K 0.75: the simulator's bombs fall short of the
     drag-free throw, so the game's prediction must use the same share; B20.0 used the full throw and released higher than the simulator
     would: 248-298 m in ATK_B20 against ~200 m) within `tol` of the lead
     point and `h_min <= height <= h_rel` and height >= pull-out floor (v / PitchSpd x (1 - cos pitch) + 60 m);
  d. state end: below the floor without a release -> done (the exe's flag +18), bombs kept.
  e. aim: the target's own position (the approach's target reference +48 -> its +FC), as the simulator; not the exe's aim point (+4C).
  The B20 releaseCeiling change stays the attack_ctl=0 path.
Flight ATK_B20 (B20.0 = 250119e4e, LG, attack_trace=1; tools/attack_ctl/b20_ctl_tracks.csv, validate.py check 5): 11 glides of our rules
  (10 D3A, 1 SBD). The glide converges as in the simulator: the gate's miss is large high up by design (170-250 m at 1300 m; the predicted
  impact closes on the aim point only as the plane nears h_rel, the simulator from the same starts shows the same) and 9 dives released at
  248-298 m with miss 2-6 m (< tol); one SBD trace ends at 321 m (plane lost), one D3A crossed zero miss 0.7 m above h_rel and kept its
  bombs. Recomputed from the recorded speed, pitch, height and track, the gate's predicted impact fits the logged miss to 0.2-0.8 m
  against one fixed point per plane: units, signs, fall time and lead are right. That point is not the ship: it is the exe's aim point
  (approach +4C, slot 0 9C40A0, written by BotApproachTargetRef_Update 9FADA0: a random point of the ship's body frame minus the exe's aim
  error), 8-152 m (median 80 m) from the ship. Our glide brought its bombs onto that point, i.e. mostly beside the ship; fixed by e.
  The simulator from the same starts (B20.0 rows, throw share 1.0, speed held to the recorded one) releases within 35 m (median 9 m) of
  the game.
B20.1 (22.12, after ATK_B20):
  f. Q consistent with the release test: Q lies hRel / tan(gamma) - kThrowShare x throw(max(vDive, speed), gamma, hRel) beyond the aim
     point (diveTaskTick before the dive: vDive). B20.0 placed Q with the drag-free throw at vDive while the release test used 0.75 x the
     throw, so the plane reached the predicted-impact match ~100 m under hRel (sim D3A 199 m against 300). Now the sim releases near hRel
     (median 10-40 m under it, the miss closes inside tol); the table was re-tuned for it (tune.py, 35 generations dive / 15 torpedo, the
     historical boxes unchanged).
  g. Brakes: the game held 64-67 m/s (pitch -0.86..-0.98) with full brakes and power 0.3 at vDive 60, the simulator 72. sim.BRAKE_K
     refitted from ATK_B20 (least squares over 1983 glide ticks of 11 dives, extract_ctl.py): 13 -> 19.4 (same quadratic form; the ATK_REF2
     checks stay green and its braked Val / flying boats come closer). The simulator's dive power follows ctlTick (0.3 + full brakes when
     faster than vDive, else 0.7). validate.py check 5d: the simulator's speed integrated along the recorded pitch with that rule holds the
     game's within -0.3..+0.6 m/s (plant: the old constant gives +6..+7, caught by table_check --selftest).
  Re-tuned table (tune.py test, 1000 scenarios seed 99; old = the B20.0 table in the B20.0 sim): dive hit / released / median release h:
  SB2C 68 % / 95 % / 215 m (old 65 / 86), SBD 71 / 97 / 208 (64 / 84), D3A 69 / 92 / 191 (56 / 77), D4Y 64 / 91 / 190 (66 / 86), TBF 64 / 85
  / 292 (77 / 100), B-25 74 / 94 / 211 (80 / 100), PBY 78 / 98 / 185 (81 / 100), B5N 66 / 90 / 332 (74 / 100), G4M 74 / 99 / 278 (74 / 100),
  H6K 73 / 97 / 213 (74 / 100), H8K 76 / 99 / 250 (75 / 100); B20 exe path on the same scenarios 1-38 %. The fast divers now dive at
  vDive 105-110 (the box top: the brakes would only slow a dive that the release no longer needs low) and release at 200-230 m (box 180-320);
  D3A is off the 80 % release gate (92 %). The glide bombers that relied on the low release (TBF, B5N, B-25) lose 3-13 points. Torpedo rows
  re-tuned with the new brakes: 91-94 % hits, 100 % released (TBF stays exe).
Step 2 - our push-over (own row round the dive task's tick 9C8790, diveTaskTick; the a3tasks row beside it runs first): a plane of the
  table still in the exe's attack run (7BC) or fly-above (778) enters the glide state (754) when the LOS to its dive point Q reaches
  gamma - lead and it faces the target (< 0.35 rad); from turn-down (79C) or aim-dive (734) it enters the glide at once. Too close for its
  dive (LOS > gamma + 0.02: flying at gamma it passes over Q; the ATK_REF2 Catalina's dive task began 2.3 km out, inside its push-over
  point) it flies away from the target until Q is 2.2 turn radii beyond the push-over distance, then turns back in (sim.NewDive extend /
  back). This lets TBF, Kate, B-25, Catalina, Betty, Mavis and Emily into the table. Trace: attack_trace gate=pushover.
Step 3 - torpedo (own row round the torpedo task's tick 9D4850, torpedoTaskTick, file own/ai/attack_ctl_torpedo_run.cpp): while the task
  of a table class is in attack run (6B4), aim (710) or prepare (740) with a torpedo and a target, the tick does the exe's approach update,
  move-to ranges, transition rule and tail itself and runs our run instead of the state's tick (the exe's states release on their own,
  so they must not run): intercept point = ship + its velocity x (range / torpedo speed + 1 s); height h_drop + max(0, d - r_hi - 300) x
  tan(gamma_d), capped at the start height (no pop-up); at least 80 m over land (pilots' ground map under the plane, 2 s and 5 s ahead) and
  no release there; power / brakes to v_drop x kSpeedScale; release (releaseOrdnance, rounds - 1) when level (|pitch| < 0.08), height <=
  h_drop + 5, range in [r_lo, r_hi], heading error < 3 deg; then go-away (6D8); past the window (range < r_lo - 100) go-away with the
  torpedo. TBF stays with the exe (exe 98 % vs ours 91 % in sim). The Codex exact port (C:\BSP\w\torp_port) has not landed; ours does
  not need it. Trace: attack_trace gate=torp.
Scale: the one factor is tools/attack_ctl/scale.tsv speed_scale (1.0 now). The plane rescale (BSP_Source docs/mod/proposals/scale_ranges,
  f = 0.62) sets it: classes.py scales MaxSpd / TravelSpeed / StallSpd / Accel / TurnCircleRadius for the simulator, the table's v_dive /
  v_drop / turn radius follow in the game through kSpeedScale, heights and ranges stay machine metres; table_check.py then flies the table
  again and fails a class that no longer meets its gates (re-run tune.py for it).

Sim, table_check.py (300 scenarios, seed 5; the old path on the same scenarios; B20.3 table: consistent Q, brakes fitted to ATK_B20, the game's ground
avoidance of ATK_B22 in the simulator and in the release floor):

| role | plane | ours hit / released | old hit (B20 exe dive; exe torpedo) |
|---|---|---|---|
| dive | SB2C | 58 % / 96 % | 35 % |
| dive | SBD | 56 % / 98 % | 37 % |
| dive | TBF | 60 % / 87 % | 37 % |
| dive | B-25 | 70 % / 94 % | 33 % |
| dive | PBY | 77 % / 97 % | 31 % |
| dive | D3A (Val) | 60 % / 96 % | 44 % |
| dive | D4Y (Judy) | 55 % / 94 % | 37 % |
| dive | B5N | 62 % / 89 % | 37 % |
| dive | G4M | 70 % / 100 % | 38 % |
| dive | H6K | 79 % / 96 % | 22 % |
| dive | H8K | 75 % / 99 % | 18 % |
| torpedo | TBD | 92 % / 100 % | 79 % |
| torpedo | PBY | 93 % / 100 % | 0 % |
| torpedo | B5N | 95 % / 100 % | 0 % |
| torpedo | B6N | 94 % / 100 % | 78 % |
| torpedo | G3M | 93 % / 100 % | 0 % |
| torpedo | G4M | 94 % / 100 % | 0 % |
| torpedo | H6K | 95 % / 100 % | 91 % |
| torpedo | H8K | 95 % / 100 % | 93 % |
No run flies into the sea (0 % below 2 m). Every class releases >= 87 %.

MOD_CHANGES rows (src/x64/clean/changes/ai_rules.tsv): 009C5180, 009C8790, 009D4850 ai_attack_ctl feature, switch attack_ctl=0.

Automatic checks (player.py runs table_check.py --selftest):
  - table_check.py: the files are what --write makes; every number inside its historical box; torpedo drop height + 5 <= MaxFall, range
    window not empty; each class flown in sim releases >= 80 %, never into the sea, hits more than the old path. Plants: number outside its
    box, hand edit of the header, empty dive window, empty torpedo window, a torpedo row that cannot release in sim.
  - validate.py: the simulator reproduces ATK_REF2 (kinematics, limits, release / no release 10 of 10); check 4: our rules flown from the
    recorded starts (still and turning ship) never go into the sea and release against the still ship (plant: a run aimed 5 m under water);
    check 5 replays flight ATK_B20 (gate model, aim point, release height, 5d glide speed under brakes; plants: aim, throw share, brake 13).
  - after the first flight with attack_ctl=1: attack_trace rows gate=ctl / pushover / torp replayed against the table (release inside the
    window; no plane below 2 m).

### B20.3: flight ATK_B22 (B20.2 in the installed game, USN05) released nothing; root causes and fix

ATK_B22 (Lenovo, attack_trace=1): D3A / B5N flew ~25 dives of our glide and released 0-1 times; the simulator said 64-71 % hits. Three
causes, none of them in the simulator:
  1. The heading. 1934eb1ed moved the pitch and the release test from the exe's aim point (approach +4C: a random point of the ship's body
     frame plus the exe's aim error) to the ship itself, but the heading command stayed the exe's (bearing to that point, aim_off 44-230 m
     from the ship). The planes flew straight past the ship 66-75 m abeam (roll ~0; cross_track in the samples), so the predicted impact
     could never come within tol. The logged aim_off is that offset of the exe's point, not our aim error; validate's fitted gate point
     (median 7 m from the ship) is the release test's aim, as built. Fix: ctlTick steers at the ship's lead point (near: roll rate =
     turnBetween x 8, as the exe; far: heading command); the release and the state end use our heading error.
  2. The game's pilot ground avoidance. In every D3A dive the pitch left its command (nose up) and the speed fell (105 -> 60 m/s) once
     the time to the sea at the sink rate was under ~5 s (onset 4.6-5.2 s, median 5.1). The B20.1 table (D3A v_dive 105, h_rel 203 m:
     2.5 s) put the whole release window inside it (B20.0, 64 m/s and 250-300 m, released at ~5-6 s and worked). Fix: sim.step models it
     (AVOID_T 4.8 s, dives steeper than 0.35 rad: nose up, brakes); NewDive and ctlTick release only above RELEASE_T = 5.3 s of sink
     (kReleaseSeconds); re-tuned (tune.py dive, 35 gens, E:/BSP_wt/attack_ctl_out/tune5). The steep divers' h_rel box goes up to 450 m
     (robots.lua DiveBombReleaseAlt 350-450): at game speeds (scale 1.0) a 50-60 deg dive needs ~400 m above the target for 5.3 s of
     sink. PBY set by hand inside its box (0.52 rad, 250 m, 82 m/s, tol 7.5): tune5's row kept its bombs from the ATK_REF2 start (check 4).
  3. The push-over never ran early enough. Every plane stays in the dive task's first state (constructor 9C7710: 4F0 leader, 52C wingman)
     until the exe hands over through fly-above (one tick) to the glide at 1000-1150 m; our gate watched only fly-above / attack run, so a
     shallow class (B5N gamma 0.48, push-over ~2.6 km out) always began its glide too steep and overflew. Fix: the push-over gate also
     runs in 4F0 / 52C (push only, no extension from the formation); a glide that begins too close extends inside ctlTick (phase 1 fly
     away level, 2 turn back in, then the dive at gamma - lead), as sim.NewDive step 2.
No torpedo run in ATK_B21 / ATK_B22: those flights flew plain USN05 (no REF scene overlay); there the Japanese strike carries bombs
(Kates Equipment 2) and the exe gives them the dive task. ATK_REF2 / ATK_B20 had the make_ref_scene.py overlay (TBF, Kate, PBY, Mavis,
Emily with torpedoes).
validate.py check 5 now gates: e. >= 60 % of the dives release, f. the flight line passes the gate's aim point within 15 m, g. at most
25 % of the dives see the pitch leave its command before the release / end, and the onset fits sim.AVOID_T (ATK_B22: within 0.5 s).
ATK_B22 is a known-bad flight: it must fail c, e, f, g (table_check --selftest plants: ATK_B22 taken as good; no avoidance in the sim).

### B20.4: flown on the game (ATK_B24-B27, win4060 / Lenovo, USN05 and the REF scene)

- ATK_B23 was a stale freeze (B20.1 table): build.json carries commit + modules time, pack_player refuses a stale or foreign freeze,
  the trace logs the table hash (event=table), validate refuses a flight whose rows / hash are not its entry's.
- Push-over fitted to 18 real push-overs (slow nose-down onset); predictive push in sim and C++; the dive may steepen while 5.3 s of
  sink stays under h_rel; last-chance release at 1.5 x tol. ATK_B24a: D3A 9/9 released at 374-381 m (miss 3-12 m).
- Kates never dived: the exe's transition rule (9C83E0) takes any attacking state back to the formation while the approach's attack
  flag (+4C8) is off, beyond ~1100 m, and it runs before the state's tick. B20.4d runs the task's tick itself for our glide with the
  flag held. ATK_B26: D3A 9/9, Kate 7/9 (2 shot down), the sim's release height within 4 m median / 11 m max of the game's.
- Torpedo: the run was gated on approach+2C (the exe's pending drops, always 0) and never ran; now on the stores. The land test read
  the pilots' avoid-zone map (62-76 m over water off Midway): now the world's ground. Our run replaced the state's tick, so the
  pilot's gain / cruise height / flags were never set and the pilot's avoidance held a Kate at 86 m: now the state's tick runs first.
  ATK_B27b: TBF 1/1, Kate 1/1 torpedo releases.
- Flying boats (B20.4f-h): the pilot's own avoidance (99F1C0 / avoid flags) held them over the drop height: its avoid-zone map reads
  60-80 m over the water off Midway (PBY level at 90 m), it climbed over the target ship (H8K), and its ground margin grows with the
  plane (H6K 35-58 m over a 34 m drop). The run gives the pilot the world's ground (task+268 = 1) over water, and on the final run
  clears the vehicle and (over the sea, above 10 m) the ground flags; descent may steepen to 0.2 rad 20 m above the slope. The sim
  models the pilot's floor and climb (PILOT_GROUND / PILOT_MARGIN / PILOT_SHIP_AVOID); check 4 adds the ATK_B27b run starts;
  three selftest plants. ATK_B30b (038466f99, 420 s): TBF, PBY, Kate, H6K, H8K torpedo 1/1 each, released at 21-47 m, lowest
  21 m, none into the sea.
