#include "../feature_bounds.h"
#include "../../own/ai/helm_math.h"

// Supply only the data and engine queries used by the production functions.
using s32 = int;
constexpr float kTwoPi = 6.283185307f;
enum Gear { kAhead, kAstern };
struct Point {
    float x, y;
    Point operator+(Point b) const { return {x+b.x, y+b.y}; }
    Point operator-(Point b) const { return {x-b.x, y-b.y}; }
    Point operator*(float f) const { return {x*f, y*f}; }
};
Point directionTo(float h) { return {std::sin(h), std::cos(h)}; }
float lengthOf(Point p) { return std::hypot(p.x, p.y); }
float headingOf(Point p) { return std::atan2(p.x, p.y); }
float angleBetween(float a, float b) { return std::remainder(a-b, kTwoPi); }
struct Type { float turnAngle, yaw; };
struct Ship { Type* type; float speed; float real = 0, rudderSeconds = 6, halfLength = 247; };      // halfLength: the game's field, the whole length of Hornet
struct Ref { Ship* p; Ship* get() const { return p; } };
struct Memory { int side = 0; };
struct Navigation {
    Ref ship;
    Gear gear = kAhead;
    Point place{};
    float distanceToPoint = 300, wantedHeading = 1.7f;
    Memory memory{};
};
struct Settings { int law = 1, plant = 0; } config;
struct Counts { int otherSide = 0, lawTurns = 0; } g_counts;
const Settings& settings() { return config; }
Ship* shipOf(const Navigation* n) { return n->ship.get(); }
Memory& memoryOf(Navigation* n, const Ship*) { return n->memory; }
float speedAhead(const Ship* s) { return s->speed; }
float headingOf(const Ship*) { return 0; }
float headingRate(const Ship* s, float u) { return -u * s->type->yaw; }
namespace ships::yaw {                                                       // what yaw_law.h reads from a ship of the game
float realRudder(const Ship* s) { return s->real; }
float rudderSeconds(const Ship* s) { return s->rudderSeconds; }
}
namespace math = game::ai::helm::math;                                       // the production law, not a copy
#include "steering.inc"

static void cases() {
    constexpr float deg = kTwoPi / 360;
    Type tight{5*deg, .1f}, wide{10*deg, .025f};
    Ship ship{&tight, 10};
    auto order = [&](float error) {
        Navigation n{{&ship}};
        return rudder(&n, error, rudderFor(&n, error));
    };
    for (float sign : {-1.f, 1.f}) {
        check(sign < 0 ? "port hard" : "starboard hard", [&](bool bad) {
            config.plant = bad ? 1 : 0;
            const float u = order(sign * 45 * deg);
            config.plant = 0;
            return u == -sign;
        });
    }
    // the game's own law: the band is 1.2 x turnAngle (6 degrees here)
    check("proportional radians, the game's band", [&](bool bad) {
        Navigation n{{&ship}};
        return nearValue(rudderFor(&n, bad ? 3.f : 3*deg), -.5f);
    });
    // the helm law: proportional within math::kBand (0.05 rad) of the error that is left once the real rudder is back at midships, whatever turnAngle is
    check("proportional radians, the band of the law", [&](bool bad) { return nearValue(order(bad ? 1.f : 1*deg), -1*deg / .05f); });
    check("the real rudder's swing comes off the error", [&](bool bad) {
        ship.real = -1;                                                      // hard over: 0.1 rad/s x 6 s / 2 = 0.3 rad to go while it comes back
        const float u = order(bad ? .4f : .3f + 1*deg);
        ship.real = 0;
        return nearValue(u, -1*deg / .05f);
    });
    check("the swing grows with the rudder's seconds", [&](bool bad) {
        ship.real = -1;
        ship.rudderSeconds = bad ? 6.f : 12.f;                               // 0.6 rad: at 0.5 rad it must already turn back
        const float u = order(.5f);
        ship.real = 0;
        ship.rudderSeconds = 6;
        return u == 1;
    });
    check("half a rudder swings a quarter", [&](bool bad) {
        ship.real = bad ? -1.f : -.5f;
        const float u = order(.3f / 4 + 1*deg);
        ship.real = 0;
        return nearValue(u, -1*deg / .05f);
    });
    check("the law does not know turnAngle", [&](bool bad) {
        Type slow{5.f, .1f};                                                 // turnAngle in the hundreds of degrees: the realism data
        ship.type = &slow;
        Navigation n{{&ship}};
        const float u = bad ? rudderFor(&n, 1*deg) : order(1*deg);
        ship.type = &tight;
        return nearValue(u, -1*deg / .05f);
    });
    check("half a hull is half the length in the field", [&](bool bad) { return nearValue(bad ? ship.halfLength : halfOf(&ship), 123.5f); });
    check("still threshold m/s", [&](bool bad) {
        ship.speed = bad ? .41f : .4f;
        return order(1) == 0;
    });
    check("reverse velocity", [&](bool bad) {
        ship.speed = bad ? 10.f : -10.f;
        return order(1) == 1;
    });
    ship.speed = 10;
    // bow to a quay, astern at 0.6: the order to stop comes (gear 0). It must not go on astern (until 25.12 it did, up to 60 s)
    check("a stop order ends the backing out", [&](bool bad) {
        return !math::mayBackOut(bad ? 1 : 0, true, -3.f, 0.f, false);
    });
    check("a ship with a goal goes on backing", [&](bool bad) {
        return math::mayBackOut(bad ? 0 : 1, true, -3.f, 0.f, false) && math::mayBackOut(1, false, 0.f, 1.f, false);
    });
    check("a moored ship does not begin to back", [&](bool bad) { return !math::mayBackOut(bad ? 1 : 0, false, 0.f, 1.f, false); });
    check("class radius 100 vs 400 metres", [&](bool bad) {
        ship.type = &tight;
        const float first = order(1.7f);
        ship.type = bad ? &tight : &wide;
        return first == -1 && order(1.7f) == 1;
    });
    check("NaN yaw skips circle", [&](bool bad) {
        ship.type = &wide;
        wide.yaw = bad ? .025f : missing;
        return order(1.7f) == -1;
    });
}
