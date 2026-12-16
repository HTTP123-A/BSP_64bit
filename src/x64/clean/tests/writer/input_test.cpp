// input_test.cpp - own/input against the exe on made-up devices: every function a device, DirectInput, XInput or a shake request offers is
// a note taker that answers from what it was asked, the same for both sides.
#include "notes.h"
#include "../../own/input/input.h"
#include <cstring>
using namespace test;
using namespace input;
using test::s32; using test::u32; using test::u8;

namespace {
constexpr int kActions = 6, kBindings = 4, kModifiers = 3, kPads = 3, kShakes = 5, kControls = 12, kContexts = 5;
constexpr u32 kHeapUsed = 0x0D000000;                                     // ora/int.h HEAP: the test heap only grows, this word is its end
using ShakeNode = Tree<ShakeEntry>::Node;
struct World {
    InputManager manager;
    InputDevices devices;
    Action actions[kActions];
    Binding bindings[kActions][kBindings];
    Modifier modifiers[kActions][kBindings][2][kModifiers];
    u32 contexts[kActions][kContexts], levels[8], words[64];
    Listener listeners[kActions];
    Keyboard keyboard;
    Mouse mouse;
    Joystick joystick;
    JoystickControl joystickControls[kControls];
    s32 before[kControls], now[kControls];
    Pad pads[kPads];
    Ref<Device> active[limits::kDeviceClasses][limits::kDevicesPerClass];
    ShakeNode heads[kPads], nodes[kPads][kShakes];
    u32 requests[kPads][kShakes][10];                                     // a table and the fields of fading / alternating requests
    u32 directInput[4], application[0x60], timer[2], clock[4];
    u32 guidVector[4], guids[8][4], guid[4];
    InputKey keys[6];
    AxisPair pairs[4];
    char names[6][8];
    u32 settings[0x40];
    u32 playScreen[0x242];
    u32 handle;
    JoystickBinding joystickBinding;
};
static_assert(sizeof(DeviceSettings) <= sizeof(World::settings) * 4);
World* world = nullptr;
u32 deviceTable, devicesTable, comTable, requestTable, timerTable, afterUpdateStub, onRemovedStub;   // addressFor takes a new exe address each time: once only
bool importsAnswer = false;

// ---- note takers
STUB(tick, 1, kAny, 0, 1 << 1); STUB(ignoresPair, 1, kYesNo, 0, 0); STUB(isDown, 1, kYesNo, 0, 0); STUB(hasInput, 0, kYesNo, 0, 0); STUB(anyButton, 0, kYesNo, 0, 0);
STUB(setMotor, 2, kAny, 0, 1 << 2); STUB(devicesTick, 1, kAny, 0, 1 << 1); STUB(beforeTick, 0, kAny, 0, 0); STUB(bindAgain, 0, kAny, 0, 0); STUB(takeInUse, 2, kAny, 0, 0);
STUB(window, 0, kAny, 0, 0); STUB(buttonHistory, 0, kAny, 0, 0); STUB(acquire, 1, kAny, 0, 0); STUB(cooperate, 3, kAny, 0, 0); STUB(doubleClick, 0, kAny, 0, 0);
STUB(eraseShake, 3, kAny, 0, 0); STUB(insertShake, 2, kAny, 0, 0); STUB(deleteShake, 1, kAny, 0, 0); STUB(shakeTick, 1, kAny, 0, 1 << 1); STUB(isOver, 0, kYesNo, 0, 0);
STUB(assign, 1, kAny, 0, 0); STUB(endBinding, 0, kAny, 0, 0); STUB(copyBinding, 1, kAny, 0, 0); STUB(reserveBindings, 1, kAny, 0, 0); STUB(resizeWords, 1, kAny, 0, 0);
STUB(reserveWords, 1, kAny, 0, 0); STUB(invalid, 0, kAny, 0, 0); STUB(putGuids, 4, kAny, 1 << 4, 0); STUB(insertGuids, 4, kAny, 0, 0);
STUB(onRemoved, 0, kAny, 0, 0);
template <const Stub* STUB> void noteWithoutThis(Cpu& c) {                // stdcall and cdecl functions: ecx is whatever the caller left there
    std::string text = say("%s(", STUB->name);
    for (int i = 1; i <= STUB->words; ++i) text += " " + nameOf(argument(c, i));
    answer(text + ")");
    leaveStub(c, STUB->words, 0);
}
void noteClass(Cpu& c) { leaveStub(c, 0, x32::m32(c.ecx + 4)); }        // made-up devices keep their class at +4
void noteValue(Cpu& c) {                                                  // -1 .. 1, often 0
    const u32 h = answer(say("value %s %X", nameOf(c.ecx).c_str(), argument(c, 1)));
    leaveStubFloat(c, 1, h % 3 == 0 ? 0.0f : static_cast<float>(static_cast<s32>(h % 2001) - 1000) * 0.001f);
}
void noteMotor(Cpu& c) { leaveStub(c, 0, answer(say("motor %s", nameOf(c.ecx).c_str())) & 1); }
void noteStrength(Cpu& c) { leaveStubFloat(c, 0, static_cast<float>(answer(say("strength %s", nameOf(c.ecx).c_str())) % 100) * 0.01f); }
void notePoll(Cpu& c) { const u32 h = answer(say("poll %s", nameOf(argument(c, 1)).c_str())); leaveStub(c, 1, h % 5 == 0 ? 0x80000000u | h : h & 0xFF); }
void noteDeviceState(Cpu& c) {                                            // (this, bytes, where)
    const u32 h = answer(say("state %s %X", nameOf(argument(c, 1)).c_str(), argument(c, 2)));
    u8* to = x32::gp<u8>(argument(c, 3));
    for (u32 i = 0; i < argument(c, 2); ++i) to[i] = static_cast<u8>((h >> (i % 24)) * 0x9D + i * 0x35);
    leaveStub(c, 3, h % 7 == 0 ? 0x80000000u : 0);
}
void noteMetrics(Cpu& c) { leaveStub(c, 1, answer(say("metrics %X", argument(c, 1))) & 1); }
void noteGetState(Cpu& c) {                                               // XInputGetState(user, state)
    const u32 h = answer(say("xinput %X", argument(c, 1)));
    auto* s = x32::gp<PadState>(argument(c, 2));
    s->packet = h; s->buttons = static_cast<u16>(h >> 3); s->leftTrigger = static_cast<u8>(h >> 7); s->rightTrigger = static_cast<u8>(h >> 11);
    for (int i = 0; i < 4; ++i) s->sticks[i] = static_cast<s16>((h >> (i * 5)) * 0x2B1 + i * 0x1234);
    leaveStub(c, 2, h % 4 == 0 ? 0x48F : h % 4 == 1 ? 0x10 : 0);
}
void noteSetState(Cpu& c) { const auto* v = x32::gp<u16>(argument(c, 2)); answer(say("vibration %X %X %X", argument(c, 1), v[0], v[1])); leaveStub(c, 2, 0); }
void noteAfterUpdate(Cpu& c) { answer("afterUpdate"); leaveStub(c, 0, 0); }   // a plain function: ecx is what the loop left there
void noteClock(Cpu& c) { leaveStub(c, 0, addressOf(world->clock)); }
void noteSettings(Cpu& c) { answer(say("settings %s %X", nameOf(c.ecx).c_str(), argument(c, 1))); leaveStub(c, 1, addressOf(world->settings)); }

void makeTables() {
    const auto table = [](std::initializer_list<std::pair<int, x32::Fn>> slots) { u32* t = fresh<u32>(32); for (const auto& [i, f] : slots) t[i] = addressFor(f); return addressOf(t); };
    deviceTable = table({{kDeviceClassOf, noteClass}, {kTick, note<&s_tick>}, {kIgnoresPair, note<&s_ignoresPair>}, {kIsDown, note<&s_isDown>}, {kValueOf, noteValue},
                         {kHasInput, note<&s_hasInput>}, {kAnyButton, note<&s_anyButton>}, {kSetMotor, note<&s_setMotor>}});
    devicesTable = table({{kDevicesTick, note<&s_devicesTick>}, {kDevicesBeforeTick, note<&s_beforeTick>}});
    comTable = table({{7, noteWithoutThis<&s_acquire>}, {9, noteDeviceState}, {13, noteWithoutThis<&s_cooperate>}, {25, notePoll}});
    requestTable = table({{kShakeDelete, note<&s_deleteShake>}, {kShakeMotor, noteMotor}, {kShakeStrength, noteStrength}, {kShakeIsOver, note<&s_isOver>}, {kShakeTick, note<&s_shakeTick>}});
    timerTable = table({{5, noteClock}});
    afterUpdateStub = addressFor(noteAfterUpdate); onRemovedStub = addressFor(note<&s_onRemoved>);
    const std::pair<u32, x32::Fn> replaced[] = {
        {::game::exe::fn::input::bindAgain, note<&s_bindAgain>}, {::game::exe::fn::inputDevices::takeInUse, note<&s_takeInUse>}, {::game::exe::fn::application::window, note<&s_window>}, {::game::exe::fn::xinput::getState, noteGetState},
        {::game::exe::fn::xinput::setState, noteSetState}, {::game::exe::fn::input::eraseShake, note<&s_eraseShake>}, {::game::exe::fn::input::insertShake, note<&s_insertShake>}, {::game::exe::fn::mouse::updateButtonHistory, note<&s_buttonHistory>},
        {::game::exe::fn::binding::assign, note<&s_assign>}, {::game::exe::fn::binding::end, note<&s_endBinding>}, {::game::exe::fn::binding::copy, note<&s_copyBinding>}, {::game::exe::fn::binding::reserve, note<&s_reserveBindings>},
        {::game::exe::fn::words::resize, note<&s_resizeWords>}, {::game::exe::fn::words::reserve, note<&s_reserveWords>}, {::game::exe::fn::crt::invalidParameter, noteWithoutThis<&s_invalid>}, {::game::exe::fn::guids::put, note<&s_putGuids>},
        {::game::exe::fn::guids::insert, note<&s_insertGuids>}, {::game::exe::fn::inputSettings::ofDevice, noteSettings}};
    for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
    const u32 metrics = x32::m32(::game::exe::var::imports::getSystemMetrics), doubleClick = x32::m32(::game::exe::var::imports::getDoubleClickTime);   // what the import slots hold
    importsAnswer = x32::core_fn(metrics) && x32::core_fn(doubleClick);
    if (importsAnswer) { x32::set_fn(metrics, noteMetrics, "note"); x32::set_fn(doubleClick, note<&s_doubleClick>, "note"); }
    std::printf("input: import slots %X %X %s\n", metrics, doubleClick, importsAnswer ? "answered by note takers" : "not functions here");
}

// ---- the world
template <class T> void fill(Array<T>& a, T* items, int count, int capacity) { setRef(a.items, items); a.count = count; a.capacity = capacity; }
template <class T> void fill(Vector<T>& v, T* items, int count, int capacity) { setRef(v.first, items); setRef(v.last, items + count); setRef(v.limit, items + capacity); }
void makeDevice(Device* d, u32 deviceClass) { d->table = deviceTable; x32::m32(addressOf(d) + 4) = deviceClass; }
float anyNumber(Random& r) { return r.chance(20) ? 0.0f : r.number(-1.2f, 1.2f); }
void makeWorld(Random& r) {
    if (!world) { world = fresh<World>(); worldFirst = addressOf(world); worldEnd = addressOf(world + 1); makeTables(); }
    static const u32 heapUsed = x32::m32(kHeapUsed);
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    // devices: a keyboard, a mouse, a joystick and up to three pads in the places; some of them in use
    w.devices.table = devicesTable;
    makeDevice(&w.keyboard, kKeyboard); makeDevice(&w.mouse, kMouse); makeDevice(&w.joystick, kPad);
    for (Pad& p : w.pads) makeDevice(&p, kPad);
    setRef(w.devices.places[kKeyboard][r.below(2)], static_cast<Device*>(&w.keyboard));
    setRef(w.devices.places[kMouse][0], static_cast<Device*>(&w.mouse));
    for (int i = 0; i < kPads; ++i) if (r.chance(70)) setRef(w.devices.places[kPad][i * 2], static_cast<Device*>(&w.pads[i]));
    if (r.chance(50)) setRef(w.devices.places[kPad][7], static_cast<Device*>(&w.joystick));
    w.devices.takesAnyPad = r.chance(50);
    w.devices.devicesChanged = r.chance(30);
    const Device* inUse[limits::kDeviceClasses][4] = {{&w.keyboard}, {&w.mouse}, {&w.pads[0], &w.pads[1], &w.joystick, &w.pads[2]}};
    for (int c = 0; c < limits::kDeviceClasses; ++c) {
        const int count = c == kPad ? r.below(5) : r.below(2);
        for (int i = 0; i < count; ++i) setRef(w.active[c][i], const_cast<Device*>(inUse[c][i]));
        if (r.chance(90)) fill(w.devices.classes[c].active, w.active[c], count, 8);
        w.devices.classes[c].wanted = r.below(4);
    }
    global<u32>(::game::exe::var::inputDevices) = addressOf(&w.devices);
    // actions
    w.manager.table = 0x1234;
    fill(w.manager.actions, w.actions, kActions, kActions);
    for (int i = 0; i < 8; ++i) w.levels[i] = r.below(4);
    fill(w.manager.contextLevels, w.levels, 1 + r.below(8), 8);
    w.manager.usesLevels = r.chance(70);
    w.manager.level = r.below(4);
    for (int a = 0; a < kActions; ++a) {
        Action& action = w.actions[a];
        action.isActive = r.chance(70);
        const int contexts = r.below(kContexts);
        for (int i = 0; i < contexts; ++i) w.contexts[a][i] = r.chance(15) ? kAnyContext : r.below(w.manager.contextLevels.count);
        fill(action.contexts, w.contexts[a], contexts, kContexts);
        const int bindings = r.below(kBindings + 1);
        fill(action.bindings, w.bindings[a], bindings, kBindings);
        for (int b = 0; b < bindings; ++b) {
            Binding& binding = w.bindings[a][b];
            binding.isUsable = r.chance(80); binding.isCurved = r.chance(40); binding.countsFull = r.chance(15);
            binding.deviceClass = r.chance(10) ? kNoDevice : r.below(3); binding.deviceNumber = r.below(4);
            const Device* device = binding.deviceClass == kKeyboard ? static_cast<const Device*>(&w.keyboard) : binding.deviceClass == kMouse ? static_cast<const Device*>(&w.mouse)
                                 : static_cast<const Device*>(&w.pads[r.below(kPads)]);
            setRef(binding.device, const_cast<Device*>(device));
            binding.control = r.chance(50) ? 0x3C + r.below(4) : r.below(0x50);
            binding.sensitivity = r.number(0.2f, 2.0f);
            for (int list = 0; list < 2; ++list) {
                const int count = r.chance(60) ? 0 : r.below(kModifiers + 1);
                fill(list == 0 ? binding.mustBeDown : binding.mustBeUp, w.modifiers[a][b][list], count, kModifiers);
                for (int m = 0; m < count; ++m) {
                    Modifier& mod = w.modifiers[a][b][list][m];
                    mod.deviceClass = r.below(3); mod.deviceNumber = r.below(3); mod.control = r.below(0x40);
                    setRef(mod.device, static_cast<Device*>(&w.keyboard));
                }
            }
        }
        action.valueBefore = anyNumber(r); action.value = anyNumber(r);
        action.downBefore = r.chance(50); action.down = r.chance(50);
        if (r.chance(70)) {
            Listener& l = w.listeners[a];
            setRef(action.listener, &l);
            for (bool* f = &l.pressedQuickly; f <= &l.waitsForHold; ++f) *f = r.chance(30);
            l.sinceRelease = r.number(0, 1); l.sincePress = r.number(0, 1); l.heldFor = r.number(0, 1); l.repeatClock = r.number(0, 1);
        }
    }
    global<u32>(::game::exe::var::input::manager) = addressOf(&w.manager);
    global<u32>(::game::exe::var::input::afterUpdate) = r.chance(50) ? 0 : afterUpdateStub;
    global<float>(::game::exe::var::input::tapSeconds) = r.number(0.1f, 0.5f); global<float>(::game::exe::var::input::repeatSeconds) = r.number(0.2f, 0.8f); global<float>(::game::exe::var::input::repeatStepSeconds) = r.number(0.05f, 0.2f);
    // keyboard, mouse, joystick: their DirectInput objects
    w.directInput[0] = comTable;
    for (u8& k : w.keyboard.read) k = r.chance(5);
    for (u8& k : w.keyboard.now) k = r.chance(5);
    if (r.chance(90)) setRef(w.keyboard.directInput, static_cast<void*>(w.directInput));
    if (r.chance(90)) setRef(w.mouse.directInput, static_cast<void*>(w.directInput));
    if (r.chance(90)) setRef(w.joystick.directInput, static_cast<void*>(w.directInput));
    w.mouse.isRead = r.chance(80); w.mouse.cooperates = r.chance(50); w.mouse.swapsButtons = r.chance(30);
    for (s32& m : w.mouse.moved) m = r.below(200) - 100;
    for (u8& b : w.mouse.buttons) b = r.chance(30) ? 0x80 : r.below(0x80);
    w.application[0] = 0x4321;
    x32::m8(addressOf(w.application) + 0x2C) = r.chance(50);
    x32::m8(addressOf(w.application) + 0x170) = r.chance(20);
    global<u32>(::game::exe::var::application) = addressOf(w.application);
    global<u8>(::game::exe::var::input::mouseInverted) = r.chance(50);
    global<float>(::game::exe::var::input::mouseSpeed) = r.number(10, 200);
    global<u8>(::game::exe::var::input::shakesPads) = r.chance(70);
    if (!importsAnswer) x32::m8(addressOf(w.application) + 0x2C) = 0;   // the import table is read-only here: Windows is not asked
    w.joystick.controls = 1 + r.below(kControls); w.joystick.stateBytes = static_cast<u32>(w.joystick.controls) * 4;
    setRef(w.joystick.about, w.joystickControls); setRef(w.joystick.before, w.before); setRef(w.joystick.now, w.now);
    for (int i = 0; i < kControls; ++i) {
        JoystickControl& c = w.joystickControls[i];
        c.kind = r.below(3); c.remapsDeadZone = r.chance(50); c.range = r.chance(50) ? 65535 : 1000 + r.below(9000);
        w.before[i] = r.below(c.range + 1); w.now[i] = r.chance(30) ? w.before[i] : r.below(c.range + 1);
        if (c.kind == kJoystickHat) { static const s32 hats[] = {0, 4500, 9000, 13500, 18000, 22500, 27000, 31500, -1, 65535}; w.now[i] = hats[r.below(10)]; }
    }
    w.joystick.firstMoved = r.chance(60) ? -1 : r.below(kControls);
    w.joystick.readsTriggers = r.chance(50);
    w.timer[0] = timerTable;
    w.clock[0] = r.next(); w.clock[1] = r.below(4); w.clock[2] = 1000000 + r.below(1000000);
    global<u32>(::game::exe::var::timer) = addressOf(w.timer);
    // pads and their shake requests: a tree as a line to the right, by key
    for (int p = 0; p < kPads; ++p) {
        Pad& pad = w.pads[p];
        pad.index = p; pad.motors[0] = r.number(0, 1); pad.motors[1] = r.chance(30) ? 0.0f : r.number(0, 1);
        ShakeNode& head = w.heads[p];
        setRef(pad.shakes.head, &head);
        head.isEnd = 1; head.black = 1;
        const int count = r.below(kShakes + 1);
        pad.shakes.count = count;
        ShakeNode* last = &head;
        u32 key = 0;
        for (int i = 0; i < count; ++i) {
            ShakeNode& n = w.nodes[p][i];
            u32* request = w.requests[p][i];
            request[0] = requestTable;
            reinterpret_cast<float*>(request)[4] = r.number(0.1f, 2); reinterpret_cast<float*>(request)[5] = r.number(0, 2);                // fading: seconds, elapsed
            reinterpret_cast<float*>(request)[6] = r.number(0.1f, 1); reinterpret_cast<float*>(request)[7] = r.number(0.1f, 1);             // alternating
            reinterpret_cast<float*>(request)[9] = r.number(0, 3);
            n.value = {key += 1 + r.below(5), {addressOf(request)}};
            setRef(n.left, &head); setRef(n.right, &head); setRef(n.parent, last);
            if (last == &head) setRef(head.parent, &n); else setRef(last->right, &n);
            last = &n;
        }
        setRef(head.left, count ? &w.nodes[p][0] : &head);
        setRef(head.right, last);
        if (!count) setRef(head.parent, &head);
    }
    // settings
    fill(reinterpret_cast<DeviceSettings*>(w.settings)->axisPairs, w.pairs, r.below(5), 4);
    for (int i = 0; i < 6; ++i) {
        w.keys[i].id = r.below(3);
        std::snprintf(w.names[i], 8, "k%d", r.below(3));
        setRef(w.keys[i].name, static_cast<const char*>(w.names[i]));
    }
    for (AxisPair& p : w.pairs) { const int first = r.below(5); setRef(p.first, &w.keys[first]); setRef(p.last, &w.keys[first] + (r.chance(90) ? 2 : r.below(2))); }
    w.guidVector[1] = r.chance(20) ? 0 : addressOf(w.guids);
    w.guidVector[2] = w.guidVector[1] + 16 * r.below(4); w.guidVector[3] = w.guidVector[1] + 16 * (3 + r.below(3));
    for (u32& g : w.guid) g = r.next();
    w.playScreen[0x900 / 4] = r.below(9); x32::m8(addressOf(w.playScreen) + 0x904) = r.chance(50);
    w.handle = r.chance(20) ? 0 : 1 + r.below(12);
    w.joystickBinding = {static_cast<u32>(r.below(10)), static_cast<u32>(r.below(w.joystick.controls)), r.chance(50)};
}

// ---- what is compared
std::string floats(const float* f, int n) { std::string t; for (int i = 0; i < n; ++i) t += about(f[i]); return t; }
std::string show(const Listener& l) {
    std::string t;
    for (const bool* f = &l.pressedQuickly; f <= &l.waitsForHold; ++f) t += *f ? '1' : '0';
    return t + " " + floats(&l.sinceRelease, 4);
}
std::string showActions() {
    std::string t = say("level %u ", world->manager.level);
    for (const Action& a : world->actions) {
        t += say("[%d %d %d ", a.isActive, a.downBefore, a.down) + about(a.valueBefore) + about(a.value);
        if (a.listener) t += show(*a.listener.get());
        for (const Binding& b : a.bindings) {
            t += say(" b%d %s", b.isUsable, nameOf(b.device.address).c_str());
            for (const Modifier& m : b.mustBeDown) t += " " + nameOf(m.device.address);
            for (const Modifier& m : b.mustBeUp) t += " " + nameOf(m.device.address);
        }
        t += "] ";
    }
    return t;
}
std::string showDevices() {
    const World& w = *world;
    std::string t = say("changed %d ", w.devices.devicesChanged);
    for (const ClassDevices& c : w.devices.classes) t += say("(%s %s) ", nameOf(c.active.first.address).c_str(), nameOf(c.active.last.address).c_str());
    for (const auto& c : w.active) for (const Ref<Device>& d : c) t += nameOf(d.address) + " ";
    t += say("kb %X %X ", std::hash<std::string_view>{}(std::string_view(reinterpret_cast<const char*>(w.keyboard.now), 768)) & 0xFFFFFFFF, w.keyboard.directInput.address != 0);
    t += say("mouse %d %d %d %X %X %X ", w.mouse.isRead, w.mouse.cooperates, w.mouse.swapsButtons, w.mouse.movedInAll[0], w.mouse.movedInAll[1], w.mouse.movedInAll[2]) + about(w.mouse.doubleClickSeconds);
    t += say("joy %d %d %d ", w.joystick.isRead, w.joystick.firstMoved, w.joystick.firstMovedWay) + about(w.joystick.quietUntil) + floats(w.joystick.triggers, 2);
    for (int i = 0; i < kControls; ++i) t += say("%d,%d ", w.before[i], w.now[i]);
    for (const Pad& p : w.pads) {
        t += say("pad %d %X %X %X ", p.isConnected, p.state.packet, p.vibration[0], p.vibration[1]) + floats(p.motors, 2);
        for (s16 s : p.state.sticks) t += say("%d ", s);
    }
    return t;
}
std::string showAll() { return showActions() + showDevices() + notes; }
std::string showRequests() {
    std::string t;
    for (const auto& pad : world->requests) for (const auto& r : pad) t += floats(reinterpret_cast<const float*>(r) + 4, 6);
    return t;
}

void testActions() {
    closeness = 1e-5f;
    compare("squaredPair", 0xA91D60, 2000, [](Run& go, Random& r) {
        makeWorld(r);
        const float a = r.chance(10) ? 0.0f : r.number(-1, 1), b = r.chance(10) ? 0.0f : r.number(-1, 1);
        go(0xA91D60, 0, {a, b});
        return about(static_cast<float>(go.number));
    });
    compare("listen", 0xA91A50, 3000, [](Run& go, Random& r) {
        makeWorld(r);
        Listener& l = world->listeners[0];
        const u32 eax = go(0xA91A50, &l, {r.number(0, 0.3f), r.below(2), r.below(2)});
        return say("%X ", eax & 0xFF) + show(l);
    });
    struct OnAction { const char* name; u32 function; };
    for (const OnAction& f : {OnAction{"anyIgnoresPair", 0xA92090}, {"pollBindings", 0xA92370}, {"bindDevices", 0xA91E80}})
        compare(f.name, f.function, 2000, [f](Run& go, Random& r) {
            makeWorld(r);
            const u32 eax = go(f.function, &world->actions[r.below(kActions)]);
            return say("%X ", f.function == 0xA92090 ? eax & 0xFF : 0) + showAll();
        });
    compare("activate", 0xA92D40, 2000, [](Run& go, Random& r) {
        makeWorld(r);
        go(0xA92D40, &world->actions[r.below(kActions)], {&world->manager.contextLevels, r.below(2), r.below(4)});
        return showAll();
    });
    compare("refreshContexts", 0xA93020, 1000, [](Run& go, Random& r) { makeWorld(r); go(0xA93020, &world->manager); return showAll(); });
    compare("setContext", 0xA933F0, 1000, [](Run& go, Random& r) {
        makeWorld(r);
        go(0xA933F0, &world->manager, {r.below(world->manager.contextLevels.count), r.below(6)});
        return showAll();
    });
    compare("update", 0xA92C40, 2000, [](Run& go, Random& r) { makeWorld(r); go(0xA92C40, &world->manager, {r.number(0, 0.2f)}); return showAll(); });
    struct ByNumber { const char* name; u32 function; bool isMember; };
    for (const ByNumber& f : {ByNumber{"wasPressed", 0x4C43C0, false}, {"isHeld", 0x4C5090, false}, {"wasReleased", 0x535EE0, false}, {"wentDown", 0x4C50D0, false}, {"wasReleasedIn", 0x534E90, true}})
        compare(f.name, f.function, 1000, [f](Run& go, Random& r) {
            makeWorld(r);
            const u32 number = r.below(kActions);
            return say("%X", (f.isMember ? go(f.function, &world->manager, {number}) : go(f.function, 0, {number})) & 0xFF);
        });
    compare("removeBinding", 0xA934B0, 500, [](Run& go, Random& r) {
        makeWorld(r);
        Action& a = world->actions[r.below(kActions)];
        if (!a.bindings.count) return std::string("none");
        Ref<Binding>* at = fresh<Ref<Binding>>();
        setRef(*at, &a.bindings[r.below(a.bindings.count)]);
        const u32 eax = go(0xA934B0, &a.bindings, {at});
        return say("%X %d ", eax, a.bindings.count) + notes;
    });
    compare("appendBinding", 0xA93440, 500, [](Run& go, Random& r) {
        makeWorld(r);
        Action& a = world->actions[r.below(kActions)];
        if (r.chance(20)) a.bindings.items.address = 0;
        a.bindings.capacity = a.bindings.count + r.below(2);
        go(0xA93440, &a.bindings, {&world->bindings[0][0]});
        return say("%d ", a.bindings.count) + notes;
    });
    compare("assignWords", 0xA92E70, 500, [](Run& go, Random& r) {
        makeWorld(r);
        Array<u32> to{}, from{};
        fill(to, world->words, r.below(4), r.below(30));
        fill(from, world->contexts[0], r.below(kContexts + 1), kContexts);
        for (u32& c : world->contexts[0]) c = r.next();
        auto* place = fresh<Array<u32>>(2);
        place[0] = to; place[1] = from;
        const u32 eax = go(0xA92E70, &place[0], {&place[1]});
        std::string t = say("%d %d %d ", eax == addressOf(&place[0]), place[0].count, place[0].capacity);
        for (u32 word : world->words) t += say("%X ", word);
        return t + notes;
    });
}

void testDevices() {
    closeness = 1e-5f;
    compare("classIsFull", 0xA90490, 500, [](Run& go, Random& r) { makeWorld(r); return say("%X", go(0xA90490, &world->devices, {r.below(3)}) & 0xFF); });
    compare("activeDevice", 0x4BA6D0, 500, [](Run& go, Random& r) { makeWorld(r); return nameOf(go(0x4BA6D0, &world->devices, {r.below(3), r.below(6) - 1})); });
    compare("updateDevices", 0xA918A0, 1000, [](Run& go, Random& r) { makeWorld(r); go(0xA918A0, &world->devices, {r.number(0, 0.1f)}); return showAll(); });
    for (u32 f : {0xA90F90u, 0xA90180u}) compare(f == 0xA90F90 ? "anyDeviceHasInput" : "anyPadButton", f, 500, [f](Run& go, Random& r) { makeWorld(r); return say("%X ", go(f, &world->devices) & 0xFF) + notes; });
    compare("removeActive", 0xA90EE0, 1000, [](Run& go, Random& r) {
        makeWorld(r);
        if (r.chance(50)) world->devices.onRemoved = onRemovedStub;
        const Device* which[] = {&world->keyboard, &world->mouse, &world->pads[0], &world->pads[1], &world->pads[2], &world->joystick};
        go(0xA90EE0, &world->devices, {which[r.below(6)]});
        return showDevices() + notes;
    });
    compare("small answers", 0, 50, [](Run& go, Random& r) {
        makeWorld(r);
        std::string t;
        go(0xA97390, &world->devices);
        t += say("%X %X %X %X ", go(0xA90EC0, &world->devices) & 0xFF, go(0xA93EA0, &world->keyboard, {r.below(9)}) & 0xFF, go(0xA96360, &world->keyboard), go(0x604A20, world->playScreen) & 0xFF);
        return t;
    });
    compare("keyboard", 0, 1000, [](Run& go, Random& r) {
        makeWorld(r);
        const u32 key = r.below(256);
        std::string t = say("%X %X %X %X ", go(0xA95E70, &world->keyboard, {key}) & 0xFF, go(0xA95F10, &world->keyboard), go(0xA95F00, &world->keyboard), go(0xA2C100, &world->keyboard) & 0xFF);
        go(0xA95E90, &world->keyboard, {key});
        return t + about(static_cast<float>(go.number)) + notes;
    });
    compare("tickKeyboard", 0xA9A4A0, 500, [](Run& go, Random& r) { makeWorld(r); return say("%X ", go(0xA9A4A0, &world->keyboard, {0.1f}) & 0xFF) + showDevices() + notes; });
    compare("mouse", 0, 2000, [](Run& go, Random& r) {
        makeWorld(r);
        const u32 control = r.below(13);
        const std::string t = say("%X ", go(0xA99F70, &world->mouse, {control}) & 0xFF);
        go(0xA99FE0, &world->mouse, {control});
        return t + about(static_cast<float>(go.number)) + notes;
    });
    compare("tickMouse", 0xA9A180, 1000, [](Run& go, Random& r) { makeWorld(r); return say("%X ", go(0xA9A180, &world->mouse, {0.1f}) & 0xFF) + showDevices() + notes; });
    compare("tickPad", 0xA9A7F0, 1000, [](Run& go, Random& r) { makeWorld(r); return say("%X ", go(0xA9A7F0, &world->pads[r.below(kPads)], {0.1f}) & 0xFF) + showDevices() + notes; });
    compare("joystickBindingDown", 0xA98780, 2000, [](Run& go, Random& r) { makeWorld(r); return say("%X", go(0xA98780, &world->joystick, {&world->joystickBinding}) & 0xFF); });
    compare("tickJoystick", 0xA98E30, 2000, [](Run& go, Random& r) { makeWorld(r); return say("%X ", go(0xA98E30, &world->joystick, {0.1f}) & 0xFF) + showDevices() + notes; });
    compare("putGuid", 0xA97FA0, 500, [](Run& go, Random& r) {
        makeWorld(r);
        go(0xA97FA0, world->guidVector, {world->guid});
        return say("%s %s ", nameOf(world->guidVector[1]).c_str(), nameOf(world->guidVector[2]).c_str()) + notes;
    });
    compare("isInAxisPair", 0x6A9F70, 2000, [](Run& go, Random& r) {
        makeWorld(r);
        return say("%X ", go(0x6A9F70, world->playScreen, {r.below(4), &world->keys[r.below(6)]}) & 0xFF) + notes;
    });
}

void testShaking() {
    closeness = 1e-5f;
    compare("shakeOf", 0xA94B50, 1000, [](Run& go, Random& r) { makeWorld(r); return nameOf(go(0xA94B50, &world->pads[r.below(kPads)], {r.below(25)})); });
    compare("currentShake", 0xA94D40, 1000, [](Run& go, Random& r) { makeWorld(r); return nameOf(go(0xA94D40, r.below(25))); });
    compare("forgetIfOver", 0xA957D0, 1000, [](Run& go, Random& r) { makeWorld(r); go(0xA957D0, &world->handle); return say("%X", world->handle); });
    compare("refreshMotor", 0xA949A0, 1000, [](Run& go, Random& r) { makeWorld(r); go(0xA949A0, &world->pads[r.below(kPads)], {r.below(2)}); return showDevices() + notes; });
    compare("tickShakes", 0xA954C0, 2000, [](Run& go, Random& r) { makeWorld(r); go(0xA954C0, &world->pads[r.below(kPads)], {r.number(0, 0.2f)}); return showDevices() + notes; });
    compare("tickAllPads", 0xA95960, 1000, [](Run& go, Random& r) { makeWorld(r); go(0xA95960, 0, {r.number(0, 0.2f)}); return showDevices() + notes; });
    compare("addShake", 0xA95780, 1000, [](Run& go, Random& r) {
        makeWorld(r);
        go(0xA95780, &world->pads[r.below(kPads)], {r.below(30), world->requests[0][0]});
        return showDevices() + notes;
    });
    compare("requests", 0, 1000, [](Run& go, Random& r) {
        makeWorld(r);
        u32* request = world->requests[r.below(kPads)][r.below(kShakes)];
        request[0] = requestTable;
        const float seconds = r.number(0, 0.5f);
        go(0xA93FC0, request, {seconds});
        const u32 over = go(0x8723D0, request) & 0xFF;
        go(0xA94510, request, {seconds});
        return say("%X ", over) + showRequests();
    });
}
void run() { testActions(); testDevices(); testShaking(); }
Group group("input", run);
}  // namespace
