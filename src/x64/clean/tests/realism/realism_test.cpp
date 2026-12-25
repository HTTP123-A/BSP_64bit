// realism_test.cpp - offline test of the realism C++ items (own/weapons/realism.h, scale_fire.h torpedo_lead_cap) on the staged numbers of
// MOD agents/sub/wave_2012/realism_stage (torpedoes.tsv: k = 0.62 shown, 0.31 machine). No game, no install.
//   realism_test <torpedoes.tsv> [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   O1 open fire: the four ship types read the ShipGlobals.RealismOpenFire shares; destroyer guns (5 in/38, 12.7 cm/50) open fire at 7-10 km
//      shown (the owner's band), Yamato's at 0.7 of its range; the captain holds inside the open-fire distance; a typo or no table = 1
//   L1 torpedo lead: a submarine's aim (ai/submarine_attack.cpp aimPoint: lead = min(run seconds, torpedo_lead_cap)) of every torpedo at
//      9/10 of its run against a 15 kn target misses by less than 25 m (the game's 12 s cap misses by up to km)
//   T1 torpedo settings: every torpedo with a second setting (column other_settings) has its long setting slower and longer; the AI picks
//      the fast one within its run, the long one beyond it, nothing beyond the long run; the reach is the long run; off = one setting
//   S1 submerged speed by class: the classes of the table make their knots whatever MaxSpeed they have, others the global share of it; off, no table or a wrong value = global
//   E1 sensors (sensor_env): vision = daylight x weather (Globals.DayTime 4/8/18/22, NightVisibility 0.3, WeatherReconModifiers), radar and sonar
//      keep their range at night and in fog; a late-war radar ship (detection.tsv USN44 BB: SG 8,680 m, vision 11,751 m vs a cruiser) sees
//      a cruiser at night at more than twice its lookouts' range; bad clock values = no cut
//   M1 missile reach (missile_reach): the ship anti-ship missiles fly at the realism speeds (missiles.tsv new_cruise) and the AI's gate lets
//      them go at a radar track (modern surface radar 40 km real = 12,400 m machine, x 1.1) but not past 0.85 x their reach; the old rows
//      held them under that radar; off = the old rows
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/weapons/realism.h"
#include "../../own/weapons/approach.h"
#include <algorithm>
#include "../../own/weapons/missiles/missile_reach.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "../test_plant.h"
static int g_fail = 0;
static void fail(const char* what, const std::string& row) { if (g_fail++ < 20) std::printf("FAIL %s: %s\n", what, row.c_str()); }
static std::string fmt(const char* f, double a = 0, double b = 0, double c = 0) { char t[240]; std::snprintf(t, sizeof t, f, a, b, c); return t; }

// the settings of bsp_ultra.ini as shipped (the test host has no settings reader of its own)
namespace ultra {
int IniInt(const char* section, const char*, int fallback) { return std::strcmp(section, "realism") == 0 ? 1 : fallback; }
float IniFloat(const char* section, const char* key, float fallback) {
    if (std::strcmp(section, "scale_fire") == 0 && std::strcmp(key, "torpedo_lead_cap") == 0) return 660.0f;
    return fallback;
}
}  // namespace ultra

constexpr float kKnot = 0.514444f, kMachine = 0.31f, kShown = 0.62f;
struct Shot { float range, swimSpeed; };                                    // a view of a class with `range` (realism::torpedoReach)
static float torpedoRange(float speed, float run) { return speed * (run / speed) * 0.6f; }   // shots/flight.cpp deriveTorpedoRange: speed x seconds x 0.6

