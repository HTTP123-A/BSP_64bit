// sinking.h - how water in the hull leans, trims and slows a ship, and how a dead ship goes down: the rule alone (no game memory, no CRT).
// [sinking] physics=1 (needs [heel] model=1). Used by hydro.cpp (water forces, drive) and heel.cpp (heel2 stands the hull at the list and trim),
// and by tests/sinking (offline numbers and plants). Nothing here changes health or damage: the water is the game's own (leaks.cpp, 6 zones:
// 3 along the hull on each side, as LeakCurve::zone), only where it leans the hull and how the hull goes down.
//
//   W        = sum of the water w_i, D = displacement + W (the units of LeakCurve: displacement / 10 of the parts, floodedShare x that = full)
//   share    = W / mostWater                                                   how full the hull is (1 = the game's limit)
//   GM       = GM0 (1 - free_surface min(share, 1)), at least 5 % of GM0        free surface of the water in the hull eats the stability
//   h        = sum w_i arm_i / D,  arm_i = side_i armToBeam B                  heeling arm of the water (wing compartments ~ 0.3 B off centre)
//   list     : BM/2 t^3 + GM t = h, t = tan(list)                              wall-sided (Scribanti) formula: a ship stiffens as it leans; BM = B / 3.6
//   trim     : tan(trim) = sum w_i along_i / (D GML),  GML = gmlToLength L     the longitudinal metacentric height is about the length of the ship
//   signs    : list > 0 = the right side up (as heel2's lean, asin(right.y)): water on the right (side +1) gives list < 0.
//              trim > 0 = bow up (as heel2's pitch): water forward (along > 0) gives trim < 0.
//   speed    = 1 - lostSpeed share - 0.5 min(|trim| / plunge, 1)^2 - 0.3 min(|list| / capsize, 1)^2, at least 0.3
//   alive    : the list is held below the capsize angle (the health decides when a ship is lost, not the water: the balance stays).
//   fate     : decided once at death from the attitude then: list ratio |list| / capsize, trim ratio |trim| / plunge. The larger one, if it is
//              0.5 or more and the hull was at least leastShare full, says capsize (to the side of the list) or bow / stern first; otherwise
//              even (the game's own way down). A small flood never capsizes a ship.
//   sinking  : the list or trim goes from its value at death to capsizeFinal / plungeFinal with smoothstep(t / fateSeconds).
//   damage control (alive, crew): above counterStartDeg of list the crew floods the zone opposite the heaviest one (counter-flooding, as the IJN
//              did on Yamato and Musashi) at counterRate x displacement per second, never more than balances the list and never above the room
//              the game leaves (its cap by health); and pumps the heaviest zone at pumpRate x displacement per second. Both times crewSpeed:
//              1 when the player puts the crew on water first, 0.5 otherwise, 0 without a crew.
// Only + - * / and compares (atan by a series): the same numbers on every machine.
//
// Historical basis (the numbers of the kind table):
//   Yamato 7.4.1945: list to port from torpedoes on the port side, counter-flooded, list ~20 deg then rolled over to port (capsize ~20-23 deg).
//   Musashi 24.10.1944: many hits forward, bow down, sank bow first after a long list fight (BB: plunge 6 deg).
//   Yorktown 4.6.1942: 26 deg list to port, abandoned, later counter-flooded back to ~17 (CV capsize 26).
//   Hood 24.5.1941: magazine, broke in two (the game's break, [settings] breakUpChance / WreckChance: not changed here).
//   Fletcher class (Johnston, Hoel, Spence): narrow hull, small GML in tonnes: bow first or rolled over (DD plunge 5, capsize 35).
//   Indianapolis 30.7.1945: bow blown off, settled by the bow and rolled to starboard in 12 min (CA).
//   GM / B: Iowa 2.82 / 33, Fletcher ~1.0 / 12, Liberty 0.6-1.0 / 17.3 (as heel.cpp). GML ~ L for displacement ships.
#pragma once
#include <cstdint>

