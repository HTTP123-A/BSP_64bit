// hud_readouts.cpp - the per-vehicle HUD readouts (MOD docs/proposals/HUD_PER_VEHICLE_1222.md, first step 22.12). Module "hud_readouts"
// (clean\modules.json), switch [hud] readouts=1 in bsp_ultra.ini. Goes ROUND three updates of the game's HUD (put on by hud_readouts_install
// like aam_lock.cpp) and, after the game has drawn its own parts, writes the widgets that the mod's layouts add (MOD wave_2012 hud_stage):
//   submarine (650450 HudSubmarineScreen_Update, gui_sub.lua):
//     sub_depth_Text      "18 m > 40" (depth of the hull, the depth wanted), orange below the damage depth (settings +4B0h), red 15 m deeper
//     sub_depth_mark_Icon, sub_depth_tick_periscope/test/crush_Icon   marks on the depth dial (hud_stage art, game_hud_vehicle.ats): damage
//                         depth red, periscope level green, deepest lever level amber, KillDepth dark red; see-through where the dial does not reach
//     sub_air_Icon        frame 1 = battery face with [realism] sub_battery, else frame 0 (the game's O2 face); sub_battery_glyph_Icon with it
//     sub_battery_Text    "BATT 62% 14:30" ("AIR .." without sub_battery): the game's air store and the time to the must-surface limit at the
//                         rate of the last seconds; "+3:10" while it fills. sub_o2_glyph_Icon shows with the O2 bar
//     sub_o2_Icon / sub_o2_arrow_Icon / sub_o2_Text   the second bar: the crew's O2 (ships/sub_oxygen.h, [sub_o2]); hidden without it
//   plane (609BD0 HudPlaneScreen_UpdateInstruments, gui_plane.lua):
//     plane_speed_unit_Text "km/h" or "mph" (the game's unit switch), plane_alt_unit_Text "m" beside the ALTHUD digits,
//     plane_climb_Text "+12 m/s" (smoothed over 1 s, on the scale of the altitude), plane_stall_Text "STALL" amber near the stall speed, red below 1.2 x
//   23.12 plates (owner: the numbers in a frame by the dial, not loose beside it): each group sits on the game's counter frame
//     (gui/elements/counter_end + counter_mid, as gui_counters.lua) attached to its instrument: sub_depth_plate left of the depth arc,
//     sub_store_plate left of the two air gauges (glyph + "62% 14:30"), plane_alt_plate left of the plane dial (ALTHUD digits + m, climb),
//     plane_speed_plate under the speed window (km/h, or STALL), ship_info_plate above the dial (shell kind + range); plate() shows them.
//     Layout: hud_stage make.py; offline check tools/hud/hud_layout_check.py (inside the plate at 4:3 / 16:10 / 16:9 / 21:9)
//   ship (64DD30 HudShipScreen45_Update, gui_ship.lua; its page is found when 64C0F0 loads the layout):
//     ship_speed_unit_Text "kn" (the digits are m/s x 1.944), ship_range_Text "8.4 km" = the player's mark (own/menu/hud_aim.h, sight.cpp);
//     "/\ 45 s" amber = his guns throw over the slope, seconds of flight; the distance in red = no way over it ([scale_fire] high_arc)
//   the altitude gauge (25.12, always on): needles and digits (ALTHUD, plane_alt_num1..4_Icon) on the scale of the distances (shown_altitude.h: 1300 m in
//     the machine read 2600), the big needle full at the ceiling of the plane's class
// A widget the layout does not have is left out; without the switch nothing is written and the added widgets stay empty or see-through.
#include "menu.h"
#include "hud_readouts.h"
#include "own/shared/mission_end.h"
#include "hud_aim.h"
#include "../shared/exe_fields.h"
#include "../planes/ceilings.h"
#include "shown_altitude.h"
#include "own/weapons/shell_visuals.h"
namespace weapon_groups { int loadedShellKind(uint32_t unit); }
#include "own/weapons/aa/ciws_state.h"
#include "own/shared/player_text.h"
#include "own/ships/sub_oxygen.h"
#include <cstddef>
#include <cstring>
#include <string>

