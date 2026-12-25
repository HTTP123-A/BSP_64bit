// gun_fire.h - one shot: the barrel, the scatter, the effects, and the thing that flies.
#pragma once
#include "../shared/owners.h"
#include "gun.h"
#include "../fx/muzzle_blast.h"
#include "muzzle_flame.h"
#include "shell_fire.h"
#include "dispersion.h"
#include "gunnery_log.h"
#include "gunners.h"
#include "own/script/feature_hooks.h"
#include "missiles/missile_flight.h"
#include "missiles/cell_launch.h"
#include "missiles/launch_style.h"
#include "missiles/player_shot.h"
#include "missiles/rail_arm_nodes.h"
#include "director/state/settings.h"
#include "aa/aa_gun.h"
#include "aa/ciws_state.h"
#include "../fx/night_light.h"   // ours [night]: AA at a plane in a searchlight beam (scatterOf)
#if __has_include("gen_src/shared/salvo_plan.h")
#include "gen_src/shared/salvo_plan.h"
#else
#include "salvo_plan.h"
#endif

namespace weapon_cpp::gun_fire {
using gun::isArtillery;

// ---- scatter
inline bool isShell(int32_t shotKind) { return shotKind >= kShellFirst && shotKind <= kShellLast; }
// the crew or pilot of the computer whose skill changes the scatter; nullptr = a player, or nobody
inline const void* scatterSource(const Gun* gun) {
    const Unit* const unit = gun->unit;
    if (unit == nullptr || gun->ammunition->shot == nullptr) return nullptr;
    if (isKind(unit, kPlane) && gun->cls->kind == kPlaneBarrels) return computerHolds(unit, 1) ? static_cast<const Plane*>(unit)->pilot : nullptr;
    const int32_t kind = gun->ammunition->shot->kind;
    if (kind == kTorpedoShot) return gun->torpedoCrew != nullptr && computerHolds(unit, 5) ? gun->torpedoCrew : nullptr;
    if (kind == kDepthCharge) return !computerHolds(unit, 7) ? nullptr : gun->depthChargeCrewB != nullptr ? gun->depthChargeCrewB : gun->depthChargeCrewA;
    if (kind == kFlakShot) return computerHolds(unit, 3) ? gun->flakCrew : nullptr;
    if (isShell(kind)) return computerHolds(unit, 4) ? gun->shellCrew : nullptr;
    return gun->bulletCrew != nullptr && computerHolds(unit, 2) && computerHolds(unit, 3) ? gun->bulletCrew : nullptr;
}
inline float scatterOf(const Gun* gun) {
    const bool light = gun::isAntiAir(gun->cls->kind);
    const float scatter = light && settings()->exactGuns != 0 ? 0.0f : gun->ammunition->scatter;
    const void* const source = scatterSource(gun);
    float lit = 1.0f;                                                        // ours [night] searchlights: a plane in a beam is easier to hit
    if ((light || (gun->ammunition->shot != nullptr && gun->ammunition->shot->kind == kFlakShot)) && gun->target.object != nullptr && ::night_light::active())
        lit = ::night_light::aaScatter(static_cast<const void*>(static_cast<Actor*>(gun->target.object)));
    return (source != nullptr ? scatter * scatterFactorOf(source) : scatter) * lit;
}
// tubes side by side: evenly from -spread / 2 to spread / 2
inline float tubeAngle(float spread, int32_t tubes, int32_t tube) { return tubes < 2 ? 0.0f : spread / static_cast<float>(tubes - 1) * static_cast<float>(tube) - spread * 0.5f; }
// a random point in a cone around the barrel. turn, out: given when another computer has fired this shot
inline Vec3 scattered(Gun* gun, const Axes& muzzle, float scatter, bool isGiven, float turn, float out) {
    if (!isGiven) {
        turn = randomBetween(0.0f, kTwoPi);
        out = sineOf(scatter) / cosineOf(scatter) * randomBetween(0.0f, 1.0f);
        if (gun->unit != nullptr && gun->ammunition->shot != nullptr && isShell(gun->ammunition->shot->kind)) out *= gun->unit->shellScatter;
    }
    const float modifier = scatterModifier(gun->unit);
    gun->scatterTurn = turn * modifier;                                      // sent to the other players
    gun->scatterOut = out * modifier;
    return muzzle.forward + (muzzle.up * cosineOf(gun->scatterTurn) + muzzle.right * sineOf(gun->scatterTurn)) * gun->scatterOut;
}

// ---- which barrel, from where
inline int32_t nextReadyBarrel(const Gun* gun) {                             // the first loaded one from the barrel on, else that barrel
    for (int32_t i = 0; i < gun->barrelCount; ++i) {
        const int32_t barrel = (gun->barrel + i) % gun->barrelCount;
        if (gun->reloadLeft[barrel] <= 0.0f) return barrel;
    }
    return gun->barrel;
}
inline void chooseBarrel(Gun* gun) {
    const bool isShared = isKind(gun, kSharedGun);
    if (isShared && isGuest()) {                                             // the host has said which one
        const int32_t last = static_cast<int32_t>(gun->cls->muzzles.size()) - 1;
        gun->barrel = gun->barrelFromHost > last ? last : gun->barrelFromHost;
        if (gun->barrel < 0) gun->barrel = 0;
        return;
    }
    gun->barrel = nextReadyBarrel(gun);
    if (isShared) gun->barrelFromHost = gun->barrel;
}
inline Matrix muzzleMatrix(const Gun* gun) {
    const Matrix& muzzle = worldOf(gun->muzzleNode);
    const Entity* const carrier = gun->parent;
    if (carrier == nullptr || !movesBetweenSteps(carrier)) return muzzle;
    Matrix room;
    return *movementSince(carrier, &room) * muzzle;
}
inline bool takeRound(Gun* gun, int32_t barrel) {                            // true: the last one; the barrel then gets a new magazine
    Magazine* const m = gun->magazine;
    if (m->left == nullptr) return false;
    return --m->left[barrel] <= 0;
}
inline void throwBack(Gun* gun) {                                            // recoil; some models have no barrels that move
    if (gun->cls->recoilDistance == 0.0f || static_cast<uint32_t>(gun->barrel) >= gun->barrels.size()) return;
    Barrel& barrel = gun->barrels.first[gun->barrel];
    if (barrel.speed == 0.0f) barrel.speed = gun->cls->recoilSpeed;
}
// attack_trace=1 (test driver only): each round with the angles of its mount, the muzzle and the line of the barrel in the ship's own frame.
// tools/linuxfly/gunarcs/ga_judge.py lays that line against the model of the ship.
inline void traceShot(const Gun* gun, const Matrix& muzzle, const Vec3& place) {
    if (!attack_trace::listener || asShip(gun->unit) == nullptr) return;
    const Unit* const unit = gun->unit;
    const Matrix& ship = unit->world;
    const Vec3 at = place - ship.place, way = muzzle.forward;
    const auto own = [&ship](const Vec3& v) { return Vec3{dot(v, ship.right), dot(v, ship.up), dot(v, ship.forward)}; };
    const Vec3 from = own(at), to = own(way);
    attack_trace::listener->event(addressOf(unit), "event=shot unit=%d class=%d mount=%d yaw=%.2f pitch=%.2f from=%.2f,%.2f,%.2f way=%.4f,%.4f,%.4f", static_cast<int>(unit->networkId),
                                  unit->cls != nullptr ? *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(static_cast<const UnitClass*>(unit->cls)) + weapons::missile::kVehicleIdAt) : 0,
                                  gun->mountIndex, gun->now.yaw / kDegree, gun->now.pitch / kDegree, from.x, from.y, from.z, to.x, to.y, to.z);
}
inline bool isInMenu() { const InputState* const s = input()->state; return s->menuOpen != 0 && s->menuTime > 0.0f; }       // ?

