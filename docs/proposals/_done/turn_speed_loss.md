<!-- status: done (archived 2026-12-22, finished work) -->
# Speed loss in turns (design proposal, 15/12/2026)

Status: **design only**. Nothing built, nothing run, no existing source changed. Default OFF (`[turnloss] enabled=0`).

## Tóm tắt (cho chủ dự án)
- Hiện tại **tàu không mất tốc độ khi bẻ lái**. Hàm tốc độ dọc 0x92D300 chỉ giảm tốc độ mục tiêu theo độ chúi mũi; HEEL2 có tham số
  `speed_loss` nhưng chỉ dùng để tính góc nghiêng, không động vào vận tốc (chú thích trong code ghi rõ "game khong giam toc khi quay").
- Đề xuất: khi tàu đang quay, hạ tốc độ mục tiêu: `target_eff = target * (1 - c * q^2)`, `q` = tốc độ quay hiện tại / tốc độ quay khi bẻ hết lái.
  `c` theo dáng thân tàu (rộng/dài): khu trục mất ~28 %, tuần dương ~28 %, thiết giáp ~35-40 % khi bẻ hết lái. Mất dần trong vài giây
  và hồi dần khi trả lái về giữa (khu trục ~5 s, thiết giáp ~10-15 s).
- Móc vào đúng chỗ đã có: `AxialHook` (0x92D300) trong `shipphys.cpp`, chỉ khi `[shipphys] mode=replace`. AI không phải đổi gì.
- Thử trên Lenovo: khu trục, tuần dương, thiết giáp; đo tốc độ trước, trong và sau khi bẻ hết lái.

---

## 1. Findings: the ship drive today

### 1.1 Where speed and turning are computed
The per-tick ship motion is `UnitInstance_UpdateShipMotion 0x825F20`. The pure C++ reference of one step is
`src\shared\entry\ship_kernel.h` (comment lines 1-8 list the exe functions):
- **Engine / forward speed `0x92D300`** (`shk::Step::Speed`, `ship_kernel.h:274-287`; live replacement `bsps_axial`,
  `src\game\physics\physics\src\ship_motion.cpp:81-111`):
  `want = (1 - |r2.y|) * target` (only the pitch of the bow reduces it), then the forward speed moves toward `want` at
  `accel` (class `+0x504`) or `retard` (class `+0x508`, scaled by crew skill `unit+0x1038`, ShipGlobals `+0x228`), doubled below 3 m/s.
  The side velocity is kept as it is. **No term uses the rudder or the yaw rate.**
- **Steering `0x92E8C0`** (`Step::Steer`, `ship_kernel.h:303-321`; hook `SteerHook`, `shipphys.cpp:437`): rudder `ctrl+0x80` moves to the
  wanted rudder `unit+0x984` at 0.5 /s; yaw rate moves to `YawRate(rudder)` at 2 rad/s^2.
- **Yaw rate `0x811890`** (patched RUDDER, jump to `0x122F100`, lag constant at `0x122F000`) -> `0x82ECB0 yawRateOf` ->
  `0x82E890 radiusFactor` (`src\game\ships\turning.cpp:16-23`): `yaw = turnRate(cls+0x4F8) / den(speedShare) * (v / topSpeed(cls+0x500)) * rudder * steeringPower(unit+0x9DC)`.
  So the yaw rate is proportional to speed: the **turning radius barely depends on speed** (only through the 3-point `den` curve).
- **Heel**: old exe patch `HEEL` at `0x933AA7` -> cave `0xCE1220` (constants `0xCE1200`, `K * mass * clamp(yaw * V, +-2)`, cap 10-15°),
  read by `slaw::GatherConstants` (`src\game\features\ship_law.h:22-32`). With `[heel] model=1` + `[shipphys] mode=replace` (both set in
  `config\game\bsp_ultra.ini` lines 277-279 and 385-387) the newer **HEEL2** law runs instead (`src\game\physics\physics\src\ship_heel.cpp`).
- **AI**: `[shipdrive] enabled=1 mode=replace` ports `DriveOrderRing 0x9F3F80` (`src\game\ai\ai\src\ship_drive.cpp`). It steers by heading
  error and only compares the forward speed with **0.4 m/s and 1 m/s** thresholds (lines 102-109, 231-233, 425-426). Course prediction
  `placeAfter 0x8120E0` (`src\game\ships\helm.cpp:99-110`) uses the **actual** velocity, so it stays consistent if the ship slows down.

### 1.2 Does a turn speed loss exist?
**No.** `BspsHeelParams::speed_loss` (`src\game\physics\physics\include\bsp_ship.h:137`, default 0.25, ini `[heel] speed_loss`) is only used inside
HEEL2 (`ship_heel.cpp:201`, `kv = 1 - speed_loss * |rudder|`) to compute the centripetal acceleration for the heel angle. The comment there says
the game does not slow down in turns. The water forces (`0x9329C0`) damp the side velocity, not the forward one.

