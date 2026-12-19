# User-facing Vietnamese text -> English

**Status (16/12/2026, branch `english`): done except the items marked LEFT below.**
- Part 1 (12 launcher strings): done in `src/_retired/old_build_20261219/start/start.cpp` with the English below; compiled with cl (toolchain) OK. Header comment now says "in English".
- Part 2: logs of the run before are now `*.previous`; README.md "Logs" updated. No tool reads `*.truoc` (searched BSP_Source and MOD tools).
- Part 3: the 6 Vietnamese comment lines of `src/_retired/old_build_20261219/start/boot.ini` are English. LEFT: `game=C:\BSP\BSP_Source\out\game` (a behaviour change,
  belongs to `docs/portability_todo.md` item 2), and installed `out\game\boot.ini` (out/ is not touched; whoever adds `less_draws` to the template
  writes it in English).
- Part 4: `src/_retired/old_build_20261219/start/HUONG_DAN.txt` -> `src/_retired/old_build_20261219/start/README_x64.txt` (English, private path gone). NOT `README.txt`: the original game folder already has
  its own `README.txt` (game data, `assets\docs\README.txt`), so `readme.txt` in `assets.py` SKIP_ROOT would hide it. `tools/_retired/old_build_20261219/package.py` writes
  `README_x64.txt` and `--to` deletes a stale `HUONG_DAN.txt`; `tools/build/assets.py` SKIP_ROOT has `readme_x64.txt` (and keeps `huong_dan.txt`);
  `tools/pull/layout.py` target updated.
- Part 5: all 17 log strings with `CHUA THU` -> `untested` (bsp_r4host.cpp:2893 was a comment, not the log text). No tool parses `CHUA THU` from
  game logs. Also the 25 `CHUA THU` in comment lines of `config/game/bsp_ultra.ini` (shipped as bin\config\game\bsp_ultra.ini) -> `untested`.
- Fresh scan (non-ASCII and unaccented Vietnamese words in string literals of tracked src/, tools/, config/, build.py): one more,
  `src/game/weapons/collide/hook/dmgq.cpp:43`. Its tail is English now ("part read faults", "other thread"). LEFT: the words `goi` and
  `ban goc (fallback)` in that line, because `tools/mod/bsptool/comp_legacy.json` (untracked, ignored) parses
  `dmgq replace: goi (?P<calls>\d+), C\+\+ \d+, ban goc \(fallback\) (?P<fallback>\d+)`. Change both together if wanted.
- Not tracked, not done: `tools/mod/bsptool` (ignored by .gitignore) prints much unaccented Vietnamese; it is a developer tool of the MOD side.

Original list (as found before the change):

Not changed yet: ad7c builds B10.6 from this tree. Found with a search for Vietnamese letters and for common unaccented Vietnamese words
in string literals of `src/`, `tools/`, `build.py`, `config/`. Comments for developers are not listed. `tools/setup/setup.ps1` is already English.
The overlay (`src/shared/perf_overlay.h`, `src/x64/renderer/src/host_dx11/bsp_r4host_perf.inl`) prints only English; their Vietnamese is in comments only.

Total: **12** launcher message strings (11 error boxes), **1** log file suffix, **7** boot.ini comment lines (6 in `src/_retired/old_build_20261219/start/boot.ini`, 1 only in
installed `boot.ini` files), **1** help file (19 Vietnamese lines, renamed), **18** log lines with "CHUA THU" = **39** items.

## 1. Launcher error boxes: `src/_retired/old_build_20261219/start/start.cpp` (MessageBox title is already English: "Battlestations Pacific x64")