// ours (missiles/cell_launch.h): a Missile shot fired steeply upward starts at its cell on the deck, and the device's launch effect stands there
inline bool isCellLaunch(const Gun* gun, const Vec3& direction) {
    const ShotClass* const shot = gun->ammunition->shot;
    return shot != nullptr && shot->kind == weapons::missile::kMissileShot && !rail_arms::isReleasing(gun) && weapons::missile::cell::isCellLaunch(direction.y);
}
// ours (missiles/launch_style.h): the missile of a ship launcher leaves by its launcher kind (cell, canister, arm), not flat along the aim
inline void shipMissileDirection(Gun* gun, Vec3& direction) {                 // not const: positionOf refreshes the ship
    const ShotClass* const shot = gun->ammunition->shot;
    if (shot == nullptr || shot->kind != weapons::missile::kMissileShot || asShip(gun->unit) == nullptr) return;
    if (rail_arms::isReleasing(gun)) { direction = rail_arms::release().direction; return; }   // along the rail as it stands (missiles/rail_arm.h)
    namespace launch = weapons::missile::launch;
    positionOf(gun->unit);                                                   // its world matrix up to date
    const Vec3 bow = gun->unit->world.forward;
    const launch::Dir d = launch::shipLaunchDirection(gun::missileVehicleOf(shot), launch::Dir{direction.x, direction.y, direction.z}, launch::Dir{bow.x, bow.y, bow.z});
    direction = Vec3{d.x, d.y, d.z};
}
// the local player's own missile trigger: group 6 / 7 fire (missiles/player_shot.h). Not "a gun the player controls": the guns of the
// player's own ship count as his, and their SmartAuto salvos went through unplanned (B10.53 TRN9: 4 Tomahawks + 1 Harpoon at one target).
inline bool isPlayersTrigger(const Gun* gun) { return weapons::missile::playerShot().gun == addressOf(gun); }
// ours: a ship's AI (crews, SmartAuto salvos) launches only what the salvo plan allows (shared/salvo_plan.h): at most 4 anti-ship missiles
// and 2 SAMs guided at once, and an anti-ship missile only while some target in its reach still needs one (missile_flight.cpp
// shipHasRoom: W - C over the targets, less the side's missiles still in their cells). Otherwise it holds: nothing is launched just
// to be redirected. The player's own trigger never holds.
inline Actor* missileTargetOf(Gun* gun);
// what this shot goes at: the target of the order an arm launcher carries out, the player's own, else what the launcher, its crew or the ship aims at
inline Actor* shotTargetOf(Gun* gun) {
    if (rail_arms::isReleasing(gun) && rail_arms::release().target != nullptr) return rail_arms::release().target;
    if (isPlayersTrigger(gun) && weapons::missile::playerShot().target != 0) return reinterpret_cast<Actor*>(static_cast<uintptr_t>(weapons::missile::playerShot().target));
    return missileTargetOf(gun);
}
inline bool hasChosenTarget(const Unit* unit) {                           // the player gave this ship a target (T, right click) and it is still there
    const Ship* const ship = asShip(unit);
    return ship != nullptr && ship->director != nullptr && directorTarget(ship->director) != nullptr && weapons::director::targetRuleOf(addressOf(static_cast<const void*>(ship->director))).isPrimary != 0;
}
// ours (missiles/player_shot.h crewMayTake): the crew of the ship he steers leaves him one loaded cell of a SAM the ship has several cells of
inline bool leavesOneBack(const Gun* gun, int32_t vehicle) {
    int loaded = 0, all = 0;
    const auto partAt = [](uint32_t address) { return reinterpret_cast<const Entity*>(static_cast<uintptr_t>(address)); };
    const auto fields = [](const Entity* e) { return reinterpret_cast<const exe_fields::Entity*>(e); };
    for (const Entity* part = partAt(fields(gun->unit)->firstPart); part != nullptr; part = partAt(fields(part)->nextPart)) {
        if (!isKind(part, weapons::kinds::kGun)) continue;
        const Gun* const one = static_cast<const Gun*>(part);
        const ShotClass* const shot = one->ammunition != nullptr ? static_cast<const ShotClass*>(one->ammunition->shot) : nullptr;
        if (shot == nullptr || shot->kind != weapons::missile::kMissileShot || gun::missileVehicleOf(shot) != vehicle || !gun::isOperational(one, {})) continue;
        for (int32_t b = 0; b < one->barrelCount; ++b) {
            if (one->reloadLeft[b] >= gun::kNeverLoaded) continue;           // nothing left to load
            ++all;
            if (one->reloadLeft[b] <= 0.0f) ++loaded;
        }
    }
    return !weapons::missile::crewMayTake(loaded, all);
}
inline uint32_t playerObject() { return addressOf(static_cast<const void*>(static_cast<Actor*>(owners::playerObject<Ptr32<Actor>>()))); }
inline bool shipHolds(Gun* gun, const ShotClass* shot) {
    if (asShip(gun->unit) == nullptr || isPlayersTrigger(gun)) return false;
    const int32_t vehicle = gun::missileVehicleOf(shot);
    const bool sam = msl::salvo::isSam(vehicle);
    if (sam) {                                                            // ours: no aircraft or missile to fire at (missiles/target_rule.h), or one behind a hill it cannot get over
        Actor* const target = shotTargetOf(gun);
        if (target == nullptr || !gun::missileClearsGround(gun, shot, target) || gun::hasEnoughSams(gun, shot, target)) return true;
        if (gun::isSteered(gun->unit) && leavesOneBack(gun, vehicle)) return true;
    }
    const int32_t owner = gun->unit->networkId;
    if (!sam && gun::isSteered(gun->unit) && weapons::missile::keepsAntiShip(addressOf(gun->unit), true, hasChosenTarget(gun->unit), gameTime())) return true;
    if (!sam && weapons::missile::guidedBy(owner, false) >= msl::salvo::kAntiShipPerShip) return true;
    return !weapons::missile::shipHasRoom(owner, vehicle);                // SAMs: SmartFc midcourse of its class; others: a target with room
}
// ours: may the player's own missile go, and at what? One rule (missiles/target_rule.h playersTarget): a kind this missile hits, a SAM only within its
// reach, no land in the way. Without a target of his an anti-ship missile stays; a SAM takes the first aircraft in reach its launcher, crew or ship
// aims at, and createShot is given the same one. Not fired: he is told why.
inline Actor* missilePicks(Gun* gun, int which);
inline weapons::missile::rule::Refusal playersShotRefused(Gun* gun, const ShotClass* shot) {
    weapons::missile::PlayerShot& order = weapons::missile::playerShot();
    Actor* const chosen = reinterpret_cast<Actor*>(static_cast<uintptr_t>(order.target));
    Actor* const picks[] = {missilePicks(gun, 0), missilePicks(gun, 1), missilePicks(gun, 2)};
    const auto aimed = weapons::missile::rule::playersTarget(gun::missileVehicleOf(shot), chosen, picks,
        [shot](Actor* target) { return gun::missileAcceptsThing(shot, target); }, [gun, shot](Actor* target) { return gun::missileCanHit(gun, shot, target); },
        [gun, shot](Actor* target) { return gun::missileClearsGround(gun, shot, target); });
    if (aimed.refused == weapons::missile::rule::Refusal::None) order.target = addressOf(aimed.target);
    return aimed.refused;
}
inline void __fastcall fire(Gun* gun, Edx, bool isGiven, float turn, float out) {
    if (isInMenu() || gun->dead != 0 || (gun->failure > 0 && !isGuest())) return;
    if (const ShotClass* const shot = gun->ammunition->shot; shot != nullptr && shot->kind == weapons::missile::kMissileShot && isPlayersTrigger(gun)) {
        weapons::missile::PlayerShot& order = weapons::missile::playerShot();
        order.refused = playersShotRefused(gun, shot);
        if (order.refused != weapons::missile::rule::Refusal::None) return;   // fireMissile (parts/weapon_groups.h) tells him
    }
    if (const ShotClass* const shot = gun->ammunition->shot; shot != nullptr && shot->kind == weapons::missile::kMissileShot &&
        (weapons::missile::heldFromOthers(addressOf(gun), addressOf(gun->unit), gun::missileVehicleOf(shot), gameTime(), playerObject()) ||   // the player's: group 6 / 7 chosen, or a press waits
         shipHolds(gun, shot))) return;
    if (const ShotClass* const shot = gun->ammunition->shot; isMissile(shot) && rail_arms::takes(gun, shot, shotTargetOf(gun))) return;   // ours: an arm launcher turns first (missiles/rail_arm_nodes.h)
    const bool byArm = rail_arms::isReleasing(gun);                           // the arm is there: this is the shot of its order
    if (byArm) rail_arms::release().hasLeft = true;
    const Matrix muzzle = muzzleMatrix(gun);
    chooseBarrel(gun);
    const int32_t barrel = gun->barrel;
    const bool hasMuzzles = gun->cls->muzzles.size() > 0;

    const float scatter = scatterOf(gun);
    Vec3 direction = muzzle.forward;
    if (gun->ammunition->shot->kind == kTorpedoShot) {
        float angle = tubeAngle(scatter, static_cast<int32_t>(gun->cls->muzzles.size()), barrel);
        if (!isGiven && gun->ammunition->shot->homingYawRate == 0.0f)        // ours: the gyro error of an unguided torpedo (dispersion.h)
            angle += weapons::dispersion::torpedoGyroError(weapons::dispersion::settings(), weapons::dispersion::nextUnit(), weapons::dispersion::nextUnit());
        direction = turnedAround(direction, muzzle.up, angle);
    } else if (scatter > 0.0f) direction = scattered(gun, muzzle.axes(), scatter, isGiven, turn, out);
    shipMissileDirection(gun, direction);

    const Vec3 inGun = hasMuzzles ? gun->cls->muzzles.first[barrel] : Vec3{0, 0, 0};
    Vec3 place = hasMuzzles ? placed(inGun, muzzle) : worldOf(gun->yawNode).place;
    if (byArm) place = rail_arms::release().place;                           // where the missile on the rail is drawn
    const bool isCell = isCellLaunch(gun, direction);
    if (isCell) place.y = weapons::missile::cell::cellHeight(worldOf(gun->yawNode).place.y);   // ours: out of its deck cell (missiles/cell_launch.h)
    if (const ShotClass* const shot = gun->ammunition->shot; shot != nullptr && shot->kind == weapons::missile::kMissileShot && !byArm && asShip(gun->unit) != nullptr)
        vls_lids::openFor(gun, place, direction, gun::missileVehicleOf(shot), isCell);   // ours: its cell's lid / tube's cover opens first (missiles/vls_lid.h)
    traceShot(gun, muzzle, place);
    const int32_t magazine = hasMuzzles ? barrel : 0;
    const bool isLast = takeRound(gun, magazine);
    weapon_cpp::spawnShot(gun, &place, &inGun, &direction, isLast);
    if (const ShotClass* const fired = fx::blast::mode() && hasMuzzles ? gun->ammunition->shot : nullptr; fired && (isShell(fired->kind) || fired->kind == kFlakShot || isAaBullet(gun))) {
        const Vec3 axis = muzzle.forward;
        fx::blast::fire(gameTime(), isShell(fired->kind) ? fired : nullptr, aafire::calibreOf(shotNameOf(fired)), place.x, place.y, place.z, axis.x, axis.y, axis.z);
    }
    if (isLast) gun->magazine->left[magazine] = gun->magazine->shotsPerBarrel;

    throwBack(gun);
    weapon_cpp::rearm(gun, barrel, true);
    gun->barrelPause = gun->ammunition->barrelPause;
    gun->barrel = (barrel + 1) % gun->barrelCount;
}

