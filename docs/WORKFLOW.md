# WORKFLOW - where everything lives and how a release goes (23.12.2026)

## Tóm tắt (tiếng Việt)

- **Một lối vào:** `python -B tools/bsp/bsp.py --help` liệt kê mọi lệnh (dựng, bay, khoá máy, cài, web, dữ liệu, Codex, Claude 2, dọn worktree). Nó chỉ gọi script có sẵn, không thêm logic.
- **Cây phát hành:** `C:\BSP\g2d_wt` (nhánh `b20rel`). Mọi nhánh việc nằm ở `C:\BSP\w\<tên>` (worktree), gom vào `b20rel` bằng agent tích hợp. Bộ công cụ phát hành (relkit) còn ở `E:\BSP_wt\relkit_wt\tools\release` cho tới khi nhánh `relkit` được gộp.
- **Một bản phát hành:** dữ liệu (`build_release.py --out DIR`) → `release.py build N --data DIR\overlay` → `release.py fly N` (máy thử, có khoá) → `release.py install N --note "..."` (máy chính, game phải đóng) → `web.py row/news/push`.
- **Máy:** từ 23.12 mọi máy được bay thử. Máy chính bay NGẦM (máy `main`: desktop ẩn, không cửa sổ, không âm thanh, ưu tiên Idle, chỉ khi `playing.py` báo game đã đóng và không có bản dựng sản phẩm). Bay ngầm trên win4060 (chính), máy chính, LG Gram, Lenovo; riêng Lenovo được bay hiện (`W4060_VISIBLE=1`). Linux: big (3080, bản Linux chính), pctest (2080 Ti), A40 (máy chủ chung, chỉ nice 19).
- **Khoá máy:** `bsp.py lock machines` cho biết ai giữ, bao lâu và **làm gì**: STALE (không có nhịp tim > 30 phút) thì lệnh acquire tiếp theo tự lấy, cứ bay; LONG HOLD (giữ > 2 giờ vẫn có nhịp tim) thì dừng tiến trình của job đó nếu nó đã xong/treo. Không cần hỏi ai.
- **Dọn:** `bsp.py ops worktrees` viết danh sách + MỘT script dọn (chuyển `out\` và gói cũ sang `E:\BSP_cold`, `git worktree remove` không --force). Chỉ chạy script sau khi chủ dự án đồng ý.
- **Dựng thử vs dựng sản phẩm:** dựng thử (`player.py --experiment`, `--only`) nhường khoá dựng nặng cho bản sản phẩm đang chờ.

## 1. Places

| What | Where | Notes |
|---|---|---|
| Main checkout (repo `.git`, `local.json`, `local.json.release`, the installed game `out\game`) | `C:\BSP\BSP_Source` | The owner plays `out\game`. Its `main` branch = the installed release (release.py moves it). Branch `publish` = what the owner pushes. |
| Release tree | `C:\BSP\g2d_wt`, branch `b20rel` | Builds every product release. `out\package\<N>` packages, `out\release\<N>.json` state of each release (a stopped command goes on there), `out\freeze_<n>`, `out\player_<n>.console`. |
| Work branches | `C:\BSP\w\<name>` (about 120 worktrees) | One agent = one worktree from `b20rel`. Older ones: `E:\BSP_wt\*_wt` (about 190, cold) and a few under `MOD\agents\sub\*\wt`. All share the one `.git`. |
| Release kit (relkit) | `E:\BSP_wt\relkit_wt\tools\release` (branch `relkit`, not yet in `b20rel`) | `release.py` build / fly / install / status / undo-data / rollback (`--linux` lane), `web.py`, `flights.py`, `bundle.py`, `grades.py`, `linux.py`, `test_release.py` (133 planted cases). `bsp.py` finds it here until `tools/release` exists in the tree. |
| Release config | `C:\BSP\BSP_Source\local.json.release` (not in git; template `tools/release/config.example.json`) | tree, main, game, mod, flight tools, overlays, private words, `dlss_sdk` (23.12). |
| Data stage (game data overlay of a release) | `MOD\agents\sub\wave_2012\scale_release_stage\build_release.py` | 27 layers (B20.8: 1,128 files). `--out DIR` builds into its own folder (never into the shared `overlay\` a flight may read). Several layers read files of worktrees **by path** (b20, b205-b209, ai2, bal, det2, hud, j2, loc, newmis, sfx, vls3, watch): those worktrees must stay until the layer is moved into the stage. |
| Progress page data | `MOD\analysis\dash\plan.json`, `exit32.json`, `pics.json` | Changed only through `web.py` (it checks Vietnamese text and private words, `push` uploads). |
| Coordinator handoff | `C:\BSP\ops\handoff\COORDINATOR_HANDOFF_*.md` (= `MOD\docs\handoff`, a junction) | release.py install appends one line to the newest one. `COORDINATOR.md` there is the history of 13-14.12, not the current state. |
| Agent status line | `MOD\agents\sub\g2_status.txt` | `kit.status()` appends. |
| Codex jobs | `MOD\agents\sub\<job>\TASK.md` -> `codex.log`; runner `MOD\agents\sub\cx.sh WORKTREE JOBDIR` | `cx.sh` stops below 5 % weekly usage left (`codex_left.py`), and kills a start that printed nothing in 180 s. |
| Claude 2 jobs | `MOD\agents\claude2\<job>\TASK.md` -> `REPORT.md`, `job.log`; `run_job.ps1 -Job NAME` | Guarded: waits while the owner plays, idle priority, memory cap. `dispatcher.ps1` keeps N queued jobs running. |
| Backups | saves: `D:` and `E:\BSP_backup` (save_guard.py); data overlay backups `pre_<NAME>` (undo: `release.py undo-data N`); game snapshot `snapshot.py take pre_<n>` before every install | |
| Cold storage | `E:\BSP_cold` | old packages (`packages\`), worktree outputs (`wt_out\`), third-party SDKs (`thirdparty\dlss`), archives. Nothing is deleted on C:, it moves here. |
| Linux lane | big `~/bsp_release` (packages L20.x), tree `C:\BSP\w\l201` | `release.py ... L20.x --linux`. |

## 2. Machines

| Machine | Role | Rules |
|---|---|---|
| Main PC (Windows, 24 GB) | builds, installs, the owner plays; since 23.12 also hidden flights (machine `main`) | Builds run at idle priority, 2 compilers while the owner plays (player.py waits). Install only when `playing.py` says the game is closed. Flights (`W4060_MACHINE=main`, `machines/main.env`, no ssh): root `D:\BSP_test_main` (own game copy synced by `w4060_sync.sh`; the installed game is only read), `hidden_run.ps1 -Desk 1 -Prio Idle` = a new desktop that is never shown, no console, sound=0, input only to the game it started (`hidden_run.ps1 -SelfTest 1`: planted pids refused). `main_gate.py` before the lock and before every flight: owner playing or a product build holds/waits for the heavy-build lock = no flight on main (one line, exit 3). |
| win4060 (RTX 4060) | main Windows flight machine | Hidden only (the owner may be working there): ssh session, no window, no input. Root `D:\test\w4060`. Battles may fly at 4x. |
| LG Gram | light flights | Check the battery first. Root `C:\BSP_hidden`, no python there. |
| Lenovo laptop | flights (Windows, `C:\BSP_old\hidden`) | Two locks: its own machine lock and the shared Lenovo lock. Hidden by default; `W4060_VISIBLE=1` = a visible run in the logged-on session (one-shot task, deleted after); refused on every other machine. |
| big (Linux, RTX 3080) | primary Linux build + flights, render checks | `/mnt/bspfast` for hot data; the root disk is full, cold data to the NAS. |
| pctest (Linux, RTX 2080 Ti) | second Linux flight machine (pc_m1..m4); bad RAM: flights only, no build | through the jump host only. |
| A40 (shared, 112 threads) | build farm, faultsim | up to 100 threads, nice 19, only `~/bsp_farm`. |

Addresses and account names are not in this repository: they come from untracked files (`out/*_ssh.txt`, `tools/win4060/machines/lenovo.env`, `privacy_patterns.local.txt`).

### Locks

| Lock | Tool | Held by |
|---|---|---|
| A test machine (win4060, main, lg, lenovo) | `bsp.py lock w4060 acquire OWNER --wait S` with `W4060_MACHINE=<name>`; folder `<root>\w4060.lock` on the machine | every flight (`release.py fly` holds it as `release:<N>`) |
| The shared Lenovo lock | `bsp.py lock lenovo ...` | Lenovo flights (with the machine lock) |
| Heavy build (main PC) | `.git/bsp_heavy_build.*` (player.py) | one core/modules/link build at a time, in ticket order (24.12, `heavy_queue.py`): release build, train build (`TRAIN=1` or worktree `C:/BSP/w/train*`), interrupted experiment, experiment; an experiment build yields at the next unit to a waiting release or train build. Queue: `python -B tools/build/heavy_queue.py`; test `test_heavy_fifo.py` |
| Progress page files | `web.py` (own lock) | one writer at a time |

**Stale rule** (printed by `bsp.py lock machines` and `lock ... status`): heartbeat older than 30 min = STALE, the next `acquire` moves it aside (kept as `*.lock.stale_<time>`) and takes it: just run the flight. Held more than 2 h and still beating = LONG HOLD: if that job is over or hung, stop its process (pid and host are in the line); never delete the lock folder by hand. The holder of a long job calls `refresh TOKEN` between steps.

## 3. A release, end to end

1. **Branches.** Each change is a branch from `b20rel` in `C:\BSP\w\<name>`, committed with its own check (a planted fault proves the check works). Agents never push.
2. **Integration agent.** Merges the finished branches into `b20rel` in `C:\BSP\g2d_wt` (list kept in the coordinator's to-do, e.g. `C:\BSP\w\b208\out\B209_TODO.md`), runs the unit checks of the merged parts, commits.
3. **Data.** `python -B build_release.py --out <DIR> --id <ID>` in the data stage (builds from the clean game, never from `out\game`), then the same line with `--check`: every check runs (a failure hides no other), table at the end and in `<DIR>\check_table.tsv`, one log each in `<DIR>\check_logs`, exit 1 if any failed; `--only NAME,NAME` repeats some. Without `--out` it stops. K4 / K2 / K3 `IC_...` missing = the stage is older than the tree: build it again, do not edit the tables.
4. **Build.** `bsp.py release build N --data <DIR>\overlay` (background; ~1-2 h). Steps: tree (clean, contains `main`, no private words in the tree that install would publish - checked now at the start, 23.12), player (`player.py --no-checks`, the owner's 22.12 rule; `--checks` runs them; the names check still runs beside the compiler and only warns: look for `*** NAMES CHECK` in the last lines, its limits only go down), freeze, pack (`pack_player.py`, DLSS SDK from `dlss_sdk` of the config), imports, gate (faultsim judge). A pack that fails or dies moves its half package to `out\package\_failed\` so the same command runs again.
5. **Fly.** `bsp.py release fly N`: smoke IJN12, USN10 torpedoes, TRN9 missiles, MENU_MOUSE, CHECKPOINT, SIEGE_REL, hidden, on the first free machine; flies only what has no PASS with this exe, this game data and this data overlay. One PASS of each is enough (owner 20.12: fewer flights).
6. **Install.** `bsp.py release install N --note "what is new"`: game closed, gate PASS (or `--waive gate --why "<owner's words>"`), flights PASS; snapshot, install, compare every file, then the data overlay with its backup; `main` moves, `publish` is made (not pushed), one line in the handoff.
7. **Web.** `bsp.py web row MATCH --pct N --eta T --note T`, `web news "CÀI N: ..."`, `web pic FILE "caption"`, `web push`. `bsp.py web show` first: it warns about old "Đang làm gì" lines.

Linux: the same verbs with `L20.x --linux` (package and flights on big and pctest, install = `~/bsp_release/current`, `rollback` exists).

Linux package copies (24.12, pctest has bad RAM): `m7_pack.sh` writes the package id (sha256 of its manifest, taken on the build host) to `out/linux_pkg_id/<lane>.txt`. Copy with `src/x64/clean/linux/boot/pkg_copy.sh a40:DIR pctest:DIR ID`: every file is compared on both sides, about 15 s a side, and a damaged copy gets no name. Any other folder (game data, shader cache): `bsppkg.py list` on the machine with the source, `bsppkg.py files DIR --list FILE` on the copy. Never build or pack on pctest, never take a hash from pctest as the reference.

## 4. Agent jobs

| Kind | Who | Where it works | Result |
|---|---|---|---|
| Code change | Claude subagent (opus for code / judges / root causes) or Codex (`cx.sh`) or Claude 2 (`run_job.ps1`) | its own worktree `C:\BSP\w\<name>` | a branch with commits + a short report (what, checks, what is left) |
| Experiment build | the same agent | `player.py --experiment` or `--only REGEX` in its worktree | never installed; yields the heavy lock |
| Product build | the integration / release agent only | `C:\BSP\g2d_wt` | `release.py build` |
| Flight | sonnet agent | `release.py fly` or `tools/win4060/fly_any.sh` | PASS/FAIL lines in `out\release\N.json` |
| Data layer | agent of that layer | its stage folder | a layer in `build_release.py` |
| Web / sync / tidy | sonnet or haiku | `web.py` | page rows |

Rules that save time: one big release (B20.x) gathers many branches, built, judged and flown once; an offline PASS of a low-risk change is enough to install; only the failed mission is flown again; a found bug becomes a check (planted fault first).

## 5. Pain points of 21-23.12 and their fixes

| # | Pain | Fix | State |
|---|---|---|---|
| 1 | `BSP_DLSS_SDK` was read from the environment only: a build agent without it built for an hour and then pack_player refused | `dlss_sdk` in `local.json.release` (or `local.json`), given to player.py and pack_player.py; a configured SDK without its files stops the build at the start | done (relkit daf8a48cc) |
| 2 | A failed pack left `out\package\N`; the rerun refused ("exists and is not from this command"); a hand move to `E:\BSP_cold\B20.8_failedpack_0112` was needed | the half package moves to `out\package\_failed\N_<time>`; a pack killed with its process is recognised by the state file | done (relkit) |
| 3 | Private words were found only at install, after build and flights (B20.8b rebuild for a lab name in 3 scripts) | the same published-tree search runs at build start | done (relkit) |
| 4 | Lenovo held by `release:B20.53` for 7 h; flight agents asked what to do | status prints the age as h/m and the rule (STALE / LONG HOLD); `bsp.py lock machines` shows every machine at once | done (wf) |
| 5 | Too many places to look for a tool (tools/, MOD\tools, MOD\agents\sub, E:\BSP_wt, relkit) | `bsp.py` lists them all (+ lock, ops, web verbs, claude2, data stage) | done (wf) |
| 6 | 328 worktrees (118 in `C:\BSP\w`, 70 GB of `out\`), git slower, C: at 66 GB free | `bsp.py ops worktrees` -> report + one cleanup script (moves, never deletes) | report done; running it waits for the owner |
| 7 | The data stage reads 17 worktrees by hard path (`REPO = C:\BSP\w\b208`, `WORLD = ...\w\watch\...`): removing a worktree would break the next data build silently | worktrees.py protects every worktree the stage names; next: copy each layer's inputs into the stage (`inputs\<layer>`) | protection done; move of inputs = backlog |
| 8 | The relkit lives on a branch outside the release tree, so `b20rel` agents and `bsp.py` depend on `E:\BSP_wt` | merge `relkit` into `b20rel` (23 commits, tools only) | waits for a quiet moment (no release running) |
| 9 | The handoff to read first is unclear: memory points at `COORDINATOR.md` (14.12) while the live file is `COORDINATOR_HANDOFF_2012.md`; three handoff copies (`.bak_*`) | this file is the map; the handoff should name it on its first line | backlog (doc) |
| 10 | "Đang làm gì" lines on the page stay after the work is done (3 lines about B20.8 building, 1-4 h old) | `web.py show` warns already; the release agent drops its own line in the same step as `web news` | rule |
| 11 | `tools/win4060/machines/lenovo.env` is untracked (git ignore), so a fresh worktree cannot run Lenovo flights or `lock machines` for it | keep the address in `out/*_ssh.txt` only and commit `lenovo.env` like `lg.env` | backlog (small) |
| 12 | Duplicate scripts: `flight_tools` falls back to `E:\BSP_wt\st_wt\tools\win4060`; `MOD\tools\maintenance\install_pkg.sh` and `tools/mod_tools/maintenance/install_pkg.sh`; 10 `relay_*.ps1` of 13.12 in `MOD\agents\claude2` | drop the fallback once the tree's copy is the only one; move the 13.12 relays to `_retired` | backlog |