### 1.3 Class data that matters (from `out\game\scripts\datatables\autoload\vehicleclasses.lua`)
| Class | Type | Length | Width | MaxSpeed m/s (kn) | MaxAccel | Retardation | B/L |
|---|---|---|---|---|---|---|---|
| Fletcher 1943 | Destroyer | 110 | 10 | 18.78 (36.5) | 3 | 2 | 0.091 |
| Shimakaze 1943 | Destroyer | 118 | 10 | 21.04 (40.9) | 3 | 2 | 0.085 |
| Cleveland 1945 | Cruiser | 180 | 16 | 16.72 (32.5) | 3 | 2 | 0.089 |
| Iowa 1944 | BattleShip | 220 | 33 | 16.98 (33.0) | 1.5 | 1 | 0.150 |
| Yamato 1945 | BattleShip | 262 | 33 | 13.89 (27.0) | 0.3 | 1 | 0.126 |
| Elco PT | TorpedoBoat | 24 | 4 | 25.72 (50) | - | 4 | 0.167 |
In memory: length `cls+0xA0`, width `cls+0xA4`, mass `cls+0xB0`, top speed `cls+0x500`, turn rate `cls+0x4F8`, accel `cls+0x504`, retard
`cls+0x508` (`ship_law.h:68-69`; note `ship_types.h:118` calls `+0x508` "acceleration": the shipphys/kernel naming, checked against the exe,
is accel `+0x504` / retard `+0x508`). There is no `TurnCircleRadius` for ships (that key is for planes).

---

## 2. The rule

Real ships lose 20-50 % of their speed in a hard turn (drift angle of the hull, rudder drag, heel). Most of the loss comes from the hull's
drift angle, which grows with how hard the ship is actually turning relative to its length. We use the measured yaw rate, not the rudder, so the
loss builds up as the ship starts turning and fades as it straightens, with no extra state for "turning or not".

```
r      = |dot(w, r1)|                      yaw rate now (rad/s)           w = mot+0xC, r1 = body+8+12 (up axis)
r_max  = |YawRate(unit, 1.0)|              yaw rate at full rudder, at the current speed (0x811890, already called by SteerHook as YawCb)
q      = clamp(r / r_max, 0, 1)            share of a hard turn
beta   = atan2(|v_side|, |v_fwd|)          drift angle (optional term, small in this game: hydro damps side speed)
loss   = c * q^2 + d * sin(beta)^2         target loss share
f_tgt  = 1 - min(loss, 0.6)
f     <- f + (f_tgt - f) * (1 - exp(-dt / tau))      tau = tau_in if f_tgt < f, else tau_out (recovery)
target_eff = target * f,   but never below min(target, 3 m/s)
```
The engine law then moves the forward speed toward `target_eff` with the class accel/retard limits as today, so the loss looks like drag and the
recovery is the ship accelerating again.

### 2.1 Per-class constants (from length L and beam B; no new data tables)
- `c = clamp(0.10 + 2.0 * B/L, 0.15, 0.40) * k_type`
  - Fletcher 0.28, Shimakaze 0.27, Cleveland 0.28, Iowa 0.40, Yamato 0.35, carriers (250 x 30) 0.34.
  - `k_type` (ini, by unit kind id of `0x746B90`, same ids as HEEL2 `BSPS_HT_*`): destroyer 1.0, cruiser 1.0, battleship 1.0, carrier 1.0,
    cargo/landing 1.1, **torpedo boat 0.4** (planing hulls lose little and the PT gameplay depends on agility), submarine 0.8 surfaced / 0 submerged.
- `d = 0` by default (drift is small in this simulation; enable 1.0 if the side speed proves meaningful in the log).
- `tau_in = clamp(0.8 * L / topSpeed, 3, 15) s`: Fletcher 4.7 s, Cleveland 8.6 s, Iowa 10.4 s, Yamato 15 s.
- `tau_out = 1.5 * tau_in` (recovery slower than loss, the WoWs "heavy" feel).
- Floors: skip when `|target| < 3 m/s`, when going astern (`v_fwd < 0`), when the ship is dead, disabled (`ctrl+0x14`) or steering is jammed
  (`unit+0x9E4`, then `q` comes from a stuck rudder; keep the loss, it is physical) - only the first three are skipped.

Expected steady hard turn at full speed: Fletcher 36.5 -> ~26 kn, Cleveland 32.5 -> ~23 kn, Iowa 33 -> ~20 kn, Yamato 27 -> ~17.5 kn.
`c_scale` in the ini multiplies every `c` (0.5 = mild, 1 = default, 1.25 = WoWs-like).

### 2.2 Why it is AI-safe
- Orders are untouched: AI and players still set the same throttle/rudder (`unit+0x828/0x82C`, helm ring). We only change what the engine law aims at.
- The AI's speed tests use 0.4 and 1 m/s; the 3 m/s floor keeps every ship far above them, so "stopped"/"astern" logic never triggers.
- Yaw rate is proportional to speed, so the turning **radius** stays the same; a 180° turn takes 20-40 % longer. Formation keeping and
  collision avoidance (`ai_ship_steering`, `ai_ship_neighbours`) work from actual positions/velocities each tick and adapt; slower ships in turns
  only increase avoidance margins.