static void openFire() {
    realism::Tables& t = realism::tables();
    const float table[realism::kTypes] = {0.8f, 0.75f, 0.75f, 0.7f};     // realism.py OPEN_FIRE
    for (int k = 0; k < realism::kTypes; ++k) t.openFire[k] = planted("open_full") ? 0.0f : table[k];
    t.loaded = true;
    using realism::typeOf;
    if (typeOf(true, false, false, false) != realism::kDestroyer || typeOf(false, true, false, false) != realism::kLightCruiser ||
        typeOf(false, true, true, false) != realism::kHeavyCruiser || typeOf(false, false, false, true) != realism::kBattleShip ||
        typeOf(false, false, false, false) != realism::kOtherType) fail("O1 ship types", "");
    if (realism::openFireShare(realism::kOtherType) != 1.0f) fail("O1 other ships keep the whole range", "");
    struct Gun { const char* name; float shownKm; realism::ShipType type; float lo, hi; };
    const Gun guns[] = {{"5 in/38", 10.3f, realism::kDestroyer, 7.0f, 10.0f}, {"12.7 cm/50", 11.4f, realism::kDestroyer, 7.0f, 10.0f},
                        {"Yamato 46 cm", 26.0f, realism::kBattleShip, 17.5f, 18.7f}, {"8 in/55", 18.0f, realism::kHeavyCruiser, 13.0f, 14.0f}};
    for (const Gun& g : guns) {
        const float range = g.shownKm * 500.0f, share = realism::openFireShare(g.type), open = range * share / 500.0f;   // machine m, shown km
        if (!(open >= g.lo && open <= g.hi)) fail("O1 open-fire distance", std::string(g.name) + fmt(": opens fire at %.2f km shown", open));
        const float near = range * share * realism::kHoldNear, far = range * share * realism::kHoldFar;
        if (!(near < far && far < range * share)) fail("O1 the captain holds inside the open-fire distance", g.name);
    }
    t.openFire[realism::kDestroyer] = 0.1f;
    if (realism::openFireShare(realism::kDestroyer) != 1.0f) fail("O1 a typo in the table counts as no row", "");
    t.openFire[realism::kDestroyer] = 0.8f;
    t.loaded = false;
    {   // H1: the distance is for the first shell; who is in a fight answers over the whole range
        const auto inFight = [](float now, float own, float target) { return !planted("no_answer") && realism::isInFight(now, own, target); };
        constexpr float kNever = -1.0e10f;
        if (realism::isInFight(500.0f, kNever, kNever) || realism::isInFight(500.0f, 439.0f, kNever) || realism::isInFight(5.0f, 400.0f, 400.0f)) fail("O2 no shot in the last minute is no fight", "");
        if (!inFight(500.0f, 441.0f, kNever) || !inFight(500.0f, kNever, 499.0f) || !inFight(500.0f, 500.0f, kNever)) fail("O2 a ship in a fight answers", "");
    }
    {   // H1: it waits for the open-fire distance only while it gets nearer; asked twice a second. Returns when it opens fire (or -1)
        const auto opens = [](float from, float closing, float nearest) {
            realism::Approach a;
            for (float now = 100.0f; now < 1300.0f; now += 0.5f) {
                const float d = std::max(nearest, from - closing * (now - 100.0f));
                if (d < 5750.0f) return now - 100.0f;
                if (!a.isWorthWaiting(7, now, d, 5750.0f) && !planted("silent_chase")) return now - 100.0f;
            }
            return -1.0f;
        };
        if (const float at = opens(8215.0f, 30.0f, 0.0f); !(at > 80.0f && at < 84.0f)) fail("O3 a ship that closes holds its fire to the distance", fmt("%.0f s", at));
        if (const float at = opens(8215.0f, 0.0f, 0.0f); !(at >= 29.0f && at < 32.0f)) fail("O3 a ship that cannot close opens fire", fmt("%.0f s", at));
        if (const float at = opens(8215.0f, 25.0f, 7760.0f); !(at >= 0.0f && at < 92.0f)) fail("O3 a chase that stops closing opens fire", fmt("%.0f s", at));
        realism::Approach a;
        a.isWorthWaiting(7, 100.0f, 8000.0f, 5750.0f);
        if (a.isWorthWaiting(7, 130.0f, 8000.0f, 5750.0f) || !a.isWorthWaiting(8, 131.0f, 8000.0f, 5750.0f) || !a.isWorthWaiting(8, 500.0f, 8000.0f, 5750.0f)) fail("O3 another target or a pause begins anew", "");
    }
    if (realism::openFireShare(realism::kDestroyer) != 1.0f) fail("O1 no table = the game's whole range", "");
    t.loaded = true;
}

