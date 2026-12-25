# Battlestations: Pacific x64 on Linux: installation guide

For people who play. No programming is needed. This page is about a **built package** (a folder with `bsp.sh` in it). How the package is made: last part of this page.

**We do not ship any file of the game.** You need your own, legally owned copy of Battlestations: Pacific. The package only reads that folder and never writes into it.

## 1. What you need

| Need | How to check |
|---|---|
| Ubuntu 22.04 or newer, 64-bit (the package is made so that it starts on 22.04; other distributions are not tried) | `lsb_release -d` |
| glibc 2.35 or newer | `ldd --version` |
| a graphics card with a Vulkan driver (NVIDIA driver, or Mesa for AMD and Intel) | `vulkaninfo --summary` (from the package `vulkan-tools`) |
| a screen: X11 or Wayland | the self-test says if there is none |
| your own game folder: the one that has `scripts`, `movies` and the other game folders inside | open it and look |
| about the free disk space of the package and a few hundred MB for saves and logs | |

Install the programs the package asks for (once):

```
sudo apt install python3 libsdl2-2.0-0 libvulkan1 mesa-vulkan-drivers libpulse0
```

- `python3` runs the self-test. `libsdl2-2.0-0` makes the window and reads keyboard, mouse and pad. `libvulkan1` is the Vulkan loader. `libpulse0` is the sound.
- With an NVIDIA card the driver brings its own Vulkan; `mesa-vulkan-drivers` is then not needed.
- Optional: `zenity` (a box that tells you when the game stops with an error; without it the message is only on the terminal and in `start.txt`).
- DLSS (NVIDIA only) needs the driver's own file `libnvidia-ngx.so.1`. Without it the game uses FSR 2 or TAA instead and nothing fails.

## 2. Step by step

1. **Unpack the package** to a folder where you may write, with a plain name (for example `~/bsp`). Do not put it in a folder that is read only. Open a terminal there.
2. **Run the self-test:**
   ```
   ./bsp.sh --selftest
   ```
   Every line starts with `OK`, `WARN` or `FAIL`; the last line is `BSP SELFTEST PASS` or `BSP SELFTEST FAIL`. A `FAIL` line says what is missing and often the apt package for it:
   - `SDL2 (apt: libsdl2-2.0-0)`, `Vulkan loader (apt: libvulkan1)`, `Vulkan driver (apt: mesa-vulkan-drivers, or the NVIDIA driver)`: install it with `sudo apt install ...`.
   - `this machine has glibc X, the package needs GLIBC_Y`: this Linux is too old for the package. Use Ubuntu 22.04 or newer.
   - a package file or hash that does not fit: the package is damaged or was changed; unpack it again.
   - `WARN` lines do not stop the game: no Pulse (no sound), no DISPLAY / WAYLAND_DISPLAY (only a text terminal), no DLSS, films of the game folder missing.
3. **Say where your game folder is.** Make the file `~/.local/share/bsp/bsp.conf` with one line:
   ```
   mkdir -p ~/.local/share/bsp
   echo 'game_dir=/path/to/your/game/folder' > ~/.local/share/bsp/bsp.conf
   ```
   Instead, for one start: `BSP_GAME_DIR=/path/to/your/game/folder ./bsp.sh`. The folder must have `scripts` inside; otherwise `bsp.sh` says `no game folder`.
4. **Play:**
   ```
   ./bsp.sh
   ```
   The first start runs the self-test once more and writes a small mark file so that the next starts skip it (a new package makes a new test). The game opens in full screen at the size of the monitor, with sound and films. At "press Enter" you choose or make a profile.
5. **Another monitor:** `./bsp.sh --monitor 1` opens the game on monitor 1 for this start (0 is the main one). Every start prints the list of monitors (`MONITOR 0 ...`) and marks the one the game uses. For every start write `monitor=1` in `~/.local/share/bsp/run/boot.ini`.

Only one game can run from one run folder at a time (`the game is already running`).

## 3. Where things are