- `placeAfter 0x8120E0` predicts from the actual velocity, so torpedo/gun lead and AI interception stay consistent.
- Watch item: AI torpedo runs and "follow leader on the wake" (`pointOnWake 0x810630`) may lag slightly in sharp turns; check in the test.

### 2.3 Multiplayer
The rule only uses the ship's own state and is deterministic (float, no CRT calls except `exp` -> use the deterministic `exp` approximation
style of `ship_heel.cpp`, or a 2-term rational). All machines must have the same `[turnloss]` setting, as for `[shipphys] mode=replace`.

## 3. Where to hook
- **Function**: `AxialHook` in `C:\BSP\BSP_Source\src\game\physics\physics\hook\shipphys.cpp:469` (replaces the exe's
  `0x92D300` "axial speed" through `HookJmpCounted("shipphys axial", kAxial = 0x92D300, ...)`, lines 535-538).
- **Change** (replace mode only, `g_replace`): before `in.target = target;` (line 478) compute `f` and pass `target * f`. Nothing else in
  `bsps_axial` changes, so `BspsAxialIn` (and `bsps_sizeof_in`) stay the same.
- **Per-ship state** `f`: a slot table keyed by `ctrl` like `HeelSlot`/`HeelFind` (`shipphys.cpp:66, 239`); add one float and the
  precomputed `c, tau_in, tau_out` (computed on first use from `cls+0xA0/+0xA4/+0x500` and the kind id).
- **Inputs available in AxialHook**: `ctrl`, `unit = [ctrl+0x1C]`, `body = [ctrl+0x2C]`, `mot = [body+4]`, `cls = [unit+0x538]`; `w = mot+0xC`;
  `r1 = body+8+12`; `r_max` via `YawCb(unit, 1.0f)` (`0x811890`, same call SteerHook makes).
- **Switch**: `[turnloss] enabled=0` (default), `c_scale=1.0`, `drift=0.0`, `pt=0.4`, `log=0`. Read in `HeelIni()`-style at `Install()`.
  Log one line at start. In shadow mode (`[shipphys] mode=shadow`) the rule is off (the exe's own 0x92D300 runs).
- **Keep in sync**: `shk::Step::Speed` (`ship_kernel.h:274`) is the byte-exact reference used by `tests\world\ship_law32.cpp`; it is not on the
  live path today (`motion.cpp` gathers with `move=false`). If lane C ever runs `S_MOVE`, add the same factor there behind the same switch.
- **Optional, later**: a small heel term `+ h * |sin(phi)|` using the HEEL2 roll state (`BspsHeelState`) when `[heel] model=1`.

## 4. Test plan (Lenovo only, not the main PC)
Setup: `[shipphys] enabled=1 mode=replace`, `[heel] model=1`, `[turnloss] enabled=1 log=1`. The log line per 0.5 s per player ship:
`turnloss: <class> v_fwd kn, target kn, q, f, rudder, yaw deg/s`.
For each of **Fletcher (DD), Cleveland (CL), Iowa (BB)**, in a calm-sea mission (and once with rough sea):
1. Full ahead in a straight line for 60 s. Record steady speed `V0` (must equal today's top speed; with `enabled=0` too).
2. Full rudder for 180° of heading change. Record: speed at 5 s, 10 s, minimum speed, time to 90° and 180°, turning diameter (from positions).
3. Rudder to centre. Record time to recover 90 % and 99 % of `V0`.
4. Repeat with half rudder (q ~ 0.5 -> loss ~ c/4).
5. Repeat 1-3 with `enabled=0` for the baseline.
Pass criteria:
| | DD | CL | BB |
|---|---|---|---|
| Speed in steady hard turn / V0 | 0.68-0.76 | 0.68-0.76 | 0.58-0.66 |
| Time to reach 90 % of the loss | 8-15 s | 12-25 s | 20-35 s |
| Recovery to 90 % of V0 after centring | 10-20 s | 18-35 s | 25-45 s |
| Turning diameter vs baseline | +-10 % | +-10 % | +-10 % |
AI checks (same missions, 10 min each, 2 large fleet missions): no ship stuck or circling, formations reform, no new collisions vs baseline
(count ram events in the log), AI torpedo boats still make their runs. Only replay the missions that fail after a fix.

## 5. Risks
- Too strong for the arcade pace: start with `c_scale=0.7` in the shipped ini if players complain; the owner wants the heavy feel, so default 1.
- Player expectation: the HUD speed drops in turns; this is the intended effect.
- Interaction with crew skills (`turnAssist unit+0x1030`, `accelerationAssist unit+0x1038`): better crews turn harder (higher q) but also
  recover faster (higher accel); acceptable.
