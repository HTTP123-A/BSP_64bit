// bomb_dodge.h - a ship under way turns out of the way of bombs that fall on it (altitude2, DESIGN.md section 2). Pure rules, no game types
// (offline test: tests/bomb_dodge). Metres of the machine, seconds, radians; a heading of 0 looks along y, it grows to the right (as headingOf()).
#pragma once
#include <algorithm>
#include <cmath>

namespace bomb_dodge {
struct Place { float x, y; };
enum Side : int { kLeft = -1, kSteady = 0, kRight = 1 };
constexpr float kRudderLag = 3.0f;                                           // the helm goes over and the hull begins to turn
constexpr float kLeastSpeed = 3.0f;                                          // slower: it stands, or has no way on the rudder
constexpr float kNear = 60.0f;                                               // bombs that fall so near the hull (and the spread of the stick on top) are a threat
constexpr float kLeastGain = 8.0f;                                           // the turn must take the ship at least so much farther off
constexpr float kLeastTime = 3.0f;                                           // less until the bombs fall: too late for the rudder
constexpr float kSame = 5.0f;                                                // both ways as good: the ship keeps the turn it has, or takes its own way
constexpr float kTurnBy = 0.3f;                                              // the heading asked for lies so far aside: rudder hard over (helm_law.h: from 14 degrees), and the engines keep their power
constexpr float kRoom = 60.0f;                                               // kept free between two ships

// the bombs of one plane
struct Stick {
    Place centre{};
    float squares = 0.0f;                                                    // sum of the squares of the bombs' distances from the centre
    float released = 0.0f, first = 0.0f, last = 0.0f;                        // mission seconds: the first release, the first and the last impact
    int bombs = 0;
    float reach() const { return bombs > 0 ? 1.5f * std::sqrt(squares / static_cast<float>(bombs)) : 0.0f; }   // of the bulk of the bombs, not of the one that strays most
    void add(const Place& impact, float now, float hits) {
        if (bombs == 0) { *this = {impact, 0.0f, now, hits, hits, 1}; return; }
        const float n = static_cast<float>(++bombs);
        const Place from{impact.x - centre.x, impact.y - centre.y};
        centre = {centre.x + from.x / n, centre.y + from.y / n};
        squares += from.x * (impact.x - centre.x) + from.y * (impact.y - centre.y);
        first = std::min(first, hits);
        last = std::max(last, hits);
    }
};
struct Hull { Place place; float heading, speed, yaw, halfLength; };         // yaw: radians per second with the rudder hard over

// lookouts see the bomb doors and the falling bombs: seconds from the release to the order, by crew skill (0 stun .. 5 elite)
inline float secondsToSee(int skill) {
    constexpr float kBySkill[] = {8.0f, 6.0f, 4.5f, 4.5f, 3.5f, 3.0f};
    return kBySkill[std::clamp(skill, 0, 5)];
}
inline Place ahead(const Place& from, float heading, float way) { return {from.x + std::sin(heading) * way, from.y + std::cos(heading) * way}; }
struct Pose { Place place; float heading; };
// where the ship is after `seconds` with the rudder hard over to a side. turnsAlready: no lag any more
inline Pose after(const Hull& ship, int side, float seconds, bool turnsAlready = false) {
    const float straight = side == kSteady ? seconds : std::min(seconds, turnsAlready ? 0.0f : kRudderLag);
    const Place from = ahead(ship.place, ship.heading, ship.speed * straight);
    if (side == kSteady || !(ship.yaw > 1e-4f)) return {ahead(from, ship.heading, ship.speed * (seconds - straight)), ship.heading};
    const float radius = ship.speed / ship.yaw, angle = ship.yaw * (seconds - straight), aside = static_cast<float>(side);
    const Place centre = ahead(from, ship.heading + aside * 1.5707963f, radius);
    const float heading = ship.heading + aside * angle;
    return {ahead(centre, heading - aside * 1.5707963f, radius), heading};
}
// from a place to the keel line of a ship
inline float distanceToHull(const Pose& ship, float halfLength, const Place& to) {
    const float dx = to.x - ship.place.x, dy = to.y - ship.place.y, s = std::sin(ship.heading), c = std::cos(ship.heading);
    const float along = dx * s + dy * c, across = dx * c - dy * s;
    return std::hypot(std::max(std::fabs(along) - halfLength, 0.0f), across);
}
inline float clearance(const Hull& ship, int side, const Stick& stick, float now, bool turnsAlready = false) {
    return distanceToHull(after(ship, side, std::max((stick.first + stick.last) * 0.5f - now, 0.0f), turnsAlready), ship.halfLength, stick.centre);
}
inline bool isSeen(const Stick& stick, float now, int skill) { return now >= stick.released + secondsToSee(skill); }
inline bool threatens(const Hull& ship, const Stick& stick, float now) {
    return ship.speed >= kLeastSpeed && stick.last - now >= kLeastTime && clearance(ship, kSteady, stick, now) < stick.reach() + kNear;
}
// two ships on their ways come too near: `mine` turns to a side, the other one goes on
inline bool meets(const Hull& mine, int side, const Hull& other, float seconds) {
    const float room = (mine.halfLength + other.halfLength) * 0.7f + kRoom;
    const Place gapNow{other.place.x - mine.place.x, other.place.y - mine.place.y};
    const float now = std::hypot(gapNow.x, gapNow.y);
    for (float t = 2.0f; t <= seconds; t += 2.0f) {
        const Pose me = after(mine, side, t), it = after(other, kSteady, t);
        const float gap = std::hypot(it.place.x - me.place.x, it.place.y - me.place.y);
        if (gap < room && gap < now) return true;
    }
    return false;
}
// which way to turn, kSteady = go on. has: the turn it is in; mayLeft, mayRight: no land and no ship there; own: its own way when both are as good
inline int choose(const Hull& ship, const Stick& stick, float now, int has, bool mayLeft, bool mayRight, int own) {
    const float steady = clearance(ship, kSteady, stick, now), left = mayLeft ? clearance(ship, kLeft, stick, now, has == kLeft) : -1.0f,
                right = mayRight ? clearance(ship, kRight, stick, now, has == kRight) : -1.0f;
    int side = left > right ? kLeft : kRight;
    if (mayLeft && mayRight && std::fabs(left - right) < kSame) side = has != kSteady ? has : own;
    const float best = side == kLeft ? left : right;
    return best >= steady + kLeastGain ? side : kSteady;
}
}  // namespace bomb_dodge