struct Torp { int id; std::string name; float kn, runM, runS; std::string other; };
static std::vector<Torp> readTorpedoes(const char* path) {
    std::vector<Torp> out;
    std::ifstream in(path);
    std::string line;
    std::getline(in, line);
    while (std::getline(in, line)) {
        std::vector<std::string> c;
        std::stringstream ss(line);
        for (std::string f; std::getline(ss, f, '\t');) c.push_back(f);
        if (c.size() < 11) continue;
        out.push_back({std::atoi(c[0].c_str()), c[1], std::strtof(c[4].c_str(), nullptr), std::strtof(c[6].c_str(), nullptr), std::strtof(c[8].c_str(), nullptr), c[10]});
    }
    return out;
}
static void lead(const std::vector<Torp>& torps) {
    const float cap = planted("lead12") ? 12.0f : scale_fire::settings().torpedoLeadCap, target = 15.0f * kKnot;
    if (scale_fire::settings().torpedoLeadCap != 660.0f) fail("L1 the ini value is read", fmt("%.0f", scale_fire::settings().torpedoLeadCap));
    for (const Torp& t : torps) {
        const float seconds = 0.9f * t.runS, miss = (seconds - std::fmin(seconds, cap)) * target;
        if (miss >= 25.0f) fail("L1 lead", t.name + fmt(": %.0f s run, misses by %.0f m", seconds, miss));
    }
}
// "36 kn/40 km, 40 kn/32 km" -> the longest of the settings (km of history)
static bool longest(const std::string& other, float* kn, float* km) {
    bool any = false;
    for (const char* p = other.c_str(); *p;) {
        float k = 0, d = 0;
        if (std::sscanf(p, "%f kn/%f km", &k, &d) == 2) { if (!any || d > *km) { *kn = k; *km = d; } any = true; }
        const char* comma = std::strchr(p, ',');
        if (!comma) break;
        p = comma + 1;
    }
    return any;
}
static void settingsOfTorpedoes(const std::vector<Torp>& torps) {
    int pairs = 0;
    for (const Torp& t : torps) {
        float kn = 0, km = 0;
        if (!longest(t.other, &kn, &km)) continue;
        const float slowRun = std::fmax(km * 1000.0f * kMachine, 1500.0f), fastSpeed = t.kn * kKnot, slowSpeed = kn * kKnot;
        const Shot fast{torpedoRange(fastSpeed, t.runM), fastSpeed}, slow{torpedoRange(slowSpeed, slowRun), slowSpeed};
        if (!(slow.swimSpeed < fast.swimSpeed && slow.range >= fast.range)) {
            if (slow.range < fast.range) continue;                           // a faster second setting (Mark 15 45 kn / 5.5 km): not a long one
            fail("T1 the long setting is slower and longer", t.name);
        }
        if (slow.range <= fast.range) continue;
        ++pairs;
        realism::rememberLong(&fast, &slow);
        const float reach = realism::torpedoReach(&fast);
        if (reach != slow.range) fail("T1 the reach is the long run", t.name + fmt(": %.0f m, long run %.0f m", reach, slow.range));
        const float crew = fast.range * 0.9f, longLimit = realism::stretchedLimit(crew, fast.range, slow.range);
        const auto pick = [&](float way) { return planted("always_fast") ? realism::chooseSetting(way, crew, false, longLimit) : realism::chooseSetting(way, crew, true, longLimit); };
        if (pick(crew * 0.5f) != realism::Setting::kFast) fail("T1 near: the fast setting", t.name);
        if (pick((crew + longLimit) * 0.5f) != realism::Setting::kLong) fail("T1 beyond the fast run: the long setting", t.name + fmt(" at %.0f m", (crew + longLimit) * 0.5f));
        if (pick(longLimit * 1.05f) != realism::Setting::kNone) fail("T1 beyond the long run: no torpedo", t.name);
        if (!(longLimit > crew && longLimit <= slow.range)) fail("T1 the crew's share of the long run", t.name);
        const int gunA = 1, gunB = 2;
        realism::fireLong(&gunA, true);
        realism::fireLong(&gunB, false);
        if (!realism::firesLong(&gunA) || realism::firesLong(&gunB) || realism::firesLong(&t)) fail("T1 each tube keeps its own setting", t.name);
        realism::tables().longOf.clear();
    }
    if (pairs < 4) fail("T1 torpedoes with a long setting", fmt("%d", pairs));
    const Shot lone{3000.0f, 20.0f};
    if (realism::torpedoReach(&lone) != 3000.0f || realism::longOf(&lone) != nullptr) fail("T1 one setting: its own run", "");
}
static void submerged() {
    struct Sub { int id; const char* name; float maxKn, submergedKn; };           // maxKn: MaxSpeed in the game's class table
    const Sub subs[] = {{901, "Type XXI", 30.0f, 17.2f}, {902, "Akula", 33.05f, 35.0f}, {903, "Kilo", 29.16f, 17.0f}, {906, "Gato", 21.0f, 8.75f}};   // ids of the test
    realism::Tables& t = realism::tables();
    t.submerged.clear();
    if (!planted("global_only")) for (const Sub& s : subs) t.submerged[s.id] = planted("share_of_history") ? s.submergedKn * 1.5f : s.submergedKn;
    constexpr float kGlobal = 0.45f;
    for (const Sub& s : subs) {
        const float kn = s.maxKn * realism::submergedFactor(s.id, s.maxKn * kKnot, kGlobal);
        if (std::fabs(kn - s.submergedKn) > 0.05f) fail("S1 submerged speed of the class", std::string(s.name) + fmt(": %.1f kn, history %.1f kn", kn, s.submergedKn));
    }
    if (realism::submergedFactor(904, 10.0f, kGlobal) != kGlobal) fail("S1 a class without a row keeps the global factor", "");
    t.submerged[905] = 70.0f;
    if (realism::submergedFactor(905, 10.0f, kGlobal) != kGlobal) fail("S1 a wrong value keeps the global factor", "");
    t.loaded = false;
    if (realism::submergedFactor(901, 10.0f, kGlobal) != kGlobal) fail("S1 no table keeps the global factor", "");
    t.loaded = true;
}

