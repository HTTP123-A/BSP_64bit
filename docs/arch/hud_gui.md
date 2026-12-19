# HUD, GUI, Menus, Camera, and Input

## What it does

This subsystem covers everything between the player and the battle: reading keyboard, mouse, joystick, and gamepad controls, driving gamepad rumble, steering the in-game and cutscene cameras, and running every menu screen and battle HUD overlay. On the front end it handles the main menu, options and control-binding screens, tactical unit library, briefings, loading screens, prompts, and movie playback.

During a mission it updates the battle HUD: unit selection, binoculars, gun and periscope views, weapon-group sights, tactical map and minimap markers, off-screen directional arrows, health bars, damage indicators, support/power-up menus, timers, warnings, and fading mission narrative text. Camera steps position the ship, submarine, plane, cockpit, bomb, torpedo, and movie cameras, while `CameraNode` computes the view and projection matrices used for rendering and HUD marker projection.

## Main files and classes

| Path | Role |
|---|---|
| `src/x64/clean/own/menu/menu.h` | Shared menu/HUD layouts and helpers: `Widget`, `WidgetKind`, `Screen`, `WatchingScreen`, `Observer`, and virtual widget/screen dispatchers. |
| `src/x64/clean/own/menu/screens/screen_base.cpp` | Common screen lifecycle (`registerScreen`, `constructScreen`, `destroyScreen`, `commitPages`) backed by the game's screen table (`menu_screens`). |
| `src/x64/clean/own/menu/screens/hud_screens.cpp` | Battle HUD screen logic (`menu_hud_screens`): `GunView`, `OverlayView`, `Periscope`, `pilotUpdate`, `limboUpdate`, and role handoff. |
| `src/x64/clean/own/menu/screens/menu_screens.cpp` | Front-end screen helpers (`menu_menu_screens`): `MoviePlayer`, menu navigation readers (`readNavigation`, `readSideKeys`), frame titles, and hover dimming (`dimText`). |
| `src/x64/clean/own/menu/widgets/` | Widget tree implementation (`widget_basics.cpp`, `widget_classes.cpp`, `widget_update.cpp`, `widget_models.cpp`, `listbox.cpp`, `icons_texts.cpp`, `shapes.cpp`, `shape_drawing.cpp`, `text_lines.cpp`), including `ListBox`, `followPointer`, `update`, hit-clipping, text line layout, and shape buffers. |
| `src/x64/clean/own/menu/hud/markers.cpp`, `marker_drawing.cpp`, `marker_types.h` | In-world unit HUD markers (`menu_markers`, `menu_marker_drawing`): `Unit`, `Markers`, `Marker`, `FogMarker`, corner boxes, off-screen arrows, distance text, and `healthColour`. |
| `src/x64/clean/own/menu/system/story.cpp` | Mission narrative queue and countdowns (`menu_story`): `Narrative`, `WaitingText`, `stepCountdown`, `stepPhase`, and Lua completion callbacks. |
| `src/x64/clean/own/gui_cpp.cpp` (`src/game/ui/gui_cpp.cpp`, `src/game/ui/gui/`) | `gui_gen.py`-generated registration table (`kRows`, `gui_register`) wiring readable `gui::*` screen/widget modules (such as `GuiManager`, HUD panels, minimap, options, pause, and library screens). |
| `src/x64/clean/own/gui_rows.h` | Calling-convention adapters (`GuiRow`, `gui_entry`, `gui_register`, `gui_pops`) preserving expected `eax`/`xmm` registers across translated callers. |
| `src/x64/clean/own/gui_call.cpp` (`src/game/replace/gui_call.cpp`) | Bridge (`gui_game_call`) from readable x64 GUI C++ back into translated 32-bit game functions, handling integer, float/double `st0` returns, and exception unwinding. |
| `src/x64/clean/own/input/input.h`, `actions.cpp`, `devices.cpp`, `shaking.cpp` | Readable input stack (`input_actions`, `input_devices`, `input_shaking`, 52 functions): `InputManager`, `InputDevices`, `Keyboard`, `Mouse`, `Joystick`, `Pad`, `Action`, `Binding`, `Listener`, `ShakeRequest`, `FadingShake`, `AlternatingShake`, `update`, `pollBindings`, `updateDevices`, `refreshMotor`. |
| `src/x64/clean/own/camera_input/camera_node.h`, `camera_node.cpp` | Scene camera math and settings (`camera_node`, 25 functions): `CameraNode`, lazy `projectionMatrix`, `viewProjectionMatrix`, `inverseMatrix`, `computeAxes`, `turnTo`, and viewport/clear properties. |
| `src/x64/clean/own/camera64.cpp` (`src/game/camera/camera64.cpp`, `src/game/camera/camera64/cam_modes.h`) | Readable per-mode camera steps (`camera64`): `cameraStep`, `movieStep`, `MovieRunner`, dispatching `cam64::Run` for ship, plane, weapon, movie, input, free, and view modes with fallback to translated steps. |
| `src/game/camera/camera_input/` | Older camera/input overlay headers (`ci_camera.h`, `ci_input.h`, `ci_modes.h`) compiled via `src/game/features/cam_game32.cpp`; input rows moved to `own/input`. |
| `src/x64/clean/own/generated_menu/`, `generated_camera_and_input/` | Generated per-address C++ replacements (`auto_menu`, 313 `.cpp` files; `auto_camera_and_input`, 62 `.cpp` files; plus smaller `lanec_menu` and `lanec_camera_and_input` sets) such as `DialogCommandSetPanel_Write` and `GameInputContexts_SetLevel1Set`. |

