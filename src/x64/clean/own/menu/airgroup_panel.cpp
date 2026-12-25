// airgroup_panel.cpp - the air group panel of the Support Manager (MOD docs/proposals/airgroup_presets_1222.md). Module "airgroup_panel",
// with [airgroup] on=1. Goes round 675C40 HudSupportManagerScreen_Update and, while the chosen entry is a carrier of the player, writes the
// texts that the mod's layout adds to gui_support_full.lua (tools/airgroup/layout_stage.py): airgroup_Text (the carrier and its preset),
// airgroup_1_Text .. airgroup_11_Text (the keys, one squadron slot each: class, planes, loadout by name, ready / rearm m:ss / queued / airborne, then
// the hangar, the deck crew and the target, then the last message) on airgroup_back_Icon. The lines come from planes/airgroup.cpp.
// Keys while that screen shows a carrier of the player: F5/F6/F7 preset 1/2/3, Shift+F5/F6/F7 save the carrier as that preset of its class,
// F8 launch all. A layout without the widgets: nothing shows, the keys still work. The keys are input actions of the game (Inputs.lua rows
// IC_AG_*, IG_INGAMEALWAYS like the Support Manager's own; tools/keys/keys_patch.py writes them and makes preset 1..3 / launch all rows of the
// Controls menu, rebindable): the 64-bit exe has no GetAsyncKeyState import, so the raw key path of the first version did nothing (23.12).
#include "menu.h"
#include "../planes/airgroup.h"
#include <string>

namespace x32 { void glog(const char* format, ...); }
namespace ultra { int IniInt(const char*, const char*, int); }
namespace game::planes { int airgroupPanel(u32 unit, std::string* lines, int most, bool* message); void airgroupKey(u32 unit, int action); }