namespace x32 { void glog(const char* format, ...); }
namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace menu::readouts {
namespace {
using namespace hud_readouts;
struct Settings { bool on = false, nautical = false, battery = false; float shownMetresPerKm = 1000.0f; };
const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        v.on = ultra::IniInt("hud", "readouts", 0) != 0;
        v.nautical = ultra::IniInt("hud", "nautical", 0) != 0;
        v.battery = ultra::IniInt("realism", "sub_battery", 0) != 0;                      // the game's air store is the battery (own/ships/sub_realism.h)
        v.shownMetresPerKm = ultra::IniFloat("scale_fire", "shown_metres_per_km", 1000.0f);   // L1: the HUD markers and the map use the same
        if (!(v.shownMetresPerKm > 1.0f)) v.shownMetresPerKm = 1000.0f;
        return v;
    }();
    return s;
}
float now() { return global<float>(exe::var::gameTime); }
Colour colourOf(const Colour4& c) { return Colour{c.r, c.g, c.b, c.a}; }

// ---- widgets of a page, by name (found every frame: a new mission makes a new page, a kept pointer could outlive it)
Widget* child(u32 page, const char* name) {
    if (!page) return nullptr;
    const OwnedString text(name);
    return call<Widget*>(exe::fn::widget::findChild, page, {&text, 1});
}
void write(Widget* w, const char* line, const Colour4& c = kWhite) {
    if (!w) return;
    const OwnedString text(line);
    call(exe::fn::widget::setTextSource, w, {&text, 1});
    setColour(w, colourOf(readoutColour(c)));                              // white = the game's warm white of its HUD texts
    show(w, true);
}
// a line in two columns (23.12b): the part before `sep` into NAME_Text, the rest into NAME_B_Text ("18 m" | "> 40", "62%" | "14:30");
// a layout without the B widget gets the whole line
void writeSplit(u32 page, const char* name, const char* line, const char* sep, const Colour4& c) {
    char nameB[64];
    std::snprintf(nameB, sizeof nameB, "%.*s_B_Text", static_cast<int>(std::strlen(name) - 5), name);
    Widget* b = child(page, nameB);
    if (!b) { write(child(page, name), line, c); return; }
    Split part = splitLine(line, sep);
    write(child(page, name), part.a, c);
    write(b, part.b, c);
}
void clear(Widget* w) { if (w) write(w, ""); }
void turn(Widget* w, float angle) { if (w) callVirtual(w, 17, {angle}); }
void seeThrough(Widget* w, bool hidden, const Colour4& c = kWhite) { if (w) setColour(w, colourOf(hidden ? Colour4{c.r, c.g, c.b, 0.0f} : c)); }
// a plate of the layout (hud_stage make.py plate(): NAME_L_Icon / NAME_M_Icon / NAME_R_Icon = the game's counter frame, see-through until shown)
void plate(u32 page, const char* name, bool shown) {
    for (const char* part : {"_L_Icon", "_M_Icon", "_R_Icon"}) {
        char full[64];
        std::snprintf(full, sizeof full, "%s%s", name, part);
        seeThrough(child(page, full), !shown);
    }
}

int g_logged = 0;
void logOnce(const char* what) { if (g_logged < 20) { ++g_logged; x32::glog("hud_readouts: %s", what); } }

// ---- the submarine. Its fields (ships/ship_types.h Submarine): +100h height of the hull, +1200h four level heights,
// +1268h level wanted, +127Ch air (1 = full), +1280h unlimited; settings (0x424C40): +4B0h damage depth, +4B8h warn, +4BCh need
constexpr u32 kHeight = offsetof(exe_fields::Entity, world.place.y), kLevels = offsetof(exe_fields::Ship, depths), kLevelWanted = offsetof(exe_fields::Ship, depthWanted),
              kAir = offsetof(exe_fields::Ship, air), kUnlimited = offsetof(exe_fields::Ship, airIsUnlimited), kSubmarineKind = 8;
constexpr u32 kClassAt = offsetof(exe_fields::Unit, unitClass), kRunOutAt = offsetof(exe_fields::ShipClass, airRunOutTime), kReloadAt = offsetof(exe_fields::ShipClass, airReloadTime);
struct SubmarineRules {                                                    // the game's settings (0x424C40, GameSettings_LoadFromLuaGlobals): the submarine part
    u8 unknown000[0x3F4];
    float killHeight;                                                      // +3F4h KillDepth
    u8 unknown3F8[0xB8];
    float damageDepth;                                                     // +4B0h
    u8 unknown4B4[0x4];
    float warn, need;                                                      // +4B8h, +4BCh
};
static_assert(offsetof(SubmarineRules, killHeight) == 0x3F4 && offsetof(SubmarineRules, damageDepth) == 0x4B0 && offsetof(SubmarineRules, need) == 0x4BC);
struct SubWatch { u32 unit = 0; Rate air; };
SubWatch g_sub;