| file:line | Current text | Proposed English |
|---|---|---|
| start.cpp:19 | Game vẫn chưa tự đóng hẳn. Hãy lưu việc đang làm rồi khởi động lại máy. | The game has not closed completely. Save your work and restart the PC. |
| start.cpp:25 | Không ghi được tệp: `<file>` / Hãy chép cả thư mục này sang chỗ ghi được (ví dụ C:\Games), không để trong Program Files. | Cannot write the file: `<file>` / Copy this whole folder to a place where files can be written (for example C:\Games), not into Program Files. |
| start.cpp:40 | Game đang chạy rồi. | The game is already running. |
| start.cpp:41 | Đường dẫn của thư mục này có chữ có dấu: `<folder>` / Hãy chuyển nó tới chỗ chỉ có chữ không dấu, ví dụ C:\Games\BSP64. | The path of this folder has accented or non-English characters: `<folder>` / Move it to a path with plain letters only, for example C:\Games\BSP64. |
| start.cpp:43 | Thiếu tệp: `<file>` / Bộ game chưa chép đủ, hãy chép lại cả thư mục. | File missing: `<file>` / The game was not copied completely; copy the whole folder again. |
| start.cpp:44 | Thiếu thư mục: `<folder>` | Folder missing: `<folder>` |
| start.cpp:47 | Không thấy thư mục game: `<game>` / Mở tệp boot.ini bằng Notepad, sửa dòng game= thành thư mục game (có các thư mục movies, sound, models). | Game folder not found: `<game>` / Open boot.ini with Notepad and set the line game= to the game folder (the one with the folders movies, sound, models). |
| start.cpp:47 | (trống) | (empty) |
| start.cpp:48 | Đường dẫn thư mục game có chữ có dấu, game không đọc được: `<game>` | The game folder path has accented or non-English characters; the game cannot read it: `<game>` |
| start.cpp:67 | Không mở được bin\boot.exe (lỗi N). Có thể phần mềm diệt virus đang chặn. | Cannot start bin\boot.exe (error N). An antivirus program may be blocking it. |
| start.cpp:70 | Không mở được bộ vẽ hình (Direct3D 11). / Hãy cập nhật driver card màn hình rồi thử lại. / Chi tiết: bin\bsp_r4lib.log | Cannot start the renderer (Direct3D 11). / Update the graphics card driver and try again. / Details: bin\bsp_r4lib.log |
| start.cpp:74 | Game dừng vì lỗi (mã X). ... Hãy gửi thư mục logs: `<folder>` | The game stopped because of an error (code X). ... Please send the logs folder: `<folder>` |

## 2. Log file names: `src/_retired/old_build_20261219/start/start.cpp:62`

| file:line | Current | Proposed |
|---|---|---|
| start.cpp:62 | the previous run's logs are kept as `guest64.log.truoc`, `engine.log.truoc`, `out.txt.truoc` | `.previous` (`guest64.log.previous` ...). Update README.md "Logs" (`*.truoc`) at the same time. |

## 3. Settings file comments: `src/_retired/old_build_20261219/start/boot.ini` (copied into every package as `boot.ini`)

| file:line | Current text | Proposed English |
|---|---|---|
| boot.ini:1 | Cài đặt của "Battlestations Pacific x64.exe". Sửa bằng Notepad rồi mở lại game. | Settings of "Battlestations Pacific x64.exe". Edit with Notepad, then start the game again. |
| boot.ini:2 | Thư mục game đang chơi (chỉ đọc, không bao giờ ghi vào) | Folder of the installed game (only read, never written) |
| boot.ini:3 | `game=C:\BSP\BSP_Source\out\game` | not text, but a private absolute path: empty `game=` plus a fallback to the exe's folder (`docs/portability_todo.md`, item 2) |
| boot.ini:4 | 1 = bật, 0 = tắt | 1 = on, 0 = off |
| boot.ini:10 | 2 = bộ vẽ Direct3D 11. sync: 1 = chờ màn hình (không xé hình). msaa: khử răng cưa 1, 2, 4 | 2 = Direct3D 11 renderer. sync: 1 = wait for the display (no tearing). msaa: anti-aliasing 1, 2, 4 |
| boot.ini:14 | 1 = vẽ hình trên luồng riêng (nhanh hơn), 0 = cách cũ: thử 0 nếu hình có gì lạ | 1 = draw on its own thread (faster), 0 = the old way: try 0 if the picture looks wrong |
| boot.ini:16 | 1 = hiện dòng số ở góc phải trên: tên bản, tốc độ, khung hình mỗi giây, CPU, card màn hình (phím Scroll Lock tắt/bật). 0 = không | 1 = show a line of numbers at the top right: build, speed, frames per second, CPU, graphics card (Scroll Lock turns it off/on). 0 = hide |
| installed `out\game\boot.ini:19` (not in `src/_retired/old_build_20261219/start/boot.ini`; whoever adds `less_draws` to the template) | 1 = bot ve bong o xa (nhanh hon); thu 0 neu bong o xa nhap nhay | 1 = draw fewer distant shadows (faster); try 0 if distant shadows flicker |

The other boot.ini lines (`window=1` ... `overlay=1`) are keys and values only.

## 4. Help file of the package: `src/_retired/old_build_20261219/start/HUONG_DAN.txt` -> rename to `README.txt`