// ---- what is seen, heard and felt of a shot
inline void startSteadyFire(Gun* gun, const Matrix& muzzle) {                // flame of a gun that fires on and on
    EffectDescription* const description = gun->ammunition->steadyFireEffect;
    if (description == nullptr) return;
    if (gun->steadyFire == nullptr) {
        Ptr32<Effect> effect = nullptr;
        startEffect(&effect, description, gun->muzzleNode, &muzzle);
        keepEffect(&gun->steadyFire, &effect);
        letGo(effect);
        setLoudness(gun->steadyFire, gun->unit->silentGuns != 0 ? 0.0f : 1.0f);
    } else moveEffect(gun->steadyFire, &muzzle);
    tellFireEffect(gun->unit, gun, nullptr);
}
inline void feelSteadyFire(Gun* gun, bool isOwn) {
    if (gun->ammunition->steadyFeel == 0 || (gun->steadyFeelOn != 0) == isOwn) return;
    if (isOwn) startFeel(gun->ammunition, gun); else stopFeel(gun->ammunition, gun);
    gun->steadyFeelOn = isOwn;
}
// the device's fire effect (FireEfx, loaded with the device class) at the cell of a cell launch
inline void startCellFire(Gun* gun, const Vec3& cell) {                    // the fire effect at the cell, in the world (the burst and its smoke stay there)
    EffectDescription* const description = gun->ammunition->fireEffect;
    if (description == nullptr) return;
    const Matrix place = matrixOf(kUpright, cell);
    Effect* const effect = startEffect(description, &place);
    if (effect != nullptr) {
        effect->startedHere = 1;
        setLoudness(effect, gun->unit->silentGuns != 0 ? 0.0f : 1.0f);
    }
    tellFireEffect(gun->unit, gun, effect);
    letGo(effect);
}
inline void startMuzzleFire(Gun* gun, const Matrix& muzzle) {
    EffectDescription* const description = gun->ammunition->fireEffect;
    if (description == nullptr) return;
    Effect* const effect = startEffect(description, gun->muzzleNode, &muzzle);
    if (effect != nullptr) {
        effect->startedHere = 1;
        setLoudness(effect, gun->unit->silentGuns != 0 ? 0.0f : 1.0f);
    }
    tellFireEffect(gun->unit, gun, effect);
    letGo(effect);
}
inline void startAtCamera(const Gun* gun) {                                  // only for the player who fires
    Entity* const camera = static_cast<Game*>(owners::game<Ptr32<Game>>())->camera;
    if (camera == nullptr || gun->ammunition->playerFireEffect == nullptr) return;
    const Matrix place = matrixOf(kUpright, positionOf(camera));
    Effect* const effect = startEffect(gun->ammunition->playerFireEffect, &place);
    if (effect != nullptr) effect->startedHere = 1;
    letGo(effect);
}
inline void shake(const Gun* gun) {
    if (gun->ammunition->cameraShake == 0.0f || static_cast<Game*>(owners::game<Ptr32<Game>>())->camera == nullptr) return;
    const Actor* steered = static_cast<Actor*>(owners::playerObject<Ptr32<Actor>>());
    if (steered == nullptr) return;
    if (isKind(steered, kSquadron)) steered = static_cast<const Squadron*>(steered)->leader;
    if (gun->unit == steered) shakeCamera(static_cast<Game*>(owners::game<Ptr32<Game>>())->camera, gun->ammunition->cameraShake);
}
inline void holdOthersBack(const Gun* gun) {                                 // the guns of a ship do not fire all at once
    Unit* const unit = gun->unit;
    if (isArtillery(gun->cls->kind)) ::units::stateOf(unit).fire.artilleryPause = randomBetween(0.075f, 0.225f);
    if (gun->cls->kind == kTorpedoTube) ::units::stateOf(unit).fire.torpedoPause = torpedoPauseFor(unit);
}