void submarine(u32 screen) {
    const u32 page = field<u32>(reinterpret_cast<void*>(static_cast<uintptr_t>(screen)), 8);   // 650B90 guiWidget_8: the page of GUI_sub
    const u32 unit = owners::playerObject<u32>();
    void* viewed = reinterpret_cast<void*>(static_cast<uintptr_t>(unit));
    if (!page || !unit || !callVirtual<bool>(viewed, 23, {kSubmarineKind})) return;
    const SubmarineRules* const rules = call<const SubmarineRules*>(exe::fn::settings::get, 0);
    if (!rules) return;
    const float t = now(), height = global<float>(unit + kHeight), air = global<float>(unit + kAir);
    float levels[4];
    for (int i = 0; i < 4; ++i) levels[i] = global<float>(unit + kLevels + 4 * i);
    const s32 wanted = std::clamp(global<s32>(unit + kLevelWanted), 0, 3);
    const bool unlimited = global<u8>(unit + kUnlimited) != 0;
    const float damageDepth = rules->damageDepth, warn = rules->warn, need = rules->need;
    char line[64];

    depthLine(line, sizeof line, height, levels[wanted]);
    writeSplit(page, "sub_depth_Text", line, " >", depthColour(height, damageDepth));
    seeThrough(child(page, "sub_depth_glyph_Icon"), false);
    plate(page, "sub_depth_plate", true);
    plate(page, "sub_store_plate", true);
    const Ticks ticks = ticksOf(levels, damageDepth, rules->killHeight);   // the marks of the dial, where it reaches them
    for (int i = 0; i < kTicks; ++i) {
        Widget* mark = child(page, kTickWidgets[i]);
        if (!mark) continue;
        if (ticks.shown[i]) turn(mark, dialAngle(ticks.height[i], levels, global<float>(exe::var::data::data_E08CB0)));
        seeThrough(mark, !ticks.shown[i], kTickColours[i]);
    }
    const bool battery = settings().battery;
    if (Widget* face = child(page, "sub_air_Icon")) setFrame(face, airFrame(battery));     // battery face only when the store is the battery
    for (const char* glyph : kStoreGlyph) seeThrough(child(page, glyph), std::strcmp(glyph, storeGlyph(battery)) != 0);   // line 1: the face's glyph

    if (g_sub.unit != unit) g_sub = SubWatch{unit, Rate{}};
    feed(g_sub.air, air, t, 3.0f);
    storeLine(line, sizeof line, "", air, g_sub.air.known ? g_sub.air.value : 0.0f, need, unlimited);   // the glyph names the store
    writeSplit(page, "sub_battery_Text", line, " ", unlimited ? kWhite : storeColour(air, warn, need, false));

    sub_oxygen::Boat boat;
    const bool o2 = sub_oxygen::read(unit, t, boat);
    Widget *frame = child(page, "sub_o2_Icon"), *arrow = child(page, "sub_o2_arrow_Icon"), *text = child(page, "sub_o2_Text");   // (cleared with its B column when the O2 bar is off)
    seeThrough(frame, !o2);
    seeThrough(arrow, !o2);
    seeThrough(child(page, "sub_o2_glyph_Icon"), !o2);
    plate(page, "sub_o2_plate", o2);
    if (!o2) { clear(text); clear(child(page, "sub_o2_B_Text")); return; }
    turn(arrow, barAngle(boat.o2));
    const float under = sub_oxygen::underWater(height, levels[1]) ? -1.0f / std::max(sub_oxygen::settings().factor * global<float>(global<u32>(unit + kClassAt) + kRunOutAt), 1.0f)
                                                                  : 1.0f / std::max(global<float>(global<u32>(unit + kClassAt) + kReloadAt), 0.1f);   // class +838h / +83Ch
    storeLine(line, sizeof line, "", boat.o2, unlimited ? 0.0f : under, need, unlimited);
    writeSplit(page, "sub_o2_Text", line, " ", unlimited ? kWhite : storeColour(boat.o2, warn, need, boat.mustSurface));
}