namespace sinking {
enum Kind : int8_t { kBB, kCA, kCL, kDD, kCV, kAP, kLS, kPT, kSS, kKinds };   // the order of heel.cpp HeelKind (no diving row: a diving boat is a submarine)
enum Fate : int8_t { kAfloat, kEven, kCapsize, kBowFirst, kSternFirst, kFates };
constexpr const char* kFateNames[kFates] = {"afloat", "even", "capsize", "bow first", "stern first"};
constexpr float kPi = 3.14159265f, kDegree = kPi / 180.0f;

struct KindData {
    float gmToBeam;                                                          // GM0 / B (as heel.cpp)
    float gmlToLength;                                                       // GML / L
    float armToBeam;                                                         // arm of the water of one side / B
    float freeSurface;                                                       // share of GM0 lost when the hull is full
    float capsizeDegrees;                                                    // list at which it goes over
    float plungeDegrees;                                                     // trim at which it goes down by the bow or stern
    float leastShare;                                                        // a fate other than even needs this much water at death
    float lostSpeed;                                                         // speed lost per share of water
};
struct Settings {
    bool isOn = false;
    float listScale = 1.0f, trimScale = 1.0f;
    bool counterFlood = true;
    float counterRate = 0.004f;                                              // of the displacement per second, at crewSpeed 1
    float pumpRate = 0.0015f;
    float counterStartDegrees = 2.5f;
    float fateSeconds = 45.0f;                                               // game seconds from death to the final angle
    float capsizeFinalDegrees = 85.0f, plungeFinalDegrees = 40.0f;
    KindData kinds[kKinds] = {
        //  gm/B   gml/L  arm/B  fs    caps  plng  least lost
        {0.080f, 1.20f, 0.30f, 0.55f, 22.0f, 6.0f, 0.35f, 0.40f},           // BB  Yamato (capsize ~20-23), Musashi (bow first)
        {0.070f, 1.10f, 0.30f, 0.60f, 28.0f, 6.0f, 0.30f, 0.45f},           // CA  Indianapolis
        {0.070f, 1.10f, 0.30f, 0.60f, 28.0f, 6.0f, 0.30f, 0.45f},           // CL
        {0.080f, 1.00f, 0.32f, 0.65f, 35.0f, 5.0f, 0.25f, 0.50f},           // DD  Fletcher
        {0.080f, 1.10f, 0.30f, 0.60f, 26.0f, 6.0f, 0.30f, 0.45f},           // CV  Yorktown 26 deg
        {0.050f, 1.00f, 0.30f, 0.60f, 30.0f, 5.0f, 0.25f, 0.50f},           // AP  Liberty
        {0.120f, 1.00f, 0.30f, 0.50f, 30.0f, 4.0f, 0.25f, 0.50f},           // LS  flat and wide
        {0.100f, 1.00f, 0.30f, 0.60f, 40.0f, 6.0f, 0.20f, 0.60f},           // PT
        {0.055f, 1.00f, 0.25f, 0.50f, 40.0f, 6.0f, 0.30f, 0.50f},           // SS  on the water
    };
};

struct Hull { float displacement, mostWater, length, beam; Kind kind; };
struct Attitude {
    float list = 0.0f, trim = 0.0f;                                          // radians (signs above)
    float share = 0.0f, water = 0.0f, gm = 0.0f;
    float listRatio = 0.0f, trimRatio = 0.0f;                                // |list| / capsize, |trim| / plunge
    float speedFactor = 1.0f;
};
struct Control { float added = 0.0f, pumped = 0.0f; int into = -1, from = -1; };

inline float clampTo(float x, float low, float high) { return x < low ? low : (x > high ? high : x); }
inline float absOf(float x) { return x < 0.0f ? -x : x; }
inline bool isNumber(float x) { return x == x && x - x == 0.0f; }
inline float atanOf(float x) {                                               // as heel.cpp steadyAtan: error below 1e-7 rad
    const float size = absOf(x);
    const bool inverted = size > 1.0f;
    float t = inverted ? 1.0f / size : size;
    const bool reduced = t > 0.26794919f;
    if (reduced) t = (t * 1.7320508f - 1.0f) / (t + 1.7320508f);
    const float t2 = t * t;
    float r = t * (1.0f + t2 * (-0.33333333f + t2 * (0.2f + t2 * (-0.14285714f + t2 * 0.11111111f))));
    if (reduced) r += 0.52359878f;
    if (inverted) r = 1.5707963f - r;
    return x < 0.0f ? -r : r;
}
inline float smooth(float x) { x = clampTo(x, 0.0f, 1.0f); return x * x * (3.0f - 2.0f * x); }

// the zones of LeakCurve (leaks.cpp initLeaks / zone): index < count / 2 the left side (places.x = -width), the rest the right; within a side
// index 0 is the stern third, the last the bow third. along = the middle of its part of the length (m, + = bow)
inline void layoutOf(int count, float length, float* side, float* along) {
    const int half = count >> 1 > 0 ? count >> 1 : 1;
    for (int i = 0; i < count; ++i) {
        const int k = i % half;
        side[i] = i < half ? -1.0f : 1.0f;
        along[i] = (static_cast<float>(k) + 0.5f) / static_cast<float>(half) * length - 0.5f * length;
    }
}

// list from the wall-sided formula: BM/2 t^3 + GM t = h, solved by Newton (convex and rising for t > 0: from the second step on it comes down
// to the root), the sign of h
inline float listOf(float h, float gm, float bm) {
    const float size = absOf(h);
    if (!(size > 0.0f)) return 0.0f;
    float t = size / gm;
    if (t > 4.0f) t = 4.0f;
    for (int i = 0; i < 16; ++i) {
        const float f = 0.5f * bm * t * t * t + gm * t - size, d = 1.5f * bm * t * t + gm;
        t -= f / d;
        if (t < 0.0f) t = 0.0f;
    }
    const float a = atanOf(t);
    return h < 0.0f ? -a : a;
}

inline Attitude attitudeOf(const Hull& hull, const float* water, const float* side, const float* along, int count, const Settings& s, bool isAlive) {
    Attitude a;
    const KindData& k = s.kinds[hull.kind >= 0 && hull.kind < kKinds ? hull.kind : kDD];
    const float beam = hull.beam > 0.1f ? hull.beam : 0.1f, length = hull.length > 1.0f ? hull.length : 1.0f;
    float sum = 0.0f, side_ = 0.0f, ahead = 0.0f;
    for (int i = 0; i < count; ++i) {
        const float w = water[i] > 0.0f && isNumber(water[i]) ? water[i] : 0.0f;
        sum += w;
        side_ += w * side[i];
        ahead += w * along[i];
    }
    const float displacement = hull.displacement > 1e-3f ? hull.displacement : 1e-3f;
    const float all = displacement + sum;
    a.water = sum;
    a.share = sum / (hull.mostWater > 1e-3f ? hull.mostWater : 1e-3f);
    const float gm0 = k.gmToBeam * beam;
    a.gm = gm0 * (1.0f - k.freeSurface * clampTo(a.share, 0.0f, 1.0f));
    if (a.gm < 0.05f * gm0) a.gm = 0.05f * gm0;
    const float h = side_ * k.armToBeam * beam / all * s.listScale;
    a.list = -listOf(h, a.gm, beam / 3.6f);
    a.trim = -atanOf(ahead / all / (k.gmlToLength * length) * s.trimScale);
    const float capsize = k.capsizeDegrees * kDegree, plunge = k.plungeDegrees * kDegree;
    if (isAlive) a.list = clampTo(a.list, -0.95f * capsize, 0.95f * capsize);
    a.listRatio = absOf(a.list) / capsize;
    a.trimRatio = absOf(a.trim) / plunge;
    const float t = clampTo(a.trimRatio, 0.0f, 1.0f), l = clampTo(a.listRatio, 0.0f, 1.0f);
    a.speedFactor = clampTo(1.0f - k.lostSpeed * clampTo(a.share, 0.0f, 1.0f) - 0.5f * t * t - 0.3f * l * l, 0.3f, 1.0f);
    return a;
}

inline Fate fateOf(const Attitude& a, const KindData& k) {
    if (a.share < k.leastShare) return kEven;
    if (a.listRatio >= a.trimRatio) return a.listRatio >= 0.5f ? kCapsize : kEven;
    if (a.trimRatio < 0.5f) return kEven;
    return a.trim < 0.0f ? kBowFirst : kSternFirst;
}

// the list and trim a dead ship is stood at, seconds after its death; atDeath = its attitude then
struct Pose { float list, trim; };
inline Pose sinkingPose(Fate fate, const Attitude& atDeath, float seconds, const Settings& s) {
    const float p = smooth(seconds / (s.fateSeconds > 0.1f ? s.fateSeconds : 0.1f));
    Pose pose{atDeath.list, atDeath.trim};
    switch (fate) {
    case kCapsize: {
        const float final_ = (atDeath.list < 0.0f ? -1.0f : 1.0f) * s.capsizeFinalDegrees * kDegree;
        pose.list = atDeath.list + (final_ - atDeath.list) * p;
        break;
    }
    case kBowFirst: pose.trim = atDeath.trim + (-s.plungeFinalDegrees * kDegree - atDeath.trim) * p; break;
    case kSternFirst: pose.trim = atDeath.trim + (s.plungeFinalDegrees * kDegree - atDeath.trim) * p; break;
    default: break;
    }
    return pose;
}

// fix2010 (23.12, review_b2010 item 5): the pose of a ship this step. Alive: its attitude now. Dead: the fate's pose from its attitude at death,
// for every fate. hydro.cpp gave a dead kEven / kAfloat ship its attitude NOW (unclamped, the water still rising: leaks.cpp lifts the cap of a dead
// ship) -> "even" sinkers rolled to ~-38 deg (Yamato -38.7, capsize 22; Fletcher -37.3; Essex -36.2), against "a small flood does not capsize".
inline Pose poseOf(bool isDead, Fate fate, const Attitude& now, const Attitude& atDeath, float deadSeconds, const Settings& s) {
    if (!isDead) return Pose{now.list, now.trim};
    return sinkingPose(fate, atDeath, deadSeconds, s);
}

// sinkfix (23.12, flight SINKPROOF1): heel2 stands a flooded hull by a push alone ([heel] fb=0: ownStiffness x sin(commanded), the game's
// buoyancy gives the rest, nothing reads the roll). Past ~60 deg the game's buoyancy fades: a wreck going over to its capsize pose (85 deg) ran past
// the commanded angle, past 90 deg, and the push stayed on: the hull spun round its long axis as it sank (DeRuyter, IJN04: -73, -126, -179, +129,
// +106 deg every 6 s). For a command beyond kFarRoll the push now fades out and turns round over kFadeRoll past the commanded angle, the roll measured
// over the full turn (atan2 of right.y and up.y: asin(right.y) reads 100 deg as 80). Commands up to kFarRoll (every live ship, its list held below
// 0.95 x capsize <= 38 deg; turns; the sea) keep the push unchanged (share 1).
constexpr float kFarRoll = 0.9f, kFadeRoll = 0.1f;
inline float fullRollOf(float rightY, float upY) {                           // radians in [-pi, pi], > 0 right side up (as heel2's lean)
    if (!isNumber(rightY) || !isNumber(upY)) return 0.0f;
    if (absOf(upY) < 1e-6f) return rightY < 0.0f ? -0.5f * kPi : 0.5f * kPi;
    const float a = atanOf(rightY / upY);
    if (upY > 0.0f) return a;
    return rightY < 0.0f ? a - kPi : a + kPi;
}
inline float standShare(float roll, float commanded) {                       // what part of heel2's push to give: 1 .. -1
    const float size = absOf(commanded);
    if (!(size > kFarRoll) || !isNumber(roll)) return 1.0f;
    const float past = (commanded < 0.0f ? -roll : roll) - size;             // how far beyond the commanded angle, on its side
    return 1.0f - 2.0f * clampTo(past / kFadeRoll, 0.0f, 1.0f);
}

// damage control of one step: counter-flooding into the zone opposite the heaviest and pumping the heaviest. room = how much more water the game
// allows (its cap by health) - the water now; water is changed in place
inline Control damageControl(const Hull& hull, float* water, const float* side, const float* along, int count, float room, float crewSpeed,
                             float seconds, const Settings& s) {
    Control c;
    if (!(crewSpeed > 0.0f) || !(seconds > 0.0f) || count < 2) return c;
    const Attitude a = attitudeOf(hull, water, side, along, count, s, true);
    if (absOf(a.list) < s.counterStartDegrees * kDegree) return c;
    const float heavySide = a.list < 0.0f ? 1.0f : -1.0f;                   // list < 0: the right side is down
    int heaviest = -1;
    for (int i = 0; i < count; ++i)
        if (side[i] == heavySide && (heaviest < 0 || water[i] > water[heaviest])) heaviest = i;
    if (heaviest < 0 || !(water[heaviest] > 0.0f)) return c;
    const int half = count >> 1;
    const int opposite = heaviest < half ? heaviest + half : heaviest - half;
    float moment = 0.0f;                                                     // water x side: what is left to balance
    for (int i = 0; i < count; ++i) moment += (water[i] > 0.0f ? water[i] : 0.0f) * side[i];
    const float imbalance = absOf(moment);
    const float d = hull.displacement > 1e-3f ? hull.displacement : 1e-3f;
    if (s.counterFlood && room > 0.0f) {
        float add = s.counterRate * d * crewSpeed * seconds;
        if (add > room) add = room;
        if (add > 0.5f * imbalance) add = 0.5f * imbalance;                  // the opposite side gains, the moment falls by add: half leaves margin for the pumps
        if (add > 0.0f) { water[opposite] += add; c.added = add; c.into = opposite; }
    }
    float pump = s.pumpRate * d * crewSpeed * seconds;
    if (pump > water[heaviest]) pump = water[heaviest];
    if (pump > 0.0f) { water[heaviest] -= pump; c.pumped = pump; c.from = heaviest; }
    return c;
}
}  // namespace sinking