static void sensors() {
    using realism::DayClock;
    const DayClock noon{12, 4, 8, 18, 22, 0.3f, 1.0f}, midnight{0, 4, 8, 18, 22, 0.3f, 1.0f}, dawn{6, 4, 8, 18, 22, 0.3f, 1.0f},
                   dusk{20, 4, 8, 18, 22, 0.3f, 1.0f}, fogNoon{12, 4, 8, 18, 22, 0.3f, 0.3f}, fogNight{1, 4, 8, 18, 22, 0.3f, 0.3f};
    const auto near = [](float a, float b) { return std::fabs(a - b) < 1e-4f; };
    auto& t = realism::tables();
    t.radarSize[42] = planted("shared_size") ? 0.65f : 0.36f;
    t.lookout[43] = planted("no_lookout") ? 1.0f : 1.25f;
    t.loaded = true;
    const float ring = planted("ring_full") ? 1.0f : realism::visionRing(1.0f, 42, fogNight);
    if (!near(ring, 0.09f) || !near(realism::visionRing(1, 42, dawn), 0.65f)) fail("E2 map vision", "");
    const float sizeSq = 0.65f * 0.65f;
    const float realKm = 28 * std::sqrt(sizeSq * realism::radarRatioSq(42, sizeSq));
    if (!near(realKm, 10.08f) || realism::radarRatioSq(43, sizeSq) != 1 || realism::visionRing(1, 42, noon) != 1)
        fail("E3 radar size and fallback", "");
    if (!realism::mainBattery(9000, 9000) || realism::mainBattery(4000, 9000)) fail("E4 secondary gun", "");
    const float fired = 100;
    DayClock flashNight = midnight, flashNoon = noon;
    flashNight.flashMost = flashNoon.flashMost = 2;
    if (realism::flashFactor(flashNight, 129.99f, fired) != 2 ||
        realism::flashFactor(flashNight, planted("flash_late") ? 129.0f : 130.0f, fired) != 1 ||
        realism::flashFactor(flashNoon, 101, fired) != 1 || realism::flashFactor(flashNight, 99, fired) != 1)
        fail("E4 artillery window", "");
    if (!near(realism::visionRing(1, 43, midnight), 0.375f) || realism::visionRing(1, 43, noon) != 1 ||
        !near(realism::visionRing(1, 42, midnight), 0.3f)) fail("E5 observer night lookout", "");
    const int radar = planted("radar_night") ? realism::kVision : realism::kRadar;   // the plant: radar cut like the lookouts
    if (!near(realism::sensorRangeFactor(realism::kVision, noon), 1.0f)) fail("E1 vision at noon", "");
    if (!near(realism::sensorRangeFactor(realism::kVision, midnight), 0.3f)) fail("E1 vision at midnight = NightVisibility", "");
    if (!near(realism::sensorRangeFactor(realism::kVision, dawn), 0.65f) || !near(realism::sensorRangeFactor(realism::kVision, dusk), 0.65f))
        fail("E1 vision half way through dawn and dusk", "");
    if (!near(realism::sensorRangeFactor(realism::kVision, fogNoon), 0.3f) || !near(realism::sensorRangeFactor(realism::kVision, fogNight), 0.09f))
        fail("E1 fog x night on vision", "");
    for (const DayClock* c : {&midnight, &fogNoon, &fogNight})
        if (realism::sensorRangeFactor(radar, *c) != 1.0f || realism::sensorRangeFactor(realism::kSonar, *c) != 1.0f) fail("E1 radar and sonar keep their range", "");
    // a script's own cut (SetSimplifiedReconMultiplier, on every sensor by the game) and the night: an eye gets the stronger one, once
    for (const float cut : {0.8f, 0.5f, 0.25f, 10.0f}) {
        DayClock both = midnight, day = noon;
        both.sensorCut = day.sensorCut = cut;
        if (!near(cut * realism::sensorRangeFactor(realism::kVision, both), cut > 1 ? cut * 0.3f : cut < 0.3f ? cut : 0.3f)) fail("E6 script cut at night", fmt("%.2f", cut));
        if (realism::sensorRangeFactor(realism::kVision, day) != 1.0f || realism::sensorRangeFactor(realism::kRadar, both) != 1.0f) fail("E6 script cut by day, radar", fmt("%.2f", cut));
    }
    const DayClock bad{0, 4, 8, 18, 22, 0.0f, 7.0f}, broken{0, 8, 4, 18, 22, 0.3f, 1.0f};
    if (realism::sensorRangeFactor(realism::kVision, bad) != 1.0f || realism::sensorRangeFactor(realism::kVision, broken) != 1.0f) fail("E1 bad clock values = no cut", "");
    const float sg = 8680.0f, lookouts = 11751.0f;                         // detection.tsv recon class USN44 BB, against a cruiser (ReconModifier 1)
    if (!(sg * realism::sensorRangeFactor(radar, midnight) > 2.0f * lookouts * realism::sensorRangeFactor(realism::kVision, midnight)))
        fail("E1 a radar ship sees at night more than twice as far as its lookouts", fmt("radar %.0f m, lookouts %.0f m", sg * realism::sensorRangeFactor(radar, midnight), lookouts * 0.3));
}