// ---- ours: AA fire that is drawn (aa/aa_rules.h, [aa] of bsp_ultra.ini). Every round still flies and hits as before; only every Nth of a
// light AA mount starts its tracer, far ones flash less, and (merge=k) one round in k flies with k times the damage.
struct AaRound { bool isAa = false, flash = true, flies = true, tracer = true; float damage = 1.0f; };
inline AaRound aaRound(Gun* gun) {
    AaRound r;
    const aafire::Settings& s = aafire::settings();
    if (!isAaBullet(gun)) {                                                    // rounds of every AA bullet count (balance: damage_*)
        const ShotClass* const heavy = gun->ammunition != nullptr ? static_cast<const ShotClass*>(gun->ammunition->shot) : nullptr;
        if (heavy != nullptr && heavy->kind == kFlakShot) { aafire::count(aafire::state().fired, aafire::kHeavy); aafire::maybeLog(gameTime()); }
        return r;
    }
    r.isAa = true;
    const aafire::Band band = bandOf(gun);
    const uint32_t count = aafire::nextRound(gun);
    const float camera = cameraMetres(gun), now = gameTime();
    const int k = band == aafire::kCiws ? 1 : s.merge;                           // a CIWS never merges: its few rounds are its whole defence
    r.flies = aafire::flies(count, k);
    r.damage = aafire::damageFactor(s, band) * static_cast<float>(r.flies ? k : 1);
    aafire::count(aafire::state().fired, band);
    if (band == aafire::kCiws) aafire::ciws::spend(gun);                       // its magazine (gunners.h ciwsStep)
    if (s.visuals) {
        const int every = aafire::tracerEvery(s, band, camera);
        const int everyFlying = k > 1 ? (every + k / 2) / k : every;
        r.tracer = r.flies && aafire::isDrawn(count / static_cast<uint32_t>(k), everyFlying < 1 ? 1 : everyFlying) && aafire::takeTracer(now);
        r.flash = r.tracer || camera < s.flashNearM || aafire::isDrawn(count, s.flashEvery);
    }
    if (r.tracer && r.flies) aafire::count(aafire::state().drawn, band);
    aafire::maybeLog(now);
    return r;
}
inline float& damageFactorOf(Shot* shot) { return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(shot) + 0xD0); }   // Flight::damageFactor
inline thread_local float aaShotDamage = 1.0f;                               // the factor createShot gives the shots of this round

