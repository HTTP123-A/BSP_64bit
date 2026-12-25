// night_light.h - night searchlights and star shells ([night] of bsp_ultra.ini; idea 3 of MOD docs/proposals/ideas_other_games_1222.md).
// Pure numbers, no game: the game side is fx/night_light.cpp (module "night_light"), the detection side is the recon rule
// (ships/detection.cpp, row "sensor" of 8048A0), the picture is the renderer (host_dx11/bsp_r4host_night.inl, OP_NIGHT_LIGHT).
//
// History the numbers come from (Morison vol. V; Hornfischer, Neptune's Inferno; Lacroix & Wells, Japanese Cruisers of the Pacific War;
// navweaps.com "Japanese Night Fighting"): the IJN trained for night battle with star shells and searchlights: Savo (cruisers lit
// Quincy / Vincennes / Astoria with searchlights at 4-8 km and drew no fire back for minutes), Guadalcanal 13.11.42 (Hiei and Akatsuki
// switched on at ~3 km and took the American fire at once: Akatsuki sank in minutes, Hiei was riddled), Tassafaronga (no lights, torpedoes),
// Kolombangara (Jintsu lit the US cruisers and was sunk by their radar-laid fire). The USN fired star shells (5"/38 Mk 33/35, ~1 kg flare,
// ~400 000 cd, ~60 s under a parachute, burst ~500-800 m up) and after Guadalcanal hardly ever used searchlights (doctrine, then radar).
// Game rules from that:
//   star shell  a ship that hears / tracks an enemy ship by radar or sonar but cannot see it, inside star_shell_m, fires one illumination
//               round; it bursts beyond the target (beyond_m, to silhouette it), burst_alt_m up, the flare falls fall_ms and burns burn_s,
//               lighting a sphere of radius_m (the sea under it to ~1.6 shown km). Never by day (plant 1). One per ship per cooldown
//               (IJN cool_ijn_s, USN cool_usn_s: the IJN flares were better and its doctrine used more), at most max_flares in the air.
//   searchlight an IJN cruiser / destroyer / battleship that sees an enemy ship inside beam_m switches its light on that target and holds it
//               while it sees it; the USN AI does not (usn_beams=0, doctrine after 11.42); the player can switch the own ship's light (key).
//   detection   an enemy ship lit by a flare or caught in a beam is seen as if it were day x lit share (lit_bonus, the vision range factor
//               grows, never past the day range); a ship with its searchlight on is seen like that from far (user_bonus): the trade-off.
//               Only vision entries; radar and sonar keep their range. With [realism] sensor_env=0 night shortens nothing, so this changes
//               nothing either.
// Balance (owner rule: Japanese missions must stay winnable): the IJN uses both tools like the history (Savo is the model); the beam goes on
// only at short range, where the night vision ring already sees the target, so the penalty never comes before the fight.
// Coordinates: game world x / z (y up), machine metres (1 shown km = 500 m; heights 1:1 like the hulls).
//
// Plants (NIGHT_LIGHT_PLANT, tests/fx/night_light.py: each must be caught):
//   1 day shells       mayFire says yes by day
//   2 no burn out      a flare never ends (its light stays at full after burn_s)
//   3 no user penalty  a ship with its searchlight on is not seen from farther
//   4 no light cap     the renderer gets every light, not the nearest light_count
//   5 no flare cap     a full sky takes another flare instead of recycling the oldest
//   6 key dead         the searchlight key does not switch the player's light
//   7 no follow        the player's beam ignores the selected unit (always along the camera)
//   8 AA everywhere    the AA bonus is given to planes outside the beam too
//   9 cone ignored     a target beside a beam counts as lit
//  10 Morse steady     the Morse lamp never goes dark between the flashes
//  11 hold fire      a ship told to hold its fire lights the sea all the same
// Owner 22.12 (second request): the player's searchlight key; the beam follows the selected unit (the player's target, else the unit under the
// crosshair: ships, squadrons, planes) and the lookouts see farther along it; Morse signalling (a second press within signal_tap_s flashes the
// lamp in Morse for signal_s: a look only, it still shows the ship); searching for aircraft at night (the beam rises to a plane; AA guns firing at
// a plane in a beam scatter aa_lit_scatter x less: IJN practice, e.g. the night air attacks off Rennell Island / Truk; USN AI does not by default).
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>

