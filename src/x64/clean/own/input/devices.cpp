// devices.cpp - the devices of InputDevices: which of them are in use, and how each one reads its hardware and answers "is this control down,
// what is its value". DirectInput and XInput are called through the game (their objects and import entries), as the game does.
#include "../shared/owners.h"
#include "input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/native64/marshal_device_history.h"
#include "own/native64/marshal_mouse_travel.h"
#include "own/native64/marshal_keyboard_device.h"
#include "own/native64/marshal_gamepad_input_device.h"
#include <cmath>
#include <cstring>

namespace input { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace input {
namespace {
// a COM method of DirectInput: stdcall with the object as the first argument
template <class... A> u32 directInput(const Ref<void>& object, int slot, A... arguments) {
    return call(x32::m32(x32::m32(object.address) + 4 * slot), 0, {object.address, arguments...});
}
enum DirectInputSlot : int { kAcquire = 7, kGetDeviceState = 9, kSetCooperativeLevel = 13, kPoll = 25 };
constexpr u32 kExclusiveForeground = 5;                                   // DISCL_EXCLUSIVE | DISCL_FOREGROUND
constexpr u32 kErrorDeviceNotConnected = 1167;
constexpr u32 kSwapButtons = 23;                                        // SM_SWAPBUTTON
constexpr u32 kLeftAlt = 56, kRightAlt = 184;                          // DIK_LMENU, DIK_RMENU
constexpr s16 kStickDeadZone = 6553;                                    // a tenth of the range: XInput's own dead zone is 7849 / 8689
constexpr double kStickGain = 1.2499809265136719;                         // what is left after the dead zone, back to the full range
constexpr double kJoystickDeadZone = 0.20000000298023224, kJoystickGain = 1.2500000046566129;
constexpr u32 kHatCentred = 0xFFFF, kHatUp = 0, kHatRight = 9000, kHatDown = 18000, kHatLeft = 27000;   // hundredths of a degree
constexpr u32 kTimeOfLastInput = 60;                                      // seconds to add, see Joystick::quietUntil
constexpr u32 kJoystickQueries = 90;                                    // controls asked for "was anything moved"
constexpr float kMovedEnough = 0.25f;

s32 activeCount(const ClassDevices& c) { return c.active.first ? static_cast<s32>(c.active.last.address - c.active.first.address) >> 2 : 0; }
}  // namespace

// ---- which devices are in use
bool classIsFull(InputDevices* d, s32 deviceClass) { const ClassDevices& c = d->classes[deviceClass]; return c.wanted == activeCount(c); }   // 0xA90490
void updateDevices(InputDevices* d, float seconds) {                       // 0xA918A0
    callVirtual(d, kDevicesBeforeTick);
    for (s32 c = 0; c < limits::kDeviceClasses; ++c)
        for (s32 s = 0; s < limits::kDevicesPerClass; ++s) {
            Device* device = d->places[c][s].get();
            if (!device) continue;
            callVirtual(device, kTick, {seconds});
            if (classIsFull(d, c)) continue;
            if (!d->takesAnyPad && c == kPad && !callVirtual<bool>(device, kHasInput)) continue;
            call(exe::fn::inputDevices::takeInUse, d, {c, s});
        }
}
Device* activeDevice(InputDevices* d, s32 deviceClass, s32 number) {       // 0x4BA6D0
    if (static_cast<u32>(deviceClass) >= static_cast<u32>(limits::kDeviceClasses)) return nullptr;
    const ClassDevices& c = d->classes[deviceClass];
    if (!c.active.first || static_cast<u32>(number) >= static_cast<u32>(activeCount(c))) return nullptr;
    return c.active.first.get()[number].get();
}
bool anyDeviceHasInput(InputDevices* d) {                                  // 0xA90F90
    for (const ClassDevices& c : d->classes)
        for (const Ref<Device>& device : c.active)
            if (device && callVirtual<bool>(device.get(), kHasInput)) return true;
    return false;
}
bool anyPadButton(InputDevices* d) {                                       // 0xA90180
    for (const Ref<Device>& device : d->places[kPad]) if (device && callVirtual<bool>(device.get(), kAnyButton)) return true;
    return false;
}
void removeActive(InputDevices* d, Device* device) {                       // 0xA90EE0: out of the list of its class; the manager binds again
    const s32 deviceClass = callVirtual<s32>(device, kDeviceClassOf);
    Vector<Ref<Device>>& active = d->classes[deviceClass].active;
    Ref<Device>* at = active.first.get();
    while (at != active.last.get() && at->get() != device) ++at;
    if (at == active.last.get()) return;
    d->devicesChanged = true;
    std::memmove(at, at + 1, reinterpret_cast<uintptr_t>(active.last.get()) - reinterpret_cast<uintptr_t>(at + 1));
    active.last.address -= 4;
    if (d->onRemoved) callRegisters(d->onRemoved, deviceClass, 0xFFFFFFFF);
}
void beforeTick(InputDevices*) {}                                          // 0xA97390
bool noDefault(InputDevices*) { return false; }                            // 0xA90EC0
bool neverIgnoresPair(Device*, u32) { return false; }                      // 0xA93EA0: the default of kIgnoresPair

namespace {
using namespace game::native64;
using HistoryShell = DeviceShell;
template<class State> game::Owners<State>& states() {
    static game::Owners<State> owners;
    return owners;
}
template<class State, class Marshal, class Shell> State& state(const Shell* shell) {
    return *states<State>().adopt(shellAddress(shell), [shell](State& value) {
        Check check;
        if (!Marshal::importFrom(*shell, value, check)) game::ownerStop(check.why, shell);
    });
}
struct PadMotorShell : DeviceShell {
    decltype(Pad::shakes) shakes;
    std::array<float, 2> motors;
};
static_assert(offsetof(PadMotorShell, motors) == offsetof(Pad, motors));
const bool keyboardTwin = registerTwin<Keyboard, KeyboardDevice, KeyboardDeviceMarshal, states<KeyboardDevice>>();
struct PadMarshal : GamepadInputDeviceMarshal {
    static bool importFrom(const PadMotorShell& shell, GamepadInputDevice& pad, Check& check) {
        if (!GamepadInputDeviceMarshal::importFrom(shell, pad, check)) return false;
        // A capture can begin with requests already playing.
        pad.requests.clear();
        const auto& tree = shell.shakes;
        if (!tree.count) return true;
        using Node = decltype(Pad::shakes)::Node;
        if (!tree.head || tree.count < 0) return check.fail("request tree", tree.head.address, "has no valid head or count");
        if (!check.pointer(tree.head.address, sizeof(Node), "request head")) return false;
        auto node = tree.head->parent;
        game::OwnedVector<decltype(node)> pending;
        while (node.address != tree.head.address || !pending.empty()) {
            if (node.address == tree.head.address) {
                node = pending.back();
                pending.pop_back();
                node = node->right;
                continue;
            }
            if (!node || pad.requests.size() >= static_cast<unsigned>(tree.count)) return check.fail("request node", node.address, "outside tree count");
            if (!check.pointer(node.address, sizeof(Node), "request node")) return false;
            const auto& entry = node->value;
            if (!check.pointer(entry.request.address, sizeof(ShakeRequest), "request")) return false;
            if (!pad.requests.emplace(entry.key, entry.request.get()).second) return check.fail("request key", entry.key, "repeated");
            pending.push_back(node);
            node = node->left;
        }
        return pad.requests.size() == static_cast<unsigned>(tree.count) || check.fail("request tree", tree.head.address, "wrong count");
    }
};
const bool padTwin = registerTwin<PadMotorShell, GamepadInputDevice, PadMarshal, states<GamepadInputDevice>>();
const bool historyTwin = registerTwin<HistoryShell, DeviceHistory, DeviceHistoryMarshal, states<DeviceHistory>>();
const bool travelTwin = registerTwin<Mouse, MouseTravel, MouseTravelMarshal, states<MouseTravel>>();
DeviceHistory& history(const void* shell) {
    return state<DeviceHistory, DeviceHistoryMarshal>(static_cast<const HistoryShell*>(shell));
}
MouseTravel& travel(Mouse* mouse) { return state<MouseTravel, MouseTravelMarshal>(mouse); }
}

void beginKeyboard(void* shell) { states<KeyboardDevice>().make(shellAddress(shell)); }
void endKeyboard(void* shell) { states<KeyboardDevice>().drop(shellAddress(shell)); }
void beginPad(void* shell) { states<GamepadInputDevice>().make(shellAddress(shell)); }
void endPad(void* shell) {
    const u32 address = shellAddress(shell);
    auto& owners = states<GamepadInputDevice>();
    // The final pump writes both motor levels before the base releases its links.
    if (auto* pad = owners.of(address))
        GamepadInputDeviceMarshal::exportTo(*pad, *static_cast<PadMotorShell*>(shell));
    owners.drop(address);
    // A pad the exe made keeps its request tree in the shell (the owner only copied it): its nodes and head go as in the exe (A95B71..A95B8F).
    // Our constructor leaves no tree (head 0). The requests themselves were deleted through the owner.
    static_cast<PadMotorShell*>(shell)->shakes.destroy();
}
GamepadInputDevice& padState(void* shell) {
    return state<GamepadInputDevice, PadMarshal>(static_cast<const PadMotorShell*>(shell));
}
KeyboardDevice& keyboardState(Keyboard* shell) { return state<KeyboardDevice, KeyboardDeviceMarshal>(shell); }

void beginHistory(void* shell) { states<DeviceHistory>().make(shellAddress(shell)); }
void endHistory(void* shell) { states<DeviceHistory>().drop(shellAddress(shell)); }
void beginTravel(void* shell) { states<MouseTravel>().make(shellAddress(shell)); }
void endTravel(void* shell) { states<MouseTravel>().drop(shellAddress(shell)); }
const DeviceHistory& historyOf(const void* device) { return history(device); }
void clearHistory(HistoryShell* shell) { history(shell).clear(); }
HistoryShell* constructMouseBase(HistoryShell* shell) {
    shell->table = exe::vtable::EffectsCounted;
    shell->references = 1;
    beginHistory(shell);
    shell->table = exe::vtable::MouseDevice;
    return shell;
}

template<class T> void updateHistory(T* device) {
    history(device).sample([device](u32 key) { return callVirtual(device, kIsDown, {key}); });
}

// A99E90
void updateButtonHistory(Mouse* mouse) { updateHistory(mouse); }

template<int Axis> s32 accumulated(Mouse* mouse) { return travel(mouse).totals[Axis]; }
template<int Axis> s32 setAccumulated(Mouse* mouse, s32 value) {
    travel(mouse).totals[Axis] = value;
    return value;
}

// ---- keyboard
bool keyDown(Keyboard* k, u32 key) { return key < static_cast<u32>(limits::kKeys) && keyboardState(k).down[key] != 0; }   // 0xA95E70. A binding of the profile may hold any number
float keyValue(Keyboard* k, u32 key) { return callVirtual<bool>(k, kIsDown, {key}) ? 1.0f : 0.0f; }   // 0xA95E90
u32 firstKeyDown(Keyboard* k) {                                            // 0xA95F10: for binding a key; -1 none
    for (u32 key = 0; key < limits::kKeys; ++key) if (callVirtual<bool>(k, kIsDown, {key})) return key;
    return 0xFFFFFFFF;
}
u32 keysHaveInput(Keyboard* k) { return callVirtual(k, kHasInput); }       // 0xA95F00
bool isAltDown(Keyboard* k) { return callVirtual<bool>(k, kIsDown, {kLeftAlt}) || callVirtual<bool>(k, kIsDown, {kRightAlt}); }   // 0xA2C100
u32 keyboardName() { return game::exe::var::input::keyboardName; }        // 0xA96360: "Keyboard"
bool tickKeyboard(Keyboard* k, float) {                                    // 0xA9A4A0
    auto& keys = keyboardState(k);
    keys.down.fill(0);
    k->read.fill(0);
    if (!k->directInput) return false;
    if (static_cast<s32>(directInput(k->directInput, kPoll)) < 0) { directInput(k->directInput, kAcquire); return false; }
    directInput(k->directInput, kGetDeviceState, static_cast<u32>(sizeof k->read), addressOf(k->read.data()));
    keys.read(k->read.data());
    if (owners::application<Ref<Application>>().get()->ignoresKeys) keys.down.fill(0);
    updateHistory(k);
    return true;
}

// ---- mouse
namespace {
u32 button(const Mouse* m, u32 control) { return m->swapsButtons && control <= 1 ? (control == 0 ? 1u : 0u) : control; }
}  // namespace
bool mouseDown(Mouse* m, u32 control) {                                    // 0xA99F70
    if (!m->isRead) return false;
    if (control < limits::kMouseButtons) return (m->buttons[button(m, control)] >> 7) != 0;
    if (control - kMouseX <= kMouseWheel - kMouseX) return callVirtualFloat(m, kValueOf, {control}) != 0.0f;
    return false;
}
float mouseValue(Mouse* m, u32 control) {                                  // 0xA99FE0
    if (!m->isRead) return 0.0f;
    control = button(m, control);
    if (control < limits::kMouseButtons) return (m->buttons[control] & 0x80) ? 1.0f : 0.0f;
    float v = 0.0f;
    if (control == kMouseX) v = static_cast<float>(m->moved[0]);
    else if (control == kMouseY) { v = static_cast<float>(m->moved[1]); if (global<u8>(exe::var::input::mouseInverted)) v = -0.0f - v; }
    else if (control == kMouseWheel) v = static_cast<float>(static_cast<s32>(0u - static_cast<u32>(m->moved[2])));
    return static_cast<float>(static_cast<double>(global<float>(exe::var::input::mouseSpeed)) / 100.0 * v);
}
bool tickMouse(Mouse* m, float) {                                          // 0xA9A180
    m->isRead = false;
    if (!m->directInput) return false;
    if (!m->cooperates) {
        const u32 window = call(exe::fn::application::window, owners::application<Ref<Application>>().get());
        directInput(m->directInput, kSetCooperativeLevel, window, kExclusiveForeground);
        m->cooperates = true;
    }
    if (Application* app = owners::application<Ref<Application>>().get(); app->mouseSettingsChanged) {
        app->mouseSettingsChanged = false;
        m->swapsButtons = call(global<u32>(exe::var::imports::getSystemMetrics), 0, {kSwapButtons}) != 0;
        m->doubleClickSeconds = static_cast<float>(static_cast<double>(call(global<u32>(exe::var::imports::getDoubleClickTime), 0)) / 1000.0);
    }
    if (static_cast<s32>(directInput(m->directInput, kPoll)) < 0) { directInput(m->directInput, kAcquire); return false; }
    if (static_cast<s32>(directInput(m->directInput, kGetDeviceState, 20u, addressOf(m->moved))) >= 0) m->isRead = true;   // DIMOUSESTATE2
    travel(m).add(m->moved);
    call(exe::fn::mouse::updateButtonHistory, m);
    return true;
}

// ---- game pad (XInput)
s16 stickAxis(s16 v) {
    if (v < kStickDeadZone && v > -kStickDeadZone) return 0;
    const int n = v > 0 ? v - kStickDeadZone : v + kStickDeadZone;
    return static_cast<s16>(static_cast<int>(static_cast<double>(n) * kStickGain));
}
bool tickPad(Pad* p, float) {                                              // 0xA9A7F0
    const u32 result = call(exe::fn::xinput::getState, 0, {p->index, &p->state});
    p->isConnected = result != kErrorDeviceNotConnected;
    if (result) return false;
    if (!global<u8>(exe::var::input::shakesPads)) p->vibration[0] = p->vibration[1] = 0;
    call(exe::fn::xinput::setState, 0, {p->index, &p->vibration});
    for (s16& stick : p->state.sticks) stick = stickAxis(stick);
    return true;
}

// ---- joystick (DirectInput)
bool joystickBindingDown(Joystick* j, const JoystickBinding* b) {          // 0xA98780
    if (u32(b->kind) - 1 > kBindHatDown - 1) return false;                         // no such kind: its control is not read
    const s32 v = j->now.get()[b->control];
    const auto range = [&] { return j->about.get()[b->control].range; };
    const auto oneOf = [v](std::initializer_list<s32> l) { for (s32 x : l) if (v == x) return true; return false; };
    switch (b->kind) {
    case kBindButton: return v != 0;
    case kBindMoved: return b->againstRest ? v != j->before.get()[b->control] : v != range() / 2;
    case kBindLowQuarter: return v < range() / 4;
    case kBindHighQuarter: return v > range() * 3 / 4;
    case kBindHatLeft: return oneOf({22500, 27000, 31500});
    case kBindHatRight: return oneOf({4500, 9000, 13500});
    case kBindHatUp: return oneOf({31500, 0, 4500});
    case kBindHatDown: return oneOf({13500, 18000, 22500});
    default: return false;
    }
}
namespace {
s32 truncated(double x) { return x >= -2147483648.0 && x < 2147483648.0 ? static_cast<s32>(x) : static_cast<s32>(0x80000000u); }   // _ftol2
float clockSeconds() {
    const u32 ticks = callVirtual(owners::timer<Ref<void>>().get(), 5);   // {s64 ticks, s64 ticks per second}
    const auto word64 = [](u32 at) { return static_cast<int64_t>(static_cast<uint64_t>(x32::m32(at)) | static_cast<uint64_t>(x32::m32(at + 4)) << 32); };
    return static_cast<float>(static_cast<double>(word64(ticks)) / static_cast<double>(word64(ticks + 8)));
}
}  // namespace
bool tickJoystick(Joystick* j, float) {                                    // 0xA98E30
    j->isRead = false;
    if (!j->directInput) return false;
    if (static_cast<s32>(directInput(j->directInput, kPoll)) < 0) { directInput(j->directInput, kAcquire); return false; }
    std::memcpy(j->before.get(), j->now.get(), static_cast<size_t>(j->controls) * 4);
    if (static_cast<s32>(directInput(j->directInput, kGetDeviceState, j->stateBytes, j->now.address)) < 0) return false;
    j->isRead = true;
    for (s32 i = 0; i < j->controls; ++i) {
        const JoystickControl& about = j->about.get()[i];
        s32& now = j->now.get()[i];
        if (about.remapsDeadZone) {                                       // a fifth around the middle is the middle, the rest is stretched
            const s32 half = about.range / 2;
            const double h = static_cast<float>(half);
            if (now > half) {
                const s32 edge = truncated(h * kJoystickDeadZone + h);
                now = now < edge ? half : truncated(h + static_cast<double>(now - edge) * kJoystickGain);
            } else {
                const s32 edge = truncated(h - h * kJoystickDeadZone);
                now = now > edge ? half : truncated(h - static_cast<double>(edge - now) * kJoystickGain);
            }
        }
        if (j->firstMoved != -1) continue;                                // binding a control: the first one that moves
        const u32 v = static_cast<u32>(now);
        const auto take = [&](s32 way) { j->firstMoved = i; j->firstMovedWay = way; };
        if (about.kind == kJoystickButton && v != 0) { take(0); continue; }
        if (about.kind == kJoystickAxis) {
            const s32 half = about.range / 2;
            if (now != half) { take(now >= half ? 1 : 0); continue; }
        }
        if (v != static_cast<u32>(j->before.get()[i])) { take(0); continue; }
        if (about.kind == kJoystickHat && static_cast<u16>(v) != kHatCentred && (v == kHatUp || v == kHatRight || v == kHatDown || v == kHatLeft))
            take(v == kHatLeft ? 0 : v == kHatRight ? 1 : v == kHatUp ? 2 : 3);
    }
    for (u32 q = 0; q < kJoystickQueries; ++q)
        if (std::fabs(callVirtualFloat(j, kValueOf, {q})) > kMovedEnough) { j->quietUntil = static_cast<float>(static_cast<double>(clockSeconds()) + kTimeOfLastInput); break; }
    if (j->readsTriggers) {
        PadState state{};
        call(exe::fn::xinput::getState, 0, {0, &state});
        j->triggers[0] = static_cast<float>(static_cast<double>(state.leftTrigger) / 255.0);
        j->triggers[1] = static_cast<float>(static_cast<double>(state.rightTrigger) / 255.0);
    }
    return true;
}

// ---- input settings (the binding screens)
void putGuid(Vector<Guid>* guids, const Guid* guid) {                      // 0xA97FA0: push_back of the game's checked std::vector
    const u32 first = guids->first.address, last = guids->last.address;
    if (first && (last - first) >> 4 < (guids->limit.address - first) >> 4) {
        callRegisters(exe::fn::guids::put, last, 1, {guid, guids, guid, 0});
        guids->last.address += sizeof(Guid);
        return;
    }
    if (first > last) call(exe::fn::crt::invalidParameter, 0);
    Ref<Guid> where{};
    call(exe::fn::guids::insert, guids, {&where, guids, last, guid});
}
namespace {
bool sameKey(const InputKey* a, const InputKey* b) { return a->id == b->id && (a->id == 0 || std::strcmp(a->name.get(), b->name.get()) == 0); }
void checkedAccess(bool fails) { if (fails) call(exe::fn::crt::invalidParameter, 0); }   // where the game's checked iterators would complain
}  // namespace
bool isInAxisPair(void* settings, u32 device, const InputKey* key) {       // 0x6A9F70: one of the two halves of an axis pair of the device
    auto* entry = reinterpret_cast<DeviceSettings*>(static_cast<uintptr_t>(call(exe::fn::inputSettings::ofDevice, addressOf(settings) + 8, {device})));
    Vector<AxisPair>& pairs = entry->axisPairs;
    AxisPair* at = pairs.first.get();
    checkedAccess(at > pairs.last.get());
    for (;; ++at) {
        checkedAccess(pairs.first.get() > pairs.last.get());
        if (at == pairs.last.get()) return false;
        checkedAccess(at >= pairs.last.get());
        const u32 keys = at->first ? (at->last.address - at->first.address) >> 3 : 0;
        checkedAccess(keys == 0);
        if (sameKey(key, at->first.get())) return true;
        checkedAccess(keys <= 1);
        if (sameKey(key, at->first.get() + 1)) return true;
        checkedAccess(at >= pairs.last.get());
    }
}

// ---- in the game: whether the player's input reaches the game now
bool takesGameInput(PlayScreen* s) { return !(s->phase == 7 || s->phase == 6 || s->phase == 3 || (s->phase == 4 && !s->isPaused)); }   // 0x604A20

namespace {
extern "C" const x32::Fn k3a_004BA6D0 = GAME_MEMBER(activeDevice); extern "C" void k3_004BA6D0(x32::Cpu& c) { k3a_004BA6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00604A20 = GAME_MEMBER(takesGameInput); extern "C" void k3_00604A20(x32::Cpu& c) { k3a_00604A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A90180 = GAME_MEMBER(anyPadButton); extern "C" void k3_00A90180(x32::Cpu& c) { k3a_00A90180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A90EE0 = GAME_MEMBER(removeActive); extern "C" void k3_00A90EE0(x32::Cpu& c) { k3a_00A90EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A98780 = GAME_MEMBER(joystickBindingDown); extern "C" void k3_00A98780(x32::Cpu& c) { k3a_00A98780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A98E30 = GAME_MEMBER(tickJoystick); extern "C" void k3_00A98E30(x32::Cpu& c) { k3a_00A98E30(c); }   // K3 direct target
x32::Rep rows[] = {
    {0xA93EC0, "input_devices", "clearHistory", GAME_MEMBER(clearHistory)},
    {0xA9A0B0, "input_devices", "constructMouseBase", GAME_MEMBER(constructMouseBase)},
    {0xA90490, "input_devices", "classIsFull", GAME_MEMBER(classIsFull)},
    {0xA918A0, "input_devices", "updateDevices", GAME_MEMBER(updateDevices)},
    {0x4BA6D0, "input_devices", "activeDevice", k3a_004BA6D0},
    {0xA90F90, "input_devices", "anyDeviceHasInput", GAME_MEMBER(anyDeviceHasInput)},
    {0xA90180, "input_devices", "anyPadButton", k3a_00A90180},
    {0xA90EE0, "input_devices", "removeActive", k3a_00A90EE0},
    {0xA97390, "input_devices", "beforeTick", GAME_MEMBER(beforeTick)},
    {0xA90EC0, "input_devices", "noDefault", GAME_MEMBER(noDefault)},
    {0xA93EA0, "input_devices", "neverIgnoresPair", GAME_MEMBER(neverIgnoresPair)},
    {0xA95E70, "input_devices", "keyDown", GAME_MEMBER(keyDown)},
    {0xA95E90, "input_devices", "keyValue", GAME_MEMBER(keyValue)},
    {0xA95F10, "input_devices", "firstKeyDown", GAME_MEMBER(firstKeyDown)},
    {0xA95F00, "input_devices", "keysHaveInput", GAME_MEMBER(keysHaveInput)},
    {0xA2C100, "input_devices", "isAltDown", GAME_MEMBER(isAltDown)},
    {0xA96360, "input_devices", "keyboardName", GAME_MEMBER(keyboardName)},
    {0xA9A4A0, "input_devices", "tickKeyboard", GAME_MEMBER(tickKeyboard)},
    {0xA99E90, "auto_camera_and_input", "MouseDevice_UpdateButtonHistory", GAME_MEMBER(updateButtonHistory)},
    {0xA99F10, "auto_camera_and_input", "native_mouse_accumulated_x", GAME_MEMBER(accumulated<0>)},
    {0xA99F20, "auto_camera_and_input", "native_mouse_accumulated_y", GAME_MEMBER(accumulated<1>)},
    {0xA99F30, "auto_camera_and_input", "native_mouse_accumulated_z", GAME_MEMBER(accumulated<2>)},
    {0xA99F40, "auto_camera_and_input", "set_native_mouse_accumulated_x", GAME_MEMBER(setAccumulated<0>)},
    {0xA99F50, "auto_camera_and_input", "set_native_mouse_accumulated_y", GAME_MEMBER(setAccumulated<1>)},
    {0xA99F60, "auto_camera_and_input", "set_native_mouse_accumulated_z", GAME_MEMBER(setAccumulated<2>)},
    {0xA99F70, "input_devices", "mouseDown", GAME_MEMBER(mouseDown)},
    {0xA99FE0, "input_devices", "mouseValue", GAME_MEMBER(mouseValue)},
    {0xA9A180, "input_devices", "tickMouse", GAME_MEMBER(tickMouse)},
    {0xA9A7F0, "input_devices", "tickPad", GAME_MEMBER(tickPad)},
    {0xA98780, "input_devices", "joystickBindingDown", k3a_00A98780},
    {0xA98E30, "input_devices", "tickJoystick", k3a_00A98E30},
    {0xA97FA0, "input_devices", "putGuid", GAME_MEMBER(putGuid)},
    {0x6A9F70, "input_devices", "isInAxisPair", GAME_MEMBER(isInAxisPair)},
    {0x604A20, "input_devices", "takesGameInput", k3a_00604A20},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace input
