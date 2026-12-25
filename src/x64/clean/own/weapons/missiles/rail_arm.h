// rail_arm.h - a launcher with a rail on a trainable arm (Mk 13 GMLS of the Perry): it stands upright with a missile on the rail, turns and lowers to the
// direction of the shot, fires along the rail, stands up again and the next missile rises out of the magazine onto the rail. Owner 25.12: "the missile
// leaves sideways or straight up while the arm stands still". No game headers here so the offline test (tests/rail_arm) runs the exact same code; the
// guns, nodes and shots are in rail_arm_nodes.h.
//
// What is held while the arm turns is the ORDER (which gun, which missile, whose press, at what), not a missile: a missile made at once would hang in the
// world for seconds while the ship moves on. States:
//   Ready   upright, a missile on the rail (at the start of a mission the first kind of kinds[])
//   Aim     an order: train and lift together to launchAngles; there within kThereDeg = the shot leaves (Does::fire) and released() says whether it did
//   Clear   the empty arm stays kClearSeconds
//   Return  back to the load position: upright, train 0 or 180, the nearer one
//   Load    the next missile rises along the rail. One of the other kind ordered or chosen: the loaded one goes down first
// Times: NAVEDTRA 14109 gives about 10 s from SM-1 to SM-1 and 22 s from Harpoon to Harpoon, shot to shot; kAimSeconds of it are the next Aim.
// Angles: degrees, bearing clockwise from the ship's bow (-180 .. 180), pitch above the deck.
#pragma once
#include <cmath>
#include <cstdint>