// ---- what flies
enum class Tracer { noShot, no, yes };
inline Tracer nextInPattern(Gun* gun, bool isLast) {
    Tracer result = isLast ? Tracer::yes : Tracer::no;
    if (gun->tracerPattern != -1) {
        const uint32_t entry = gun->magazine->pattern[gun->patternPlace];
        result = entry == 0 ? Tracer::noShot : (entry & 2) != 0 ? Tracer::yes : Tracer::no;
    }
    const int32_t length = gun->magazine->shotsPerBarrel * gun->shotsInOne;
    gun->patternPlace = length == 0 ? 0 : (gun->patternPlace + 1) % length;
    return result;
}
inline bool isMadeByHost(int32_t shotKind) { return (shotKind >= 8 && shotKind <= 15) || shotKind == 18 || shotKind == 19; }
inline void createAll(Gun* gun, const Vec3* place, const Vec3& direction, bool tracer) {       // some guns fire a ring of shots
    const int32_t count = gun->cls->shotsPerTrigger;
    if (count <= 1) { weapon_cpp::createShot(gun, place, &direction, tracer); return; }
    const bool isSteep = direction.y * direction.y > 0.998f * length2(direction);
    const Vec3 right = unitOf(cross(isSteep ? Vec3{0, 1, 0.1f} : Vec3{0, 1, 0}, direction)), up = unitOf(cross(direction, right));
    for (int32_t i = 0; i < count; ++i) {
        const float angle = static_cast<float>(i) * kTwoPi / static_cast<float>(count);
        const Vec3 one = direction + (right * cosineOf(angle) + up * sineOf(angle)) * gun->cls->shotCone;
        weapon_cpp::createShot(gun, place, &one, tracer);
    }
}
// how late the fuse of a flak shell is (flakOrder starts with 0). No order: a script fires a gun nobody has aimed yet (GunForceFire)
inline float fuseOf(const ShotOrder* order) { return order != nullptr ? order->value : 0.0f; }
inline void sendShot(const Gun* gun) {
    const bool hasFuse = gun->cls->kind == kFlak || (gun->cls->kind == kDualPurpose && gun->ammunitionIndex == 1);
    ShotMessage m;
    shotMessage(&m, gun, gun->barrelFromHost, gun->scatterTurn, gun->scatterOut, hasFuse, hasFuse ? fuseOf(gun->shotOrder) : 0.0f);
    sendToAll(gun, &m.base);
}
inline void __fastcall spawnShot(Gun* gun, Edx, const Vec3* place, const Vec3* inGun, const Vec3* wanted, bool isLast) {
    const int32_t player = gun->controllingPlayer == kNobody && isKind(gun, kPlaneGun) ? gun->unit->gunPlayer : gun->controllingPlayer;
    const bool isOwn = player == static_cast<Game*>(owners::game<Ptr32<Game>>())->localPlayer;
    const Matrix muzzle = flameInMuzzle(*inGun);                             // turned: the flame lies along the barrel
    if (gun->triggerHeld != 0) {
        startSteadyFire(gun, muzzle);
        feelSteadyFire(gun, isOwn);
    }
    const AaRound round = aaRound(gun);
    if (isCellLaunch(gun, *wanted) || rail_arms::isReleasing(gun)) startCellFire(gun, *place);
    else if (round.flash) startMuzzleFire(gun, muzzle);
    else tellFireEffect(gun->unit, gun, nullptr);                           // ours: not drawn, still heard of
    holdOthersBack(gun);
    if (isOwn) startAtCamera(gun);
    shake(gun);

    Tracer tracer = nextInPattern(gun, isLast);
    if (tracer == Tracer::yes && !round.tracer) tracer = Tracer::no;
    const ShotClass* const shot = gun->ammunition->shot;
    if (shot == nullptr || tracer == Tracer::noShot || (isGuest() && isMadeByHost(shot->kind))) return;
    if (round.flies) {
        Vec3 direction;
        shotDirection(gun, &direction, wanted);
        aaShotDamage = round.damage;
        createAll(gun, place, direction, tracer == Tracer::yes);
        aaShotDamage = 1.0f;
    }
    if (isKind(gun, kSharedGun)) sendShot(gun);
}