// ---- the plane. HudPlaneScreen (generated_planes/h606c60_types.h): +B4h planePage, +168h the plane; plane +100h height, class (+538h)
// +184h stall speed; speed = virtual 129 (m/s, as 609BD0 reads it); the game's unit switch: byte 0xF88988 (miles)
constexpr u32 kPlanePage = offsetof(exe_fields::PlaneScreen, page), kPlaneShown = offsetof(exe_fields::PlaneScreen, plane), kStallSpeed = offsetof(exe_fields::PlaneClass, stallSpeed);
struct PlaneWatch { u32 plane = 0; Rate climb; };
struct GaugeScreen { u8 unknown000[0x150]; u32 needle, lowNeedle; };       // HudPlaneScreen_Enter 6093D0 builds them; the low one is full at 50 m
static_assert(offsetof(GaugeScreen, needle) == 0x150 && offsetof(GaugeScreen, lowNeedle) == 0x154);
struct Needle { u8 unknown00[0x18]; float top; };
static_assert(offsetof(Needle, top) == 0x18);
struct AltitudeDigits { u32 screen, speedDigits, digits; };                 // the exe patch ALTHUD (tools/mod_tools/scripts/althud_build.py): whose digits, the counter
constexpr float kLowNeedleTop = 50.0f;
PlaneWatch g_plane;
const ::game::mission_end::Registered kMissionEnd("HUD readouts", nullptr, +[] {
    g_sub = {};
    g_plane = {};
    hud_aim::publish(nullptr, 0.0f, -1.0f);
    hud_aim::g_wayUnit.store(nullptr);
    for (auto& mark : hud_aim::g_ways) mark.time.store(-1.0f);
});

// the game has just written its needles and digits with the height in the machine: write them again with the altitude the player reads
void altitudeGauge(u32 screen, u32 unit) {
    const auto& gauge = global<GaugeScreen>(screen);
    const float altitude = shown::altitude(global<float>(unit + kHeight));
    const auto turnTo = [altitude](u32 needle, float top) {
        if (!needle) return;
        global<Needle>(needle).top = shown::altitude(top);
        call(exe::fn::hud::BSP_HudGaugeNeedle_SetValue, reinterpret_cast<void*>(static_cast<uintptr_t>(needle)), {altitude});
    };
    turnTo(gauge.needle, ceilings::dialTop(ceilings::ceilingOf(unit)));
    turnTo(gauge.lowNeedle, kLowNeedleTop);
    const auto& counter = global<AltitudeDigits>(exe::var::ultra::altitudeDigits);
    if (counter.screen == screen && counter.digits) call(exe::fn::hud::BSP_HudDigitGauge_WriteDigits, reinterpret_cast<void*>(static_cast<uintptr_t>(counter.digits)), {shown::digits(altitude)});
}

void plane(u32 screen) {
    const void* hud = reinterpret_cast<const void*>(static_cast<uintptr_t>(screen));
    const u32 page = field<u32>(hud, kPlanePage), unit = field<u32>(hud, kPlaneShown);
    if (!page || !unit) return;
    altitudeGauge(screen, unit);
    if (!settings().on) return;
    const bool miles = global<u8>(exe::var::script::miles) != 0;
    write(child(page, "plane_alt_unit_Text"), "m");
    plate(page, "plane_speed_plate", true);
    plate(page, "plane_vs_plate", true);
    const float t = now(), height = global<float>(unit + kHeight);
    if (g_plane.plane != unit) g_plane = PlaneWatch{unit, Rate{}};
    feed(g_plane.climb, height, t, 1.0f);
    char line[32];
    if (g_plane.climb.known) {
        climbLine(line, sizeof line, shown::altitude(g_plane.climb.value));
        write(child(page, "plane_climb_Text"), line, climbColour(g_plane.climb.value, height));
    } else clear(child(page, "plane_climb_Text"));
    const u32 cls = global<u32>(unit + kClassAt);
    const float speed = callVirtualFloat(reinterpret_cast<const void*>(static_cast<uintptr_t>(unit)), 129);
    const Stall stall = cls ? stallOf(speed, global<float>(cls + kStallSpeed), height) : kNoStall;
    Widget* unitText = child(page, "plane_speed_unit_Text");                // the tab under the speed window: the unit, STALL while near the stall
    if (stall == kNoStall) write(unitText, miles ? "mph" : "km/h");
    else write(unitText, "^ingame.warning_stall", stall == kStalling ? kRed : kAmber);
}

// ---- the ship. 64C0F0 loads GUI_ship and keeps its page at +34h; 64DD30 updates the same screen
constexpr u32 kShipPage = offsetof(exe_fields::ShipScreen, page);
constexpr float kAimFresh = 0.6f;                                           // seconds a published aim stays on the HUD
u32 g_shipScreen = 0;