namespace weapons::missile::arm {
constexpr float kThereDeg = 1.0f;                                          // the arm is there
constexpr float kLowestDeg = 35.0f;                                        // elevation of a shot (own choice, about what the photo of USS Rentz shows)
constexpr float kHighestDeg = 80.0f;                                       // it lifts towards a high aircraft, never past this
constexpr float kSectorDeg = 145.0f;                                       // astern of this bearing stands the superstructure: the arm stops there ...
constexpr float kSectorLiftDeg = 70.0f;                                    // ... and lifts this steeply; the missile flies up past the ship and turns
constexpr float kSideKeptDeg = 170.0f;                                     // a target that crosses the stern changes the arm's side only this side of 170
constexpr float kLoadDeg = 90.0f;
constexpr float kClearSeconds = 0.5f;
constexpr float kAimSeconds = 2.0f;                                        // of the shot-to-shot time: what the next Aim takes
constexpr float kRiseSeconds = 2.5f;                                       // the missile's way up the rail (and down)
constexpr float kSwapPauseSeconds = 1.0f;                                  // between the one that went down and the other
constexpr float kAimGivenUpSeconds = 12.0f;                                // the arm cannot get there (broken drive, no sector): the order ends, nothing is fired beside the rail
constexpr int kMostOrders = 4;
constexpr int kMostKinds = 4;

struct Kind { int32_t vehicle; float cycleSeconds; };                      // shot to shot
inline constexpr Kind kCycles[] = {{973, 10.0f}, {970, 22.0f}};
constexpr float cycleOf(int32_t vehicle) {
    for (const Kind& k : kCycles) if (k.vehicle == vehicle) return k.cycleSeconds;
    return 10.0f;
}

struct Angles { float yaw = 0.0f, pitch = 0.0f; };
inline float turnTo(float from, float to) { return std::remainder(to - from, 360.0f); }
// where the arm points for a target on this bearing, seen at this elevation. side: -1 / +1 = the side it already goes to, 0 = none yet
inline Angles launchAngles(float bearing, float elevation, int& side) {
    const float b = std::remainder(bearing, 360.0f), off = std::fabs(b);
    const float seen = std::fmin(elevation, kHighestDeg);
    if (off <= kSectorDeg) { side = 0; return {b, std::fmax(kLowestDeg, seen)}; }
    if (side == 0 || off < kSideKeptDeg) side = b < 0.0f ? -1 : 1;
    return {static_cast<float>(side) * kSectorDeg, std::fmax(kSectorLiftDeg, seen)};
}
inline float loadYaw(float yaw) { return std::fabs(std::remainder(yaw, 360.0f)) <= 90.0f ? 0.0f : 180.0f; }

struct Order {
    uint32_t gun = 0;                                                      // whose missile: the arm itself or the launcher that fires through it
    int32_t vehicle = 0;
    uint32_t target = 0;                                                   // 0 = none: along the bearing / elevation it was given with
    int32_t targetNumber = 0;
    bool ofSquadron = false;                                               // the target is a squadron: `target` is the plane the arm points at
    bool byPlayer = false;
    float bearing = 0.0f, elevation = 0.0f;
};
enum class State : uint8_t { Ready, Aim, Clear, Return, Load };
constexpr const char* nameOf(State s) { constexpr const char* k[] = {"Ready", "Aim", "Clear", "Return", "Load"}; return k[static_cast<int>(s)]; }

struct Arm {
    State state = State::Ready;
    float in = 0.0f;                                                       // seconds in this state
    float sinceShot = 1000.0f;
    int32_t onRail = 0;                                                    // the missile on the rail (also while it rises or goes down), 0 = none
    int32_t last = 0;                                                      // the kind fired last: the next one is of the same
    float below = 0.0f;                                                    // 0 = in its place on the rail .. 1 = in the magazine
    float swapPause = 0.0f;
    int side = 0;
    Order orders[kMostOrders];
    int count = 0;
};
struct Seen {                                                              // what the arm is told every step
    Angles now;
    float loadPitch = kLoadDeg;                                            // as high as the data lets it go (an unchanged device: 85)
    bool works = true;                                                     // ship and launcher whole
    bool targetLives = true;                                               // of orders[0]
    float bearing = 0.0f, elevation = 0.0f;                                // of orders[0]'s target
    int32_t chosen = 0;                                                    // the missile the player has chosen (weapon 5 / 6), 0 = none
    Kind kinds[kMostKinds]{};                                              // vehicle: the missiles this arm fires, the arm's own first; cycleSeconds unused
    bool left[kMostKinds]{};                                               // one of them is still in the magazine
    int kindCount = 0;
};
struct Does { Angles to; bool fire = false; bool dropped = false; };

inline bool isLeft(const Seen& s, int32_t vehicle) {
    for (int i = 0; i < s.kindCount; ++i) if (s.kinds[i].vehicle == vehicle) return s.left[i];
    return false;
}
// what shall lie on the rail: the first order's, else the player's choice, else more of the same; a kind that is used up gives way to another
inline int32_t wantedOnRail(const Arm& a, const Seen& s) {
    if (a.count > 0) return a.orders[0].vehicle;
    if (s.chosen != 0 && (s.chosen == a.onRail || isLeft(s, s.chosen))) return s.chosen;
    if (a.onRail != 0) return a.onRail;                                    // what is on it stays
    if (isLeft(s, a.last)) return a.last;
    for (int i = 0; i < s.kindCount; ++i) if (s.left[i]) return s.kinds[i].vehicle;
    return 0;
}
inline void enter(Arm& a, State state) { a.state = state; a.in = 0.0f; }
inline void dropFirst(Arm& a) {
    for (int i = 1; i < a.count; ++i) a.orders[i - 1] = a.orders[i];
    if (a.count > 0) --a.count;
    a.side = 0;
}
// true = taken. The same gun orders once: its next order comes after its shot
inline bool take(Arm& a, const Order& order) {
    for (int i = 0; i < a.count; ++i) if (a.orders[i].gun == order.gun) return false;
    if (a.count >= kMostOrders) return false;
    a.orders[a.count++] = order;
    return true;
}
// seconds until the arm takes a press for this missile: 0 = now. The launchers of the arm wait this long (Gun::barrelPause), so crews hold, the
// player's press is kept its 2 s and the HUD counts the seconds, by the rules every launcher has
inline float secondsToReady(const Arm& a, int32_t vehicle) {
    const float loaded = cycleOf(a.last != 0 ? a.last : vehicle) - kAimSeconds - a.sinceShot;
    const float swap = a.onRail != 0 && a.onRail != vehicle ? (1.0f - a.below) * kRiseSeconds + kSwapPauseSeconds + kRiseSeconds : 0.0f;
    switch (a.state) {
    case State::Ready: return 0.0f;                                        // also with the other kind on the rail: the order is taken and changes it
    case State::Aim: return cycleOf(a.orders[0].vehicle);
    case State::Clear: return std::fmax(loaded, kClearSeconds);
    case State::Return: return a.onRail != 0 ? 1.0f + swap : std::fmax(loaded, 1.0f);
    case State::Load: break;
    }
    return std::fmax(std::fmax(swap, a.onRail == vehicle ? a.below * kRiseSeconds : a.swapPause + kRiseSeconds), std::fmax(loaded, 0.1f));
}
// the shot of orders[0] was let go after Does::fire: it left, or it was refused (its target is behind a hill now)
inline void released(Arm& a, bool left) {
    if (left) {
        a.last = a.onRail;
        a.onRail = 0;
        a.below = 1.0f;
        a.sinceShot = 0.0f;
        enter(a, State::Clear);
    } else enter(a, State::Return);
    dropFirst(a);
}
inline Does step(Arm& a, const Seen& s, float dt) {
    Does d;
    a.in += dt;
    a.sinceShot += dt;
    if (!s.works) { a.count = 0; a.side = 0; d.to = s.now; if (a.state == State::Aim) enter(a, State::Return); return d; }
    if (a.count > 0 && (!s.targetLives || (a.onRail != a.orders[0].vehicle && !isLeft(s, a.orders[0].vehicle)))) {   // nothing to shoot at, or with
        dropFirst(a);
        d.dropped = true;
        if (a.state == State::Aim) enter(a, State::Return);
    }
    const Angles load{loadYaw(s.now.yaw), s.loadPitch};
    const bool upright = std::fabs(turnTo(s.now.yaw, load.yaw)) <= kThereDeg && std::fabs(load.pitch - s.now.pitch) <= kThereDeg;
    d.to = load;
    const int32_t wanted = wantedOnRail(a, s);
    switch (a.state) {
    case State::Ready:
        if (wanted != 0 && wanted != a.onRail) enter(a, upright ? State::Load : State::Return);
        else if (a.count > 0) enter(a, State::Aim);
        break;
    case State::Aim:
        if (a.count == 0) { enter(a, State::Return); break; }
        d.to = launchAngles(s.bearing, s.elevation, a.side);
        d.fire = std::fabs(turnTo(s.now.yaw, d.to.yaw)) <= kThereDeg && std::fabs(d.to.pitch - s.now.pitch) <= kThereDeg;
        if (!d.fire && a.in > kAimGivenUpSeconds) { dropFirst(a); d.dropped = true; enter(a, State::Return); }
        break;
    case State::Clear:
        d.to = s.now;
        if (a.in >= kClearSeconds) enter(a, State::Return);
        break;
    case State::Return:
        if (upright) enter(a, a.onRail != 0 && (wanted == 0 || wanted == a.onRail) ? State::Ready : State::Load);
        break;
    case State::Load:
        if (a.onRail != 0 && wanted != 0 && a.onRail != wanted) {          // the other kind: this one goes down
            a.below += dt / kRiseSeconds;
            if (a.below >= 1.0f) { a.below = 1.0f; a.onRail = 0; a.swapPause = kSwapPauseSeconds; }
        } else if (a.onRail == 0) {
            a.swapPause = std::fmax(0.0f, a.swapPause - dt);
            const float loadedAt = a.last != 0 ? cycleOf(a.last) - kAimSeconds : 0.0f;
            if (wanted != 0 && a.swapPause <= 0.0f && a.sinceShot >= loadedAt - kRiseSeconds) { a.onRail = wanted; a.below = 1.0f; }
        } else {
            a.below = std::fmax(0.0f, a.below - dt / kRiseSeconds);
            if (a.below == 0.0f) enter(a, State::Ready);
        }
        break;
    }
    return d;
}
}  // namespace weapons::missile::arm