// B20.4: the captain's open-fire hold by night and weather (realism::holdShareInLight): inside what its lookouts see, never under 0.3
static void nightHold() {
    const auto hold = [](float f) { return planted("night_hold") ? 1.0f : realism::holdShareInLight(f); };   // the plant: the day hold at night
    if (hold(1.0f) != 1.0f || hold(0.95f) != 1.0f) fail("N1 day (and light haze) keeps the open-fire hold", "");
    const float yamatoOpen = 13029.0f * 0.7f, yamatoSeesBB = 11947.0f;   // machine m: Yamato open fire (0.7 x range), day vision vs BB (detection.tsv)
    for (float f : {0.3f, 0.45f, 0.65f, 0.09f}) {
        const float held = yamatoOpen * hold(f), seen = yamatoSeesBB * f;
        if (held > seen && hold(f) > realism::kLeastHold) fail("N1 the hold lies inside the lookouts' range", fmt("factor %.2f: held %.0f m, seen %.0f m", f, held, seen));
        if (hold(f) < realism::kLeastHold - 1e-6f) fail("N1 the hold is never under 0.3 of the open-fire distance", fmt("factor %.2f", f));
    }
    // rain and storm come as the script's cut (+74h), the engine's weather stays 1: noon with 0.85 / 0.65, midnight in a storm, a night whose script cuts to 0.25
    struct Now { float hour, cut, sees, held; };                          // sees: the stronger of dark (0.3) and cut; held: 1.1 x that, 0.3 to 1
    for (const Now& w : {Now{12, 1.0f, 1.0f, 1.0f}, {12, 0.85f, 0.85f, 0.935f}, {12, 0.65f, 0.65f, 0.715f}, {0, 1.0f, 0.3f, 0.33f}, {0, 0.65f, 0.3f, 0.33f}, {0, 0.25f, 0.25f, 0.3f}}) {
        const realism::DayClock c{w.hour, 4, 8, 18, 22, 0.3f, 1.0f, w.cut};
        const float sees = planted("storm_hold") ? realism::eyeShare(c) : realism::sightNow(c);   // the plant: as it was up to 25.12, a captain who does not know of the storm
        if (std::fabs(sees - w.sees) > 1e-5f || std::fabs(realism::holdShareInLight(sees) - w.held) > 1e-5f)
            fail("N2 the captain holds where his lookouts still see in this weather", fmt("hour %.0f, script cut %.2f: %.3f", w.hour, w.cut, sees));
    }
    if (realism::holdShareInLight(0.0f) != 1.0f || realism::holdShareInLight(5.0f) != 1.0f) fail("N1 a broken factor = the day hold", "");
}

