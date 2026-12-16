# own/input - what the player presses

Readable C++ for the game's input: actions and their bindings, the devices
(keyboard, mouse, joysticks, game pads) and the shaking of the pads. It replaces
52 functions of the exe. Until 16/12 these rows lived in the vendor overlay
(`vendor/bsp_src/src/modules/camera_input/src/ci_input.h`, `ci_input2.h`,
rows of `dll/features/cam_game32.cpp`). They were written in a "read/write
offsets" style, and vendor stays frozen.

| file | module (replace.ini) | what |
|---|---|---|
| `input.h` | | Layouts of the game's objects with offset checks, device slots, the game functions and globals it uses (names from `src/game/exe/exe.tsv`). |
| `actions.cpp` | `input_actions` | InputManager: contexts and levels, polling of bindings, the tap/hold listener, the "was pressed / is held" questions. |
| `devices.cpp` | `input_devices` | InputDevices: which devices are in use; keyboard, mouse and joystick (DirectInput); pad (XInput); input settings. |
| `shaking.cpp` | `input_shaking` | Shake requests of the pads (a tree by key), fading and alternating requests. |

## How it works

* `input::update` (0xA92C40) runs every tick:
  1. it ticks the devices;
  2. if the devices changed, the bindings find their devices again;
  3. it polls every active action.
* Polling an action (`pollBindings`):
  * every usable binding whose modifiers allow it asks its device for a value;
  * a pad stick (controls 0x3C..0x3F) is squared with its other half, the curve is applied, then the sensitivity;
  * the values are combined: same sign gives the larger one, opposite signs give the sum.
* The listener (`listen`, 0xA91A50) turns "down before / down now" into:
  * quick presses and double presses;
  * quick releases;
  * long holds and repeats.

  It uses the game's tap and repeat times (globals `input::tapSeconds`, `repeatSeconds`, `repeatStepSeconds`).
* Contexts: an action is active when one of its contexts has the manager's level, or when it has the context `kAnyContext`.

## Limits

These are in `shared/limits.h`, and each one says why it is fixed:

| name | value | fixed by |
|---|---|---|
| `kDeviceClasses` x `kDevicesPerClass` | 3 x 8 | the layout of InputDevices |
| `kKeys` | 256 | DirectInput |
| `kMouseButtons` | 8 | DIMOUSESTATE2 |
| `kPadMotors` | 2 | XInput |

The stick dead zone `kStickDeadZone` = 0x1999 is in `devices.cpp`. It is the game's own
value, not a limit.

## Tests

`clean/tests/writer/input_test.cpp`, group `input` (Ubuntu harness).

* The test compares every replaced function with the exe on made-up devices.
* Every device slot, every DirectInput/XInput call and every shake request is a note taker. It answers from what it was asked.

Not in the x64 build: the auto-test mouse filter of the 32-bit DLL
(`camport::SetMouseStateFilter`, used only by `dll/features/autostart.cpp`).

## Taking rows out of vendor

The rows are taken out without editing vendor:

* `modules.json` gives `camera_input` a `"moved"` map: own module -> addresses.
* `port.py build` writes the camera_input wrap so that it skips those table rows.
* `port.py build` fails when a moved address has no row in the named own module.
