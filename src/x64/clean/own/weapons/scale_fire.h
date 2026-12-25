// scale_fire.h - the switches of the map scale plan (21.12: one game mode, 1 km shown = 500 m in the machine, ranges history x 0.62).
// config/game/bsp_ultra.ini, section [scale_fire]; a missing key = the game's own behaviour (the offline tests of the exe keep passing):
//   flat=1                     shells fly from their real V0 at the low elevation (shots/flat_fire.h), not thrown at 45 degrees
//   high_arc=1                 a target on land behind or on a slope that the low arc strikes: the gun lifts and drops the shell on it (gun_path.h)
//   reduced_charge=1           with high_arc: medium and heavy guns, which cannot lift that far, may fire a slower, more curved shot over the slope
//   lead_cap=30                seconds: the longest flight the AI leads a target for (game 12; Yamato at full range flies 17-24 s)
//   torpedo_lead_cap=660       seconds: the longest run a submarine leads its target for when it aims its torpedoes (game 12; runs now 60-603 s)
//   fx_fade=14000              metres: the distance at which a particle layer without LODFadeOut fades (game 5000: splashes at 10 km vanished)
//   shown_metres_per_km=500    machine metres per shown km in the HUD markers and the map (game 1000; miles follow: 92.6)
//   shells=1                   ammunition kinds: ShellFamilies of classtables/one_mode_shells.lua, key B, AI choice (shell_kinds.h)
//   big_map=1                  maps above 80 km (WORLD_PLAN "Nav grid v2"): torpedoes start anywhere within 250 km (game 50), GetBorderCross
//                              looks 300 km (game 50), the pilots' ground outside the height grid is sea (game: the edge cells stretched),
//                              luaSpawn "near" looks 300 km for the border in its last try (game 40), the sea's shadow triangle of the
//                              floating objects reaches 400 km (game 50: cameras beyond ~25 km from the middle lost the shadows on the sea)
//   unit_clip=0                ship and gun materials (ship.shfx, shipvcindexed.shfx, gun*.shfx: FinalLODFadeOut) are not faded by the scene's
//                              ObjectRenderClip (scene_walk.cpp fadeOf, exe 00B1DFF0); props, trees and buildings keep it (game 1: every
//                              FinalLODFadeOut material fades over 200 m past the clip, so ships vanished at 6 km while guns reach 13 km)
//   display_far=40000          metres: the far plane of the game camera (lens.h displayFar, game 20000) and the depth scale of the focus blur
//                              that divides by it; islands and high views on 100 km maps were cut at 20 km
// Read once; a change needs a new start of the game.
#pragma once
namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }
// builds without the settings reader (writer tests, small offline hosts): every key reads as its default
extern "C" inline int scale_fire_no_int(const char*, const char*, int value) { return value; }
extern "C" inline float scale_fire_no_float(const char*, const char*, float value) { return value; }
#pragma comment(linker, "/alternatename:?IniInt@ultra@@YAHPEBD0H@Z=scale_fire_no_int")
#pragma comment(linker, "/alternatename:?IniFloat@ultra@@YAMPEBD0M@Z=scale_fire_no_float")

