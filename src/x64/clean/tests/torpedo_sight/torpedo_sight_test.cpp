// torpedo_sight_test.cpp - offline test of own/weapons/torpedo_sight.h ([realism] torpedo_wake / torpedo_detect). No game, no install.
//   torpedo_sight_test [plant]      exit 0 = every check holds; a plant breaks one rule on purpose and must exit 1
//   W1 drives: Mk 14 / Mk 15 / Mk 13 / Type 91 steam, Type 93 / Type 95 / 53-65K faint, Mk 24 / USET-80 electric, long clones (11xx) as their
//      fast bullet, an unknown bullet steam; the trail: steam keeps it, faint only for its launch seconds, electric never
//   D1 ranges (machine m): a destroyer's lookouts see a steam wake by day at 450-700 m = 15-40 s before a 46 kn torpedo arrives; an oxygen wake
//      at most 0.35 of that, an electric one under 80 m; by night (NightVisibility 0.3) under 0.45 of the day; IJN lookouts by night beyond
//      USN ones; a battleship's lookouts see farther than a destroyer's, a PT boat's less; a submerged boat has no lookouts; destroyer and
//      submarine sonar hear any torpedo (electric too, by night) at their range, a battleship (no sonar) does not hear an electric one
//   D2 the list: an enemy torpedo far away is unknown, known once a ship of the side is near, still known after it ran away (tracked); own
//      torpedoes are known; a shot not in the list is not tracked; a torpedo not reported for 1 s is gone; without judging all are known;
//      the map list of a side holds its own and the known enemy ones
//   W2 the strips of a wake that leaves none (24.12, IJN06: the frame's job pool ran over): 75 oxygen torpedoes for 60 s at 56 frames/s, then 10 s with
//      the clock standing: never more than 4 strips each (its first two that fade, the two that wait), no strip drawn after the launch seconds, and a
//      torpedo allowed its trail again draws again
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/weapons/torpedo_sight.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace ultra {
int IniInt(const char* section, const char*, int fallback) { return std::strcmp(section, "realism") == 0 ? 1 : fallback; }
float IniFloat(const char*, const char*, float fallback) { return fallback; }
}  // namespace ultra

#include "../test_plant.h"
static int g_fail = 0;
static void check(bool ok, const char* what, double a = 0, double b = 0) { if (!ok && g_fail++ < 30) std::printf("FAIL %s (%.1f, %.1f)\n", what, a, b); }

using namespace torpedo_sight;
constexpr float kKnot = 0.514444f;
static Drive drive(int bullet) { return planted("one_drive") ? Drive::kSteam : driveOfBullet(bullet); }
static Light day() { return Light{1.0f, 1.0f, 100.0f}; }
static Light night() { return Light{planted("no_night") ? 1.0f : 0.3f, 1.0f, 100.0f, true}; }
static Observer ship(int classId, int side, float x = 0, float z = 0, float y = 0) { return Observer{x, y, z, side, classId}; }
static float sight(const Observer& o, Drive d, const Light& l) { return sightRange(o, d, l); }

// an effect with two Autostart strips as the game runs it: updateAllParts (src/game effects point_effect.h) and updateFoam (own/effects/foam_trail.cpp)
// with the numbers of MuzzleTorpedoTravelUnderwater: starts after 0.15 s, a stopped one is a part for 1.5 s more, or 12 s when it has drawn
struct Strip { bool isWaiting = true, isRunning = true, hasTrail = false; float startTime = 0, idleTime = 0, fades = 0; };
struct Wake {
    Strip* place[2] = {};
    std::vector<Strip*> fading;
    void stop(int i) { Strip* s = place[i]; s->isRunning = s->isWaiting = false; fading.push_back(s); place[i] = nullptr; }
    void update(float dt) {
        for (auto& p : place) if (!p) p = new Strip;
        for (size_t i = 0; i < fading.size();) if (fading[i]->hasTrail ? fading[i]->fades > 12.0f : fading[i]->idleTime > 1.5f) { delete fading[i]; fading[i] = fading.back(); fading.pop_back(); } else ++i;
        for (Strip* s : place) if (s->isWaiting && (s->startTime += dt) > 0.15f) s->isWaiting = false, s->hasTrail = true;
        for (Strip* s : fading) (s->hasTrail ? s->fades : s->idleTime) += dt;
    }
    int strips() const { return 2 + static_cast<int>(fading.size()); }
    bool draws() const { return place[0]->hasTrail || place[1]->hasTrail; }
    ~Wake() { for (Strip* s : place) delete s; for (Strip* s : fading) delete s; }
};
static void takeTrail(Wake& w) {
    if (planted("stop_every_frame")) { for (int i = 0; i < 2; ++i) if (w.place[i]) w.stop(i); return; }     // as it was up to 24.12
    if (planted("never_stop")) return;
    const auto place = [&w](int32_t i) { return w.place[i]; };
    leaveNoTrail(place, 2, [&w](Strip* s) { w.stop(w.place[0] == s ? 0 : 1); });
}
static void testStrips() {
    constexpr int kTorpedoes = 75, kPool = 10000;
    static Wake wakes[kTorpedoes], electric;
    const float dt = 1.0f / 56.0f;
    int most = 0; bool drawsLate = false, electricDraws = false;
    for (int frame = 0; frame < 70 * 56; ++frame) {
        const float step = frame < 60 * 56 ? dt : 0.0f, run = static_cast<float>(frame) * dt;
        int all = 0;
        for (Wake& w : wakes) {
            if (!keepsTrail(Drive::kFaint, run)) takeTrail(w);
            w.update(step); all += w.strips();
            drawsLate |= run > kFaintTrailSeconds + 1.0f && w.draws();
        }
        if (!keepsTrail(Drive::kElectric, run)) takeTrail(electric);
        electric.update(step); electricDraws |= electric.draws();
        most = all > most ? all : most;
    }
    check(most <= 4 * kTorpedoes, "W2 at most 4 strips for each torpedo; all together, the pool", most, kPool);
    check(!drawsLate && !electricDraws, "W2 no strip draws after the launch seconds, none of an electric torpedo");
    for (int frame = 0; frame < 20; ++frame) electric.update(dt);
    check(electric.draws(), "W2 a wake that is let go draws again");
}

