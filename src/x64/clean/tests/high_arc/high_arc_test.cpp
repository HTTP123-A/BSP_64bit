// high_arc_test.cpp - guns that shoot over a hill (own/weapons/shots/high_arc.h, [scale_fire] high_arc) on a made-up coast, without the game: the way is
// chosen, the shell is flown in small steps against the ground, and it has to come down on the target. run.py builds and runs it, and builds it again with
// each planted fault in the headers.   high_arc_test MOUNTS.tsv
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include "own/menu/hud_aim.h"
#include "own/weapons/shots/high_arc.h"

namespace {
namespace ha = weapons::high_arc;
namespace ff = weapons::flat_fire;
using ha::Place;
using ha::Way;
int bad = 0, cases = 0;
void expect(const char* what, bool holds, const std::string& row = "") {
    ++cases;
    if (!holds) { std::printf("FAIL %s %s\n", what, row.c_str()); ++bad; }
}
std::string text(double v) { char b[32]; std::snprintf(b, sizeof b, "%.2f", v); return b; }
constexpr double kDegree = 0.017453292519943295;

// ---- the coast: the gun at 0, 9, 0 fires along +z; metres, under 0 = sea
using Ground = std::function<double(double z)>;
double slopeUp(double z) { return z < 3000 ? -20.0 : (z - 3000) * 0.07; }                    // 140 m up at 5 km: an even slope, the low arc stays over it
double shelf(double z) { return z < 3000 ? -20.0 : z < 3500 ? (z - 3000) * 0.32 : 160.0 - (z - 3500) * 0.04; }   // the target behind the edge of a shelf
double wall(double z) { return z > 4300 && z < 4800 ? 1500.0 : slopeUp(z); }                 // nothing gets over it and down again
double folds(double z) { return z < 3000 ? -20.0 : 4.0 + 1.5 * std::sin(z * 0.2); }          // flat land with folds of 1.5 m
double sea(double) { return -20.0; }

const Place kGun{0, 9, 0};
constexpr ha::Ballistics k76{915, 5704, false}, k14{730, 10931, false}, k14Reduced{730, 10931, true};      // a 76 mm dual purpose gun, a 14 inch gun
Place on(const Ground& g, double z) { return {0, std::fmax(g(z), 0.0) + 5.0, z}; }
ha::Choice way(const ha::Ballistics& gun, const Ground& g, const Place& to, double mostDegrees, bool wasUp = false, const std::function<bool(const ha::Arc&, double)>& isFree = {}) {
    return ha::choose(gun, kGun, to, wasUp, [&](double, double z, double& h) { h = g(z); return true; }, [=](double pitch) { return pitch <= mostDegrees * kDegree; },
                      [&](const ha::Arc& a, double metres) { return !isFree || isFree(a, metres); });
}
// where the shell comes down
struct Fall { double z, y, seconds; };
Fall fly(const Ground& g, double pitch, double speed, double targetZ) {
    if (!(speed > 0)) return {};                                             // no way was chosen: nothing is fired
    const double dt = 0.5 / speed;
    double t = 0, z = 0, y = kGun.y;
    for (;; t += dt) {
        z = speed * std::cos(pitch) * t;
        y = kGun.y + speed * std::sin(pitch) * t - 0.5 * ff::kG * t * t;
        if (y <= std::fmax(g(z), 0.0) || (std::fabs(z - targetZ) < 0.6 && y <= std::fmax(g(targetZ), 0.0) + 5.0)) return {z, y, t};
    }
}
bool lands(const Ground& g, const ha::Choice& c, double z, double within = 12.0) {
    const Fall f = fly(g, c.pitch, c.speed, z);
    return std::fabs(f.z - z) < within && std::fabs(f.seconds - c.seconds) < 0.6;
}

void ways() {
    ha::Choice c = way(k76, slopeUp, on(slopeUp, 5000), 80);
    expect("an even slope: the low arc is clear and is taken", c.way == Way::kLow && c.speed == 915, text(c.pitch / kDegree));
    expect("the low shell lands on the target", lands(slopeUp, c, 5000, 80.0));
    c = way(k76, shelf, on(shelf, 5200), 80);
    expect("behind the edge of a shelf: the 76 mm throws", c.way == Way::kHigh, text(c.pitch / kDegree));
    expect("the thrown shell stands between 45 degrees and the mount's most", c.pitch > 45 * kDegree && c.pitch <= 80 * kDegree, text(c.pitch / kDegree));
    expect("the thrown shell lands on the target at the time told", lands(shelf, c, 5200), text(fly(shelf, c.pitch, c.speed, 5200).z) + " m " + text(c.seconds) + " s");
    expect("a mount of 45 degrees cannot throw: no way", way(k76, shelf, on(shelf, 5200), 45).way == Way::kNone);
    expect("the low arc needs no lift", way(k76, slopeUp, on(slopeUp, 5000), 5).way == Way::kLow);
    expect("too near to throw: no way", way(k76, [](double z) { return z > 1000 && z < 1200 ? 90.0 : 5.0; }, {0, 10, 1500}, 80).way == Way::kNone);
    expect("a wall: no way", way(k76, wall, on(wall, 5000), 80).way == Way::kNone);
    expect("out of range of the speed: no way", way({200, 4000, false}, sea, {0, 5, 5000}, 80).way == Way::kNone);
    expect("folds of flat land do not lift the gun", way(k76, folds, on(folds, 5000), 80).way == Way::kLow);
    expect("open sea: low", way(k76, sea, {0, 5, 5000}, 80).way == Way::kLow);
    // a big gun's charge
    expect("a 14 inch gun behind the shelf: no way without another charge", way(k14, shelf, on(shelf, 5200), 45).way == Way::kNone);
    c = way(k14Reduced, shelf, on(shelf, 5200), 45);
    expect("a 14 inch gun with a reduced charge", c.way == Way::kReduced && c.speed < 730 && c.pitch < 45 * kDegree, text(c.pitch / kDegree));
    expect("its shell lands on the target", lands(shelf, c, 5200, 40.0), text(fly(shelf, c.pitch, c.speed, 5200).z));
    expect("a clear low arc keeps the full charge", way(k14Reduced, slopeUp, on(slopeUp, 5000), 45).way == Way::kLow);
}
void friends() {
    const auto lowIsShut = [](const ha::Arc& a, double) { return a.slope > 0.5; };
    expect("a ship of one's own side in the low arc: thrown over it", way(k76, slopeUp, on(slopeUp, 5000), 80, false, lowIsShut).way == Way::kHigh);
    expect("in every way: silent", way(k76, slopeUp, on(slopeUp, 5000), 80, false, [](const ha::Arc&, double) { return false; }).way == Way::kNone);
}
// a gun that is up needs more room before it comes down: at the edge it does not swing between the two
void steady() {
    double edge = 0;
    for (double h = 0; h < 200; h += 0.5) {
        const Ground g = [h](double z) { return z < 3000 ? -20.0 : z < 3300 ? h : 40.0; };
        if (way(k76, g, {0, 45, 5000}, 80).way != Way::kLow) { edge = h; break; }
    }
    expect("the ridge has an edge", edge > 1, text(edge));
    const auto at = [&](double h, bool wasUp) { return way(k76, [h](double z) { return z < 3000 ? -20.0 : z < 3300 ? h : 40.0; }, {0, 45, 5000}, 80, wasUp).way; };
    expect("just under the edge: a low gun stays low, a high one stays up", at(edge - 2, false) == Way::kLow && at(edge - 2, true) == Way::kHigh, text(edge));
    expect("well under the edge it comes down", at(edge - 9, true) == Way::kLow);
}
void barrel() {
    const double d = 5200, up = on(shelf, d).y - kGun.y;
    const ha::Choice high = way(k76, shelf, on(shelf, d), 80), r = way(k14Reduced, shelf, on(shelf, d), 45);
    ha::Choice c = ha::alongBarrel(k76, high.way, high.speed, d, up, high.pitch + 0.008);
    expect("laid to throw, the barrel is up: the shell is thrown", c.way == Way::kHigh && c.speed == high.speed, text(c.speed));
    c = ha::alongBarrel(k76, high.way, high.speed, d, up, 0.05);
    expect("laid to throw, the barrel is still down: the full speed", c.way == Way::kLow && c.speed == 915, text(c.speed));
    c = ha::alongBarrel(k76, Way::kLow, 915, d, up, high.pitch);
    expect("laid low: never thrown", c.way == Way::kLow, text(c.speed));
    for (const double error : {-0.08, 0.0, 0.08}) {                          // the crew's error of the aim is larger than the step from low to reduced
        c = ha::alongBarrel(k14Reduced, r.way, r.speed, d, up, r.pitch + error);
        expect("a reduced charge is in the gun, wherever the barrel stands", c.way == Way::kReduced && c.speed == r.speed, text(error));
        c = ha::alongBarrel(k14Reduced, Way::kLow, 730, d, up, r.pitch + error);
        expect("a full charge is in the gun", c.way == Way::kLow && c.speed == 730, text(error));
    }
}
// how often the ground is asked: the longest way of a big gun, and one where every way is shut
void looks() {
    int asked = 0, most = 0;
    const auto count = [&](const ha::Ballistics& gun, const Ground& g, double z, double mostDegrees) {
        asked = 0;
        ha::choose(gun, kGun, on(g, z), false, [&](double, double at, double& h) { ++asked; h = g(at); return true; }, [=](double p) { return p <= mostDegrees * kDegree; },
                   [](const ha::Arc&, double) { return true; });
        most = asked > most ? asked : most;
    };
    count(k14Reduced, sea, 10500, 45); count(k14Reduced, slopeUp, 5000, 45); count(k14Reduced, shelf, 5200, 45); count(k14Reduced, wall, 5000, 45);
    count(k76, shelf, 5200, 80); count(k76, wall, 5000, 80); count(k76, folds, 5500, 80);
    std::printf("high_arc: the ground is asked %d times at most\n", most);
    expect("a few looks at the ground", most <= 200, std::to_string(most));
}
// the point where a ship will be is not a place on land, also when it lies on a shore (own/menu/hud_aim.h)
void leads() {
    expect("no lead before the first aim", !hud_aim::isLead(0, 0, 0));
    hud_aim::noteLead(true, 10, 5, 3000);
    expect("the lead of a ship", hud_aim::isLead(10, 5, 3000) && !hud_aim::isLead(10, 5, 3001));
    hud_aim::noteLead(false, 10, 5, 3000);
    expect("the same place, aimed at itself", !hud_aim::isLead(10, 5, 3000));
}
// The fault the owner saw: a flat shell was held at the elevation of its Range on flat water
void uphill() {
    const Place to = on(slopeUp, 5000);
    ha::Arc low;
    expect("the low arc reaches", ha::arcTo(5000, to.y - kGun.y, 915, false, &low));
    const float aimed = static_cast<float>(std::atan(low.slope)), sight = static_cast<float>(std::atan2(to.y - kGun.y, 5000));
    const float old = ff::clampedPitch(aimed, 915, 5704), now = ha::pitchOverSight(aimed, sight, 915, 915, 5704);
    expect("before: the shell strikes the slope hundreds of metres short", fly(slopeUp, old, 915, 5000).z < 4500, text(fly(slopeUp, old, 915, 5000).z));
    expect("now: it reaches the bunker 145 m up", std::fabs(fly(slopeUp, now, 915, 5000).z - 5000) < 80, text(fly(slopeUp, now, 915, 5000).z));
    expect("the Range stays a limit: far above the line of sight is held", ha::pitchOverSight(sight + 0.2f, sight, 915, 915, 5704) < sight + 0.04f);
    // the family's slower shell, it has to be laid higher by the difference of the two arcs, not of the two whole elevations
    ha::Arc slow;
    ha::arcTo(5000, to.y - kGun.y, 760, false, &slow);
    const float other = ha::pitchOverSight(aimed, sight, 915, 760, 5704);
    expect("a slower shell of the family at the bunker", std::fabs(other - std::atan(slow.slope)) < 0.001, text(other / kDegree) + " " + text(std::atan(slow.slope) / kDegree));
    // on the level the old rule and the new one are the same number, to the bit
    for (const float speed : {760.0f, 915.0f}) for (float p = -0.05f; p < 0.3f; p += 0.0013f) {
        const float a = ff::clampedPitch(ff::repitched(p, 915, speed), speed, 5704), b = ha::pitchOverSight(p, 0.0f, 915, speed, 5704);
        if (std::memcmp(&a, &b, sizeof a) != 0) { expect("level: as before", false, text(p)); return; }
    }
    expect("level: as before", true);
}
// the mounts of the game's data: which can throw at three quarters of their range
void mounts(const char* path) {
    std::ifstream f(path);
    std::string line;
    int up = 0, all = 0, wrong = 0, atFull = 0;
    while (std::getline(f, line)) {
        std::istringstream s(line);
        double device, bullet, most, speed, range;
        if (line.empty() || line[0] == '#' || !(s >> device >> bullet >> most >> speed >> range) || speed * speed <= range * ff::kG) continue;
        ++all;
        const auto shut = [](const ha::Arc& a, double) { return a.slope > 0.5; };
        const bool throws = way({speed, range, false}, sea, {0, 9, range * 0.75}, most, false, shut).way == Way::kHigh;
        up += throws;
        wrong += throws != (most >= 66.0);                                   // 0.75 of the range needs 65.7 degrees
        atFull += way({speed, range, false}, sea, {0, 9, range * 0.99}, most, false, shut).way == Way::kHigh;
    }
    std::printf("high_arc: of %d mounts of the data %d can throw at 3/4 of their range, %d at 0.99 of it\n", all, up, atFull);
    expect("a mount throws exactly when it lifts that far", all > 100 && up > 20 && up < all && wrong == 0, std::to_string(wrong));
}
}  // namespace
int main(int count, char** words) {
    ways(); friends(); steady(); barrel(); looks(); leads(); uphill();
    if (count > 1) mounts(words[1]); else expect("MOUNTS.tsv is given", false);
    std::printf(bad ? "high_arc: %d of %d checks FAILED\n" : "high_arc: %d wrong of %d checks\n", bad, cases);
    return bad ? 1 : 0;
}
