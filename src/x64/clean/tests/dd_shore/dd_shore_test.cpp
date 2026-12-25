// dd_shore_test.cpp - destroyers and the shore ([ddshore], own/ai/dd_shore.h, own/ai/gunnery_candidates.h) on a small made-up coast, without the game:
// a ship's guns get candidates in the order of the gunnery AI, refuse them as the game's guns do (range, arc, line of fire), and the crew fires at what is
// left. run.py builds and runs it, and builds it again with each planted fault in the two headers. The gun crew itself (6DEF30, 6DF520) and the line
// of fire (729670) are held against the exe by linux/crews.sh.
#include <cstdarg>
#include <cstdio>
#include <functional>
#include <vector>
#include "own/ai/dd_shore.h"
#include "own/ai/gunnery_candidates.h"

namespace ultra { int IniInt(const char*, const char*, int v) { return v; } float IniFloat(const char*, const char*, float v) { return v; } }
namespace x32 { void glog(const char*, ...) {} }

namespace {
using ddshore::Place;
int bad = 0, cases = 0;
void expect(const char* what, int got, int want) {
    ++cases;
    if (got != want) { std::printf("FAIL %s: %d, want %d\n", what, got, want); ++bad; }
}

// ---- the coast: the ship at 0, 0; the shore from z = 3000 on
using Ground = std::function<double(double x, double z)>;                  // metres; under 0 = sea
double flatShore(double, double z) { return z < 3000 ? -20.0 : 6.0; }      // as Wolmi-do: 6 m high
double lowRidge(double x, double z) { return z > 2500 && z < 2700 ? 15.0 : flatShore(x, z); }
double hill(double x, double z) { return z > 2500 && z < 2900 ? 400.0 : flatShore(x, z); }

enum Kind { kShip = 6, kPlane = 15, kFort = 27 };
struct Target { const char* name; int kind; Place at; int rank; float secondsToArrive; };
struct Gun {
    int category; double range, speed, facing, halfArc;                    // 5 = flak, 6 = dual purpose, 3 = medium artillery; radians from +z
    int bearing(const Target& t) const { return std::fabs(std::atan2(t.at.x, t.at.z) - facing) <= halfArc; }
};
constexpr Place kMuzzle{0, 12, 0};
bool hitsGround(const Ground& ground, const Place& to) {                   // 72CDD0: the straight line from the muzzle to 5 m above the target
    const Place end{to.x, std::max(to.y + 5.0, 5.0), to.z};
    for (double t = 0; t <= 1.0; t += 0.001)
        if (ground(end.x * t, end.z * t) > kMuzzle.y + (end.y - kMuzzle.y) * t) return true;
    return false;
}
struct Scene {
    Ground ground = flatShore;
    bool enabled = true, friendOnLine = false;
    bool accepts(const Gun& gun, const Target& t) const {
        const bool land = ddshore::isOnLand([&t](int kind) { return kind == t.kind; });
        if (gun.category == 5 && t.kind != kPlane) return false;           // flak does not rank ships and the shore (run.py part 1)
        if (std::hypot(t.at.x, t.at.y - kMuzzle.y, t.at.z) > gun.range || !gun.bearing(t)) return false;
        if (gun.category == 3 || t.kind == kPlane) return true;            // no line of fire asked (729560)
        const bool way = !hitsGround(ground, t.at) || (enabled && gun.category == 6 && land &&
            ddshore::shellClears([this](double x, double z, double& h) { h = ground(x, z); return true; }, kMuzzle, t.at, gun.speed, 9.81));
        return way && !friendOnLine;
    }
};
// what each gun of a group fires at (null = silent): UnitGunneryAi_Tick for one category: ranked targets, then the captain's
std::vector<const Target*> decide(const Scene& scene, const std::vector<Gun>& guns, const std::vector<const Target*>& seen, const Target* ordered, int cap = 99) {
    game::ai::GunneryCandidates<const Target> candidates;
    for (const Target* t : seen) candidates.addRanked(t, static_cast<float>(t->at.z), [](const Target* x) { return x->rank; });
    const int ranked = candidates.count();
    if (ordered) candidates.add(ordered, 0);
    int attackers = 0;
    if (scene.enabled && guns[0].category == 6 && ordered && ddshore::isOnLand([ordered](int kind) { return kind == ordered->kind; }))
        attackers = candidates.putFirst(ranked, [](const Target* t) { return ddshore::planeAttacks(ddshore::settings(), t->kind == kPlane, t->secondsToArrive); });
    const int count = candidates.count();
    std::vector<int> engaged(static_cast<size_t>(count) + 1);
    std::vector<const Target*> fire;
    for (const Gun& gun : guns) {
        const int best = ddshore::pickTarget(count, attackers, [&](int i) { return scene.accepts(gun, *candidates[count - 1 - i].target); }, engaged.data(), cap, false);
        if (best >= 0) ++engaged[static_cast<size_t>(best)];
        fire.push_back(best >= 0 ? candidates[count - 1 - best].target : nullptr);
    }
    return fire;
}
int at(const std::vector<const Target*>& fire, const Target& t) { int n = 0; for (const Target* f : fire) n += f == &t; return n; }

const Gun kBow{6, 5158, 792, 0, 2.5}, kStern{6, 5158, 792, 3.14159, 1.0}, kFlak{5, 4000, 850, 0, 3.2}, kCruiser{3, 9000, 760, 0, 2.5};   // 5"/38, 40 mm, 6 inch
const std::vector<Gun> kDestroyer(5, kBow);
const Target fort{"fort", kFort, {0, 6, 3200}, 18, 1000}, farFort{"far fort", kFort, {0, 6, 6000}, 18, 1000}, buried{"buried fort", kFort, {0, 0, 3200}, 18, 1000}, 
    ship{"ship", kShip, {800, 5, 2000}, 9, 1000}, bomber{"dive bomber", kPlane, {300, 900, 2500}, 2, 25}, second{"second bomber", kPlane, {-300, 900, 2600}, 2, 30},
    scout{"scout far away", kPlane, {0, 2000, 3500}, 2, 1000};

void accepts() {
    Scene s;
    expect("land in range: five guns fire", at(decide(s, kDestroyer, {}, &fort), fort), 5);
    expect("land in range, not ordered but seen", at(decide(s, kDestroyer, {&fort}, nullptr), fort), 5);
    expect("land out of range", at(decide(s, kDestroyer, {}, &farFort), farFort), 0);
    expect("land out of the arc of the stern gun", at(decide(s, {kBow, kStern}, {}, &fort), fort), 1);
    expect("flak never fires at land", at(decide(s, {kFlak}, {}, &fort), fort), 0);
    s.ground = lowRidge;
    expect("low ridge: the shell flies over it", at(decide(s, kDestroyer, {}, &fort), fort), 5);
    s.friendOnLine = true;
    expect("low ridge, a friend in between", at(decide(s, kDestroyer, {}, &fort), fort), 0);
    s.friendOnLine = false; s.enabled = false;
    expect("low ridge, switch off: the game refuses", at(decide(s, kDestroyer, {}, &fort), fort), 0);
    s.enabled = true; s.ground = hill;
    expect("behind a hill: no fire", at(decide(s, kDestroyer, {}, &fort), fort), 0);
    expect("behind a hill: the cruiser is not asked", at(decide(s, {kCruiser}, {}, &fort), fort), 1);
    Scene stock; stock.enabled = false;
    expect("switch off, fort on the ground: the game fires", at(decide(stock, kDestroyer, {}, &fort), fort), 5);
    expect("switch off, fort 6 m under the ground: the game refuses (PW04 until 24.12)", at(decide(stock, kDestroyer, {}, &buried), buried), 0);
}
void planes() {
    Scene s;
    auto f = decide(s, kDestroyer, {&fort, &bomber}, &fort);
    expect("a plane attacks a ship ordered to the shore: all dual-purpose guns", at(f, bomber), 5);
    f = decide(s, kDestroyer, {&fort, &bomber, &second}, &fort, 2);
    expect("two planes, two guns each: the fifth gun stays on planes", at(f, bomber) + at(f, second), 5);
    expect("two planes: both under fire", at(f, bomber) >= 2 && at(f, second) >= 2, 1);
    f = decide(s, kDestroyer, {&fort, &scout}, &fort);
    expect("a scout that does not come: the shore goes on", at(f, fort), 5);
    f = decide(s, {kBow, kStern}, {&fort, &bomber}, &fort);
    expect("a gun that cannot bear on the plane stays silent or fires at the shore, never both", at(f, bomber) + at(f, fort), 1);
    f = decide(s, {kFlak, kFlak}, {&bomber}, &fort);
    expect("flak on the plane as ever", at(f, bomber), 2);
    f = decide(s, kDestroyer, {&ship, &bomber}, &ship);
    expect("ordered at a ship: the game's order stays", at(f, ship), 5);
    f = decide(s, kDestroyer, {&ship, &fort}, &fort);
    expect("a ship near by does not take the guns from the ordered shore", at(f, fort), 5);
    s.enabled = false;
    f = decide(s, kDestroyer, {&fort, &bomber}, &fort);
    expect("switch off: the captain's target first, as the game", at(f, fort), 5);
}
void shell() {
    const auto sea = [](double, double, double&) { return false; };
    expect("no ground at all: free", ddshore::shellClears(sea, {0, 10, 0}, {0, 10, 4000}, 792, 9.81), 1);
    expect("too far for the shell", ddshore::shellClears(sea, {0, 10, 0}, {0, 10, 4000}, 150, 9.81), 0);
    const double way = 3000, v = 300, angle = 0.5 * std::asin(9.81 * way / (v * v)), top = way / 4 * std::tan(angle);   // the parabola's top is known
    const auto wall = [&](double above) { return [=](double, double z, double& h) { h = z > 1450 && z < 1550 ? 10 + top + above : -5; return true; }; };
    expect("a wall 6 m under the top of the way", ddshore::shellClears(wall(-6), {0, 10, 0}, {0, 10, way}, v, 9.81), 1);
    expect("a wall 1 m under it: too close", ddshore::shellClears(wall(-1), {0, 10, 0}, {0, 10, way}, v, 9.81), 0);
    const auto mound = [](double, double z, double& h) { h = z > 2940 ? 40 : -5; return true; };
    expect("the mound of the battery itself", ddshore::shellClears(mound, {0, 10, 0}, {0, 10, 3000}, 792, 9.81), 1);
}
void trace() {
    ddshore::Tally t;
    for (int i = 0; i < 5000; ++i) t.add(7, ddshore::kAsked);
    for (int i = 0; i < 3; ++i) t.add(7, ddshore::kShot);
    for (uint32_t i = 100; i < 200; ++i) t.add(i, ddshore::kShot);         // more targets than places: no harm
    expect("every question is counted", static_cast<int>(t.of(7, ddshore::kAsked)), 5000);
    expect("shots", static_cast<int>(t.of(7, ddshore::kShot)), 3);
    int lines = 0;
    const auto write = [&lines](const char*) { ++lines; };
    t.report(100, write); expect("a line per target", lines, 24);
    t.report(110, write); expect("nothing 10 s later", lines, 24);
    t.report(131, write); expect("again after 30 s", lines, 48);
    t.report(5, write); expect("a new mission starts at 0", lines, 72);
}
}  // namespace

int main() {
    accepts(); planes(); shell(); trace();
    std::printf("dd_shore rule: %d cases, %d wrong\n", cases, bad);
    return bad ? 1 : 0;
}
