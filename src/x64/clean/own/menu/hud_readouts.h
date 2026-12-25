// hud_readouts.h - what the per-vehicle HUD readouts show (MOD docs/proposals/HUD_PER_VEHICLE_1222.md): the numbers and lines, worked out
// from plain values. hud_readouts.cpp reads the game and writes the widgets every HUD frame; this file keeps no game memory and calls
// nothing of the game. Offline: tests/hud_readouts/run.py --plant.
// config/game/bsp_ultra.ini, section [hud] (a missing key = no readouts, the game's HUD as before):
//   readouts=1        the module writes the texts of gui_sub.lua / gui_plane.lua / gui_ship.lua and the second (O2) bar of the submarine
//   nautical=0        distances in shown km (1) or nautical miles (shown metres per km x 1.852)
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace hud_readouts {

// ---- a rate from two readings: smoothed, so one frame of the physics does not jump the number
struct Rate {
    float value = 0.0f, last = 0.0f, lastTime = -1.0f;
    bool known = false;
};
// a new reading at `now`; tau seconds of smoothing. A gap (pause, new mission, time back) starts again
inline void feed(Rate& r, float reading, float now, float tau) {
    const float dt = now - r.lastTime;
    if (r.lastTime < 0.0f || dt < 0.0f || dt > 2.0f) { r = Rate{0.0f, reading, now, false}; return; }
    if (dt < 1e-4f) return;                                                  // the same frame twice
    const float raw = (reading - r.last) / dt;
    const float k = std::min(1.0f, dt / std::max(tau, 1e-3f));
    r.value = r.known ? r.value + (raw - r.value) * k : raw;
    r.known = true;
    r.last = reading;
    r.lastTime = now;
}

// ---- submarine
// "18 m" and the depth wanted when it differs by 2 m or more: "18 m > 40"
inline int depthLine(char* out, size_t size, float height, float wantedHeight) {
    const int depth = static_cast<int>(std::lround(std::max(0.0f, -height)));
    const int wanted = static_cast<int>(std::lround(std::max(0.0f, -wantedHeight)));
    if (std::abs(wanted - depth) >= 2) return std::snprintf(out, size, "%d m > %d", depth, wanted);
    return std::snprintf(out, size, "%d m", depth);
}
// "mm:ss" (or "h:mm:ss"), "--:--" beyond 10 h or for no time
inline int clock(char* out, size_t size, float seconds) {
    if (!(seconds >= 0.0f) || seconds > 36000.0f) return std::snprintf(out, size, "--:--");
    const int s = static_cast<int>(seconds + 0.5f);
    if (s >= 3600) return std::snprintf(out, size, "%d:%02d:%02d", s / 3600, s / 60 % 60, s % 60);
    return std::snprintf(out, size, "%d:%02d", s / 60, s % 60);
}
// a store that runs down (battery, O2): "BATT 62% 14:30" = the share and the time to `floor` at the present rate (per second, < 0 = running
// down); filling: "BATT 62% +3:10" = time to full; steady or unknown: no time. unlimited: "BATT --". An empty name: "62% 14:30" (the HUD
// plate shows the store's glyph in front of the line, 23.12)
inline int storeLine(char* out, size_t size, const char* name, float share, float rate, float floor, bool unlimited) {
    if (!name[0]) {                                                          // no name: the same line without it
        char full[64];
        storeLine(full, sizeof full, "-", share, rate, floor, unlimited);
        return std::snprintf(out, size, "%s", full + 2);
    }
    if (unlimited) return std::snprintf(out, size, "%s --", name);
    share = std::clamp(share, 0.0f, 1.0f);
    const int percent = static_cast<int>(share * 100.0f + 0.5f);
    char t[24] = "";
    if (rate < -1e-6f) clock(t, sizeof t, std::max(0.0f, share - floor) / -rate);
    else if (rate > 1e-6f && share < 0.995f) { t[0] = '+'; clock(t + 1, sizeof t - 1, (1.0f - share) / rate); }
    return t[0] ? std::snprintf(out, size, "%s %d%% %s", name, percent, t) : std::snprintf(out, size, "%s %d%%", name, percent);
}
// the arrow of the game's air bar: 0.5 K - K x share (650450), K = 1.4660766 (the game sets it on the first update)
constexpr float kAirDial = 1.4660766f;
inline float barAngle(float share) { return 0.5f * kAirDial - kAirDial * std::clamp(share, 0.0f, 1.0f); }
// the arrow of the depth dial (650450): 4 levels, 13 degrees each; levels[0] highest .. levels[3] deepest (heights, below 0)
constexpr double kDialStep = 0.22689280907313028;
inline float dialAngle(float height, const float levels[4], float dialStartDegrees) {
    const double start = double(dialStartDegrees) * 3.1415927f / 180.0;
    float h = std::clamp(height, levels[3], levels[0]);
    int step = 1;
    while (step <= 3 && !(h >= levels[step])) ++step;
    const float above = levels[step - 1];
    const float part = float((double(h) - above) / (double(levels[std::min(step, 3)]) - above));
    return float(-((3.0 - (double(part) + (step - 1))) * kDialStep - start));
}
// the depth text: white, orange below the damage depth (the hull takes damage there), red within 10 m of the dial's deepest level
struct Colour4 { float r, g, b, a; };
constexpr Colour4 kWhite{1.0f, 1.0f, 1.0f, 1.0f}, kAmber{1.0f, 0.72f, 0.15f, 1.0f}, kRed{1.0f, 0.25f, 0.2f, 1.0f}, kGreen{0.55f, 1.0f, 0.55f, 1.0f};
// the game's HUD texts are warm white (gui_objectives SelectedObjective 1 / 0.98 / 0.92): plain white readouts take that; warnings keep theirs
constexpr Colour4 kWarmWhite{1.0f, 0.98f, 0.92f, 1.0f};
inline Colour4 readoutColour(const Colour4& c) { return c.r == 1.0f && c.g == 1.0f && c.b == 1.0f ? Colour4{kWarmWhite.r, kWarmWhite.g, kWarmWhite.b, c.a} : c; }
// a line in two columns: before `sep` and after it ("18 m > 40" at " >": "18 m" | "> 40"; "62% 14:30" at " ": "62%" | "14:30"); no sep: all in a
struct Split { char a[32], b[32]; };
inline Split splitLine(const char* line, const char* sep) {
    Split s{};
    const char* at = std::strstr(line, sep);
    const size_t n = at ? static_cast<size_t>(at - line) : std::strlen(line);
    std::snprintf(s.a, sizeof s.a, "%.*s", static_cast<int>(n), line);
    if (at) { at += std::strlen(sep); while (*at == ' ') ++at; std::snprintf(s.b, sizeof s.b, "%s%s", sep[1] ? sep + 1 : "", at); }
    if (s.b[0] == '>' && s.b[1] && s.b[1] != ' ') { char t[32]; std::snprintf(t, sizeof t, "> %s", s.b + 1); std::snprintf(s.b, sizeof s.b, "%s", t); }
    return s;
}
inline Colour4 depthColour(float height, float damageDepth) {
    const float depth = -height;
    if (damageDepth > 0.0f && depth > damageDepth + 15.0f) return kRed;
    if (damageDepth > 0.0f && depth > damageDepth) return kAmber;
    return kWhite;
}
// the marks of the depth dial (hud_stage art: dial_tick_*): each at a height (below 0), shown only where the dial reaches it
enum TickKind { kPeriscopeTick = 0, kTestTick = 1, kDamageTick = 2, kCrushTick = 3, kTicks = 4 };
constexpr const char* kTickWidgets[kTicks] = {"sub_depth_tick_periscope_Icon", "sub_depth_tick_test_Icon", "sub_depth_mark_Icon", "sub_depth_tick_crush_Icon"};
constexpr Colour4 kTickColours[kTicks] = {{0.55f, 1.0f, 0.55f, 0.85f}, {1.0f, 0.85f, 0.35f, 0.85f}, {1.0f, 0.3f, 0.2f, 0.85f}, {0.75f, 0.1f, 0.1f, 0.9f}};
struct Ticks { float height[kTicks]; bool shown[kTicks]; };
// periscope = the periscope level (levels[1]); test = the deepest level the lever orders (levels[3], the safe limit of the class);
// damage = settings +4B0h (a depth, > 0); crush = KillDepth (settings +3F4h, a height < 0: the hull is lost there)
inline bool onDial(float height, const float levels[4]) { return height >= levels[3] && height <= levels[0]; }
inline Ticks ticksOf(const float levels[4], float damageDepth, float killHeight) {
    Ticks t{};
    t.height[kPeriscopeTick] = levels[1];
    t.height[kTestTick] = levels[3];
    t.height[kDamageTick] = damageDepth > 0.0f ? -damageDepth : 1.0f;     // 1 m above the sea: never on the dial
    t.height[kCrushTick] = killHeight < 0.0f ? killHeight : (killHeight > 0.0f ? -killHeight : 1.0f);
    for (int i = 0; i < kTicks; ++i) t.shown[i] = onDial(t.height[i], levels);
    t.shown[kPeriscopeTick] = t.shown[kPeriscopeTick] && levels[1] < levels[0];   // a boat without a periscope level has none
    return t;
}
// the air dial (sub_air_Icon): frame 1 = battery face (hud_stage art), frame 0 = the game's O2 face. With [realism] sub_battery the game's air is
// the battery; without it, it is the crew's air, so the face and the line say so
inline int airFrame(bool battery) { return battery ? 1 : 0; }
// the plate of the stores (gui_sub.lua sub_store_plate, 23.12): line 1 has the glyph of the air face (battery or O2) and no name
constexpr const char* kStoreGlyph[2] = {"sub_air_glyph_Icon", "sub_battery_glyph_Icon"};
inline const char* storeGlyph(bool battery) { return kStoreGlyph[airFrame(battery)]; }
inline const char* airLabel(bool battery) { return battery ? "BATT" : "AIR"; }
inline Colour4 storeColour(float share, float warn, float need, bool mustSurface) {
    if (mustSurface || share <= need) return kRed;
    return share <= warn ? kAmber : kWhite;
}

// ---- plane
// "+12 m/s" / "-8 m/s"; within 0.5 m/s: "0 m/s"
inline int climbLine(char* out, size_t size, float metresPerSecond) {
    const int v = static_cast<int>(std::lround(metresPerSecond));
    if (v == 0) return std::snprintf(out, size, "0 m/s");
    return std::snprintf(out, size, "%+d m/s", v);
}
// diving fast near the sea: amber; climbing / level: white
inline Colour4 climbColour(float metresPerSecond, float height) { return metresPerSecond < -15.0f && height < 400.0f ? kAmber : kWhite; }
// stall: the game's lift falls off below StallRangeMax x stall speed (planeglobals 1.6) and is gone below StallRangeMin (1.2).
// 0 = none, 1 = near (amber, below `nearShare`), 2 = stalling (red, below `stallShare`). Not on the deck: speed below a third of the stall
// speed or height below `ground` metres
enum Stall { kNoStall = 0, kNearStall = 1, kStalling = 2 };
inline Stall stallOf(float speed, float stallSpeed, float height, float nearShare = 1.35f, float stallShare = 1.2f, float ground = 25.0f) {
    if (!(stallSpeed > 1.0f) || speed < stallSpeed / 3.0f || height < ground) return kNoStall;
    if (speed < stallShare * stallSpeed) return kStalling;
    return speed < nearShare * stallSpeed ? kNearStall : kNoStall;
}

// ---- distance: machine metres -> shown km (or nautical miles) with one decimal below 10, none above
inline int distanceLine(char* out, size_t size, float metres, float shownMetresPerKm, bool nautical) {
    if (!(metres >= 0.0f) || !(shownMetresPerKm > 1.0f)) return std::snprintf(out, size, "--");
    const float unit = nautical ? shownMetresPerKm * 1.852f : shownMetresPerKm;
    const float v = metres / unit;
    const char* name = nautical ? "nm" : "km";
    return v < 9.95f ? std::snprintf(out, size, "%.1f %s", v, name) : std::snprintf(out, size, "%.0f %s", v, name);
}
// ours [scale_fire] high_arc: the player's guns throw their shells over a slope: a small arch and the seconds until they land, in the place of the distance.
// Both signs are in the game's font; "/\\ 118 s" is narrower than "12.4 km". No words: nothing to translate
inline int archLine(char* out, size_t size, float seconds) {
    return seconds >= 0.0f && seconds < 1000.0f ? std::snprintf(out, size, "/\\ %.0f s", seconds) : std::snprintf(out, size, "/\\");
}
// the mark of the player's guns: thrown over a slope amber, no way free red (the sight itself says it as for out of range), else white
inline Colour4 markColour(bool isThrown, bool isBlocked) { return isThrown ? kAmber : isBlocked ? kRed : kWhite; }
}  // namespace hud_readouts
