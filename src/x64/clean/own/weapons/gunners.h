// gunners.h - the computer's gun crews, one step each: find out where the target will be, turn the gun, add a human error, decide whether to fire.
#pragma once
#include "aiming.h"
#include "own/ships/unit_state.h"
#include "own/shared/limits.h"
#include "own/weapons/director/state/settings.h"
#include "realism.h"
#include "night_fire.h"
#include "own/mission/day_clock.h"
#include "own/script/feature_hooks.h"
#include "sectors.h"
#include "aa/aa_gun.h"
#include "aa/ciws_state.h"
#include "missiles/missile_flight.h"
#include "missiles/rail_arm_nodes.h"

namespace weapon_cpp::gunners {
using namespace aiming;

// ---- what all crews do first
inline bool isWorthKeeping(const Actor* target, const Unit* unit) {
    return target != nullptr && target->dead == 0 && unit != nullptr && unit->parent != nullptr && unit->parent->dead == 0 && areHostile(unit->side, target->side);
}
inline void dropBadTarget(Crew* crew) { if (!isWorthKeeping(orderedTarget(crew), crew->unit)) forgetTarget(crew); }
inline bool computerAims(const Crew* crew) { return isComputerPlayer(crew->unit->controllingPlayer); }
inline bool isLocked(const Gun* gun, LockedWeapons group) { return gun->unit != nullptr && (::units::stateOf(gun->unit).lockedWeapons & group) != 0; }
inline float randomDegrees(float most) { return randomBetween(0.0f, most) * kDegree; }
struct Aim { Vec3 point; float distance; };
inline Aim aimAhead(Gun* gun, const Unit* unit, Actor* target) {
    const bool addsOwn = gun->cls->addsOwnVelocity != 0 && unit != nullptr && isKind(unit, kUnit);                       // a shot from something fast keeps its speed
    const Vec3 own = addsOwn ? velocityOf(unit) : Vec3{0, 0, 0};
    Aim a;
    leadTarget(&positionOf(gun), target, gun->ammunition->shot->speed, addsOwn ? &own : noVelocity(), &a.point, &a.distance);
    return a;
}

// ---- light guns: their aim wanders around the target
// How large the next error is: a part of the target's size as seen from here, and a random angle
inline float nextErrorSize(BulletCrew* crew, Actor* target, const Angles& wanted) {
    const BulletSkill& skill = bulletSkills()[crew->level];
    float size = 0.0f;
    if (skill.ofTargetSize > 0.0f) {
        const Vec3 box{0.8f, 0.5f, 0.8f}, middle{0, 0, 0}, edge = pointOnHull(target, &box, &middle, {-1.0f, 1.0f, 1.0f, 1.0f});
        refresh(target);
        const Angles side = anglesFromMuzzle(crew->gun, placed(edge, target->world) + Vec3{0, 1, 0});
        size = wrapped(turnBetween(wanted.yaw, side.yaw) + turnBetween(wanted.pitch, side.pitch)) * skill.ofTargetSize;
    }
    size += randomDegrees(skill.degrees);
    const Actor* const ordered = orderedTarget(crew);
    if (ordered == nullptr || !isKind(ordered, kShip)) return size;
    const bool ofComputer = computerHolds(ordered, 0);
    return size / (ofComputer ? settings()->errorAgainstComputer : settings()->errorAgainstPlayer);
}
inline void drift(AimError& e, float dt, float distance) {
    e.yaw += e.yawRate * dt;
    e.pitch += e.pitchRate * dt;
    const float most = weapon_ranges::maxAimError / distance;                                     // never more than 25 m beside the target
    for (float* const axis : {&e.yaw, &e.pitch}) {
        if (sizeOf(*axis) <= most) continue;
        *axis = held(*axis, -most, most);
        e.left = 1.0f;                                                       // and now back again
        e.yawRate = e.yaw * -0.5f;
        e.pitchRate = e.pitch * -0.5f;
    }
}
inline bool isWorthFiring(const Gun* gun, float distance, const Angles& wanted) {
    if (distance >= gun->ammunition->shot->range * 0.9f) return false;
    return gapBetween(gun->now.yaw, wanted.yaw) + gapBetween(gun->now.pitch, wanted.pitch) < 5.0f * kDegree;
}
// ---- ours ([aa] ciws=1): a CIWS is its own fire control, whoever steers the ship. aa/ciws_rules.h decides (what it takes, when it fires, when it rests),
// here are its eyes and hands: the enemy's missiles in flight (missile_flight.h), what its side sees, the free sector of its mount, the exact lead of its
// radar (no crew error). The kill of a missile stays the SmartCIWS script's (smartweapons.lua luaCIWSControl): this gun shows it and shoots at planes.
inline aafire::V3 v3(const Vec3& v) { return {v.x, v.y, v.z}; }
constexpr float kLowestCiws = -0.05f;                                        // sea skimmers: not into the water
inline Angles ciwsAngles(Gun* gun, const Vec3& point) {
    Angles a = anglesFromMuzzle(gun, point);
    if (a.pitch < kLowestCiws) a.pitch = kLowestCiws;
    return a;
}
inline bool isBoat(const Actor* other) { return isKind(other, kFlyingE) || isKind(other, kFlyingC); }   // kinds 14 and 12: torpedo boats, landing ships (object_kinds.h; "flying" in the names of the list only)
struct CiwsSight { Vec3 place; Actor* object; };                             // of a track; object: nullptr = a missile
constexpr int kCiwsMost = 160;
// everything it could take, or (only != 0) this one target alone
inline int ciwsLooks(Gun* gun, Unit* crew, float reach, uint64_t only, aafire::ciws::Track* tracks, CiwsSight* sights, int most) {
    const aafire::Settings& s = aafire::settings();
    const aafire::ciws::Rules rules;
    const Vec3 here = positionOf(gun), own = velocityOf(crew);
    const Sectors sectors(mountOf(gun));
    uint64_t taken[8];
    const int sisters = only != 0 ? 0 : aafire::ciws::targetsOfSisters(reinterpret_cast<uintptr_t>(static_cast<Unit*>(gun->unit)), reinterpret_cast<uintptr_t>(gun), gameTime(), taken, 8);
    int n = 0;
    const auto add = [&](uint64_t key, const Vec3& place, const Vec3& velocity, Actor* object, bool missile, bool atUs) {
        const Vec3 gap = place - here;
        if (lengthOf(gap) >= reach * rules.track) return;
        const Angles a = ciwsAngles(gun, place);
        if (!sectorsAllow(sectors, wrapped(a.yaw), wrapped(a.pitch), kMayFire)) return;   // the superstructure is there: a sister mount's side
        sights[n] = {place, object};
        aafire::ciws::Track& c = tracks[n++];
        c = {key, missile, object != nullptr && !isKind(object, kPlane), atUs, false, v3(gap), v3(velocity - own), 0.0f};
        for (int i = 0; i < sisters; ++i) c.shared = c.shared || taken[i] == key;
        c.turn = larger(gapBetween(gun->now.yaw, a.yaw) / larger(gun->cls->yawSpeed, 0.1f), gapBetween(gun->now.pitch, a.pitch) / larger(gun->cls->pitchSpeed, 0.1f));
    };
    constexpr uint64_t kMissileKey = 1ull << 63;                            // no address has this bit
    if (only == 0 || (only & kMissileKey) != 0) {
        weapons::missile::ShotView views[::game::limits::kMissilesInFlight];
        const int missiles = weapons::missile::missilesInFlight(views, ::game::limits::kMissilesInFlight);
        for (int i = 0; i < missiles && n < most; ++i) {
            const weapons::missile::ShotView& m = views[i];
            const uint64_t key = kMissileKey | static_cast<uint64_t>(m.id);
            if ((only != 0 && key != only) || !areHostile(crew->side, m.side)) continue;
            const float flat2 = m.fx * m.fx + m.fz * m.fz;
            const Vec3 velocity = flat2 > 1e-6f ? Vec3{m.fx, 0.0f, m.fz} * (s.ciwsMissileSpeed / rootOf(flat2)) : Vec3{0, 0, 0};
            add(key, {m.x, m.y, m.z}, velocity, nullptr, true, m.target != 0 && m.target == gun->unit->networkId);
        }
    }
    if (only == 0 || (only & kMissileKey) == 0) {
        for (const SeenNode* node = knowledgeOf(crew->side)->flying; node != nullptr && n < most; node = node->next) {
            Actor* const other = node->seen->unit;
            if (only != 0 && reinterpret_cast<uintptr_t>(other) != only) continue;         // by its address alone: the target of the last step may be gone
            if (other == nullptr || other->dead != 0 || !isKind(other, kUnit) || !(isKind(other, kPlane) || isBoat(other)) || !areHostile(crew->side, other->side)) continue;
            add(reinterpret_cast<uintptr_t>(other), positionOf(other), velocityOf(other), other, false, false);
        }
    }
    return n;
}
// looks round and takes the most dangerous: its track and sight, false = nothing. The lists are on the stack (nothing is allocated) and only of this call
inline bool ciwsTakes(Gun* gun, Unit* crew, aafire::ciws::Mount& mount, const aafire::ciws::Weapon& weapon, float reach, float now, aafire::ciws::Track& track, CiwsSight& sight) {
    aafire::ciws::Track tracks[kCiwsMost];
    CiwsSight sights[kCiwsMost];
    const int n = ciwsLooks(gun, crew, reach, 0, tracks, sights, kCiwsMost);
    const int at = aafire::ciws::choose(mount, tracks, n, aafire::ciws::Rules{}, weapon, reach, now, [&](int i) { return sights[i].object == nullptr || mayShootAt(gun, sights[i].object); });
    if (at < 0) return false;
    track = tracks[at];
    sight = sights[at];
    return true;
}
inline void ciwsStep(Gun* gun, Unit* crew) {
    namespace ciws = aafire::ciws;
    const ShotClass* const shot = gun->ammunition->shot;
    if (shot == nullptr || crew == nullptr || gun->unit == nullptr || gun->unit->dead != 0) return;
    const aafire::Settings& s = aafire::settings();
    const ciws::Rules rules;
    const ciws::Weapon weapon = ciws::weaponOf(shotNameOf(shot));
    const float now = gameTime(), reach = shot->range * 0.9f;
    ciws::Slot* const slot = ciws::claim(reinterpret_cast<uintptr_t>(gun), reinterpret_cast<uintptr_t>(static_cast<Unit*>(gun->unit)), weapon, now);
    if (slot == nullptr) { trigger(gun, false); return; }
    ciws::Mount& mount = slot->mount;
    ciws::tick(mount, weapon, rules, s.ciwsReload, now, slot->spent.exchange(0, std::memory_order_relaxed));

    ciws::Track track;
    CiwsSight c{};
    bool has = false;
    if (mount.target != 0 && !ciws::isLookDue(mount, now)) {
        has = ciwsLooks(gun, crew, reach, mount.target, &track, &c, 1) != 0;
        if (!has) ciws::loseTarget(mount, now);                              // shot down, or behind the superstructure: look at once
    }
    if (!has && ciws::isLookDue(mount, now)) has = ciwsTakes(gun, crew, mount, weapon, reach, now, track, c);
    bool held = false;
    Angles wanted = gun->now;
    if (has) {
        Vec3 point = c.place;
        float distance = 0.0f;
        if (c.object != nullptr) {
            const Aim aim = aimAhead(gun, crew, c.object);
            point = aim.point;
            distance = aim.distance;
        } else {
            const Vec3 here = positionOf(gun);
            const aafire::V3 v = ciws::speedOf(mount, v3(c.place), track.velocity, now);
            const aafire::V3 to = ciws::meeting(track.gap, v, shot->speed);
            point = here + Vec3{to.x, to.y, to.z};
            distance = ciws::length(to);
        }
        wanted = ciwsAngles(gun, point);
        const bool turned = setTarget(gun, wanted);
        const bool onTarget = gapBetween(gun->now.yaw, wanted.yaw) + gapBetween(gun->now.pitch, wanted.pitch) < 3.0f * kDegree;
        const bool mayTake = c.object == nullptr || !ciws::fliesAway(track);
        held = ciws::fires(mount, rules, s.ciwsSwitch, now, turned && onTarget && mayTake && distance < reach && !isLocked(gun, kLockGuns));
    } else if (ciws::rests(mount, rules, now)) {
        thiscall<void, exe::fn::weapons::BSP_TurningGun_AimToRestAngles>(gun);   // and stands still there
    }
    trigger(gun, held);
    ciws::publish(*slot, now);
    if (s.ciwsLog > 0.0f && now - slot->logged >= s.ciwsLog) {               // for the flight that proves it: ciws_log seconds
        slot->logged = now;
        char line[200];
        std::snprintf(line, sizeof line, "ciws: t %.2f ship %d mount %d yaw %.3f pitch %.3f wanted %.3f %.3f target %s rank %d fire %d rounds %d%s", now, static_cast<int>(gun->unit->networkId),
                      gun->mountIndex, gun->now.yaw, gun->now.pitch, wanted.yaw, wanted.pitch, mount.target == 0 ? "-" : mount.target >> 63 ? "missile" : "plane", mount.rank, held,
                      static_cast<int>(mount.rounds), mount.reloading ? " reloading" : "");
        aafire::logLine(line);
    }
}
inline float threatSecondsAt(const void* unit, const void* target) {
    Entity* const u = static_cast<Entity*>(const_cast<void*>(unit));
    Entity* const t = static_cast<Entity*>(const_cast<void*>(target));
    if (u == nullptr || t == nullptr) return 1.0e9f;
    return aafire::timeToArrive(v3(positionOf(t) - positionOf(u)), v3(velocityOf(t) - velocityOf(u)));
}
inline bool isCiwsGunAt(const void* gun) { return gun != nullptr && aafire::settings().ciws && isCiwsGun(static_cast<const Gun*>(gun)); }
inline const bool kAaHooks = [] {
    aafire::hooks().settings = &aafire::iniSettings;
    aafire::hooks().log = &aafire::logLine;
    aafire::hooks().threatSeconds = &threatSecondsAt;
    aafire::hooks().isCiws = &isCiwsGunAt;
    return true;
}();

inline void __fastcall bulletCrewStep(BulletCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    if (gun != nullptr && aafire::settings().ciws && isCiwsGun(gun)) { ciwsStep(gun, crew->unit); return; }   // ours: whoever steers; it goes to rest by itself
    rest(crew, dt, gun);
    if (!computerAims(crew) || gun == nullptr) return;
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;

    const Aim aim = aimAhead(gun, crew->unit, target);
    const Angles exact = anglesFromMuzzle(gun, aim.point);
    AimError& error = crew->error;
    error.left -= dt;
    if (error.left < 0.0f) {                                                 // better crews correct themselves sooner
        error.left = randomBetween(3.0f, 8.0f) * ramp(0.0f, 1.0f, 6.0f, 0.2f, static_cast<float>(crew->level));
        const float size = nextErrorSize(crew, target, exact);
        error.yawRate = (randomBell(0.0f, size) - error.yaw) / error.left;
        error.pitchRate = (randomBell(0.0f, size) - error.pitch) / error.left;
    }
    drift(error, dt, aim.distance);
    Angles wanted{wrapped(exact.yaw + error.yaw), wrapped(exact.pitch + error.pitch)};
    if (wanted.pitch < 0.0f) wanted.pitch *= 0.5f;                           // rather too high than into the water

    const bool loaded = gun->ammunition != nullptr && gun->ammunition->shot != nullptr;
    trigger(gun, loaded && setTarget(gun, wanted) && isWorthFiring(gun, aim.distance, wanted) && !isLocked(gun, kLockGuns));
}

// ---- naval guns
// Shells go over the waves: a gun that would point below the horizon is raised; against planes to the horizon, else by half of what is below
inline float overTheWaves(float pitch, const Actor* target) {
    constexpr float kLow = -0.02f;
    if (pitch >= 0.0f) return pitch;
    if (isKind(target, kPlane)) return 0.0f;
    return pitch < kLow ? pitch - (pitch - kLow) * 0.5f : pitch;
}
inline realism::ShipType shipTypeOf(const Unit* unit) {
    const bool cruiser = isKind(unit, realism::kCruiserKind);
    const uint8_t* const cls = reinterpret_cast<const uint8_t*>(static_cast<const UnitClass*>(unit->cls));
    const bool heavy = cruiser && cls != nullptr && cls[0x808] != 0;                     // VehicleClass +808h (ai/units.h isHeavyCruiser, ?)
    return realism::typeOf(isKind(unit, realism::kDestroyerKind), cruiser, heavy, isKind(unit, realism::kBattleShipKind));
}
// ours ([realism] open_fire=1, realism.h): the share of its range at which the AI's guns of this ship open fire on ships (1 = all of it)
inline float openFireShare(const Unit* unit, const Actor* target) {
    if (!realism::settings().openFire || unit == nullptr || target == nullptr || !isKind(target, kShip)) return 1.0f;
    return realism::openFireShare(shipTypeOf(unit));
}
// ours ([realism] night_fire=1, night_fire.h): at night a ship fires as far as it sees the target itself, or as its fire control radar reaches
inline const void* directorOfShip(const Actor* ship) { return isKind(ship, kShip) ? static_cast<const void*>(static_cast<const Ship*>(static_cast<const Unit*>(ship))->director) : nullptr; }
inline bool isNightNow() { realism::DayClock day{}; return day_clock::now(day) && realism::atNight(day); }
inline night_fire::Opening nightOpening(const Unit* unit, const Actor* target) {
    const UnitClass* const cls = static_cast<const UnitClass*>(unit->cls);
    return night_fire::openingOf(unit, cls != nullptr ? cls->id : 0, shipTypeOf(unit), target, false);
}
inline bool mayFireAtNight(const Unit* unit, const Actor* target, float distance, float range) {
    if (!night_fire::isOn() || unit == nullptr || target == nullptr || !isKind(unit, kShip) || !isKind(target, kShip) || !isNightNow()) return true;
    script::feature_hooks::asked(script::feature_hooks::kNightFire);
    const void* const director = directorOfShip(unit);
    if (director == nullptr) return distance < nightOpening(unit, target).most();
    auto& own = ::weapons::director::settingsOf(director);
    const float now = gameTime();
    const uint32_t id = static_cast<const Unit*>(target)->networkId;
    if (!own.nightLook.holds(id, now)) own.nightLook.target = id, own.nightLook.since = now, own.nightLook.opening = nightOpening(unit, target);
    const float opening = own.nightLook.opening.most();
    if (distance < opening) return own.nightLook.yes(id, distance, false);
    return ::weapons::director::targetRuleOf(director).isPrimary && distance < range && !own.approach.isWorthWaiting(id, now, distance, opening, realism::Approach::kAtNight) && own.nightLook.yes(id, distance, true);   // named, and it does not get nearer
}
// is the target near enough for this gun? Asked by both crews that fire naval guns: the big guns' (artillery_crew.h) and the ballistic one below
inline bool mayOpenFire(const Unit* unit, const Actor* target, float distance, float range) {
    script::feature_hooks::asked(script::feature_hooks::kOpenFire);
    if (!mayFireAtNight(unit, target, distance, range)) return false;
    const float share = openFireShare(unit, target);
    if (!(share < 1.0f) || distance < range * share) return true;
    const auto settingsOf = [&](const Actor* ship) { const void* const director = directorOfShip(ship); return director != nullptr ? &::weapons::director::settingsOf(director) : nullptr; };
    const auto lastShot = [&](const Actor* ship) { const auto* const of = settingsOf(ship); return of != nullptr ? of->lastMainShot : ::weapons::director::neverFired; };
    const float now = gameTime();
    if (realism::isInFight(now, lastShot(unit), lastShot(target))) return true;
    auto* const own = settingsOf(unit);
    if (own != nullptr && ::weapons::director::targetRuleOf(directorOfShip(unit)).isPrimary) return true;      // the player (or the mission's script) named the target: fire as soon as it is in range
    return own != nullptr && distance < range && !own->approach.isWorthWaiting(static_cast<const Unit*>(target)->networkId, now, distance, range * share);
}
inline void __fastcall shellCrewStep(ShellCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
    if (!computerAims(crew) || gun == nullptr) return;
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;
    const Aim aim = aimAhead(gun, crew->unit, target);
    const Angles exact = anglesFromMuzzle(gun, aim.point);
    const Angles wanted{crew->errorYaw + exact.yaw, overTheWaves(crew->errorPitch + exact.pitch, target)};
    setTarget(gun, wanted);
    if (gun->lastShotTime > crew->errorSince) newError(crew);                // another one after every shot
    const ShotClass* const shell = gun->ammunition->shot;
    const bool inRange = aim.distance > shell->minRange && aim.distance < aa_layers::reachOf(shell, aim.point.y) && mayOpenFire(crew->unit, target, aim.distance, shell->range);   // ours: [aa] layers
    const bool onTarget = gapBetween(gun->now.yaw, wanted.yaw) < kDegree && gapBetween(gun->now.pitch, wanted.pitch) < kDegree;
    trigger(gun, inRange && rail_arms::isAimedFor(gun, onTarget) && !isLocked(gun, kLockGuns));   // ours: the SM-1 of the Perry has a flak crew, and its arm turns after the order
}

// ---- depth charges: dropped when the submarine is, or will be, below the ship
inline bool isAboveSubmarine(const DepthChargeCrew* crew, const Vec3& submarine, const Vec3& velocity) {
    const Vec3 ship = positionOf(crew->unit);
    const float sinkTime = (ship.y - submarine.y - weapon_ranges::depthChargeClearance) / crew->gun->ammunition->shot->sinkSpeed;                      // to 15 m above it
    const Vec3 meeting = submarine + velocity * larger(0.0f, sinkTime);
    const float gap2 = smaller(length2(flat(ship - meeting)), length2(flat(ship - submarine)));
    const float radius = depthChargeSkills()[crew->level].radius;
    return gap2 < larger(weapon_ranges::minDepthChargeRadiusSquared, radius * radius);                         // 100 m always count as close
}
inline void __fastcall depthChargeCrewStep(DepthChargeCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
    const bool pausing = crew->pause > 0.0f;
    if (pausing) crew->pause -= dt;
    if (!computerAims(crew) || gun == nullptr) return;
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;
    crew->untilLook -= dt;
    if (crew->untilLook > 0.0f) return;
    crew->untilLook = 0.1f;
    const Vec3 submarine = positionOf(target);
    const bool surfaced = submarine.y > -2.0f;
    const bool drop = !surfaced && isAboveSubmarine(crew, submarine, velocityOf(target)) && crew->pause <= 0.0f && !isLocked(gun, kLockDepthCharges);
    trigger(gun, drop);
    if (!drop) return;
    if (!pausing) crew->pause -= dt;                                         // from 0 to below 0: the next pause begins
    const DepthChargeSkill& skill = depthChargeSkills()[crew->level];
    if (crew->pause < skill.pauseIfBelow) crew->pause = randomBetween(skill.pauseMin, skill.pauseMax);
}

// ---- gunners that aim at one spot of a ship for a while, then at another
// They start to fire 40 m inside of their range and within 6 degrees, they stop 20 m outside of it or beyond 9 degrees
inline bool wantsToFire(const SpotCrew* crew, float distance) {
    const Angles& is = crew->gun->now;
    const float aside = gapBetween(is.pitch, crew->wanted.pitch) + gapBetween(is.yaw, crew->wanted.yaw);
    const float off = rail_arms::isAimedFor(crew->gun, false) ? 0.0f : aside;   // ours: an arm launcher aims after the order, not before it
    return crew->firing != 0 ? distance <= crew->range + weapon_ranges::stopFireMargin && off <= 9.0f * kDegree : distance < crew->range - weapon_ranges::startFireMargin && off < 6.0f * kDegree;
}
inline void __fastcall holdTriggerFor(SpotCrew* crew, Edx, bool wish, float dt) {                // a wish counts after it has lasted for a moment
    if ((crew->wishesToFire != 0) != wish) {
        crew->wishesToFire = wish;
        crew->wishLeft = wish ? 0.1f : 0.3f;
    } else {
        if (crew->wishLeft >= 0.0f) crew->wishLeft -= dt;
        if (crew->wishLeft <= 0.0f) crew->firing = crew->wishesToFire;
    }
    if (Actor* const target = targetOf(crew)) (void)isKind(target, 2);       // the exe asks and drops the answer (8FEF9A..8FEFB0)
    vcall<void, exe::slot::gun::trigger>(crew->gun, crew->firing);           // the byte as it is (8FEFB5 movzx)
}
inline void chooseSpot(SpotCrew* crew, Actor* target) {
    const Vec3 box{0.6f, 0.6f, 0.6f};
    crew->spot = pointOnHull(target, &box, noVelocity(), spotSkills()[crew->level].from);
    refresh(target);
    const Angles exact = anglesFromMuzzle(crew->gun, placed(crew->spot, target->world));
    crew->wanted.yaw = exact.yaw + randomDegrees(crew->errorDegrees);
    crew->wanted.pitch = exact.pitch + randomDegrees(crew->errorDegrees);
    crew->untilNextSpot = randomBetween(crew->spotTimeMin, crew->spotTimeMax);
}
inline void __fastcall spotCrewStep(SpotCrew* crew, Edx, float dt) {
    dropBadTarget(crew);
    Gun* const gun = crew->gun;
    rest(crew, dt, gun);
    if (!computerAims(crew) || gun == nullptr) return;
    if (orderedTarget(crew) != nullptr && gun->unit != nullptr) {
        const void* const director = guardOf(gun->unit);
        if (director != nullptr && ::weapons::director::settingsOf(director).antiAir == 0) forgetTarget(crew);
    }
    Actor* const target = targetOf(crew);
    if (target == nullptr) return;
    crew->untilNextSpot -= dt;
    if (crew->untilNextSpot < 0.0f) chooseSpot(crew, target);
    setTarget(gun, crew->wanted);
    refresh(target);
    holdTrigger(crew, wantsToFire(crew, lengthOf(placed(crew->spot, target->world) - worldOf(gun->muzzleNode).place)), dt);
}
}  // namespace weapon_cpp::gunners