namespace menu::airgroup_panel {
namespace {
constexpr int kLines = 12;                                                   // as LINES of layout_stage.py; an older layout has 10 and drops the last two
constexpr const char* kLineWidgets[kLines] = {"airgroup_Text", "airgroup_1_Text", "airgroup_2_Text", "airgroup_3_Text", "airgroup_4_Text",
                                              "airgroup_5_Text", "airgroup_6_Text", "airgroup_7_Text", "airgroup_8_Text", "airgroup_9_Text",
                                              "airgroup_10_Text", "airgroup_11_Text"};
constexpr u32 kPage = 120, kEntryCursorNode = 772;                          // 65DAA0: the page of GUI_support_full (+78h); +300h iterator {list, node}
bool on() { static const bool v = ultra::IniInt("airgroup", "on", 0) != 0; return v; }

Widget* child(u32 page, const char* name) {
    if (!page) return nullptr;
    const OwnedString text(name);
    return call<Widget*>(exe::fn::widget::findChild, page, {&text, 1});
}
void write(Widget* w, const std::string& line, const Colour& c = Colour{1.0f, 1.0f, 1.0f, 1.0f}) {
    if (!w) return;
    const OwnedString text(line);
    call(exe::fn::widget::setTextSource, w, {&text, 1});
    setColour(w, c);
    show(w, true);
}
// one line, whatever the language: the layout's text boxes are one line high ("Multiline" false), so the game measures the line (widestLine,
// text_lines.cpp writeOneLine) and a line wider than its box is drawn smaller
constexpr u32 kWidestLine = 276;                                            // hex 0x114, WrittenText::widestLine
constexpr float kScreenWidth = 960.0f;                                      // as text_lines.cpp
float fits(const Widget* w) { return w ? airgroup::textScale(field<float>(w, kWidestLine), w->size.x * kScreenWidth) : 1.0f; }
void scaleTo(Widget* w, float scale) { if (w && w->scale.x != scale) setScale(w, {scale, scale}); }
// fix2010 (23.12): the cursor is a std::list iterator {list, node} (MSVC 2008: list = {allocator, head, size}). At end() (an empty list, or the
// cursor past the last entry) the node is the list's head, the sentinel, whose value word is garbage: carrierBase() then made a virtual call
// through a garbage table (crash, review_b2010 item 1). Now: no list, no node or the head -> no unit; and the unit must have a table in the
// exe's .rdata (0xCE2000 .. 0xE07B24) before anybody calls through it.
constexpr u32 kEntryList = 768;                                             // +300h
bool plausible(u32 a) { return a >= 0x10000u && a < 0xFFFF0000u && (a & 3u) == 0; }
u32 chosenUnit(u32 screen) {
    const u32 list = global<u32>(screen + kEntryList), node = global<u32>(screen + kEntryCursorNode);
    if (!plausible(list) || !plausible(node) || node == global<u32>(list + 4)) return 0;
    const u32 unit = global<u32>(node + 8);                                  // node: next, previous, value
    if (!plausible(unit)) return 0;
    const u32 table = global<u32>(unit);
    return table >= exe::var::image::rdataFirst && table < exe::var::image::rdataEnd && (table & 3u) == 0 ? unit : 0;
}

// keys: input actions, an edge of the action (input::wasPressed 4C43C0); the numbers are those keys_patch.py gives the rows (AG_ACTIONS there,
// checked by keys_check: a number here that is not the row's fails the build step "keys")
constexpr u32 kPresetAction[3] = {104, 105, 106};    // keys_patch.py IC_AG_PRESET_1..3 (F5 / F6 / F7)
constexpr u32 kSaveAction[3] = {107, 108, 109};      // keys_patch.py IC_AG_SAVE_1..3 (Shift + F5 / F6 / F7)
constexpr u32 kLaunchAllAction = 110;                // keys_patch.py IC_AG_LAUNCH_ALL (F8)
bool pressed(u32 action) { return (call<u32>(exe::fn::input::actionPressed, 0, {action}) & 0xFF) != 0; }
u32 g_fired = 0;                                                             // the action that acted in this frame (a second update in one frame: no second act)
void act(u32 unit, u32 action, int what) {
    if (action == g_fired) return;
    g_fired = action;
    game::planes::airgroupKey(unit, what);
}
void keys(u32 unit) {
    for (int k = 0; k < 3; ++k)
        if (pressed(kSaveAction[k])) return act(unit, kSaveAction[k], 11 + k);                  // Shift + F5 is also F5: the save wins
    for (int k = 0; k < 3; ++k)
        if (pressed(kPresetAction[k])) return act(unit, kPresetAction[k], 1 + k);
    if (pressed(kLaunchAllAction)) return act(unit, kLaunchAllAction, 20);
    g_fired = 0;
}

void panel(u32 screen) {
    const u32 page = global<u32>(screen + kPage);
    const u32 unit = chosenUnit(screen);
    std::string lines[kLines];                                               // player_text.h: format and values, put together by the text lookup
    bool said = false;                                                       // the last line is a message
    const int n = unit ? game::planes::airgroupPanel(unit, lines, kLines, &said) : 0;
    if (n > 0) keys(unit);
    Widget* line[kLines] = {};
    for (int i = 0; i < kLines; ++i) {
        Widget* w = line[i] = child(page, kLineWidgets[i]);
        if (!w) continue;
        const bool message = said && i == n - 1;
        write(w, lines[i], i == 0 ? Colour{1.0f, 0.85f, 0.4f, 1.0f} : message ? Colour{0.55f, 1.0f, 0.55f, 1.0f} : Colour{1.0f, 1.0f, 1.0f, 1.0f});
    }
    if (n > 0) {
        const int state = said ? n - 1 : n;                                  // the lines of the state share one size; the title and the message have their own
        float smallest = 1.0f;
        for (int i = 1; i < state; ++i) smallest = std::min(smallest, fits(line[i]));
        for (int i = 0; i < n; ++i) scaleTo(line[i], i == 0 || i >= state ? fits(line[i]) : smallest);
    }
    if (Widget* back = child(page, "airgroup_back_Icon")) {
        setColour(back, Colour{1.0f, 1.0f, 1.0f, n > 0 ? 0.5f : 0.0f});
        const float pitch = line[0] && line[1] ? line[1]->position.y - line[0]->position.y : 0.0f;
        const Vec2 size{back->size.x, pitch * (static_cast<float>(said ? n : n + 1) + 0.4f)};            // as high as its lines and one for the message
        if (n > 0 && pitch > 0.0f && back->size.y != size.y) callVirtual(back, 22, {&size});
    }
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
    if (!rep_on("airgroup_panel", ::game::exe::fn::hud::BSP_HudSupportManagerScreen_Update)) return;
    const Fn f = wrap_fn(::game::exe::fn::hud::BSP_HudSupportManagerScreen_Update, &around);
    if (f && f != &around) { g_next = f; glog("airgroup_panel: Support Manager update wrapped (F5-F7 preset, Shift = save, F8 launch all)"); return; }
    if (f) wrap_fn(::game::exe::fn::hud::BSP_HudSupportManagerScreen_Update, f);
    glog("airgroup_panel: no HudSupportManagerScreen_Update to wrap");
}
}  // namespace x32