| What | Where |
|---|---|
| mark file of the self-test, `bsp.conf` | `~/.local/share/bsp/` |
| settings of the launcher: `boot.ini` | `~/.local/share/bsp/run/boot.ini` (made at the first start; the comments in it say what each line does) |
| saves and your profile | `~/.local/share/bsp/save/` (the game's `options.txt` is in `user_folders/csidl_5/Battlestations-Pacific/`) |
| settings of the Options menu (picture) | `~/.local/share/bsp/run/boot/bsp_user.ini` |
| logs | `~/.local/share/bsp/run/`: `guest64.log`, `engine.log`, `out.txt`, `bsp_r4lib.log` (renderer), `start.txt` (what stopped the start). The last five runs stay (`*.previous1` ... `*.previous4`) |

Other places can be chosen with `XDG_DATA_HOME`, `BSP_RUN_DIR` (run folder) and `BSP_SAVE_DIR` (saves). **Back up `save/`** before you delete anything.

Lines of `boot.ini` you may change (1 = on, 0 = off): `window`, `input`, `pad`, `sound`, `films`, `monitor` (0 = main), `sync` (wait for the display), `msaa` (anti-aliasing 1, 2 or 4),
`perf_overlay` (a line of numbers: speed, frames per second, CPU, graphics card), and under `[video]`: `fps_cap` (60, 75, 120, 144, 165, or 0 = none) and `vsync` (0 off, 1 on, 2 adaptive).
The picture options of the game's own Options menu (Graphics, Sea and weather, upscaler) are kept in `bsp_user.ini`. Start the game again after you change a file.

## 4. Problems

| Message or sign | What to do |
|---|---|
| `bsp.sh: no game folder` | step 3: `game_dir=` or `BSP_GAME_DIR` |
| `bsp.sh: the self-test found problems` | read the `FAIL` lines above it, install what they name |
| `bsp.sh: the game cannot write into ...` | `chmod -R u+w` on the folder it names, start again |
| `the game is already running` | close the other game (or wait until it has ended) and start again |
| `Cannot start the renderer (Vulkan)` | update the graphics driver; `bsp_r4lib.log` in the run folder says more |
| `monitor N is not there, the game opens on the main one` | the monitor list printed at the start shows the numbers |
| `FILMS ARE MISSING` (self-test warning) | the game folder has no `movies` folder with the game's films: the game runs without start and menu films. Copy the folder `movies` of the game |
| no sound | install `libpulse0` (or have ALSA); `sound=` in `boot.ini` must not be 0 |
| the game stops with an error box | it names the run folder: send that whole folder (logs and `start.txt`) |

## 5. Update and removal

- **Update:** unpack the new package into a new folder and start it with `./bsp.sh`. Saves and settings stay in `~/.local/share/bsp`.
- **Remove:** delete the package folder. `~/.local/share/bsp` holds your saves; delete it only when you do not want them.

## 6. How the package is made (for builders)

The package is a one-folder result of several steps, not one command:

1. `bsp_native`, the Linux program, is compiled with g++ from this repository's sources together with the translated game code that the Windows build produces
   (`src/x64/clean/linux/boot/lane_build.sh`, `m2_build.sh`). The build machine must have g++, make, python3, SDL2, Vulkan, png and jpeg headers, and the folders that
   `src/x64/clean/linux/boot/lane_preflight.sh` lists (it checks them in seconds before anything is compiled).
2. DXVK 3.2.1 with two patches of ours (ray tracing, NVIDIA extensions) is built by `src/x64/renderer/linux/dxvk_bsp/dxvk_bsp_build.sh`.
3. `src/x64/clean/linux/boot/m7_build.sh` links everything for Ubuntu 22.04 (static libstdc++, a shim so that no glibc symbol newer than 2.35 is needed) and calls
   `tools/linux_pkg/pack.py`, which writes the folder: `bsp.sh`, `bin/bsp_native`, `lib/` (DXVK, the film decoder `libbink64.so`), `shader_cache/`, `game/` (the boot files, no game data),
   `check/bsppkg.py`, `MANIFEST.tsv` (the hash of every file), `licenses/`, `BUILD.txt`.
4. `python3 tools/linux_pkg/bsppkg.py verify <folder>` checks the layout, the hashes and every program file (glibc 2.35, libstdc++ 3.4.30, no game data inside).
   The test of the player is `./bsp.sh --selftest` (same file, plus what this machine has).
5. `tools/release/release.py build L20.x --linux` drives all of the above, `fly` tests the frozen package, `install` puts it in place. Its settings are in `local.json.release`
   (a file of your own, not in git; see `tools/release/config.example.json`).

Background and the history of the port: `docs/proposals/linux_native_plan.md` (a plan, partly old). Windows: [INSTALL_GUIDE.md](INSTALL_GUIDE.md).
