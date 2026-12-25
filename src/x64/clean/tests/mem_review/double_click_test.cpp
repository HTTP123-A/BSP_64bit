// double_click_test.cpp - the double click: the widgets' own rule (own/menu/widgets/widget_update.cpp, AA87B0) and the left double click of the Support
// Manager (own/menu/support_double_click.cpp round 675C40: a second press in time on the same choice gives that one update the tap of "Launch").
// flags: -DBSP_ASAN
#include "guest_test.h"
#include "../../own/input/device_owner/state.h"
#include <chrono>
#include <thread>
namespace input { DeviceHistory mouseNow; const DeviceHistory& historyOf(const void*) { return mouseNow; } }
static x32::Fn g_around = nullptr;
static int g_updates = 0, g_taken = 0;
static u32 g_listener = 0;
constexpr u32 kTapFlag = 0xB;                                             // the byte 675C40 reads at 67A423
namespace x32 { Fn wrap_fn(u32, Fn f) { g_around = f; return [](Cpu&) { ++g_updates; if (*gp<u8>(g_listener + kTapFlag)) ++g_taken; }; } }
#include "../../own/menu/support_double_click.cpp"
#include "../../own/menu/widgets/widget_update.cpp"

namespace {
constexpr u32 kDeviceFunction = 0x31000, kSecondsFunction = 0x31010, kListenerFunctions = 0x32000;   // made-up addresses of functions
constexpr int kActions = 300;
u32 g_screen, g_action, g_mouse;
double g_longest = 0.5;                                                   // the player's double click time, seconds

u32 makeMouse() {
    const u32 table = block(4 * 20); g_mouse = block(0x240); word(g_mouse) = table; word(table + 4 * 14) = kSecondsFunction;
    stub(kSecondsFunction, [](Cpu& c) { answerFloat(c, g_longest); });
    return g_mouse;
}
void makeScreen() {
    makeMouse();
    stub(::game::exe::fn::menu::device, [](Cpu& c) { answer(c, arg(c, 0) == 1 ? g_mouse : 0); });
    word(::game::exe::var::inputDevices) = block(0x100);
    const u32 manager = block(sizeof(input::InputManager)), actions = block(kActions * sizeof(input::Action));
    word(::game::exe::var::input::manager) = manager; word(manager + 4) = actions; word(manager + 8) = word(manager + 12) = kActions;
    g_action = actions + 255 * sizeof(input::Action); g_listener = block(sizeof(input::Listener));
    word(g_action + 0x2C) = g_listener; *x32::gp<u8>(g_action + 1) = 1;
    g_screen = block(0x500); word(g_screen + 0x5C) = 1;
    x32::support_double_click_install();
}
void update() { Cpu& c = *x32::cur(); c.ecx = g_screen; g_around(c); }
void tick(bool down) {                                                    // one tick of the input, one update of the screen
    input::mouseNow.before[0] = input::mouseNow.now[0]; input::mouseNow.now[0] = down; update();
}
void click() { tick(true); tick(true); tick(false); tick(false); }
}

TEST("one left click takes nothing, a double click takes the choice once") {
    makeScreen(); click(); CHECK(g_taken == 0);
    click(); CHECK(g_taken == 1); CHECK(*x32::gp<u8>(g_listener + kTapFlag) == 0); CHECK(g_updates == 8);
    click(); CHECK(g_taken == 1);                                         // the third press is a first one
    click(); CHECK(g_taken == 2);
}
TEST("two slow clicks are no double click") {
    makeScreen(); g_longest = 0.02; click(); std::this_thread::sleep_for(std::chrono::milliseconds(60)); click(); CHECK(g_taken == 0);
}
TEST("two clicks on two choices are no double click") {
    makeScreen(); click(); word(g_screen + 0x324) = 1; click(); CHECK(g_taken == 0); click(); CHECK(g_taken == 1);
}
TEST("the lists are built again between the presses: the same base is the same choice") {
    makeScreen(); const u32 unit = block(16), one = block(12), two = block(12); word(one + 8) = word(two + 8) = unit;
    word(g_screen + 0x1F4) = 1; word(g_screen + 0x304) = one; click(); word(g_screen + 0x304) = two; click(); CHECK(g_taken == 1);
}
TEST("two updates in one tick of the input are one press") {
    makeScreen(); tick(true); update(); CHECK(g_taken == 0); tick(false); tick(true); update(); CHECK(g_taken == 1);
}
TEST("Launch bound to the left button by the player: nothing is added") {
    makeScreen(); const u32 binding = block(sizeof(input::Binding)); word(binding + 4) = 1; word(g_action + 0x10) = binding; word(g_action + 0x14) = word(g_action + 0x18) = 1;
    click(); click(); CHECK(g_taken == 0);
    word(binding + 0x10) = 1; click(); click(); CHECK(g_taken == 1);      // the right button, the default
}
TEST("the tap of Enter or the right button goes through as it was") {
    makeScreen(); *x32::gp<u8>(g_listener + kTapFlag) = 1; tick(false); CHECK(g_taken == 1); CHECK(*x32::gp<u8>(g_listener + kTapFlag) == 1);
}
TEST("a paused action takes no double click") { makeScreen(); *x32::gp<u8>(g_action + 1) = 0; click(); click(); CHECK(g_taken == 0); }

// a widget that listens to double clicks: press, double click, and the time runs out
static int g_pressed = 0, g_double = 0;
TEST("a widget hears the first press and the second one in time") {
    const u32 devices = block(0x100), list = block(4), w = block(0x200), table = block(32), listener = block(4);
    word(::game::exe::var::inputDevices) = devices; word(list) = makeMouse(); word(devices + 0x94) = list; word(devices + 0x98) = word(devices + 0x9C) = list + 4;
    for (u32 i = 0; i < 8; ++i) word(table + 4 * i) = kListenerFunctions + 16 * i;
    word(listener) = table; word(w + 0xDC) = listener; *x32::gp<u8>(w + 0x78) = *x32::gp<u8>(w + 0x79) = 1;
    const u32 head = block(12); word(head) = word(head + 4) = head; word(w + 0x68) = head;
    stub(::game::exe::fn::menu::pointerIsOver, [](Cpu& c) { answer(c, 1); });
    stub(kListenerFunctions + 16, [](Cpu& c) { ++g_pressed; }); stub(kListenerFunctions + 80, [](Cpu& c) { ++g_double; }); stub(kListenerFunctions + 96, [](Cpu& c) { });
    auto* widget = x32::gp<menu::Widget>(w);
    const auto step = [&](bool down) { input::mouseNow.before[0] = input::mouseNow.now[0]; input::mouseNow.now[0] = down; menu::update(widget, 0.1f); };
    step(true); step(false); CHECK(g_pressed == 1 && g_double == 0); step(true); step(false); CHECK(g_pressed == 1 && g_double == 1);
    step(true); for (int i = 0; i < 8; ++i) step(false); step(true); CHECK(g_pressed == 3 && g_double == 1);
}
