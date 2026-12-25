// loadout_line.cpp - what is in the weapon set under the cursor, in one line: "2 x AIM-9 (planes), 2 x AGM-109 Tomahawk (ships, ground)". Module "loadout_line".
// Goes round the two screens that show a plane's set, both on the page of the Support Manager (gui_support_full.lua, the widgets loadout_Text and
// loadout_back_Icon that tools/loadout/layout_line.py adds):
//   675C40 HudSupportManagerScreen_Update   a set is chosen for a plane of a carrier, an airfield or the catalogue of the sites (single player, skirmish, multiplayer)
//   61BEA0 HudPowerupManagerScreen_Update   the fixed set of the squadron a power-up brings
// The words come from planes/loadout_text.h out of the set the game has loaded, never from a list of planes. A plane whose set is "none" says so; a
// kamikaze, a ship and an empty place show no line. A layout without the widgets: nothing shows, the log says it once.
#include "menu.h"
#include "../planes/loadout_text.h"
#include "../shared/owners.h"
#include <string>
#include <vector>

namespace x32 { void glog(const char* format, ...); bool rep_on(const char* module, u32 va); Fn wrap_fn(u32 va, Fn f); }

namespace menu::loadout_line {
namespace {
namespace missile = ::weapons::missile;
using planes_loadout::Weapon;

bool plausible(u32 a) { return a >= 0x10000u && a < 0xFFFF0000u && (a & 3u) == 0; }
u32 pointerAt(u32 address) { const u32 a = global<u32>(address); return plausible(a) ? a : 0; }
u32 objectAt(u32 address) {                                                 // an object of the game: its table lies in the exe's .rdata (see airgroup_panel.cpp)
    const u32 a = pointerAt(address), table = a ? global<u32>(a) : 0;
    return table >= exe::var::image::rdataFirst && table < exe::var::image::rdataEnd && (table & 3u) == 0 ? a : 0;
}

// ---- the screens
namespace support {                                                         // HudSupportManagerScreen; names as in src/game/ui/gui/support_rings/rings.h
constexpr u32 kMode = 92, kPage = 120, kEntryCount = 500, kHangarClass = 672, kEntryList = 768, kEntryNode = 772, kLoadout = 820, kCatalogClass = 932;
constexpr s32 kChoosingClass = 2;
}
namespace powerup {                                                         // HudPowerupManagerScreen
constexpr u32 kActiveRow = 32, kFirstIndex = 260, kFirstItems = 328, kSecondItems = 392, kSecondIndex = 500;   // items: {first, last} of pointers
constexpr u32 kKind = 8, kOfRace = 12, kRaceSize = 56, kLoadout = 28, kClass = 32;
constexpr s32 kSquadron = 1;
constexpr u32 kPlayerIndex = 6380, kPlayers = 6348, kRace = 40;           // of theGame, of a player
}
constexpr u32 kViewSupportManager = 188;                                   // of exe::var::view
constexpr u32 kPlaneKind = 15, kKamikazeKind = 23, kCarrierKind = 9, kAirfieldKind = 69;
constexpr int kClassIsKind = 6, kUnitIsKind = 23;                           // virtual slots
bool is(u32 object, int slot, u32 kind) { return (callVirtual<u32>(reinterpret_cast<const void*>(static_cast<uintptr_t>(object)), slot, {kind}) & 0xFF) != 0; }

struct Choice {
    u32 planeClass = 0;                                                     // 0 = no line
    s32 set = 0;                                                            // from 1; 0 = none
    bool operator==(const Choice&) const = default;
};
Choice choiceOfClass(u32 address, s32 set) {
    const u32 cls = objectAt(address);
    if (!cls || !is(cls, kClassIsKind, kPlaneKind) || is(cls, kClassIsKind, kKamikazeKind)) return {};
    return {cls, set};
}
Choice choiceOfSupport(u32 screen) {
    if (global<s32>(screen + support::kMode) != support::kChoosingClass) return {};
    bool hangar = false;                                                    // the planes of a carrier or an airfield, else the catalogue (as 675C40 asks)
    if (global<u32>(screen + support::kEntryCount) != 0) {
        const u32 list = pointerAt(screen + support::kEntryList), node = pointerAt(screen + support::kEntryNode);
        const u32 unit = list && node && node != global<u32>(list + 4) ? objectAt(node + 8) : 0;
        hangar = unit && (is(unit, kUnitIsKind, kCarrierKind) || is(unit, kUnitIsKind, kAirfieldKind));
    }
    return choiceOfClass(screen + (hangar ? support::kHangarClass : support::kCatalogClass), global<s32>(screen + support::kLoadout));
}
Choice choiceOfPowerup(u32 screen) {
    const bool second = global<s32>(screen + powerup::kActiveRow) != 0;
    const u32 items = screen + (second ? powerup::kSecondItems : powerup::kFirstItems), index = global<u32>(screen + (second ? powerup::kSecondIndex : powerup::kFirstIndex));
    const u32 first = pointerAt(items), last = pointerAt(items + 4);
    if (!first || last < first || index >= (last - first) / 4) return {};
    const u32 item = pointerAt(first + index * 4), what = item ? pointerAt(item + 4) : 0;
    if (!what || global<s32>(what + powerup::kKind) != powerup::kSquadron) return {};
    const u32 theGame = pointerAt(owners::gamePlace());
    const u32 player = theGame ? pointerAt(theGame + global<u32>(theGame + powerup::kPlayerIndex) * 4 + powerup::kPlayers) : 0;
    if (!player) return {};
    const u32 ofRace = what + powerup::kOfRace + global<u32>(player + powerup::kRace) * powerup::kRaceSize;
    return choiceOfClass(ofRace + powerup::kClass, global<s32>(ofRace + powerup::kLoadout));
}

// ---- the set as the game has it: record {count, first node}; node {previous, next, item}; item {place, platform number, rounds, reload time}
std::vector<Weapon> weaponsOf(const Choice& c) {
    std::vector<Weapon> out;
    const u32 record = c.set > 0 ? call<u32>(exe::fn::rack::loadoutOf, c.planeClass, {c.set}) : 0;
    for (u32 node = record ? pointerAt(record + 4) : 0; node && out.size() < 64; node = pointerAt(node + 4)) {
        const u32 item = pointerAt(node + 8), platform = item ? callRegisters<u32>(exe::fn::gun::loadedClass, global<u32>(item + 4), 0) : 0;
        const u32 ammunition = platform ? pointerAt(platform + 116) : 0, shot = ammunition ? pointerAt(ammunition + 52) : 0;
        if (!shot) continue;
        Weapon w;
        w.shotKind = global<s32>(shot + 8);
        const int64_t vehicleAt = missile::vehicleFieldOf(w.shotKind);
        const u32 vehicle = vehicleAt < 0 ? 0 : pointerAt(shot + static_cast<u32>(vehicleAt));
        w.vehicle = vehicle ? global<s32>(vehicle + missile::kVehicleIdAt) : 0;
        if (const u32 name = global<u32>(shot + 20); name >= 65536u) w.shotName = reinterpret_cast<const char*>(static_cast<uintptr_t>(name));
        w.rounds = global<s32>(item + 8);
        out.push_back(std::move(w));
    }
    return out;
}

// ---- the line
constexpr u32 kWidestLine = 276;                                            // hex 0x114, WrittenText::widestLine: measured when the text is set
constexpr float kScreenWidth = 960.0f;                                      // as text_lines.cpp
constexpr float kGroundMargin = 0.012f;                                     // the ground begins 0.006 before the text (layout_line.py)
constexpr int kSetSize = 22;                                                // virtual slot of a widget
Widget* child(u32 page, const char* name) {
    const OwnedString text(name);
    return call<Widget*>(exe::fn::widget::findChild, page, {&text, 1});
}
void write(Widget* w, const std::string& line) {
    const OwnedString text(line);
    call(exe::fn::widget::setTextSource, w, {&text, 1});
}
struct Shown { Choice choice; std::string line; } g_shown;
std::string g_shorter[planes_loadout::kMostParts];                          // the same set with one weapon less each: used when the whole line does not fit

void lineFor(const Choice& c) {
    if (c == g_shown.choice) return;
    const std::vector<Weapon> set = c.planeClass ? weaponsOf(c) : std::vector<Weapon>{};
    const int parts = std::min(static_cast<int>(planes_loadout::partsOf(set).size()), planes_loadout::kMostParts);
    g_shown = {c, !c.planeClass ? "" : parts == 0 ? planes_loadout::noSetLine() : planes_loadout::lineOf(set)};
    for (int i = 0; i < planes_loadout::kMostParts; ++i) g_shorter[i] = i + 1 < parts ? planes_loadout::lineOf(set, parts - 1 - i) : "";
    if (c.planeClass) x32::glog("loadout_line: class %d set %d: %s", global<s32>(c.planeClass + missile::kVehicleIdAt), c.set, ::text::inEnglish(g_shown.line).c_str());
}
void show(u32 page, const Choice& c) {
    if (!page) return;
    Widget *line = child(page, "loadout_Text"), *back = child(page, "loadout_back_Icon");
    if (!line) {
        static bool said = false;
        if (!said && c.planeClass) said = true, x32::glog("loadout_line: no widget loadout_Text in gui_support_full.lua, the line does not show");
        return;
    }
    lineFor(c);
    write(line, g_shown.line);
    const float room = line->size.x * kScreenWidth;
    float width = 0;
    for (int i = 0;; ++i) {
        const bool canDrop = i < planes_loadout::kMostParts && !g_shorter[i].empty();
        const planes_loadout::Fit fit = planes_loadout::fitOf(field<float>(line, kWidestLine), room, canDrop ? 2 : 1);
        if (fit.oneLess) { write(line, g_shorter[i]); continue; }
        if (line->scale.x != fit.scale) setScale(line, {fit.scale, fit.scale});
        width = field<float>(line, kWidestLine) * fit.scale / kScreenWidth;
        break;
    }
    menu::show(line, true);
    if (!back) return;
    setColour(back, Colour{1.0f, 1.0f, 1.0f, g_shown.line.empty() ? 0.0f : 0.5f});
    const Vec2 ground{width + kGroundMargin, back->size.y};                  // as wide as the text on it
    if (back->size.x != ground.x) callVirtual(back, kSetSize, {&ground});
}

x32::Fn g_support = nullptr, g_powerup = nullptr;
template <class After> void after(x32::Cpu& c, x32::Fn next, After&& then) {
    const u32 screen = c.ecx;
    next(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    if (screen) then(screen);
    c.eax = eax; c.ecx = ecx; c.edx = edx;
}
void aroundSupport(x32::Cpu& c) {
    after(c, g_support, [](u32 screen) { show(objectAt(screen + support::kPage), choiceOfSupport(screen)); });
}
void aroundPowerup(x32::Cpu& c) {
    after(c, g_powerup, [](u32 screen) {
        const u32 view = pointerAt(owners::viewPlace()), manager = view ? pointerAt(view + kViewSupportManager) : 0;
        if (manager) show(objectAt(manager + support::kPage), choiceOfPowerup(screen));
    });
}
}  // namespace
}  // namespace menu::loadout_line

namespace x32 {
void loadout_line_install() {
    using namespace menu::loadout_line;
    const struct { u32 va; Fn around; Fn* next; const char* name; } hooks[] = {{::game::exe::fn::hud::BSP_HudSupportManagerScreen_Update, &aroundSupport, &g_support, "Support Manager"},
                                                                               {::game::exe::fn::menu::HudPowerupManagerScreen_Update, &aroundPowerup, &g_powerup, "Power-up Manager"}};
    for (const auto& hook : hooks) {
        const Fn f = rep_on("loadout_line", hook.va) ? wrap_fn(hook.va, hook.around) : nullptr;
        const bool done = f && f != hook.around;
        if (done) *hook.next = f;
        else if (f) wrap_fn(hook.va, f);                                     // our own wrap came back: put it back as it was
        glog("loadout_line: %s update %s", hook.name, done ? "wrapped" : "not wrapped");
    }
}
}  // namespace x32
