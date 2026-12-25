// sectors.h - where a mount may turn and fire: a ring of yaw sectors around it, each with its range of pitch. Half a degree outside still counts.
#pragma once
#include "game_types.h"

namespace weapon_cpp {
struct Sectors {
    const Sector* first;
    int32_t count;
    explicit Sectors(const Mount* mount) : first(mount->sectors), count(mount->sectorCount) {}
    int32_t next(int32_t i, bool up) const { return up ? (i + 1 == count ? 0 : i + 1) : (i == 0 ? count : i) - 1; }
};
inline bool isWithin(float value, float low, float high) { return value + kDegree / 2 >= low && value - kDegree / 2 <= high; }
inline bool holdsYaw(const Sector& s, float yaw) { return isWithin(yaw, s.yawMin, s.yawMax); }

inline bool sectorsAllow(const Sectors& sectors, float yaw, float pitch, SectorUse use) {
    const float y = held(yaw, -kPi, kPi);
    // exe 7F5FC0 / 7F60A0: a pointer walk from the first sector to first + count * 20 on 32-bit addresses (no sector when they are equal), not a loop over a signed count
    const uint32_t begin = addressOf(sectors.first), end = begin + static_cast<uint32_t>(sectors.count) * static_cast<uint32_t>(sizeof(Sector));
    if (begin == end) return false;
    for (uint32_t at = begin; at != end; at += static_cast<uint32_t>(sizeof(Sector))) {
        const Sector& s = *ptr<const Sector>(at);
        if (holdsYaw(s, y) && isWithin(pitch, s.pitchMin, s.pitchMax) && (s.allows & use) != 0) return true;
    }
    return false;
}

// How far the turret has to turn: the short way round, unless a sector it may not enter lies in between; then the other way.
// The first sector on the way that does not fit the wanted pitch decides the pitch for now.
inline Angles turnToMake(const Sectors& sectors, const Angles& from, const Angles& to) {
    Angles turn{turnBetween(from.yaw, to.yaw), turnBetween(from.pitch, to.pitch)};
    const float fromYaw = held(from.yaw, -kPi, kPi), toYaw = held(to.yaw, -kPi, kPi);
    int32_t start = 0;
    while (start < sectors.count && !(holdsYaw(sectors.first[start], fromYaw) && (sectors.first[start].allows & kMayTurn) != 0)) ++start;
    if (start == sectors.count) return turn;                                 // it stands where it may not be: just go

    bool up = turn.yaw >= 0.0f;
    int32_t end = start;
    while (!holdsYaw(sectors.first[end], toYaw) && (sectors.first[end].allows & kMayTurn) != 0) {
        end = sectors.next(end, up);
        if (end == start) return turn;                                       // no sector holds the target
    }
    if ((sectors.first[end].allows & kMayTurn) == 0) {                       // the short way is closed: the long one
        turn.yaw = -turn.yaw;
        up = !up;
        // Gun arcs 25.12: `end` is the target's sector on this way, too. The game kept the closed one (pitch 0..0): the loop below ran past the target
        // into it and drove the pitch to 0, and a turret in a sector with a higher least pitch (over its own ship) stood still for good.
        for (end = start; !holdsYaw(sectors.first[end], toYaw) && (sectors.first[end].allows & kMayTurn) != 0;) {
            end = sectors.next(end, up);
            if (end == start) return turn;
        }
    }

    const float wanted = turn.pitch + from.pitch;
    for (int32_t i = start; i != end; i = sectors.next(i, up)) {
        const Sector& s = sectors.first[i];
        if (isWithin(wanted, s.pitchMin, s.pitchMax)) continue;
        turn.pitch = turnBetween(from.pitch, s.pitchMin > wanted ? s.pitchMin : s.pitchMax);
        break;
    }
    return turn;
}

// The nearest yaw where the mount may fire: the wanted one or an edge of the next firing sector to the left or right.
constexpr float kNoYaw = 3.40282347e+38f;                                    // none within `most`
inline float nearestFiringYaw(const Sectors& sectors, float yaw, float most) {
    const float y = held(yaw, -kPi, kPi);
    int32_t at = 0;
    while (at < sectors.count && !holdsYaw(sectors.first[at], y)) ++at;
    if (at == sectors.count) return kNoYaw;
    if ((sectors.first[at].allows & kMayFire) != 0) return yaw;
    float best = kNoYaw, way = kTwoPi;
    for (const bool up : {false, true}) {
        for (int32_t i = sectors.next(at, up); i != at && (sectors.first[i].allows & kMayTurn) != 0; i = sectors.next(i, up)) {
            const Sector& s = sectors.first[i];
            if ((s.allows & kMayFire) == 0) continue;
            const float edge = gapBetween(yaw, s.yawMin) <= gapBetween(yaw, s.yawMax) ? s.yawMin : s.yawMax, gap = gapBetween(yaw, edge);
            if (gap < way) { best = edge; way = gap; }
            break;
        }
    }
    return way > most ? kNoYaw : best;
}
}  // namespace weapon_cpp