// B20.4: the "can it hit" gate of the ship anti-ship missiles with the realism rows (missiles/missile_reach.h, [realism] missile_reach)
static void missileReach() {
    namespace rr = weapons::missile::reach;
    const bool on = realism::settings().missileReach && !planted("reach_old");   // the plant: the old rows
    struct Want { int vehicle; float cruise; const char* name; };
    const Want wants[] = {{970, 240, "Harpoon"}, {972, 245, "Tomahawk"}, {980, 510, "P-1000"}, {981, 270, "YJ-18"}, {983, 545, "P-700"}};   // realism missiles.tsv new_cruise
    const float radar = 12400.0f * 1.1f;                                   // modern surface radar vs a cruiser (detection.py 40 km real x 0.31), and a margin
    const rr::V ship{0, 9, 0}, still{0, 0, 0}, closing{0, 0, -15};
    for (const Want& w : wants) {
        const rr::Row* r = rr::rowOf(w.vehicle, on);
        if (!r) { fail("M1 every anti-ship missile has a row", w.name); continue; }
        if (std::fabs(r->speed - w.cruise) > 0.5f) fail("M1 the gate flies the realism speed", fmt("%.0f m/s", r->speed) + " " + w.name);
        if (!rr::canHit(w.vehicle, ship, rr::V{0, 0, radar}, still, on)) fail("M1 fired at a radar track", fmt("%.0f m", radar) + " " + w.name);
        if (!rr::canHit(w.vehicle, ship, rr::V{0, 0, 15000}, closing, on)) fail("M1 fired at a closing track at 15 km", w.name);
        if (rr::canHit(w.vehicle, ship, rr::V{0, 0, r->range * rr::kAntiShipMargin + 600}, still, on)) fail("M1 held past 0.85 x the reach", w.name);
        if (r->range > rr::kLauncherRange + 0.5f) fail("M1 the reach is not past the launcher's bullet Range (gunnery AI)", w.name);
    }
    if (rr::rowOf(973, true)->range != rr::rowOf(973, false)->range || rr::rowOf(970, false)->range != 9000.0f) fail("M1 SAM rows and the old rows unchanged", "");
    if (rr::canHit(970, ship, rr::V{0, 0, radar}, still, false)) fail("M1 the old rows (key off) are the game's: a Harpoon held under the radar track", "");
}

int main(int argc, char** argv) {
    if (argc < 2) { std::printf("usage: realism_test torpedoes.tsv [plant]\n"); return 2; }
    if (argc > 2) g_plant = argv[2];
    const std::vector<Torp> torps = readTorpedoes(argv[1]);
    if (torps.size() < 15) { std::printf("FAIL: only %zu torpedo rows read from %s\n", torps.size(), argv[1]); return 1; }
    const realism::Settings& s = realism::settings();
    if (!s.openFire || !s.torpedoSettings || !s.subSpeed || !s.sensorEnv) fail("the [realism] keys are read", "");
    openFire();
    lead(torps);
    settingsOfTorpedoes(torps);
    submerged();
    sensors();
    nightHold();
    missileReach();
    std::printf("realism: %zu torpedoes, open fire / lead / settings / submerged / sensors / night hold / missile reach, %d failed%s%s\n", torps.size(), g_fail, *g_plant ? ", plant " : "", g_plant);
    (void)kShown;
    return g_fail ? 1 : 0;
}
