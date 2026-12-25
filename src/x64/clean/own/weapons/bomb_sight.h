// bomb_sight.h - the bomb sight of the level bombers: the rules, worked out from plain values (design: D:\BSP_work\ops\altitude\DESIGN.md
// section 3). bomb_sight.cpp reads the game and writes the view angle, the camera's aim (camera64/bomb_sight_view.h), the widgets, the stick of
// the player's plane and the places of its wingmen. All lengths are machine metres. Offline: tests/bomb_sight/run.py --plant.
// The frame always covers the same width of sea, whatever the height: a ship is as large in it from 6,000 m as from 2,000 m.
// config/game/bsp_ultra.ini, section [bomb_sight] (enabled=0 = the game's bomb view as before)
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <unordered_map>

namespace bomb_sight {
struct Vec { float x, y, z; };
inline Vec operator-(const Vec& a, const Vec& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec operator+(const Vec& a, const Vec& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec operator*(const Vec& a, float k) { return {a.x * k, a.y * k, a.z * k}; }
inline float length(const Vec& a) { return std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }
inline float level(const Vec& a) { return std::hypot(a.x, a.z); }

constexpr int kZooms = 3, kFirstZoom = 1;                                   // wide, medium, close
constexpr float kSeaWidth[kZooms] = {1600.0f, 800.0f, 400.0f};              // metres of sea across the frame
constexpr float kFramePart = 0.80f;                                         // diameter of the frame / height of the picture
constexpr float kNarrowest = 0.03f, kWidest = 1.05f;                        // radians: the lens stays in this range
inline float eyeBelow(float planeHeight) { return planeHeight + 1.0f; }       // the eye hangs under the belly: nothing of the plane in the picture
inline int nextZoom(int zoom) { return (zoom + 1) % kZooms; }                // a button goes round
inline int wheelZoom(int zoom, int notches) { return std::clamp(zoom + notches, 0, kZooms - 1); }   // the wheel (forward = closer) stops at the ends

// ---- who has a sight
struct Load { bool levelKind, bombsLevel, bombs, torpedo; };                 // kind LevelBomber; a class of attack_ctl's level list; what hangs under it now
inline bool hasSight(const Load& p) { return (p.levelKind || p.bombsLevel) && p.bombs && !p.torpedo; }
// bombs are needed to open it, not to keep it: one wants to see them fall. Shift up, the cockpit or the loss of the plane close it at once
inline bool isOpen(bool wasOpen, bool held, bool outside, bool alive, const Load& p) { return held && outside && alive && (wasOpen || hasSight(p)); }

// the vertical view angle that puts `seaWidth` metres at `distance` across the frame
inline float viewAngle(float seaWidth, float distance) {
    return std::clamp(2.0f * std::atan(seaWidth / kFramePart * 0.5f / std::max(distance, 1.0f)), kNarrowest, kWidest);
}
// metres at the impact point -> part of the picture's height
inline float onPicture(float metres, float seaWidth) { return metres / seaWidth * kFramePart; }

// the aim, steady: it follows the impact point (from the plane) at `rate` a second; the first look and a jump of the time take it as it is
struct Aim { Vec to{}; float time = -1.0f; bool known = false; };
inline void follow(Aim& aim, const Vec& impact, float now, float rate) {
    const float dt = now - aim.time;
    if (!aim.known || dt < 0.0f || dt > 1.0f) aim = Aim{impact, now, true};
    else { aim.to = aim.to + (impact - aim.to) * (1.0f - std::exp(-rate * dt)); aim.time = now; }
}
// seconds of fall: the bomb keeps the plane's level speed (the game's own prediction has no air drag)
inline float fallTime(const Vec& toImpact, float levelSpeed) { return levelSpeed > 1.0f ? level(toImpact) / levelSpeed : 0.0f; }

// where the ship will be when a bomb dropped now arrives: bring the impact mark here
inline Vec leadPoint(const Vec& place, const Vec& velocity, float fall) { return {place.x + velocity.x * fall, 0.0f, place.z + velocity.z * fall}; }
// how far a bomb dropped now misses a ship: the ship aimed at is the one with the least miss, not the one under the mark now (in a column that
// steams ahead the mark lies on the ship in front while the bombs meet the one behind)
inline float miss(const Vec& impact, const Vec& place, const Vec& velocity, float fall) { return level(impact - leadPoint(place, velocity, fall)); }
// how far off a ship may be to count as the one aimed at: half the frame
inline float reach(float seaWidth) { return seaWidth * 0.5f; }
// size of the ring's picture (parts of the picture's height) for a radius that is `part` of the frame's width; the circle fills 0.92 of its texture
constexpr float kRingFills = 0.92f, kSmallestRing = 0.03f;
inline float ringSize(float part) { return std::max(2.0f * part * kFramePart / kRingFills, kSmallestRing); }
inline bool onTarget(const Vec& impact, const Vec& lead, float spread) { return level(impact - lead) <= spread; }

// ---- the ring
enum class Ring { kWhite, kGreen, kRed };
inline Ring ringColour(bool mayDrop, bool isOnTarget) { return !mayDrop ? Ring::kRed : isOnTarget ? Ring::kGreen : Ring::kWhite; }

// ---- the plane flies by itself, the player only steers the heading. Angles as the game keeps them: pitch > 0 = nose up, roll > 0 = left wing
// low; stick: pitch > 0 = nose up, roll and yaw > 0 = to the right
constexpr float kBank = 0.20943951f;                                         // 12 degrees at full stick; bombs leave a level bomber up to 20 (LevelBombAngleMax)
constexpr float kRollAnswer = 1.2f, kPitchAnswer = 1.5f;                     // 1/s: how fast a wrong angle goes away
constexpr float kMostClimb = 6.0f, kHeightAnswer = 0.25f, kTrimAnswer = 0.35f, kMostTrim = 0.15f, kMostPitch = 0.17453293f;   // m/s, 1/s, 1/s, rad, rad
constexpr float kLevelOff = 1.5f;                                            // seconds: a climbing plane keeps the height it will have then
constexpr float kRudder = 0.35f;                                             // part of the rudder that goes with full stick
constexpr float kHandsOff = 0.02f, kStraight = 0.0349f, kSettles = 2.0f;     // stick; 2 degrees of bank for 2 seconds: then the heading counts as chosen
constexpr float kHeadingAnswer = 2.0f, kSteady = 0.0873f;                    // bank for an error of the heading, at most 5 degrees: gusts turn the plane a little
struct Flight { float height, climb, speed, pitch, roll, pitchRate, rollRate, heading; };   // climb: m/s; pitchRate, rollRate: of its class, rad/s at full stick; heading: where it flies to, not its nose (a wind pushes the bombs too); grows to the right
struct Stick { float yaw, pitch, roll; };
struct Hold { bool on = false; float height = 0.0f, trim = 0.0f, time = 0.0f, heading = 0.0f, turned = 0.0f; bool straight = false; };   // straight: keeps `heading`
inline Stick holdLevel(Hold& h, const Flight& f, const Stick& player, float now) {
    const float dt = now - h.time;
    if (!h.on || dt < 0.0f || dt > 1.0f) h = Hold{true, h.on ? h.height : f.height + f.climb * kLevelOff, h.on ? h.trim : 0.0f, now, f.heading, now, false};
    else h.time = now;
    const float speed = std::max(f.speed, 10.0f), wantedClimb = std::clamp((h.height - f.height) * kHeightAnswer, -kMostClimb, kMostClimb);
    if (dt > 0.0f && dt <= 1.0f) h.trim = std::clamp(h.trim + (wantedClimb - f.climb) / speed * kTrimAnswer * dt, -kMostTrim, kMostTrim);
    const float steer = std::clamp(player.roll + player.yaw, -1.0f, 1.0f);
    const float pitch = std::clamp(wantedClimb / speed + h.trim, -kMostPitch, kMostPitch);
    if (std::fabs(steer) > kHandsOff) h.straight = false;
    if (!h.straight && (std::fabs(steer) > kHandsOff || std::fabs(f.roll) > kStraight)) h.turned = now;
    if (!h.straight && now - h.turned > kSettles) { h.straight = true; h.heading = f.heading; }
    const float roll = h.straight ? -std::clamp(std::remainder(h.heading - f.heading, 6.2831853f) * kHeadingAnswer, -kSteady, kSteady) : -kBank * steer;
    return {steer * kRudder, std::clamp((pitch - f.pitch) * kPitchAnswer / std::max(f.pitchRate, 0.01f), -1.0f, 1.0f),
            std::clamp((f.roll - roll) * kRollAnswer / std::max(f.rollRate, 0.01f), -1.0f, 1.0f)};
}

// ---- an enemy fighter that comes near: the red arrow at the edge of the frame
constexpr float kNear = 800.0f, kFar = 3000.0f, kArrives = 45.0f;            // metres, metres, seconds until it is here
inline float closing(const Vec& to, const Vec& relative) {                   // m/s at which it comes nearer
    const float d = length(to);
    return d > 1.0f ? -(to.x * relative.x + to.y * relative.y + to.z * relative.z) / d : 0.0f;
}
inline float alarm(const Vec& to, const Vec& relative) {                     // 0 = none; the largest one gets the arrow
    const float d = length(to), speed = closing(to, relative);
    if (d > kFar) return 0.0f;
    if (d <= kNear) return 1.0f + (kNear - d) / kNear;
    return speed > 1.0f && d / speed <= kArrives ? 1.0f - d / speed / (kArrives + 1.0f) : 0.0f;
}
// where the arrow sits: x to the right, y down from the middle of the picture, parts of its height; turn = from up, clockwise (up = the way ahead)
struct Mark { float x, y, turn; };
constexpr float kArrowRim = kFramePart * 0.5f + 0.035f;
inline Mark arrowAt(const Vec& ahead, const Vec& to) {
    const float a = std::atan2(to.x * ahead.z - to.z * ahead.x, to.x * ahead.x + to.z * ahead.z);
    return {std::sin(a) * kArrowRim, -std::cos(a) * kArrowRim, a};
}

// ---- close formation: one behind the other, a little to the sides and each a little higher than the one before him, so that the bombs of all
// fall on one ship and nobody flies under them. The nearest two are 1.4 wing spans apart: the game's planes swerve from each other below 1.2
// (PlaneGlobals Avoidance MaxDistMultiplier). Two wingmen that change places lengthwise while they are side by side collide (flown: two B-29 lost), so:
// going in, first the lengths, then the sides, and those only as far as there is room lengthwise; going out, first the sides, then the lengths
constexpr float kSlotSide = 0.45f, kSlotBack = 1.3f, kSlotNext = 1.3f, kSlotUp = 0.35f;   // of the wing span
struct Slot { float side, back, up; };                                       // metres to the right of the leader, behind him, above him
inline Slot closeSlot(int index, float span) {
    return {(index & 1 ? -kSlotSide : kSlotSide) * span, (kSlotBack + kSlotNext * float(index - 1)) * span, kSlotUp * float(index) * span};
}
constexpr float kCloseUpSeconds = 8.0f, kOpenSeconds = 24.0f;                // from the wide place to the close one, and back
inline float closeShare(float share, bool wanted, float seconds) {
    const float dt = std::clamp(seconds, 0.0f, 1.0f);
    return std::clamp(share + (wanted ? dt / kCloseUpSeconds : -dt / kOpenSeconds), 0.0f, 1.0f);
}
// how close each squadron flies: 0 = the game's wide places, 1 = close. The pilots are ticked by the worker threads of the frame, so planes of several squadrons
// ask at once: without the lock one thread read the table while another put a squadron in (USN09, 25.12: fault at address 8). Test: tests/sweep/run.py shares
class Shares {
public:
    struct Now { float share; bool tell; };                                 // tell: it is this plane's turn to write the log line, one every 2 s
    Now step(std::uint32_t squadron, bool open, float now) {
        const std::lock_guard<std::mutex> guard(lock_);
        if (all_.size() > 500) all_.clear();                                // squadrons of missions long gone
        One& one = all_[squadron];
        if (one.time < 0.0f || now < one.time) one = One{0.0f, now, now};
        if (now > one.time) { one.share = closeShare(one.share, open, now - one.time); one.time = now; }
        const bool tell = one.share > 0.0f && now - one.logged >= 2.0f;
        if (tell) one.logged = now;
        return {one.share, tell};
    }
    void clear() { const std::lock_guard<std::mutex> guard(lock_); all_.clear(); }
private:
    struct One { float share = 0.0f, time = -1.0f, logged = -1.0f; };
    std::mutex lock_;
    std::unordered_map<std::uint32_t, One> all_;
};
// 0 .. 1: how much lengthwise room there is; `gap` = the least distance along the way between two planes of the squadron
constexpr float kNoRoom = 0.2f, kRoom = 1.0f;                                // of the wing span
inline float roomFor(float gap, float span) { return std::clamp((gap / std::max(span, 1.0f) - kNoRoom) / (kRoom - kNoRoom), 0.0f, 1.0f); }
inline float smooth(float s) { s = std::clamp(s, 0.0f, 1.0f); return s * s * (3.0f - 2.0f * s); }
inline Vec closePlace(const Vec& wide, const Vec& leader, const Vec& front, const Slot& slot, float share, float room) {
    const float f = std::max(level(front), 1e-4f), x = front.x / f, z = front.z / f;                // level: the leader's bank does not swing them
    const Vec off = wide - leader;
    const float side = off.x * z - off.z * x, back = -(off.x * x + off.z * z), in = smooth(share * 2.0f - 1.0f) * room, along = smooth(share * 2.0f);
    const float toSide = side + (slot.side - side) * in, toBack = back + (slot.back - back) * along;
    return {leader.x + z * toSide - x * toBack, wide.y + (leader.y + slot.up - wide.y) * along, leader.z - x * toSide - z * toBack};
}
}  // namespace bomb_sight
