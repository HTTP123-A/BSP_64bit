// airgroup_panel.cpp - the air group panel of the Support Manager (MOD docs/proposals/airgroup_presets_1222.md). Module "airgroup_panel",
// with [airgroup] on=1. Goes round 675C40 HudSupportManagerScreen_Update and, while the chosen entry is a carrier of the player, writes the
// texts that the mod's layout adds to gui_support_full.lua (tools/airgroup/layout_stage.py): airgroup_Text (the carrier and its preset),
// airgroup_1_Text .. airgroup_9_Text (one squadron slot each: class, planes, loadout by name, ready / rearm m:ss / queued / airborne, then
// the hangar, the deck crew and the target, then the last message) on airgroup_back_Icon. The lines come from planes/airgroup.cpp.
// Keys while that screen shows a carrier of the player (and the game has the focus): F5/F6/F7 preset 1/2/3, Shift+F5/F6/F7 save the
// carrier as that preset of its class, F8 launch all. A layout without the widgets: nothing shows, the keys still work.
#include "menu.h"
#define NOMINMAX
#include <windows.h>

namespace x32 { void glog(const char* format, ...); }
namespace ultra { int IniInt(const char*, const char*, int); }
namespace game::planes { int airgroupPanel(u32 unit, char (*lines)[96], int most); void airgroupKey(u32 unit, int action); }

namespace menu::airgroup_panel {
namespace {
constexpr int kLines = 10;
constexpr const char* kLineWidgets[kLines] = {"airgroup_Text", "airgroup_1_Text", "airgroup_2_Text", "airgroup_3_Text", "airgroup_4_Text",
                                              "airgroup_5_Text", "airgroup_6_Text", "airgroup_7_Text", "airgroup_8_Text", "airgroup_9_Text"};
constexpr u32 kPage = 0x78, kEntryCursorNode = 0x304;                       // 65DAA0: the page of GUI_support_full; +300h iterator {list, node}
bool on() { static const bool v = ultra::IniInt("airgroup", "on", 0) != 0; return v; }

Widget* child(u32 page, const char* name) {
    if (!page) return nullptr;
    const OwnedString text(name);
    return call<Widget*>(exe::fn::widget::findChild, page, {&text, 1});
}
void write(Widget* w, const char* line, const Colour& c = Colour{1.0f, 1.0f, 1.0f, 1.0f}) {
    if (!w) return;
    const OwnedString text(line);
    call(exe::fn::widget::setTextSource, w, {&text, 1});
    setColour(w, c);
    show(w, true);
}
u32 chosenUnit(u32 screen) {
    const u32 node = global<u32>(screen + kEntryCursorNode);
    return node ? global<u32>(node + 8) : 0;                                 // node: next, previous, value
}

// keys: an edge of the key, only while the game window has the focus
bool down(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }
bool g_was[4] = {};
bool ours() {
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}
void keys(u32 unit) {
    const bool focus = ours(), shift = down(VK_SHIFT);
    for (int k = 0; k < 4; ++k) {
        const bool now = focus && down(VK_F5 + k);
        if (now && !g_was[k]) game::planes::airgroupKey(unit, k == 3 ? 20 : (shift ? 11 + k : 1 + k));
        g_was[k] = now;
    }
}

void panel(u32 screen) {
    const u32 page = global<u32>(screen + kPage);
    const u32 unit = chosenUnit(screen);
    char lines[kLines][96] = {};
    const int n = unit ? game::planes::airgroupPanel(unit, lines, kLines) : 0;
    if (n > 0) keys(unit);
    for (int i = 0; i < kLines; ++i) {
        Widget* w = child(page, kLineWidgets[i]);
        if (!w) continue;
        const bool message = i == n - 1 && n > 2 && std::strncmp(lines[i], "Hangar", 6) != 0;
        write(w, i < n ? lines[i] : "", i == 0 ? Colour{1.0f, 0.85f, 0.4f, 1.0f} : message ? Colour{0.55f, 1.0f, 0.55f, 1.0f} : Colour{1.0f, 1.0f, 1.0f, 1.0f});
    }
    if (Widget* back = child(page, "airgroup_back_Icon")) setColour(back, Colour{1.0f, 1.0f, 1.0f, n > 0 ? 0.85f : 0.0f});
}

x32::Fn g_next = nullptr;
void around(x32::Cpu& c) {
    const u32 screen = c.ecx;
    g_next(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    if (screen) panel(screen);
    c.eax = eax; c.ecx = ecx; c.edx = edx;
}
}  // namespace
}  // namespace menu::airgroup_panel

namespace x32 {
bool rep_on(const char* module, u32 va);
Fn wrap_fn(u32 va, Fn f);
void airgroup_panel_install() {
    using namespace menu::airgroup_panel;
    if (!on()) { glog("airgroup_panel: off ([airgroup] on=0)"); return; }
    const u32 va = ::game::exe::fn::hud::BSP_HudSupportManagerScreen_Update;
    if (!rep_on("airgroup_panel", va)) return;
    const Fn f = wrap_fn(va, &around);
    if (f && f != &around) { g_next = f; glog("airgroup_panel: Support Manager update wrapped (F5-F7 preset, Shift = save, F8 launch all)"); return; }
    if (f) wrap_fn(va, f);
    glog("airgroup_panel: no HudSupportManagerScreen_Update to wrap");
}
}  // namespace x32