## Data flow

```mermaid
flowchart TD
    HW["DirectInput & XInput Devices"] --> DEV["src/x64/clean/own/input/devices.cpp (InputDevices)"]
    DEV --> ACT["src/x64/clean/own/input/actions.cpp (InputManager)"]
    DEV --> SHK["src/x64/clean/own/input/shaking.cpp (Pad shakes)"]
    ACT --> CAM["src/x64/clean/own/camera64.cpp & src/game/camera/camera64/"]
    CAM --> NODE["src/x64/clean/own/camera_input/camera_node.cpp (CameraNode)"]
    ACT --> SCR["src/x64/clean/own/menu/screens/ (Screen, HUD & menus)"]
    DEV --> WDG["src/x64/clean/own/menu/widgets/ (Widget, ListBox, update)"]
    SCR --> MRK["src/x64/clean/own/menu/hud/markers.cpp & story.cpp"]
    NODE --> MRK
    SCR --> ROW["src/x64/clean/own/gui_cpp.cpp & gui_rows.h (gui_entry)"]
    WDG --> ROW
    MRK --> ROW
    ROW <--> CALL["src/x64/clean/own/gui_call.cpp (gui_game_call <-> translated exe)"]
```

## How it is tested

- **Unit & oracle tests (`src/x64/clean/tests/`)**: `tests/writer/input_test.cpp` tests `own/input` against the original executable using mock devices, DirectInput/XInput stubs, and shake requests. `tests/writer/camera_node_test.cpp` checks `CameraNode` methods against the executable. `tests/writer/menu_test.cpp`, `menu_drawing_test.cpp`, `menu_frame_test.cpp`, `menu_markers_test.cpp`, `menu_shapes_test.cpp`, and `menu_text_test.cpp` compare `own/menu` widgets, markers, text, and shapes against the executable. `tests/gui_call_test.cpp` verifies `gui_game_call` register/stack/return handling and exception unwinding; `tests/gui_pops.py` checks stack-pop byte counts emitted by `gui_pops`.
- **Fault simulation & pre-flight gate (`tools/faultsim/`)**: `tools/faultsim/gate/gate.py` runs static ABI checks (`abi/abi_check.py --strict`) and calling-convention checks (`abi/conv_check.py`) over `src/x64/clean/own` and `src/game`, followed by guarded-heap oracle sweeps (`heapguard/`) and flight-capture replay (`faultsim.py ingest` / `repro` reading `guest64.log` and `cap_*.bin` captures).
- **Linux test host (`src/x64/clean/linux/`)**: `linux_sim.sh` compiles shared clean sources (`own/gui_call.cpp` plus physics/ship/AI/weapon/ocean sources and optional `LH_EXTRA` folders) into `bsp_linux_sim.cpp` and `r4null` on Linux; `linux_sim.sh gate` runs multi-tick comparisons (`ships`, `captain`, `gunnery`, `integrate`, `lead`, `snap`, `snapframe`), null-renderer trace checks, and Lua smart-weapon checks.
- **Short flights on a real PC (`tools/_retired/old_build_20261219/run.py`, `tools/_retired/old_build_20261219/gate.py`)**: `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60` launches a single headless 60 s mission with `config/replace.ini` (where `gui_cpp=1`, `camera64=1`, `camera_input=1`, `script_camera=1`), while `python -B tools/_retired/old_build_20261219/gate.py` runs five missions (`IJN01`, `IJN15`, `IJN30`, `USN15`, `USN20`) for 60 s and 300 s at 2x speed with the Direct3D 11 renderer drawing hidden and requires clean exit code `0` with no `STOP:` log entries.