#ifndef NIGHT_LIGHT_PLANT
#define NIGHT_LIGHT_PLANT 0
#endif

namespace night_light {
constexpr int kFirstEffect = 1140, kLastEffect = 1142;                // Effects rows of the layer (kept_effects.h feature range); 1143-1149 reserved for it, not asked for (B20.9)
constexpr int kBurstRow = 1140;                                       // the star shell bursting (flash + puff + crack)
constexpr int kSmokeRow = 1141;                                       // a puff of the flare's smoke trail, near the camera
constexpr int kSmokeFarRow = 1142;                                    // the same, far (cheaper)
constexpr int kMost = 16;                                             // flares and beams kept at most (fixed arrays)
constexpr int kMostLights = 8;                                        // the renderer draws at most this many
enum Side : int { kAllies = 0, kJapan = 1 };                          // units.h Side

struct Settings {
    bool starShells = false;      // star_shells (absent or 0 = nothing of this)
    bool searchlights = false;    // searchlights
    bool playerAuto = true;       // player_auto: the player's ship fires star shells by itself like the AI (its secondary guns); 0 = key only
    bool usnBeams = false;        // usn_beams: the Allied AI switches searchlights on too (doctrine: no)
    float burnS = 60.0f;          // burn_s: a flare's life under its parachute
    float burstAltM = 380.0f;     // burst_alt_m: burst height above the sea (500-800 m real; heights 1:1, kept below the low clouds)
    float fallMs = 5.0f;          // fall_ms: parachute descent
    float radiusM = 900.0f;       // radius_m: lit sphere (the sea under a flare at 380 m: ~815 m = 1.6 shown km)
    float beyondM = 250.0f;       // beyond_m: the burst is placed this far beyond the target, seen from the firing ship
    float starShellM = 4500.0f;   // star_shell_m: farthest target a star shell is fired at (5"/127 mm star shell ~13 km real x 0.31 = 4 km)
    float coolIjnS = 30.0f;       // cool_ijn_s: a ship fires its next star shell this much later
    float coolUsnS = 45.0f;       // cool_usn_s
    float beamM = 1800.0f;        // beam_m: searchlight reach on a target (IJN 110 cm lights: ~6 km real)
    float beamHalfDeg = 2.0f;     // beam_half_deg: half the beam's cone
    float litBonus = 2.5f;        // lit_bonus: vision range factor on a fully lit target (capped at the day range)
    float userBonus = 3.0f;       // user_bonus: vision range factor on a ship with its searchlight on (capped at the day range)
    float beamAirM = 2600.0f;     // beam_air_m: an IJN ship lights an enemy plane (seen or on radar) this close at night
    float aaLitScatter = 0.6f;    // aa_lit_scatter: scatter factor of an AA gun firing at a plane in a beam (1 = no bonus)
    float signalTapS = 0.6f;      // signal_tap_s: a second key press within this = Morse signal
    float signalS = 6.0f;         // signal_s: how long the lamp flashes Morse
    int maxFlares = 12;           // max_flares: in the air at once (oldest recycled)
    int lightCount = 8;           // light_count: lights sent to the renderer (nearest first); the Video menu row sets the renderer's own cap
    float logSeconds = 0.0f;      // log_s: a line of counts every so many seconds, 0 = only at exit
    bool any() const { return starShells || searchlights; }
};

struct Flare {
    float x = 0, z = 0;           // place of the burst
    float burstY = 0;             // height of the burst
    float start = 0, burn = 0;    // when it burst, its life
    float lastPuff = -1e9f;       // the last smoke puff of its trail
    int side = 0;
    bool live = false;
};
struct Beam {
    uintptr_t owner = 0;          // the ship with the light (its unit, the key of the detection penalty)
    float ox = 0, oy = 0, oz = 0; // the lamp
    float tx = 0, ty = 0, tz = 0; // where it points (the target)
    float refreshed = -1e9f;      // the last time its ship still wanted it
    int side = 0;
    bool live = false;
    float signalUntil = 0.0f;     // > now: the lamp flashes Morse (a look; the light still shows the ship)
};
constexpr float kBeamHold = 2.5f;                                     // a beam not wanted again within this goes out
constexpr float kClockBack = 1.0f;                                    // the game clock went back this far: a new mission (or a load)

// ---- star shells
inline bool mayFire(const Settings& s, bool night, int side, float now, float lastShot) {
#if NIGHT_LIGHT_PLANT == 1
    night = true;                                                     // plant: by day too
#endif
    if (!s.starShells || !night) return false;
    const float cool = side == kJapan ? s.coolIjnS : s.coolUsnS;
    return !(now >= lastShot && now - lastShot < cool);
}
inline bool mayNotLight(bool mayFire) {                               // a ship under "hold fire": no star shell and no searchlight of its own accord
#if NIGHT_LIGHT_PLANT == 11
    return false;                                                     // plant: the order is not heard
#endif
    return !mayFire;
}
// where the flare bursts: beyond the target as seen from the shooter
inline void burstPlace(const Settings& s, float sx, float sz, float tx, float tz, float* bx, float* bz) {
    const float dx = tx - sx, dz = tz - sz, d = std::sqrt(dx * dx + dz * dz);
    if (!(d > 1.0f)) { *bx = tx; *bz = tz; return; }
    *bx = tx + dx / d * s.beyondM; *bz = tz + dz / d * s.beyondM;
}
// a flare's light now: 0..1 (0.6 s ignition, full, fades over the last 8 s, 0 after burn) and its height
inline float flareLight(const Settings& s, const Flare& f, float now, float* y) {
    const float age = now - f.start;
    *y = f.burstY - s.fallMs * (age > 0 ? age : 0.0f);
    if (!f.live || age < 0.0f) return 0.0f;
#if NIGHT_LIGHT_PLANT == 2
    return age < 0.6f ? age / 0.6f : 1.0f;                            // plant: burns for ever
#endif
    if (age >= f.burn || *y < 5.0f) return 0.0f;                      // burnt out or in the sea
    float k = age < 0.6f ? age / 0.6f : 1.0f;
    const float left = f.burn - age;
    if (left < 8.0f) k *= left / 8.0f;
    return k;
}

struct Sky {
    Flare flares[kMost];
    Beam beams[kMost];
    float lastNow = -1.0f;
    unsigned fired = 0, recycled = 0, ended = 0, beamsOn = 0, refused = 0;
};
inline int flareCap(const Settings& s) {
    int cap = s.maxFlares < 1 ? 1 : s.maxFlares > kMost ? kMost : s.maxFlares;
#if NIGHT_LIGHT_PLANT == 5
    cap = kMost + 1;                                                  // plant: no cap (the array then overflows into a refusal)
#endif
    return cap;
}
// ends what is over; a clock jump back (new mission / load) clears everything
inline void sweep(const Settings& s, Sky& k, float now) {
    if (k.lastNow >= 0.0f && now + kClockBack < k.lastNow) { for (Flare& f : k.flares) f.live = false; for (Beam& b : k.beams) b.live = false; }
    k.lastNow = now;
    for (Flare& f : k.flares) { float y; if (f.live && flareLight(s, f, now, &y) <= 0.0f && now - f.start > 1.0f) { f.live = false; ++k.ended; } }
    for (Beam& b : k.beams) if (b.live && !(now >= b.refreshed && now - b.refreshed < kBeamHold)) b.live = false;
}
// a new flare: a free slot, else the oldest (counted); returns the slot or -1
inline int addFlare(const Settings& s, Sky& k, float x, float z, int side, float now) {
    const int cap = flareCap(s);
    int live = 0, freeAt = -1, oldest = -1;
    for (int i = 0; i < kMost; ++i) {
        if (k.flares[i].live) { ++live; if (oldest < 0 || k.flares[i].start < k.flares[oldest].start) oldest = i; }
        else if (freeAt < 0) freeAt = i;
    }
    int at = live < cap ? freeAt : oldest;
    if (at < 0) { ++k.refused; return -1; }
    if (k.flares[at].live) ++k.recycled;
    Flare& f = k.flares[at];
    f = Flare{};
    f.x = x; f.z = z; f.burstY = s.burstAltM; f.start = now; f.burn = s.burnS; f.side = side; f.live = true;
    ++k.fired;
    return at;
}
inline int liveFlares(const Sky& k) { int n = 0; for (const Flare& f : k.flares) n += f.live; return n; }

// ---- searchlights
// the beam of `owner` points at (tx, ty, tz) from (ox, oy, oz) and stays on while asked again within kBeamHold
inline bool holdBeam(Sky& k, uintptr_t owner, int side, const float* lamp, const float* target, float now) {
    int freeAt = -1;
    for (int i = 0; i < kMost; ++i) {
        Beam& b = k.beams[i];
        if (b.live && b.owner == owner) { b.ox = lamp[0]; b.oy = lamp[1]; b.oz = lamp[2]; b.tx = target[0]; b.ty = target[1]; b.tz = target[2]; b.refreshed = now; return true; }
        if (!b.live && freeAt < 0) freeAt = i;
    }
    if (freeAt < 0) { ++k.refused; return false; }
    Beam& b = k.beams[freeAt];
    b = Beam{owner, lamp[0], lamp[1], lamp[2], target[0], target[1], target[2], now, side, true, 0.0f};
    ++k.beamsOn;
    return true;
}
inline void dropBeam(Sky& k, uintptr_t owner) { for (Beam& b : k.beams) if (b.live && b.owner == owner) b.live = false; }
inline bool beamUser(const Sky& k, uintptr_t unit, float now) {
    for (const Beam& b : k.beams) if (b.live && b.owner == unit && now - b.refreshed < kBeamHold) return true;
    return false;
}
inline bool beamOf(const Settings& s, const Beam& b, float* dir, float* length) {
    const float dx = b.tx - b.ox, dy = b.ty - b.oy, dz = b.tz - b.oz, d = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (!(d > 1.0f)) return false;
    dir[0] = dx / d; dir[1] = dy / d; dir[2] = dz / d;
    *length = s.beamM * 1.3f;                                        // the light reaches a bit past the target
    return true;
}

// a place inside a beam's cone (cosHalf of the lit spot) and within its reach
inline bool inBeam(const Settings& s, const Beam& b, float x, float y, float z, float cosHalf) {
    float dir[3], len;
    if (!beamOf(s, b, dir, &len)) return false;
    const float px = x - b.ox, py = y - b.oy, pz = z - b.oz, d = std::sqrt(px * px + py * py + pz * pz);
    if (!(d > 1.0f) || d > len) return false;
#if NIGHT_LIGHT_PLANT == 9
    return true;                                                      // plant: anything in reach counts as lit
#endif
    return (px * dir[0] + py * dir[1] + pz * dir[2]) / d >= cosHalf;
}
// ---- how lit a place is: 0..1 (the brightest flare over it, or 1 inside a beam's cone)
inline float litAt(const Settings& s, const Sky& k, float x, float y, float z, float now) {
    float best = 0.0f;
    for (const Flare& f : k.flares) {
        float fy; const float l = flareLight(s, f, now, &fy);
        if (l <= 0.0f) continue;
        const float dx = x - f.x, dy = y - fy, dz = z - f.z, d = std::sqrt(dx * dx + dy * dy + dz * dz) / s.radiusM;
        if (d >= 1.0f) continue;
        const float v = l * (1.0f - d * d);
        if (v > best) best = v;
    }
    const float cosHalf = std::cos(s.beamHalfDeg * 3.14159265f / 180.0f * 1.5f);   // detection: the lit spot is a little wider than the core
    for (const Beam& b : k.beams)
        if (b.live && now - b.refreshed < kBeamHold && b.signalUntil <= now && inBeam(s, b, x, y, z, cosHalf)) return 1.0f;   // a Morse lamp lights nothing
    return best;
}
// the vision range factor on a target: `now` = the factor night / weather / lookouts / flash already give (1 = day range);
// lit = litAt of the target, user = the target's searchlight is on. Never past the day range (and never below `now`).
inline float visionBonus(const Settings& s, float nowFactor, float lit, bool user) {
    if (!(nowFactor > 0.0f) || nowFactor >= 1.0f) return 1.0f;
    float k = 1.0f;
    if (lit > 0.0f) { const float b = 1.0f + (s.litBonus - 1.0f) * (lit > 1.0f ? 1.0f : lit); if (b > k) k = b; }
#if NIGHT_LIGHT_PLANT == 3
    user = false;                                                     // plant: the light costs nothing
#endif
    if (user && s.userBonus > k) k = s.userBonus;
    const float most = 1.0f / nowFactor;
    return k > most ? most : k < 1.0f ? 1.0f : k;
}

// AA: the scatter factor of a gun firing at a plane at (x, y, z): aa_lit_scatter inside a beam, else 1
inline float aaScatterAt(const Settings& s, const Sky& k, float x, float y, float z, float now) {
    if (!s.searchlights) return 1.0f;
    const float cosHalf = std::cos(s.beamHalfDeg * 3.14159265f / 180.0f * 1.5f);
    for (const Beam& b : k.beams) {
        if (!b.live || now - b.refreshed >= kBeamHold || b.signalUntil > now) continue;
#if NIGHT_LIGHT_PLANT == 8
        return s.aaLitScatter;                                        // plant: every plane
#endif
        if (inBeam(s, b, x, y, z, cosHalf)) return s.aaLitScatter;
    }
    return 1.0f;
}
// Morse: dots and dashes of "AA" (the call-up) repeated, 0.25 s units: on 1 / 3 units, off 1 unit, letters 3 units apart
inline float morseLevel(float now, float since) {
    static const unsigned char kPattern[] = {1,0,1,1,1,0,0,0,1,0,1,1,1,0,0,0,0,0,0};   // .- .-  then a word gap
    const int n = (int)sizeof kPattern;
    int u = (int)((now - since) / 0.25f); if (u < 0) u = 0;
    return kPattern[u % n] ? 1.0f : 0.0f;
}
// the player's searchlight: key presses switch it (a second press within signal_tap_s = a Morse signal for signal_s); the beam points at
// `selected` (the player's target or the unit under the crosshair, null = none) when it is within reach, else along the camera (fwd, flat)
struct PlayerLamp { bool on = false; float lastPress = -1e9f; float signalUntil = 0.0f; };
inline bool playerLamp(const Settings& s, PlayerLamp& p, bool pressed, bool night, float now, const float* lamp, const float* selected,
                       const float* fwd, float* aim) {
#if NIGHT_LIGHT_PLANT == 6
    pressed = false;                                                  // plant: the key does nothing
#endif
    if (pressed && s.searchlights) {
        if (p.on && now - p.lastPress < s.signalTapS) p.signalUntil = now + s.signalS;   // double press: Morse
        else p.on = !p.on;
        p.lastPress = now;
    }
    if (!night) { p.on = false; p.signalUntil = 0.0f; }
    if (!p.on && p.signalUntil <= now) return false;
#if NIGHT_LIGHT_PLANT == 7
    selected = nullptr;                                               // plant: never follows the selection
#endif
    if (selected) {
        const float dx = selected[0] - lamp[0], dy = selected[1] - lamp[1], dz = selected[2] - lamp[2];
        if (dx * dx + dy * dy + dz * dz <= s.beamAirM * s.beamAirM * 1.44f) { aim[0] = selected[0]; aim[1] = selected[1]; aim[2] = selected[2]; return true; }
    }
    const float hl = std::sqrt(fwd[0] * fwd[0] + fwd[2] * fwd[2]);
    if (!(hl > 0.01f)) return false;
    aim[0] = lamp[0] + fwd[0] / hl * s.beamM; aim[1] = lamp[1] - 0.012f * s.beamM; aim[2] = lamp[2] + fwd[2] / hl * s.beamM;
    return true;
}

// ---- what the renderer gets: the lights nearest the camera, at most `cap`
struct Light {                                                        // night_light_packet.h nl::Light without the packing
    float x, y, z, radius;
    float r, g, b, intensity;
    float dx, dy, dz, cosHalf;                                        // cosHalf 0 = a point light (flare)
    float length;
    int kind;                                                         // 0 flare, 1 beam
};
inline int lightsFor(const Settings& s, const Sky& k, float now, const float* eye, int cap, Light* out) {
    if (cap > kMostLights) cap = kMostLights;
#if NIGHT_LIGHT_PLANT == 4
    cap = 2 * kMost;                                                  // plant: every light
#endif
    Light all[2 * kMost]; float dist[2 * kMost]; int n = 0;
    for (const Flare& f : k.flares) {
        float y; const float l = flareLight(s, f, now, &y);
        if (l <= 0.0f) continue;
        // magnesium flare: white with a little yellow, slight flicker of the burning candle
        const float flick = 0.92f + 0.08f * std::sin(now * 23.0f + f.x * 0.01f) * std::sin(now * 7.3f + f.z * 0.013f);
        all[n] = Light{f.x, y, f.z, s.radiusM, 1.0f, 0.93f, 0.78f, l * flick, 0, -1, 0, 0, 0, 0};
        const float dx = f.x - eye[0], dy = y - eye[1], dz = f.z - eye[2];
        dist[n++] = dx * dx + dy * dy + dz * dz;
    }
    const float cosHalf = std::cos(s.beamHalfDeg * 3.14159265f / 180.0f);
    for (const Beam& b : k.beams) {
        if (!b.live || now - b.refreshed >= kBeamHold) continue;
        float dir[3], len;
        if (!beamOf(s, b, dir, &len)) continue;
        // carbon arc: cold white
#if NIGHT_LIGHT_PLANT == 10
        const float since = b.signalUntil;                            // plant: the END of the signal as its start (24.12, cx_tests4: no dark intervals)
#else
        const float since = b.signalUntil - s.signalS;
#endif
        const float level = b.signalUntil > now ? morseLevel(now, since) : 1.0f;
        if (level <= 0.0f) continue;                                  // Morse: dark between the flashes
        all[n] = Light{b.ox, b.oy, b.oz, b.signalUntil > now ? 60.0f : len, 0.86f, 0.92f, 1.0f, level, dir[0], dir[1], dir[2],
                       b.signalUntil > now ? std::cos(6.0f * 3.14159265f / 180.0f) : cosHalf, b.signalUntil > now ? 60.0f : len, 1};
        const float dx = b.ox - eye[0], dy = b.oy - eye[1], dz = b.oz - eye[2];
        dist[n++] = dx * dx + dy * dy + dz * dz;
    }
    int m = 0;
    while (m < cap && m < n) {                                        // selection sort, n <= 32
        int best = -1;
        for (int i = 0; i < n; ++i) if (dist[i] >= 0.0f && (best < 0 || dist[i] < dist[best])) best = i;
        if (best < 0) break;
        out[m++] = all[best];
        dist[best] = -1.0f;
    }
    return m;
}

// ---- the game side (fx/night_light.cpp; not used by the offline test)
struct Pair { const void* observer; const void* target; float ox, oy, oz, tx, ty, tz; };   // units (host addresses) and their places
const Settings& settings();                                           // [night] of bsp_ultra.ini, read once
bool active();                                                        // star_shells or searchlights
float reconVision(const Pair& p, float nowFactor);                    // the vision range factor of the lights on p.target (1 = none)
void reconSeen(const Pair& p, unsigned passed, float metres);         // the observing crew's star shell / searchlight (passed: RawType bits)
float aaScatter(const void* target);                                  // the scatter factor of an AA gun firing at `target` (1 = none)
}  // namespace night_light