int main(int argc, char** argv) {
    if (argc > 1) g_plant = argv[1];
    // W1
    check(drive(65) == Drive::kSteam && drive(62) == Drive::kSteam && drive(63) == Drive::kSteam && drive(69) == Drive::kSteam, "W1 steam torpedoes");
    check(drive(67) == Drive::kFaint && drive(70) == Drive::kFaint && drive(191) == Drive::kFaint, "W1 oxygen torpedoes faint");
    check(drive(4) == Drive::kElectric && drive(192) == Drive::kElectric, "W1 electric torpedoes");
    check(drive(1167) == Drive::kFaint && drive(1165) == Drive::kSteam, "W1 long clones as their fast bullet");
    check(drive(555) == Drive::kSteam, "W1 an unknown bullet is steam");
    check(keepsTrail(Drive::kSteam, 100.0f) && keepsTrail(Drive::kFaint, 1.0f) && !keepsTrail(Drive::kFaint, 10.0f) && !keepsTrail(Drive::kElectric, 0.0f), "W1 trails");

    testStrips();

    // D1
    const Observer dd = ship(kDestroyer, 0), bb = ship(kBattleShip, 0), pt = ship(kTorpedoBoat, 0), ddIjn = ship(kDestroyer, 1);
    const Observer subUp = ship(kSubmarine, 0), subDown = ship(kSubmarine, 0, 0, 0, -20.0f);
    const float steam = sight(dd, drive(65), day()), oxygen = sight(dd, drive(67), day()), electric = sight(dd, drive(4), day());
    const float speed = 46.0f * kKnot;                                     // Mk 14 in the realism tables (historical knots, machine m/s)
    check(steam >= 450.0f && steam <= 700.0f, "D1 DD sees a steam wake by day at 450-700 m", steam);
    check(steam / speed >= 15.0f && steam / speed <= 40.0f, "D1 warning 15-40 s", steam / speed);
    check(oxygen <= 0.35f * steam, "D1 oxygen wake at most 0.35 of steam", oxygen, steam);
    check(electric < 80.0f, "D1 electric wake under 80 m", electric);
    const float steamNight = sight(dd, Drive::kSteam, night());
    check(steamNight < 0.45f * steam, "D1 by night under 0.45 of the day", steamNight, steam);
    check(sight(ddIjn, Drive::kSteam, night()) > steamNight, "D1 IJN lookouts by night beyond USN", sight(ddIjn, Drive::kSteam, night()), steamNight);
    check(sight(bb, Drive::kSteam, day()) > steam && sight(pt, Drive::kSteam, day()) < steam, "D1 BB farther, PT nearer than DD");
    check(sight(subDown, Drive::kSteam, day()) == 0.0f && sight(subUp, Drive::kSteam, day()) > 0.0f, "D1 submerged boat: no lookouts");
    check(detects(dd, 880.0f, 0.0f, Drive::kElectric, night()) && detects(subDown, 0.0f, 1080.0f, Drive::kElectric, night()), "D1 sonar hears an electric torpedo by night");
    check(!detects(bb, 300.0f, 0.0f, Drive::kElectric, day()), "D1 BB has no sonar");
    check(sight(dd, Drive::kSteam, Light{1.0f, 1.0f, 500.0f}) < steam, "D1 a rough sea hides wakes");
    check(sight(dd, Drive::kSteam, Light{1.0f, 0.5f, 100.0f}) < steam, "D1 weather hides wakes");

    // the light of the mission's clock: rain and storm are the script's cut (0.85 / 0.65), the engine's weather stays 1; the stronger of dark and cut counts
    struct Now { float hour, cut, share; };
    for (const Now& w : {Now{12, 1.0f, 1.0f}, {12, 0.85f, 0.85f}, {12, 0.65f, 0.65f}, {0, 1.0f, 0.3f}, {0, 0.65f, 0.3f}, {0, 0.15f, 0.15f}}) {
        Light l = lightOf(realism::DayClock{w.hour, 4, 8, 18, 22, 0.3f, 1.0f, planted("no_storm") ? 1.0f : w.cut});
        l.waveHeight = 0.0f;
        const float seen = sight(dd, Drive::kSteam, l), most = sight(dd, Drive::kSteam, Light{});
        check(std::fabs(seen - most * w.share) < 0.1f, "D1 lookouts in rain and storm", seen, most * w.share);
        check(l.night == (w.hour == 0), "D1 the light knows the night", w.hour);
    }

    // D2
    store().tracks.clear(); store().judged = -1.0f;
    const void* const key = reinterpret_cast<const void*>(uintptr_t{0x1234500u});   // a torpedo object (its key)
    float now = 10.0f;
    report(key, 1, 3000.0f, -1.0f, 0.0f, -1.0f, 0.0f, drive(67), now);
    check(knownTo(0, key) == Known::kKnown, "D2 without judging every torpedo is known");
    Observer fleet[2] = {ship(kDestroyer, 0, 0, 0), ship(kBattleShip, 0, 200.0f, 0)};
    const auto look = [&](float t) { if (planted("see_all")) for (auto& [k, tr] : store().tracks) tr.known = 7; judge(fleet, 2, day(), t); };
    look(now);
    check(knownTo(0, key) == Known::kUnknown, "D2 a far enemy torpedo is unknown");
    check(knownTo(1, key) == Known::kKnown, "D2 own torpedo known");
    check(knownTo(0, reinterpret_cast<const void*>(uintptr_t{0x777u})) == Known::kNotTracked, "D2 another shot is not tracked");
    now += 1.0f; report(key, 1, 200.0f + 150.0f, -1.0f, 0.0f, -1.0f, 0.0f, drive(67), now); look(now);   // 150 m from the battleship: inside its sight
    check(knownTo(0, key) == Known::kKnown, "D2 known when near");
    now += 0.5f; report(key, 1, -2000.0f, -1.0f, 0.0f, -1.0f, 0.0f, drive(67), now);
    if (planted("no_latch")) store().tracks[key].known = sideBit(1);
    look(now);
    check(knownTo(0, key) == Known::kKnown, "D2 still known after it ran away");
    Shown shown[8];
    report(reinterpret_cast<const void*>(uintptr_t{0x2000u}), 0, 50.0f, -1.0f, 50.0f, 1.0f, 0.0f, Drive::kSteam, now);
    report(reinterpret_cast<const void*>(uintptr_t{0x3000u}), 1, 9000.0f, -1.0f, 0.0f, 1.0f, 0.0f, Drive::kSteam, now); look(now);
    check(shownTo(0, shown, 8) == 2, "D2 the map of side 0: own + known enemy", shownTo(0, shown, 8));
    now += 1.5f; look(now);
    check(store().tracks.empty(), "D2 a torpedo not reported for 1 s is gone", static_cast<double>(store().tracks.size()));

    std::printf("machine metres, eye 15 m reference; steam / faint / electric; warning at 46 kn (%.1f m/s)\n", speed);
    const struct { const char* name; Observer o; } rows[] = {{"DD (USN)", dd}, {"DD (IJN)", ddIjn}, {"BB", bb}, {"CA/CL", ship(kCruiser, 0)}, {"CV", ship(kCarrier, 0)},
        {"PT", pt}, {"SS surfaced", subUp}, {"SS submerged", subDown}, {"cargo", ship(kCargo, 0)}};
    for (const auto& r : rows) {
        const float s = sonarRange(r.o);
        std::printf("  %-13s day %4.0f / %3.0f / %3.0f  night %4.0f / %3.0f / %3.0f  sonar %4.0f  (warning steam day %4.1f s)\n", r.name,
                    sight(r.o, Drive::kSteam, day()), sight(r.o, Drive::kFaint, day()), sight(r.o, Drive::kElectric, day()),
                    sight(r.o, Drive::kSteam, night()), sight(r.o, Drive::kFaint, night()), sight(r.o, Drive::kElectric, night()), s,
                    detectRange(r.o, Drive::kSteam, day()) / speed);
    }
    std::printf("torpedo_sight: %s\n", g_fail ? "FAIL" : "all hold");
    return g_fail ? 1 : 0;
}