Keep Vietnamese file names out of the game package. When the tree is free:
- `git mv src/_retired/old_build_20261219/start/HUONG_DAN.txt src/_retired/old_build_20261219/start/README.txt`, English content below.
- `tools/_retired/old_build_20261219/package.py:2` (comment) and `tools/_retired/old_build_20261219/package.py:30` (`'HUONG_DAN.txt'` -> `'README.txt'`).
- `tools/build/assets.py:12`: `SKIP_ROOT` has `'huong_dan.txt'`; add `'readme.txt'` (otherwise `assets.py check/sync` treat the package's README.txt in the
  game folder as game data, root files map to `assets\docs\`). Keep `'huong_dan.txt'` until old installs are gone, and delete a stale `HUONG_DAN.txt` in `package.py --to`.
- `tools/pull/layout.py:34`: target `src/_retired/old_build_20261219/start/README.txt`.
- `README.md`, "What is where": `src/start` "its boot.ini and help text" stays true.

Proposed `README.txt` (replaces all 19 Vietnamese lines; line 15 also drops a private absolute path):
```
BATTLESTATIONS PACIFIC x64 (test build)

START
Double-click "Battlestations Pacific x64.exe".

QUIT
Alt+F4 or Quit in the menu. If the game has not closed after 10 seconds: open Task Manager, end boot.exe, then report it as below.

WHEN SOMETHING GOES WRONG, SEND
1. The whole logs folder (copy it right away: it only keeps the last run and the one before).
2. The mission name and what you were doing (for example: IJN11, just fired a torpedo).
3. A screenshot if the picture or text looks wrong.

BACK TO THE OLD VERSION
Close this game and start the original game from its own folder as before. The x64 version changes nothing there, so nothing needs reinstalling.
If you no longer need the x64 version, delete this whole folder.

SAVES
- The x64 version uses its own saves, copied from your save backup: user\user_folders\csidl_5\Battlestations-Pacific
- Playing this version does not change the saves of the old one, and the other way round.

OTHER
- The game data is read from the folder in the line game= of boot.ini, read only.
- The game takes the screen resolution every time it starts.
- The game does not connect to the Internet.

bink64.dll uses code of FFmpeg 8.1 (LGPL 2.1); licence and source in bin\imports\films\bink64.
```

## 5. Log lines meant for whoever reads the logs: "CHUA THU" (= "untested")

These go into `logs\guest64.log` / `engine.log` that players send. Proposal: replace `CHUA THU` with `untested` (same position, same punctuation).

| file:line | Current |
|---|---|
| src/game/features/ai_clean.cpp:223 | `... - CHUA THU` |
| src/game/features/coord.cpp:465 | `(CHUA THU)` |
| src/game/features/fast_guns.cpp:58 | `- CHUA THU` |
| src/game/features/last3.cpp:165 | `- CHUA THU` |
| src/game/features/last46.cpp:203 | `- CHUA THU` |
| src/game/features/mg_install.cpp:74 | `CHUA THU` |
| src/game/features/phy_game32.cpp:267 | `CHUA THU` |
| src/game/features/phy_game32.cpp:293 | `CHUA THU` |
| src/game/features/settings.cpp:332 | `CHUA THU` |
| src/game/features/weapon_install.cpp:79 | `CHUA THU` |
| src/game/physics/physics_port/src/phy_phyc.h:262 | `" (CHUA THU)"` |
| src/game/units/vehicle_device/replace/vdclass_replace.cpp:254 | `(CHUA THU)` |
| src/game/units/vehicle_device/replace/vdclass_replace.cpp:330 | `(CHUA THU)` |
| src/game/world/fast_lists/src/fast_lists.cpp:63 | `(CHUA THU)` |
| src/x64/renderer/src/host_dx11/bsp_r4host.cpp:2893 | `(CHUA THU)` |
| src/x64/renderer/src/host_dx11/bsp_r4host_fp.inl:79 | `(CHUA THU)` |
| src/x64/renderer/src/host_dx11/bsp_r4host_pt.inl:26 | `CHUA THU` |
| src/x64/renderer/src/host_dx11/hitch_host_frame.inl:17 | `(CHUA THU)` |

## Not user-facing (no change needed)
- Vietnamese in comments of `src/game/**` (ballistic, guns, AI planner, physics) and of the overlay sources.
- `src/x64/imports/films/bink64/ffmpeg/**`: non-ASCII letters in author names of the FFmpeg headers.
- Install/build tools (`build.py`, `tools/_retired/old_build_20261219/package.py`, `tools/build/*.py`, `tools/_retired/old_build_20261219/run.py`, `tools/_retired/old_build_20261219/gate.py`) already print English.
