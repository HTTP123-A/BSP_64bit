// hit_test.h - does a shot meet something on the way of one step? The sea, the ground below it, or an object.
#pragma once
#include "game_calls.h"

namespace weapon_cpp::hit_test {
inline WaterHit* __fastcall meetSea(WaterHit* out, const FlightLines* lines) {
    out->hit = 0;
    for (int32_t i = 0; i < lines->count; ++i) {
        const FlightLine& line = lines->line[i];
        if (line.to.y > waveHeight(line.to.x, line.to.y)) continue;          // the game takes the height of the wave at (x, y), not at (x, z)
        Vec3 place;
        meetWave(&place, line.from, line.to);
        out->place = place;
        out->hit = 1;
        break;
    }
    return out;
}
// A plane that has just started does not hit its own base, planes of one squadron do not hit each other
inline bool missesFriend(Plane* plane, const Entity* hit, const ShotClass* cls) {
    const bool sameSquadron = isKind(hit, kPlane) && cls->kind == kCrashingPlane && static_cast<const Plane*>(hit)->squadron == plane->squadron;
    const FlightDeck* const base = plane->base;
    if (plane->flightTime < 2.0f && base != nullptr && plane->launchSteps > 0 && base->runway->carrier == hit) {
        plane->launchSteps = 5;
        return true;
    }
    return sameSquadron;
}
// What one test is about. decides: this computer counts the damage; shows: it starts the effects
struct Test { bool decides, shows; Shot* shot; Plane* plane; const void* still; HitReport report; };
enum Result : uint32_t { kNothing = 0, kPlaneInWater = 2 };                  // everything else comes from the hit itself

inline uint32_t meetWater(Test& t, const Vec3& place, bool silent) {
    if (t.plane != nullptr && (t.plane->dying != 0 || t.plane->dead != 0)) planeHitsWater(t.plane);
    if (isInWater(t.shot)) { leavesWater(t.shot); return kNothing; }
    if (!mayEnterWater(t.shot)) { entersWater(t.shot); return kNothing; }
    t.report.record.place = place;
    if (silent) return kNothing;
    return t.plane != nullptr ? kPlaneInWater : shotHits(t.shot, t.decides, t.shows, &t.report, kHitWater, t.still);
}
inline uint32_t meetObject(Test& t) {
    Entity* const hit = t.report.record.hit;
    if (t.decides && hit != nullptr) { const HitBy by{1, t.shot->body}; tellHit(hit, &by); }
    return shotHits(t.shot, t.decides, t.shows, &t.report, kHitObject, t.still);
}
inline uint32_t follow(Test& t, FlightLines* lines) {
    const ShotClass* const cls = t.report.cls;
    WaterHit water{};
    if (isInWater(t.shot) && cls->ignoresSeaFloor == 0) meetSeaFloor(&water, lines); else weapon_cpp::meetSea(&water, lines);
    widen(lines, randomBetween(cls->widthMin, cls->widthMax));
    Entity* const owner = t.report.owner;
    bool meets = meetsObject(lines, owner != nullptr ? notHitBy(owner) : nullptr, &t.report.record);
    if (t.plane != nullptr) {
        Entity* const hit = t.report.record.hit;
        if (t.plane->squadron != nullptr && meets && hit != nullptr) meets = !missesFriend(t.plane, hit, cls);
        else if (t.plane->launchSteps > 0 && wheelsTouch(t.plane)) --t.plane->launchSteps;
    }
    const bool silent = isGuest() && t.shot->body != nullptr && isKind(t.shot->body, kTorpedo);        // the host tells what a torpedo hits
    if (meets && !silent) return meetObject(t);
    return water.hit != 0 ? meetWater(t, water.place, silent) : kNothing;
}
inline uint32_t __fastcall testLines(bool decides, bool shows, FlightLines* lines, Shot* shot, Entity* owner, ShotClass* cls, const void* still, const void*) {
    Entity* const body = shot != nullptr ? shot->body : nullptr;
    Test t{decides, shows, shot, body != nullptr && isKind(body, kPlane) ? static_cast<Plane*>(body) : nullptr, still, {}};
    const Vec3 way = lines->line[0].to - lines->line[0].from;
    t.report.shot = shot;
    t.report.owner = owner;
    t.report.cls = cls;
    t.report.direction = unitOf(way);
    setShot(&t.report.record, body);
    const uint32_t result = length2(way) > 1e-7f ? follow(t, lines) : kNothing;
    letGo(&t.report.record);
    return result;
}
// from / to by reference: the adapter then reads them in place on the game's stack (12 bytes each, as the exe pops them: ret 0x2C), the same with
// MSVC x64 and g++ (a 12-byte struct by value is a hidden pointer only for MSVC x64, entry.h by_address)
inline uint32_t __fastcall test(bool decides, bool shows, const Vec3& from, const Vec3& to, Shot* shot, Entity* owner, ShotClass* cls, const void* still, const void* last) {
    FlightLines lines{};
    lines.line[0] = {from, to};
    lines.count = 1;
    return weapon_cpp::testLines(decides, shows, &lines, shot, owner, cls, still, last);
}
}  // namespace weapon_cpp::hit_test