inline const Plane* asPlane(const Unit* unit) { return isKind(unit, kPlane) ? static_cast<const Plane*>(unit) : nullptr; }
inline const Actor* shooterOf(const Unit* unit, const Plane* plane) {        // shots of a led squadron count for its first plane
    return plane != nullptr && plane->ledByPlayer > 0.0f ? static_cast<const Actor*>(plane->squadron->leader) : unit;
}
inline void setUsualLook(Shot* shot) {
    const Vec3 one{1, 1, 1}, still{0, 0, 0};
    setLook(shot, &one, &still);
}
inline bool isNearPlayersShip(const Gun* gun) {
    Actor* const player = static_cast<Actor*>(owners::playerObject<Ptr32<Actor>>());
    if (gun->ammunitionIndex != 0 || player == nullptr || !isKind(player, kShip)) return false;
    return length2(gun->shotPlace - positionOf(player)) < 150.0f * 150.0f && gun->unit != player;
}
inline Actor* missilePicks(Gun* gun, int which) {                            // what aims for a launcher: itself, its crew, its ship
    if (which == 0) return gun->target.object;
    if (which == 1) { const Crew* const crew = gun::missileCrewFor(gun); return crew != nullptr ? targetOf(crew) : nullptr; }
    const Ship* const ship = asShip(gun->unit);
    Entity* const ordered = ship != nullptr && ship->director != nullptr ? directorTarget(ship->director) : nullptr;
    return ordered != nullptr && isKind(ordered, kUnit) ? static_cast<Actor*>(ordered) : nullptr;
}
inline Actor* missileTargetOf(Gun* gun) {                                    // only what this missile hits (missiles/target_rule.h): a SAM never takes a ship
    const ShotClass* const shot = gun->ammunition->shot;
    for (int which = 0; which < 3; ++which)
        if (Actor* const target = missilePicks(gun, which); target != nullptr && (shot == nullptr || shot->kind != weapons::missile::kMissileShot || gun::missileAcceptsThing(shot, target)))
            return target;
    return nullptr;
}
// ours (script/feature_hooks.h): the computer's ships fire, so the rules of its gun and torpedo crews must have been asked
inline void checkHooks(Gun* gun, const Shot* shot) {
    namespace hooks = script::feature_hooks;
    const Unit* const unit = gun->unit;
    if (unit == nullptr || !isKind(unit, kShip) || !isComputerPlayer(gun->controllingPlayer)) return;
    if (shot->cls->kind == kTorpedoShot) { if (realism::settings().torpedoSettings && gun->torpedoCrew != nullptr) hooks::happened(hooks::kTorpedoSetting); return; }
    if (!realism::settings().openFire || !isShell(shot->cls->kind)) return;
    const Actor* const target = shell_fire::shellTargetOf(gun);
    if (target == nullptr || !isKind(target, kShip)) return;
    hooks::happened(hooks::kOpenFire);
    if (night_fire::isOn() && gunners::isNightNow()) hooks::happened(hooks::kNightFire);
}
// ours [realism] gunnery_log (gunnery_log.h): a ship's shell at a ship is counted
inline void logGunnery(Gun* gun, const Shot* shot) {
    const Unit* const unit = gun->unit;
    if (!gunnery_log::isOn() || !isShell(shot->cls->kind) || unit == nullptr || !isKind(unit, kShip)) return;
    Actor* const target = shell_fire::shellTargetOf(gun);
    if (target == nullptr || !isKind(target, kShip)) return;
    const auto& cls = gunnery_log::seenAs<gunnery_log::ClassOfShip>(static_cast<const UnitClass*>(unit->cls));
    const bool cruiser = isKind(unit, realism::kCruiserKind);
    const gunnery_log::Shooter by{unit->side, realism::typeOf(isKind(unit, realism::kDestroyerKind), cruiser, cruiser && cls.isHeavyCruiser != 0, isKind(unit, realism::kBattleShipKind)), unit->networkId, cls.id};
    const float longest = gunnery_log::seenAs<gunnery_log::GunsOfUnit>(unit).artilleryRange;
    if (!gunnery_log::shell(by, gameTime(), lengthOf(positionOf(target) - positionOf(gun)), shot->cls->range, realism::mainBattery(shot->cls->range, longest)) || !gunners::isNightNow()) return;
    const void* const director = gunners::directorOfShip(unit);
    gunnery_log::atNight(by, detection::sightMetres(unit, target, true), detection::sightMetres(unit, target, false), detection::holds(unit, target, 1u << realism::kRadar) == 1,
                         radar_date::firesByRadarNow(cls.id), director != nullptr && ::weapons::director::targetRuleOf(director).isPrimary,
                         static_cast<const Unit*>(target)->networkId, lengthOf(flat(gun->shotPlace - positionOf(target))), director != nullptr ? &::weapons::director::settingsOf(director).nightLook : nullptr);
}
inline void __fastcall createShot(Gun* gun, Edx, const Vec3* place, const Vec3* direction, bool tracer) {
    Unit* const unit = gun->unit;
    Vec3 line = *direction;
    float launchSpeed = 0.0f;
    ShotClass* const fired = shell_fire::shotFor(gun, line, launchSpeed);              // ours [scale_fire]: the loaded kind of shell, flat fire held within its range
    Shot* const shot = makeShot(fired, unit->side, place, &line, tracer, isNearPlayersShip(gun), gun->shotOrder);
    if (shot == nullptr) return;
    shot->body->id = gun->id;
    shot->body->side = unit->side;
    gunReceivesShot(gun, shot);
    gun->lastShotTime = gameTime();
    if (launchSpeed > 0.0f && fired->speed > 0.0f) shot->velocity = shot->velocity * (launchSpeed / fired->speed);   // ours: thrown over a slope (gun_path.h)
    if (isShell(shot->cls->kind))                                             // ours: the muzzle speed error of a shell (dispersion.h), the same on every computer
        shot->velocity = shot->velocity * weapons::dispersion::shellSpeedFactor(weapons::dispersion::settings(), weapons::dispersion::bitsOf(gun->scatterTurn),
                                                                               weapons::dispersion::bitsOf(gun->scatterOut) ^ static_cast<uint32_t>(gun->barrel));
    if (gun->cls->addsOwnVelocity != 0) {
        shot->carrierVelocity = velocityOf(unit);
        shot->velocity = shot->velocity + shot->carrierVelocity;
    }
    if (gun->shotsInOne != 1) countAs(shot, static_cast<float>(gun->shotsInOne));
    if (aaShotDamage != 1.0f) damageFactorOf(shot) *= aaShotDamage;          // ours: [aa] merge and band damage (aaRound)
    setUsualLook(shot);
    shot->shooterPlayer = static_cast<uint32_t>(gun->controllingPlayer);
    if (gun->controllingPlayer == kNobody && isKind(gun, kPlaneGun)) shot->shooterPlayer = static_cast<uint32_t>(shooterOf(unit, asPlane(unit))->gunPlayer);
    addShot(unit, shot);
    logGunnery(gun, shot);
    checkHooks(gun, shot);
    shell_fire::spoilCourse(gun, shot);                                     // ours [realism] sub_flinch: the player's torpedo from a shaken boat
    if (shot->cls->kind == weapons::missile::kMissileShot) {                   // ours: its guidance knows who fired it at what (missiles/missile_flight.cpp)
        Actor* const target = shotTargetOf(gun);                               // the player's: fire in group 6 / 7 (parts/weapon_groups.h fireMissile)
        const bool isOwn = isPlayersTrigger(gun);
        const bool outOfRange = isOwn && target != nullptr && !gun::missileCanHit(gun, shot->cls, target);        // warned, still fired
        weapons::missile::launched(addressOf(shot), unit->networkId, target ? target->networkId : 0, outOfRange, isOwn,
                                   msl::salvo::isSam(gun::missileVehicleOf(shot->cls)), unit->side, target ? gun::nearestPlaneOf(gun, target)->networkId : 0, rail_arms::drawnFor(gun));
    }
}