// ship_ciws_Text "CIWS AUTO 1550": the close-in weapons of this ship work by themselves, with the rounds left in all its mounts (weapons/aa/ciws_state.h).
// Nothing on a ship without one. The text is made only when the number changes
void ciwsLine(u32 page, u32 unit) {
    static int shown = -1;
    static std::string line;
    const auto ready = aafire::ciws::readyOf(reinterpret_cast<const void*>(static_cast<uintptr_t>(unit)), now());
    if (ready.mounts == 0) { clear(child(page, "ship_ciws_Text")); return; }
    const int rounds = ready.reloading ? 0 : ready.rounds;
    if (rounds != shown || line.empty()) { shown = rounds; line = text::playerText("CIWS AUTO %1", {std::to_string(rounds)}); }
    write(child(page, "ship_ciws_Text"), line.c_str(), rounds == 0 ? kRed : kWhite);
}
void ship(u32 screen) {
    if (screen != g_shipScreen) { logOnce("ship screen updated before its layout was seen: no ship readouts"); return; }
    const u32 page = field<u32>(reinterpret_cast<const void*>(static_cast<uintptr_t>(screen)), kShipPage);
    const u32 unit = owners::playerObject<u32>();
    if (!page) return;
    const auto kind = static_cast<shell_kinds::Kind>(weapon_groups::loadedShellKind(unit));
    const char* shell = shell_visuals::label(kind);
    write(child(page, "ship_shell_Text"), shell);
    if (!unit) { plate(page, "ship_info_plate", shell[0] != 0); return; }
    write(child(page, "ship_speed_unit_Text"), "kn");
    ciwsLine(page, unit);
    float metres = 0.0f;
    Widget* range = child(page, "ship_range_Text");
    const bool aimed = hud_aim::read(unit, now(), kAimFresh, metres);
    plate(page, "ship_info_plate", aimed || shell[0] != 0);                  // the plate above the dial: shell kind + range of the mark
    if (!aimed) { clear(range); return; }
    char line[32];
    float seconds = 0.0f;
    const hud_aim::ShellWay way = hud_aim::readWay(unit, now(), kAimFresh, seconds);      // which way the shells take to a place on land (weapons/gun_path.h)
    const bool isThrown = way == hud_aim::kWayHigh || way == hud_aim::kWayReduced;
    if (isThrown) archLine(line, sizeof line, seconds);
    else distanceLine(line, sizeof line, metres, settings().shownMetresPerKm, settings().nautical);
    write(range, line, markColour(isThrown, way == hud_aim::kWayNone));
}

// ---- round the game's updates (thiscall). Registers as the game left them
x32::Fn g_subNext = nullptr, g_planeNext = nullptr, g_shipNext = nullptr, g_shipLayoutNext = nullptr;
template <x32::Fn* NEXT, void (*DO)(u32)> void around(x32::Cpu& c) {
    const u32 screen = c.ecx;
    (*NEXT)(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    if (screen) DO(screen);
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
}
void shipLayout(x32::Cpu& c) {
    const u32 screen = c.ecx;
    g_shipLayoutNext(c);
    g_shipScreen = screen;
}
}  // namespace
}  // namespace menu::readouts

namespace x32 {
bool rep_on(const char* module, u32 va);
Fn wrap_fn(u32 va, Fn f);
// replace_install() calls it after the last row is in the table (clean\replace.cpp), after aam_lock_install (both go round 609BD0)
void hud_readouts_install() {
    using namespace menu::readouts;
    if (!settings().on) glog("hud_readouts: off ([hud] readouts=0), only the altitude gauge");
    struct Hook { u32 va; Fn fn; Fn* next; const char* name; };
    const Hook hooks[] = {
        {::game::exe::fn::ships::HudSubmarineScreen_Update, &around<&g_subNext, &submarine>, &g_subNext, "HudSubmarineScreen_Update"},
        {::game::exe::fn::plane::instruments, &around<&g_planeNext, &plane>, &g_planeNext, "HudPlaneScreen_UpdateInstruments"},
        {::game::exe::fn::ships::HudShipStatusScreen_LoadLayout, &shipLayout, &g_shipLayoutNext, "HudShipStatusScreen_LoadLayout"},
        {::game::exe::fn::ships::BSP_HudShipScreen45_Update, &around<&g_shipNext, &ship>, &g_shipNext, "HudShipScreen45_Update"},
    };
    int on = 0;
    for (const Hook& h : hooks) {
        if (h.next != &g_planeNext && (!settings().on || !rep_on("hud_readouts", h.va))) continue;   // the altitude gauge has no switch
        const Fn f = wrap_fn(h.va, h.fn);
        if (f && f != h.fn) { *h.next = f; ++on; continue; }
        if (f) wrap_fn(h.va, f);                                             // our own wrap came back: put it back as it was
        glog("hud_readouts: no %s to wrap", h.name);
    }
    glog("hud_readouts: %d of 4 HUD updates wrapped (submarine depth/battery/O2, plane units/climb/stall, ship kn/range)", on);
}
}  // namespace x32
extern "C" int x64_keep_hud_readouts() { return 1; }
