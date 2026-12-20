// actions.cpp - the actions of the InputManager: their bindings give a value every tick, their contexts say whether they listen at all,
// and a listener turns the value into taps and holds.
#include "../shared/owners.h"
#include "input.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <algorithm>
#include <cmath>
#include <cstring>

namespace input { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace input {
// ---- curves
float squaredPair(float value, float other) {                             // 0xA91D60
    const float larger = std::max(std::fabs(value), std::fabs(other)), scale = 1.0f / larger;
    const float x = scale * value, y = scale * other;
    const float r = std::sqrt(y * y + x * x) * value;
    return r > 1.0f ? 1.0f : r;
}
float curved(float value) {                                               // half way: a quarter; from there up to full in a straight line
    const float a = std::fabs(value);
    if (0.5f > a) return value * 0.25f;
    float x = static_cast<float>((static_cast<double>(a) - 0.5) * 0.875);
    x = static_cast<float>(static_cast<double>(x + x) + 0.125);
    return 0.0f > value ? -x : x;
}
float combined(float sofar, float value) {
    if (value >= 0.0f && sofar >= 0.0f) return value > sofar ? value : sofar;
    if (value <= 0.0f && sofar <= 0.0f) return sofar > value ? value : sofar;
    return value + sofar;
}

// ---- one action
bool isDown(const Action& a) { return a.down && a.value > 0.0f; }
bool wasDown(const Action& a) { return a.downBefore && a.valueBefore > 0.0f; }
namespace {
Action& actionNumber(u32 number) { return owners::inputManager<Ref<InputManager>>().get()->actions[static_cast<s32>(number)]; }
bool anyIgnoresPair(Action* action) {                                     // 0xA92090
    for (const Binding& b : action->bindings)
        if (b.device && callVirtual<bool>(b.device.get(), kIgnoresPair, {b.control})) return true;
    return false;
}
bool modifiersAllow(const Binding& b) {
    for (const Modifier& m : b.mustBeDown) if (!callVirtual<bool>(m.device.get(), kIsDown, {m.control})) return false;
    for (const Modifier& m : b.mustBeUp) if ((callVirtual<u32>(m.device.get(), kIsDown, {m.control}) & 0xFF) == 1) return false;   // the game asks "== 1" here
    return true;
}
constexpr u32 kFirstPadStick = 60, kLastPadStick = 63;                // the two sticks of a pad: x, y, x, y; the other half of an axis is control ^ 1
}  // namespace

void pollBindings(Action* action) {                                       // 0xA92370
    action->valueBefore = action->value;
    action->downBefore = action->down;
    action->value = 0.0f;
    action->down = false;
    const bool ignoresPair = anyIgnoresPair(action);
    const bool full = std::any_of(action->bindings.begin(), action->bindings.end(), [](const Binding& b) { return b.countsFull; });
    for (const Binding& b : action->bindings) {
        if (!b.isUsable || !modifiersAllow(b)) continue;
        Device* device = b.device.get();
        float value = callVirtualFloat(device, kValueOf, {b.control});
        if (value != 0.0f && !ignoresPair && b.deviceClass == kPad && b.control >= kFirstPadStick && b.control <= kLastPadStick) {
            const u32 other = b.control ^ 1;
            if (!callVirtual<bool>(device, kIgnoresPair, {other})) value = squaredPair(value, callVirtualFloat(device, kValueOf, {other}));
        }
        if (b.isCurved) value = curved(value);
        value = (full ? 1.0f : b.sensitivity) * value;
        action->value = combined(action->value, value);
        action->down = action->down || callVirtual<bool>(device, kIsDown, {b.control});
    }
}

// ---- taps and holds
u32 listen(Listener* l, float seconds, bool before, bool now) {           // 0xA91A50; eax = releasedOnce, which callers read
    l->pressedQuickly = l->pressedTwice = l->releasedQuickly = l->releasedTwice = l->repeats = l->heldLong = l->heldLongNow = false;
    const float tap = global<float>(exe::var::input::tapSeconds);
    l->sinceRelease += seconds;
    l->sincePress += seconds;
    if (l->sinceRelease > tap || l->sincePress > tap) l->armedPress = l->armedRelease = false;
    if (now) {
        l->heldFor += seconds;
        l->repeatClock = seconds + l->repeatClock;
        if (!before) {
            const bool second = l->armedPress;
            l->waitsForHold = true;
            if (second) l->pressedTwice = true;
            if (tap > l->sinceRelease) l->pressedQuickly = l->armedPress = true;
            l->sincePress = 0.0f;
        } else if (l->repeatClock > global<float>(exe::var::input::repeatSeconds)) {
            l->repeats = true;
            l->repeatClock -= global<float>(exe::var::input::repeatStepSeconds);
        }
        if (l->heldFor >= tap) {
            const bool first = l->waitsForHold;
            l->heldLong = true;
            if (first) { l->heldLongNow = true; l->waitsForHold = false; }
        }
    } else {
        l->heldFor = l->repeatClock = 0.0f;
        l->waitsForHold = false;
        if (before) {
            if (l->armedRelease) l->releasedTwice = true;
            if (tap > l->sincePress) l->releasedQuickly = l->armedRelease = true;
            l->sinceRelease = 0.0f;
        }
    }
    l->pressedOnce = l->pressedQuickly && !l->pressedTwice;
    l->releasedOnce = l->releasedQuickly && !l->releasedTwice;
    return l->releasedOnce;
}
void tickListener(Action* action, float seconds) {
    if (Listener* l = action->listener.get()) listen(l, seconds, wasDown(*action), isDown(*action));
}

// ---- contexts: an action listens while one of its contexts has the manager's level
void activate(Action* action, const Array<u32>* levels, bool usesLevels, u32 level) {   // 0xA92D40
    action->isActive = std::any_of(action->contexts.begin(), action->contexts.end(),
                                   [&](u32 context) { return context == kAnyContext || (usesLevels && (*levels)[static_cast<s32>(context)] == level); });
    if (!action->isActive) {
        action->valueBefore = action->value = 0.0f;
        action->downBefore = action->down = false;
        if (Listener* l = action->listener.get()) std::memset(&l->pressedQuickly, 0, sizeof(Listener) - offsetof(Listener, pressedQuickly));
        return;
    }
    pollBindings(action);
    tickListener(action, 1.0f);
    action->valueBefore = action->value;
    action->downBefore = action->down;
}
void refreshContexts(InputManager* m) {                                   // 0xA93020
    for (Action& a : m->actions) activate(&a, &m->contextLevels, m->usesLevels, m->level);
}
void setContext(InputManager* m, u32 context, u32 level) {                // 0xA933F0
    m->contextLevels[static_cast<s32>(context)] = level;
    u32 top = 1;
    for (u32 l : m->contextLevels) top = std::max(top, l);
    m->level = top;
    refreshContexts(m);
}
void update(InputManager* m, float seconds) {                             // 0xA92C40, every tick
    callVirtual(owners::inputDevices<Ref<InputDevices>>().get(), kDevicesTick, {seconds});
    InputDevices* d = owners::inputDevices<Ref<InputDevices>>().get();
    const bool changed = d->devicesChanged;
    d->devicesChanged = false;
    if (changed) call(exe::fn::input::bindAgain, m);
    for (s32 i = 0; i < m->actions.count; ++i) {
        Action& a = m->actions[i];
        if (!a.isActive) continue;
        pollBindings(&a);
        tickListener(&a, seconds);
    }
    if (const u32 after = global<u32>(exe::var::input::afterUpdate)) call(after, 0);
}

// ---- what the game asks, by the number of the action
bool wasPressed(u32 number) { const Action& a = actionNumber(number); return isDown(a) && !wasDown(a); }   // 0x4C43C0
bool isHeld(u32 number) { return isDown(actionNumber(number)); }                                         // 0x4C5090
bool wasReleased(u32 number) { const Action& a = actionNumber(number); return !isDown(a) && wasDown(a); } // 0x535EE0
bool wentDown(u32 number) { const Action& a = actionNumber(number); return a.down && !a.downBefore; }      // 0x4C50D0: the flag only, any value
bool wasReleasedIn(InputManager* m, u32 number) { const Action& a = m->actions[static_cast<s32>(number)]; return !isDown(a) && wasDown(a); }   // 0x534E90

// ---- bindings
void bindDevices(Action* action) {                                        // 0xA91E80: find the device of every binding and modifier again
    for (Binding& b : action->bindings) {
        b.isUsable = false;
        if (b.deviceClass == kNoDevice) continue;
        Device* device = activeDevice(owners::inputDevices<Ref<InputDevices>>().get(), b.deviceClass, b.deviceNumber);
        b.device.address = addressOf(device);
        if (!device) continue;
        bool found = true;
        for (Array<Modifier>* list : {&b.mustBeDown, &b.mustBeUp}) {
            for (Modifier& m : *list) {
                Device* d = activeDevice(owners::inputDevices<Ref<InputDevices>>().get(), m.deviceClass, m.deviceNumber);
                m.device.address = addressOf(d);
                if (!d) { found = false; break; }
            }
            if (!found) break;
        }
        b.isUsable = found;
    }
}
u32 removeBinding(Array<Binding>* bindings, Ref<Binding>* at) {           // 0xA934B0: the last binding takes the place of *at; eax as the game leaves it
    Binding* last = &(*bindings)[bindings->count - 1];
    if (at->get() != last) call(exe::fn::binding::assign, at->get(), {last});
    const u32 eax = call(exe::fn::binding::end, last);
    --bindings->count;
    return eax;
}
void appendBinding(Array<Binding>* bindings, const Binding* from) {       // 0xA93440
    if (bindings->count == bindings->capacity) call(exe::fn::binding::reserve, bindings, {std::max(bindings->capacity * 2, 1)});
    const u32 place = bindings->items.address + static_cast<u32>(bindings->count) * sizeof(Binding);
    if (place) call(exe::fn::binding::copy, place, {from});
    ++bindings->count;
}
Array<u32>* assignWords(Array<u32>* to, const Array<u32>* from) {         // 0xA92E70: the contexts of an action
    call(exe::fn::words::resize, to, {0});
    call(exe::fn::words::reserve, to, {from->count});
    for (s32 i = 0; i < from->count; ++i) {
        if (to->count == to->capacity) call(exe::fn::words::reserve, to, {std::max(to->capacity * 2, 1)});
        const u32 place = to->items.address + static_cast<u32>(to->count) * 4;
        if (place) x32::m32(place) = (*from)[i];
        ++to->count;
    }
    return to;
}

namespace {
x32::Rep rows[] = {
    {0x4C43C0, "input_actions", "wasPressed", GAME_STDCALL(wasPressed)},
    {0x4C5090, "input_actions", "isHeld", GAME_STDCALL(isHeld)},
    {0x535EE0, "input_actions", "wasReleased", GAME_STDCALL(wasReleased)},
    {0x4C50D0, "input_actions", "wentDown", GAME_STDCALL(wentDown)},
    {0x534E90, "input_actions", "wasReleasedIn", GAME_MEMBER(wasReleasedIn)},
    {0xA92090, "input_actions", "anyIgnoresPair", GAME_MEMBER(anyIgnoresPair)},
    {0xA92370, "input_actions", "pollBindings", GAME_MEMBER(pollBindings)},
    {0xA91A50, "input_actions", "listen", GAME_MEMBER(listen)},
    {0xA92C40, "input_actions", "update", GAME_MEMBER(update)},
    {0xA92D40, "input_actions", "activate", GAME_MEMBER(activate)},
    {0xA93020, "input_actions", "refreshContexts", GAME_MEMBER(refreshContexts)},
    {0xA933F0, "input_actions", "setContext", GAME_MEMBER(setContext)},
    {0xA91E80, "input_actions", "bindDevices", GAME_MEMBER(bindDevices)},
    {0xA934B0, "input_actions", "removeBinding", GAME_MEMBER(removeBinding)},
    {0xA93440, "input_actions", "appendBinding", GAME_MEMBER(appendBinding)},
    {0xA92E70, "input_actions", "assignWords", GAME_MEMBER(assignWords)},
    {0xA91D60, "input_actions", "squaredPair", GAME_STDCALL(squaredPair)},
};
extern "C" const x32::Fn k3a_004C43C0 = GAME_STDCALL(wasPressed); extern "C" void k3_004C43C0(x32::Cpu& c) { k3a_004C43C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5090 = GAME_STDCALL(isHeld); extern "C" void k3_004C5090(x32::Cpu& c) { k3a_004C5090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C50D0 = GAME_STDCALL(wentDown); extern "C" void k3_004C50D0(x32::Cpu& c) { k3a_004C50D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00534E90 = GAME_MEMBER(wasReleasedIn); extern "C" void k3_00534E90(x32::Cpu& c) { k3a_00534E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A91E80 = GAME_MEMBER(bindDevices); extern "C" void k3_00A91E80(x32::Cpu& c) { k3a_00A91E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A92090 = GAME_MEMBER(anyIgnoresPair); extern "C" void k3_00A92090(x32::Cpu& c) { k3a_00A92090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A92C40 = GAME_MEMBER(update); extern "C" void k3_00A92C40(x32::Cpu& c) { k3a_00A92C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A92D40 = GAME_MEMBER(activate); extern "C" void k3_00A92D40(x32::Cpu& c) { k3a_00A92D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A933F0 = GAME_MEMBER(setContext); extern "C" void k3_00A933F0(x32::Cpu& c) { k3a_00A933F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A93440 = GAME_MEMBER(appendBinding); extern "C" void k3_00A93440(x32::Cpu& c) { k3a_00A93440(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace input