// ---- a shot without a gun: from one point of a moving object to another one, so that it falls exactly there
// The flight in steps of 1/30 s until it is as low as the goal. Returns how long that takes and where it comes down.
struct Landing { float seconds; Vec3 place; };
inline Landing fallDown(const Vec3& from, Vec3 velocity, float goalHeight, float dt) {
    Vec3 place = from;
    float before = from.y + 0.01f;
    float steps = 0.0f;
    const Vec3 flatStep = flat(velocity) * dt;
    if (from.y > goalHeight) {
        do {
            before = place.y;
            place = place + velocity * dt;
            place.y -= 0.5f * kGravity * dt * dt;
            velocity.y -= kGravity * dt;
            steps += 1.0f;
        } while (place.y > goalHeight);
    }
    const float tooFar = (place.y - goalHeight) / (place.y - before);        // part of the last step
    return {(steps - tooFar) / 30.0f, place - flatStep * tooFar};
}
inline void __fastcall shootBetween(Unit* unit, GunClass* cls, Entity* carrier, const Vec3* from, const Vec3* to, float speed, bool tracer) {
    ShotClass* const shotClass = loadedClass(cls)->ammunition->shot;
    if (shotClass == nullptr) return;
    refresh(carrier);
    const Vec3 start = placed(*from, carrier->world), goal = placed(*to, carrier->world);
    const Landing landing = fallDown(start, unitOf(goal - start) * speed, goal.y, 1.0f / (shotClass->timeFactor * 30.0f));
    const Vec3 carried = velocityOf(carrier) * landing.seconds, place = start + carried;
    const Vec3 direction = unitOf(goal + flat(goal - landing.place) + carried - place);
    Shot* const shot = makeShot(shotClass, unit->side, &place, &direction, tracer, false, nullptr);
    if (shot == nullptr) return;
    shot->velocity = direction * speed;
    const Plane* const plane = asPlane(unit);
    const Actor* const shooter = shooterOf(unit, plane);
    setOwner(shot, plane);
    shot->shooterId = shooterIdOf(shooter);
    shot->shooterSide = shooter->side;
    shot->shooterPlayer = shooter->value180;
    setUsualLook(shot);
}

// ---- an order for one shot out of a saved game or a message
inline ShotOrder* __fastcall readShotOrder(void* reader, Edx) {
    TempString type;
    readType(reader, &type);
    ShotOrder* order = nullptr;
    if (type.text != nullptr && gun::isSameText(type.text, "flak")) {
        if (void* const room = newMemory(8)) order = flakOrder(room);
    } else if (type.text != nullptr && gun::isSameText(type.text, "torpedo")) {
        if (void* const room = newMemory(36)) order = torpedoOrder(room, 0.0f, -2.5f, nullptr);
    }
    if (order != nullptr) readOrder(order, reader);
    return order;
}
}  // namespace weapon_cpp::gun_fire
