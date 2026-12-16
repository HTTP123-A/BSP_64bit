// input.h - what the player presses: actions and their bindings, the devices (keyboard, mouse, joysticks, game pads) and the shaking of the pads.
// One InputManager (a global) holds the actions; one InputDevices (a global) holds the devices. Every tick the manager polls each active action:
// its bindings ask their device for a value, the values are combined, and a listener turns "held before / held now" into taps, double taps,
// long holds and repeats. The game asks actions by number (WasPressed, IsHeld, ...). Layouts are those of the game (32-bit) and are checked below.
#pragma once
#include "../shared/containers.h"
#include "../shared/limits.h"
#include "../exe/addresses.h"

namespace input {
using game::Array; using game::Ref; using game::Tree; using game::Vector;
using game::addressOf; using game::call; using game::callFloat; using game::callRegisters; using game::callVirtual; using game::callVirtualFloat; using game::global;
using game::s16; using game::s32; using game::u8; using game::u16; using game::u32;
namespace limits = game::limits;

#define INPUT_FIELD_AT(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)

// ---- devices. Every device of the game is an object with this table of functions (slot numbers)
struct Device { u32 table; };
enum DeviceSlot : int {
    kDeviceClassOf = 2,                                                   // -> 0 keyboard, 1 mouse, 2 game pad / joystick
    kTick = 4,                                                            // (seconds): read the hardware
    kIgnoresPair = 7,                                                     // (control) -> bool. ? an axis that is not combined with its other half
    kIsDown = 8,                                                          // (control) -> bool
    kValueOf = 9,                                                         // (control) -> float (st0)
    kHasInput = 10,                                                       // -> bool: something is pressed or moved
    kAnyButton = 11,                                                      // -> bool
    kSetMotor = 14,                                                       // (motor, strength) of a game pad
};
enum DeviceClass : s32 { kKeyboard = 0, kMouse = 1, kPad = 2, kNoDevice = -1 };

// InputDevices [0xF8BBF4]: limits::kDeviceClasses x limits::kDevicesPerClass places, and per class the devices that are in use
struct ClassDevices {
    s32 wanted;                                                           // how many of this class should be in use
    Vector<Ref<Device>> active;                                           // the order is the number by which bindings name a device
    u8 unknown14[0x10];
};
static_assert(sizeof(ClassDevices) == 0x24);
struct InputDevices {
    u32 table;                                                            // slot 1 tick (seconds), slot 4 before the devices tick
    Ref<Device> places[limits::kDeviceClasses][limits::kDevicesPerClass];
    bool takesAnyPad;                                                     // else a pad is taken in use only when something on it is pressed
    u8 unknown65[3];
    ClassDevices classes[limits::kDeviceClasses];
    bool devicesChanged;                                                  // the manager binds its actions again
    u8 unknownD5[3];
    u32 onRemoved;                                                        // fastcall(class, -1), or 0
};
INPUT_FIELD_AT(InputDevices, places, 4); INPUT_FIELD_AT(InputDevices, takesAnyPad, 0x64); INPUT_FIELD_AT(InputDevices, classes, 0x68);
INPUT_FIELD_AT(InputDevices, devicesChanged, 0xD4); INPUT_FIELD_AT(InputDevices, onRemoved, 0xD8);
enum DevicesSlot : int { kDevicesTick = 1, kDevicesBeforeTick = 4 };

// keyboard (DirectInput): one byte per key code
struct Keyboard : Device {
    u8 unknown04[8];
    u8 now[limits::kKeys], before[limits::kKeys], read[limits::kKeys];   // read: as DirectInput gave it, 1 = down
    Ref<void> directInput;                                                // IDirectInputDevice8
};
INPUT_FIELD_AT(Keyboard, now, 0xC); INPUT_FIELD_AT(Keyboard, before, 0x10C); INPUT_FIELD_AT(Keyboard, read, 0x20C); INPUT_FIELD_AT(Keyboard, directInput, 0x30C);

// mouse (DirectInput, DIMOUSESTATE2). Controls 0..7 buttons, 8 x, 9 y, 10 wheel
struct Mouse : Device {
    u8 unknown04[0x208];
    Ref<void> directInput;
    bool isRead;                                                          // the last poll gave a state
    u8 unknown211[3];
    s32 moved[3];                                                         // x, y, wheel since the last poll
    u8 buttons[limits::kMouseButtons];                                    // bit 7 = down
    s32 movedInAll[3];
    bool cooperates;                                                      // SetCooperativeLevel was called
    bool swapsButtons;                                                    // Windows' setting: left and right exchanged
    u8 unknown236[2];
    float doubleClickSeconds;
};
INPUT_FIELD_AT(Mouse, directInput, 0x20C); INPUT_FIELD_AT(Mouse, moved, 0x214); INPUT_FIELD_AT(Mouse, buttons, 0x220); INPUT_FIELD_AT(Mouse, movedInAll, 0x228);
INPUT_FIELD_AT(Mouse, cooperates, 0x234); INPUT_FIELD_AT(Mouse, doubleClickSeconds, 0x238);
enum MouseControl : u32 { kMouseX = 8, kMouseY = 9, kMouseWheel = 10 };

// joystick (DirectInput): one DIJOYSTATE word per control
struct JoystickControl { u8 unknown00[8]; u32 kind; bool remapsDeadZone; u8 unknown0D[0xB]; s32 range; };          // kind 0 button, 1 axis, 2 hat
static_assert(sizeof(JoystickControl) == 0x1C);
struct Joystick : Device {
    u8 unknown04[0x21C];
    Ref<void> directInput;
    u8 unknown224[8];
    s32 controls;
    u8 unknown230[0x50];
    u32 stateBytes;
    u8 unknown284[8];
    bool isRead;
    u8 unknown28D[3];
    Ref<JoystickControl> about;
    Ref<s32> before, now;                                                 // the state words
    u8 unknown29C[0xB30 - 0x29C];
    s32 firstMoved, firstMovedWay;                                        // for binding a control: -1 none yet
    float quietUntil;                                                     // clock + 60 s at the last movement
    bool readsTriggers;
    u8 unknownB3D[3];
    float triggers[2];                                                    // left, right: 0..1 (from XInput)
};
INPUT_FIELD_AT(Joystick, directInput, 0x220); INPUT_FIELD_AT(Joystick, controls, 0x22C); INPUT_FIELD_AT(Joystick, stateBytes, 0x280);
INPUT_FIELD_AT(Joystick, isRead, 0x28C); INPUT_FIELD_AT(Joystick, about, 0x290); INPUT_FIELD_AT(Joystick, now, 0x298); INPUT_FIELD_AT(Joystick, firstMoved, 0xB30);
INPUT_FIELD_AT(Joystick, readsTriggers, 0xB3C); INPUT_FIELD_AT(Joystick, triggers, 0xB40);
struct JoystickBinding { u32 kind; u32 control; bool againstRest; };    // kind: see JoystickBindingKind
enum JoystickBindingKind : u32 { kBindButton = 1, kBindMoved = 2, kBindLowQuarter = 3, kBindHighQuarter = 4, kBindHatLeft = 5, kBindHatRight = 6, kBindHatUp = 7, kBindHatDown = 8 };
enum JoystickControlKind : u32 { kJoystickButton = 0, kJoystickAxis = 1, kJoystickHat = 2 };

// game pad (XInput), and what makes it shake
struct ShakeRequest { u32 table; };                                       // slots: 0 delete, 1 motor, 2 strength, 3 is over, 4 tick (seconds)
enum ShakeSlot : int { kShakeDelete = 0, kShakeMotor = 1, kShakeStrength = 2, kShakeIsOver = 3, kShakeTick = 4 };
struct ShakeEntry { u32 key; Ref<ShakeRequest> request; };
struct FadingShake : ShakeRequest { u8 unknown04[0xC]; float seconds, elapsed; };                                  // over when elapsed >= seconds
struct AlternatingShake : ShakeRequest { u8 unknown04[0x14]; float onSeconds, offSeconds; u8 unknown20[4]; float clock; };
INPUT_FIELD_AT(FadingShake, seconds, 0x10); INPUT_FIELD_AT(AlternatingShake, onSeconds, 0x18); INPUT_FIELD_AT(AlternatingShake, clock, 0x24);
struct PadState { u32 packet; u16 buttons; u8 leftTrigger, rightTrigger; s16 sticks[4]; };                        // XINPUT_STATE
struct Pad : Device {
    u8 unknown04[0x208];
    Tree<ShakeEntry> shakes;                                              // by key
    float motors[limits::kPadMotors];                                     // what each motor was told last
    u32 index;                                                            // XInput user index
    u8 unknown224[4];
    PadState state;
    u16 vibration[limits::kPadMotors];                                    // XINPUT_VIBRATION
    bool isConnected;
};
INPUT_FIELD_AT(Pad, shakes, 0x20C); INPUT_FIELD_AT(Pad, motors, 0x218); INPUT_FIELD_AT(Pad, index, 0x220); INPUT_FIELD_AT(Pad, state, 0x228);
INPUT_FIELD_AT(Pad, vibration, 0x238); INPUT_FIELD_AT(Pad, isConnected, 0x23C);

// ---- actions
struct Modifier { s32 deviceClass, deviceNumber; Ref<Device> device; u32 control; u32 unknown10; };                // another control that must be down (or up)
static_assert(sizeof(Modifier) == 0x14);
struct Binding {
    bool isUsable;                                                        // its device and those of its modifiers are there
    bool isCurved;                                                        // small values count less (curve)
    u8 unknown02[2];
    s32 deviceClass, deviceNumber;                                        // which device: class, number among the active ones of the class
    Ref<Device> device;
    u32 control;
    bool countsFull;                                                      // when one binding of the action has it, no binding uses its sensitivity
    u8 unknown15[3];
    Array<Modifier> mustBeDown, mustBeUp;
    float sensitivity;
};
static_assert(sizeof(Binding) == 0x34);
INPUT_FIELD_AT(Binding, mustBeDown, 0x18); INPUT_FIELD_AT(Binding, mustBeUp, 0x24); INPUT_FIELD_AT(Binding, sensitivity, 0x30);
// taps and holds of one action. All flags but the four "armed/waiting" ones live for one tick
struct Listener {
    u32 table;
    u8 unknown04[4];
    bool pressedQuickly;                                                  // pressed less than a tap after the last release
    bool pressedOnce;                                                     // ... and it is not the second such press
    bool pressedTwice;
    bool releasedQuickly;                                                 // released less than a tap after it was pressed
    bool releasedOnce;
    bool releasedTwice;
    bool repeats;                                                         // held: once every repeat step after the first repeat time
    bool heldLong;                                                        // held a tap or longer
    bool heldLongNow;                                                     // the first tick of heldLong
    bool armedPress, armedRelease;                                        // the next quick press / release is the second one
    bool waitsForHold;
    float sinceRelease, sincePress, heldFor, repeatClock;
};
INPUT_FIELD_AT(Listener, pressedQuickly, 8); INPUT_FIELD_AT(Listener, waitsForHold, 0x13); INPUT_FIELD_AT(Listener, sinceRelease, 0x14); INPUT_FIELD_AT(Listener, repeatClock, 0x20);
static_assert(sizeof(Listener) == 0x24);
constexpr u32 kAnyContext = 0xFFFFFFFF;
struct Action {
    u8 unknown00;
    bool isActive;                                                        // one of its contexts is the current level
    u8 unknown02[2];
    Array<u32> contexts;                                                  // kAnyContext: always active
    Array<Binding> bindings;
    float valueBefore;
    bool downBefore;
    u8 unknown21[3];
    float value;
    bool down;
    u8 unknown29[3];
    Ref<Listener> listener;
};
static_assert(sizeof(Action) == 0x30);
INPUT_FIELD_AT(Action, contexts, 4); INPUT_FIELD_AT(Action, bindings, 0x10); INPUT_FIELD_AT(Action, valueBefore, 0x1C); INPUT_FIELD_AT(Action, value, 0x24);
INPUT_FIELD_AT(Action, listener, 0x2C);
// InputManager [0xF8BBF8]
struct InputManager {
    u32 table;
    Array<Action> actions;
    Array<u32> contextLevels;                                             // the level of every context
    bool usesLevels;
    u8 unknown1D[3];
    u32 level;                                                            // the highest level: the contexts of this level are active
};
static_assert(sizeof(InputManager) == 0x24);
INPUT_FIELD_AT(InputManager, actions, 4); INPUT_FIELD_AT(InputManager, contextLevels, 0x10); INPUT_FIELD_AT(InputManager, level, 0x20);

// ---- input settings (the binding screens)
struct Guid { u32 words[4]; };
struct InputKey { u32 id; Ref<const char> name; };                        // equal: the same id, and for id != 0 the same name
struct AxisPair { u32 unknown00; Ref<InputKey> first, last; u32 unknown0C; };   // a vector of two keys
struct DeviceSettings { u8 unknown00[0x5C]; Vector<AxisPair> axisPairs; };
INPUT_FIELD_AT(DeviceSettings, axisPairs, 0x5C);
// ---- in the game: whether the player's input reaches the game now
struct PlayScreen { u8 unknown000[0x900]; s32 phase; bool isPaused; };    // ? the object of 0x604A20; phase names unknown

// ---- the game's own functions and globals this module uses
namespace calls {
namespace fn = game::exe::fn; namespace var = game::exe::var;
constexpr u32 kManager = var::input::manager, kDevices = var::inputDevices, kAfterUpdate = var::input::afterUpdate;
constexpr u32 kShakesPads = var::input::shakesPads, kInvertsMouse = var::input::mouseInverted, kMouseSpeed = var::input::mouseSpeed;
constexpr u32 kTapSeconds = var::input::tapSeconds, kRepeatSeconds = var::input::repeatSeconds, kRepeatStepSeconds = var::input::repeatStepSeconds;
constexpr u32 kApplication = var::application, kTimer = var::timer;
constexpr u32 kGetSystemMetrics = var::imports::getSystemMetrics, kGetDoubleClickTime = var::imports::getDoubleClickTime;   // import table
constexpr u32 kBindAgain = fn::input::bindAgain, kTakeInUse = fn::inputDevices::takeInUse, kWindowOf = fn::application::window;
constexpr u32 kXInputGetState = fn::xinput::getState, kXInputSetState = fn::xinput::setState;
constexpr u32 kEraseShake = fn::input::eraseShake, kInsertShake = fn::input::insertShake, kButtonHistory = fn::mouse::updateButtonHistory;
constexpr u32 kAssignBinding = fn::binding::assign, kEndBinding = fn::binding::end, kCopyBinding = fn::binding::copy, kReserveBindings = fn::binding::reserve;
constexpr u32 kResizeWords = fn::words::resize, kReserveWords = fn::words::reserve;
constexpr u32 kInvalidParameter = fn::crt::invalidParameter;
constexpr u32 kPutGuids = fn::guids::put, kInsertGuids = fn::guids::insert, kDeviceSettings = fn::inputSettings::ofDevice;
}  // namespace calls
// what the application object says to input
struct Application { u8 unknown00[0x2C]; bool mouseSettingsChanged; u8 unknown2D[0x143]; bool ignoresKeys; };
INPUT_FIELD_AT(Application, mouseSettingsChanged, 0x2C); INPUT_FIELD_AT(Application, ignoresKeys, 0x170);
inline InputManager* manager() { return global<Ref<InputManager>>(calls::kManager).get(); }
inline InputDevices* devices() { return global<Ref<InputDevices>>(calls::kDevices).get(); }
inline Application* application() { return global<Ref<Application>>(calls::kApplication).get(); }

// ---- curves of values (plain functions)
float squaredPair(float value, float other);                              // a stick: the pair as a square, not a circle
float curved(float value);                                                // small values count less
float combined(float sofar, float value);                                  // same sign: the larger; opposite signs: the sum
s16 stickAxis(s16 value);                                                  // XInput: dead zone, then the full range again

// ---- used by more than one file
Device* activeDevice(InputDevices* devices, s32 deviceClass, s32 number);  // null: not there
bool isDown(const Action& a);
bool wasDown(const Action& a);
void pollBindings(Action* action);
void tickListener(Action* action, float seconds);
}  // namespace input
