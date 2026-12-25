// support_double_click.cpp - a double click with the left mouse button in the Support Manager takes the chosen entry, as Enter does (owner, 25.12).
// Goes round 675C40 HudSupportManagerScreen_Update. An addition: the game itself launches there on action 255 IC_SM_ATTACK alone (67A413, the tap flag of the
// action's listener; default keys of the Controls row "Launch": right button and Enter) and reads the left button nowhere in that screen.
// The second press within the player's double click time, on the same choice, gives the screen that tap flag for this one update: base, hangar and
// catalogue then go the game's own way, with its own checks (hints, stock, free slots). One left click, the right button and Enter stay what they
// were. A player who has bound "Launch" to the left button himself gets no second launch from here.
#include "own/shared/mission_end.h"
#include "menu.h"
#include "double_click.h"
#include "own/input/device_owner/state.h"
#include "own/input/input.h"
#include <chrono>

namespace x32 { void glog(const char* format, ...); bool rep_on(const char* module, u32 va); Fn wrap_fn(u32 va, Fn f); }

namespace menu::support_double_click {
namespace {
constexpr s32 kLaunchAction = 255;                                        // Inputs.lua IC_SM_ATTACK
constexpr u32 kLeftButton = 0, kDoubleClickSeconds = 14;                  // the slot of the mouse that tells the player's double click time (A9A380)
constexpr int kMostLines = 40;                                            // of the log

struct UnitNode { u32 next, previous, unit; };
struct Screen {                                                           // names as in src/game/ui/gui/support_rings/rings.h
    GAP(0, 5C);
    s32 mode;                                                             // 0 hangar, 1 base, 2 catalogue
    GAP(60, 1F4);
    s32 entryCount;
    GAP(1F8, 2A0);
    u32 hangarClass;
    GAP(2A4, 304);
    Ref<UnitNode> entry;                                                  // the base under the cursor
    GAP(308, 324);
    s32 place;
    GAP(328, 334);
    s32 loadout;
    GAP(338, 34C);
    s32 siteCount;
    GAP(350, 354);
    Ref<UnitNode> site;
    GAP(358, 3A4);
    u32 catalogClass;
};
AT_OFFSET(Screen, mode, 0x5C); AT_OFFSET(Screen, entryCount, 0x1F4); AT_OFFSET(Screen, hangarClass, 0x2A0); AT_OFFSET(Screen, entry, 0x304);
AT_OFFSET(Screen, place, 0x324); AT_OFFSET(Screen, loadout, 0x334); AT_OFFSET(Screen, siteCount, 0x34C); AT_OFFSET(Screen, site, 0x354); AT_OFFSET(Screen, catalogClass, 0x3A4);

struct Choice {
    s32 mode, place, loadout;
    u32 hangarClass, catalogClass, entry, site;
    bool operator==(const Choice&) const = default;
};
// the unit, not its node: the game builds the lists again while the screen is open
Choice choiceOf(const Screen* s) {
    return {s->mode, s->place, s->loadout, s->hangarClass, s->catalogClass, s->entryCount > 0 && s->entry ? s->entry->unit : 0, s->siteCount > 0 && s->site ? s->site->unit : 0};
}
double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

bool isBoundToLeft(const input::Action& action) {
    for (const input::Binding& b : action.bindings) if (b.deviceClass == input::kMouse && b.control == kLeftButton) return true;
    return false;
}
double_click::Presses<Choice> presses;
const ::game::mission_end::Registered kPressEnd("support clicks", nullptr, +[] { presses = {}; });
// the listener of the launch action, when this update has to see a tap of it
input::Listener* tapWanted(const Screen* screen) {
    const void* mouse = call<const void*>(exe::fn::menu::device, owners::inputDevices<hot::Ref<void>>().get(), {input::kMouse, 0});
    auto* manager = owners::inputManager<hot::Ref<input::InputManager>>().get();
    if (!mouse || !manager || manager->actions.count <= kLaunchAction) return nullptr;
    const double at = now(), since = at - presses.firstAt;
    if (!presses.step(input::historyOf(mouse).pressed(kLeftButton), at, callVirtualFloat(mouse, kDoubleClickSeconds), choiceOf(screen))) return nullptr;
    const input::Action& action = manager->actions[kLaunchAction];
    input::Listener* listener = action.listener.get();
    if (!action.isActive || !listener || listener->releasedQuickly || isBoundToLeft(action)) return nullptr;
    static int lines = 0;
    if (lines < kMostLines && ++lines) x32::glog("double click: Support Manager, choice taken (state %d, slot %d) after %.0f ms", screen->mode, screen->place, since * 1000);
    return listener;
}

x32::Fn g_next = nullptr;
void around(x32::Cpu& c) {
    const auto* screen = reinterpret_cast<const Screen*>(static_cast<std::uintptr_t>(c.ecx));
    input::Listener* listener = nullptr;
    if (screen) {
        const x32::Cpu keep = c;
        listener = tapWanted(screen);
        c = keep;
    }
    if (listener) listener->releasedQuickly = true;
    g_next(c);
    if (listener) listener->releasedQuickly = false;                      // it was: another update in this tick takes nothing again
}
}  // namespace
}  // namespace menu::support_double_click

namespace x32 {
void support_double_click_install() {
    using namespace menu::support_double_click;
    using ::game::exe::fn::hud::BSP_HudSupportManagerScreen_Update;
    if (!rep_on("support_double_click", BSP_HudSupportManagerScreen_Update)) return;
    const Fn f = wrap_fn(BSP_HudSupportManagerScreen_Update, &around);
    if (f && f != &around) { g_next = f; glog("double click: Support Manager update wrapped (left double click = Enter)"); return; }
    if (f) wrap_fn(BSP_HudSupportManagerScreen_Update, f);
    glog("double click: no HudSupportManagerScreen_Update to wrap");
}
}  // namespace x32