## Notes / gotchas

- **Switch status (`src/x64/clean/own/menu/STATE.txt`, `switches.tsv`, `replace.ini`)**: `own/menu` contains 651 hand-written functions across 15 `menu_*` switches (588 marked `on` in `switches.tsv` after re-judging with bit-exact integer/pointer checks and an 80% branch-side threshold; the rest are disabled per address). All `menu_*` and `camera_node` switches remain `0` by default in `src/x64/clean/replace.ini`, and `menu/STATE.txt` notes the hand-written `own/menu` functions have not yet run in the game.
- **Registration order (`gui_rows.h`, `camera64.cpp`)**: `gui_rows.h` uses `#pragma init_seg(".CRT$XCV")` so `gui_cpp` rows install after older ports of the same addresses; `camera64.cpp` registers via `rep_own` so it takes precedence over older `camera_input`, `weapon`, and `physics_port` hooks while falling back to `x32::core_fn` for unhandled camera classes.
- **Exception unwinding (`gui_call.cpp`)**: `subst_gui.py` strips `extern "C"` from `gui_game_call` so MSVC `/EHsc` does not omit caller destructors when game exceptions (`x32::Resume`) unwind through C++ GUI code; during active unwinding (`std::uncaught_exceptions()`), `gui_game_call` saves and restores `*x32::cur()`.
- **Input migration & limits (`src/x64/clean/own/input/README.md`)**: Moving the 52 input functions out of the frozen `vendor` `camera_input` overlay is coordinated through a `"moved"` map in `modules.json` enforced by `port.py build`. Fixed layout bounds live in `own/shared/limits.h` (`3 x 8` device slots, `256` keys, `8` mouse buttons, `2` pad motors); `kStickDeadZone = 6553` is kept in `devices.cpp`.
- **Intentional behaviour differences (`docs/BEHAVIOUR_CHANGES.md`)**: Readable GUI and camera code uses plain floats on every thread (minor trailing-digit differences), guards null pointers in `registerUnitLibrary` and `listHangarClasses`, caps squadron health scans to 5 planes, avoids mirroring off-screen arrows in `projectOffscreenArrow`, and disables `camera64` back to the game's step on read faults.
- **Address conventions (`src/x64/clean/own/CONVENTIONS.md`)**: Game addresses stay hex only in `src/game/exe/exe.tsv` (generated to `own/exe/addresses.h`), while non-address constants are decimal with units; `python -B tools/build/exe_names.py check` enforces the ratchet.