namespace scale_fire {
struct Settings {
    bool flat = false;
    bool highArc = false, reducedCharge = false;
    float leadCap = 12.0f;                     // seconds
    float torpedoLeadCap = 12.0f;              // seconds
    float fxFade = 5000.0f;                    // metres
    float shownMetresPerKm = 1000.0f;
    bool shells = false;
    bool bigMap = false;
    bool unitClip = true;                      // false: units never fade at the scene clip
    float displayFar = 20000.0f;               // metres
};
inline const Settings& settings() {
    static const Settings s = [] {
        Settings v;
        int (*volatile keepInt)(const char*, const char*, int) = &scale_fire_no_int;          // emitted here, for the alternate names above
        float (*volatile keepFloat)(const char*, const char*, float) = &scale_fire_no_float;
        (void)keepInt; (void)keepFloat;
        v.flat = ultra::IniInt("scale_fire", "flat", 0) != 0;
        v.highArc = ultra::IniInt("scale_fire", "high_arc", 0) != 0;
        v.reducedCharge = ultra::IniInt("scale_fire", "reduced_charge", 0) != 0;
        const float lead = ultra::IniFloat("scale_fire", "lead_cap", v.leadCap);
        if (lead >= 1.0f && lead <= 60.0f) v.leadCap = lead;
        const float torpedoLead = ultra::IniFloat("scale_fire", "torpedo_lead_cap", v.torpedoLeadCap);
        if (torpedoLead >= 1.0f && torpedoLead <= 900.0f) v.torpedoLeadCap = torpedoLead;
        const float fade = ultra::IniFloat("scale_fire", "fx_fade", v.fxFade);
        if (fade >= 1000.0f && fade <= 40000.0f) v.fxFade = fade;
        const float shown = ultra::IniFloat("scale_fire", "shown_metres_per_km", v.shownMetresPerKm);
        if (shown >= 100.0f && shown <= 1000.0f) v.shownMetresPerKm = shown;
        v.shells = ultra::IniInt("scale_fire", "shells", 0) != 0;
        v.bigMap = ultra::IniInt("scale_fire", "big_map", 0) != 0;
        v.unitClip = ultra::IniInt("scale_fire", "unit_clip", 1) != 0;
        const float farPlane = ultra::IniFloat("scale_fire", "display_far", v.displayFar);
        if (farPlane >= 20000.0f && farPlane <= 100000.0f) v.displayFar = farPlane;
        return v;
    }();
    return s;
}
// the divisor of the HUD (markers.cpp writeDistance: metres per tenth) and of the map screen: kilometres or nautical miles
inline float tenthDivisor(bool inMiles) { return (inMiles ? 185.2f : 100.0f) * (settings().shownMetresPerKm / 1000.0f); }   // exactly the game's at 1000
// big_map: the numbers of the three limits and the test of the ground grid (offline test: tests/scale_fire B1-B3). The bodies that run
// (weapon_more5_f.h: src/game, which cannot include this file) writes the same numbers; run.py checks they agree.
constexpr float kTorpedoBound = 50000.0f, kBigTorpedoBound = 250000.0f;   // |x|, |y|, |z| of a torpedo that starts where it stands
constexpr float kBorderReach = 50000.0f, kBigBorderReach = 300000.0f;     // how far GetBorderCross looks
constexpr float kSpawnFar = 40000.0f;                                     // luaSpawn "near", last try: the border is looked for this far along the ray (exe double 0xD19920); big: kBigBorderReach
constexpr float kOceanExtent = 50000.0f, kBigOceanExtent = 400000.0f;     // the sea's shadow triangle (0, e), (e, -e), (-e, -e) of the floating objects
inline float spawnFar() { return settings().bigMap ? kBigBorderReach : kSpawnFar; }
inline float oceanExtent() { return settings().bigMap ? kBigOceanExtent : kOceanExtent; }
// the triangle (0, e), (e, -e), (-e, -e) holds the place (x, z)
inline bool insideSeaTriangle(float x, float z, float e) { return z >= -e && z <= e - 2.0f * (x < 0.0f ? -x : x); }
// a point outside the pilots' height grid (cell place (x + origin) / cell beyond 0 .. width - 1)
inline bool outsideGrid(float x, float z, float origin, float cellSize, int width) {
    const float last = static_cast<float>(width - 1), cx = (x + origin) / cellSize, cz = (z + origin) / cellSize;
    return width > 1 && cellSize > 0.0f && (cx < 0.0f || cz < 0.0f || cx > last || cz > last);
}
// unit_clip: the materials of units that the game fades at the scene clip. The name is the effect's (exe 00B172D0, +B8h), with or
// without folder and ending: shaderfx/ship/ship.shfx, ship.mshd, ship. Only these six of shaderfx/ship have FinalLODFadeOut = true
// (planes: shaderfx/plane, none fades; soldiers, vehicles, buildings, trees: shaderfx/common, terrain keep the clip).
inline bool unitMaterial(const char* name, int length) {
    int from = 0, to = length;
    for (int i = 0; i < length; ++i) if (name[i] == '/' || name[i] == '\\') from = i + 1;
    for (int i = from; i < length; ++i) if (name[i] == '.') { to = i; break; }
    static const char* const kUnits[] = {"ship", "shipvcindexed", "gun", "gunindexed", "gunvc", "gunvcindexed"};
    for (const char* unit : kUnits) {
        int i = 0;
        for (; from + i < to && unit[i]; ++i) {
            char ch = name[from + i];
            if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
            if (ch != unit[i]) break;
        }
        if (from + i == to && !unit[i]) return true;
    }
    return false;
}
// the share of a drawn surface left by the scene clip (fadeOf: (clip - distance) / 200 m, clamped), 1 for unit materials with unit_clip=0
inline float clipShare(float clip, float distance, float ramp, bool unit, bool unitClip) {
    if (unit && !unitClip) return 1.0f;
    const float t = (clip - distance) / ramp;
    return t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}
}  // namespace scale_fire
