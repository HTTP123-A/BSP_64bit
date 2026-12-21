// ship_life.cpp - what happens to a ship as a whole: it is placed, leaves the map, breaks apart, sinks, launches planes.
#include "own/ships/role_state.h"   // the sell time lives in the owner of the role owner layer
#include "../shared/owners.h"
#include "ship_calls.h"
#include "unit_state.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
// ---- placing
void syncAfterPlacing(Ship* ship) {
    movePart(ship->body.get(), ship->matrix());
    resetAfterMove(ship);
}
// A ship that follows goes to its station in the wake of the leader; only the leader's call (a place near the middle of the map) moves it
void placeAt(Ship* ship, const Vec3* wanted) {
    const bool decides = !isGuest();
    const bool follows = followsInFormation(ship) && decides;
    if (follows && dot(*wanted, *wanted) > 25.0f) return;
    ship->wakePause = 1.25f;
    Vec3 place = *wanted, direction{};
    if (follows) {
        const Formation& formation = *formationOf(ship);
        const StationRow* const station = stationOf(&formation, ship);
        float rest;
        pointOnWake(static_cast<const Ship*>(formation.leader.get()), station->behind[formation.shape], &place, &direction, &rest);
        const float aside = station->aside[formation.shape];
        place = {place.x - aside * direction.z, 0.0f, place.z + aside * direction.x};
    }
    if (placesAreSent()) sendPlace(ship, place, formationOf(ship) ? formationOf(ship)->shape : 0);
    moveTo(ship, place);
    syncAfterPlacing(ship);
    afterPlacing(ship);
    if (follows) setHeading(ship, -headingOf(direction.x, direction.z));
    else if (leadsFormation(ship) && decides)
        for (s32 i = 0, count = formationOf(ship)->memberCount; i < count; ++i)
            if (Unit* const member = formationMember(formationOf(ship), i); member != ship) {
                setPlace(member, nowhere());
                afterPlacing(member);
            }
}
void placeLike(Ship* ship, const Matrix* matrix) {
    moveTo(ship, *matrix);
    syncAfterPlacing(ship);
}

// ---- the border of the map: a warning, then the ship leaves the mission
void leaveMap(Ship* ship, const BorderExit* exit) {
    const bool guest = isGuest();
    const bool decides = !guest && (isSteeredByHand(ship) || !formationOf(ship) || formationOf(ship)->leader.get() == ship);
    if (isLocalPlayer(ship) || decides) send(ship, Note<s32>(80, ::game::exe::vtable::LeaveMapMessage, exit->number), guest ? kToHost : kToAll);
}
void watchBorder(Ship* ship, float seconds) {
    if (ship->isDead) return;
    auto& border = units::stateOf(ship).border;
    if (!isOutside(ship->place()) || !leavesOnItsOwn(ship)) {
        border = {units::kInside, settings().borderSeconds};
        ship->warningSeconds = 0.0f;
        return;
    }
    units::Zone zone = units::kWarned;
    border.seconds -= seconds;
    if (isFarOutside(ship->place(), settings().borderMargin) || border.seconds < 0.0f) {
        zone = units::kMustLeave;
        border.seconds = -1.0f;
    }
    if (!followsInFormation(ship) || isLocalPlayer(ship)) {
        if (isLocalPlayer(ship)) ship->warningSeconds -= seconds;
        else ship->warningSeconds = 1.0f;
        if (border.zone == units::kInside || ship->warningSeconds < 0.0f) {
            reportBorder(ship);
            ship->warningSeconds = settings().borderWarningPause;
        }
    }
    border.zone = zone;
    if (border.seconds < 0.0f) thiscall<void, ::game::exe::fn::ship::watchBorder>(ship, exitAt(ship->place()));
}
void leaveMission(Ship* ship, s32 party) {                                   // the message of leaveMap() arrives
    constexpr s32 kNoExit = 9;                                               // ? mode of the game
    if (gameMode() == kNoExit) return;
    if (owners::missionEvents<Ref<void>>().get() && owners::game<Ref<Game>>().get() && thiscall<bool, ::game::exe::fn::ship::leaveMission>(ship, owners::game<Ref<Game>>().get()->localPlayer)) thiscall<void, ::game::exe::fn::events::reportBorder>(owners::missionEvents<Ref<void>>().get(), ship, 1);
    const game::Guard guard(unitsLock());
    kill(ship, DeathWay{4});
    clearHullShape(ship->body.get());
    setInScript(ship, "ExitZoneParty", party);
}
void leaveInTime(Living* unit) {                                             // the mission has said when
    if (::units::roleOf(unit).sellTime > gameTime() || isGuest()) return;
    countLeaving(unit);
    kill(unit, DeathWay{3});
}

// ---- the end
// 80F9F0: a list counts when its begin is not 0 and (end - begin) / size, signed, is not 0 (a negative length of a whole size or more counts too)
bool hasPieces(const BuildingClass* kind) {
    const auto counts = [](u32 begin, u32 end, s32 size) { return begin != 0 && static_cast<s32>(end - begin) / size != 0; };
    return counts(kind->piecesA, kind->piecesAEnd, 80) || counts(kind->piecesB, kind->piecesBEnd, 28);
}
void breakUp(Ship* ship) {
    if (hasPieces(ship->shipClass.get())) forgetPieces(ship);
    breakInTwo(ship->body.get());
}
void fallApart(Ship* ship) {
    detachAllParts(ship->body.get());
    const BuildingClass& kind = *ship->shipClass.get();
    if (!(kind.shallowLimitA > 0.0f) && !(kind.shallowLimitB > 0.0f)) return;
    kill(ship, DeathWay{1});
    clearHullShape(ship->body.get());
}
void sinkNow(Ship* ship, u32) {
    if (ship->isDead || ship->invincible > 0.0f) return;
    destroyUnit(ship, 1);
    ship->sinkingSeconds = ship->underWaterSeconds = 0.0f;
    deleteObject<16>(ship->pilot);
}
// The health is at its end: small hulls die at once, big ones may break in two
void healthHasChanged(Ship* ship) {
    showDamage(ship);
    if (!(ship->health <= 0.0f)) return;                                      // 827ABB comiss/jb: an unordered health is alive
    if (ship->shipClass->mass < 100.0f) {                                   // 827ADC: the message is 20h bytes, its byte at +1C is 0
        struct HealthChanged : Message { u8 unknown1C, unknown1D[3]; };
        HealthChanged message{Message(154, ::game::exe::vtable::HealthChangedMessage), 0, {}};
        send(ship, message, kToAll);
        return;
    }
    const auto* const body = reinterpret_cast<const UnitParts*>(ship->body.get());
    if (hasBreakPoints(body) && settings().breakUpChance > randomBetween(0.0f, 1.0f)) sendBreakUp(ship);
}
void dropPart(Ship* ship, s32 part) { detachPart(ship->body.get(), part, {0.0f, 0.0f, 0.0f}); }
void destroyAndTell(Unit* unit, s32 way) {
    if (deathsAreSent() && owners::game<Ref<Game>>().get()->sessionMode <= 1) {
        struct DeathNote : Message { u8 unknown1C[4]; u8 way, unknown21[3]; u32 key; };
        DeathNote note{Message(78, ::game::exe::vtable::DeathMessage), {}, static_cast<u8>(way), {}, reinterpret_cast<const u32*>(unit)[112 / 4]};
        sendToOthers(unit, note);
        leaveGroup(unit);
    }
    removeUnit(unit, way);
    reportDeath(unit);
}

// ---- planes it has launched
void addLaunched(Ship* ship, Unit* plane) {
    for (s32 i = 0; i < kLaunchSlots; ++i) {
        if (ship->launched[i].target) continue;
        watch(&ship->launched[i], plane);
        ::units::stateOf(ship).launch.lastSlot = i;
        ::units::stateOf(ship).launch.launching = 0;
        break;
    }
    if (s32& stock = ::units::stateOf(ship).launch.catapultStock; stock > 0) --stock;
}
void leaveShipyard(const Ship* ship) { send(ship, Note<s32>(122, ::game::exe::vtable::LeaveShipyardMessage, 0), kUsual); }

// ---- bases to land at
Unit* landingPlaceOf(Ship* ship) {                                           // where its orders send it, else the nearest
    if (auto* const director = ship->director.get()) {                      // as 812960: the director is asked anew each time (test, kind, answer)
        const auto ordered = [director] { return vcall<Unit*, exe::slot::director::orderedTarget>(director); };
        if (ordered() && ordered()->is(Kind::CommandBuilding)) return ordered();
    }
    return nearestLandingPlace(ship);
}
bool landAt(Ship* ship, Unit* base) {
    if (!vcall<bool, exe::slot::shipClass::canLand>(ship->shipClass.get()) || ship->landingPause > 0.0f) return false;
    if (!base) base = nearestLandingPlace(ship);
    return base && takeLandingPlace(base);
}

// ---- one step of every unit with weapons. part = its second base class
void stepUnit(u8* part, float seconds) {
    auto* const unit = reinterpret_cast<Ship*>(part - 0x310);
    constexpr u32 kPartNumber = 536, kSlot = 92;                            // +218h of this part, slot 5Ch of the unit
    if (*reinterpret_cast<const s32*>(part + kPartNumber) >= 0) vcall<void, kSlot>(unit, 9u);   // 953CC4: ? when the part number is set, that slot of the unit with 9
    stepOneself(unit, seconds);
    if (auto& locked = ::units::stateOf(unit).lockedWeapons; locked && !flagAt(unit, 0x61)) locked = 0;                          // ?
    auto& fire = ::units::stateOf(unit).fire;
    if (fire.artilleryPause > 0.0f) fire.artilleryPause -= seconds;
    if (fire.torpedoPause > 0.0f) fire.torpedoPause -= seconds;
    const s32 player = unit->roleOwner[0];
    if (player != kPlayers && !computerHolds(unit, player)) unit->isHeldByPlayer = 0;
    if (!unit->isHeldByPlayer) stepOutsideMap(unit, seconds);
}

x32::Rep rows[] = {
    {0x8193A0, "ship_life", "placeAt", GAME_MEMBER(placeAt)},
    {0x819840, "ship_life", "placeLike", GAME_MEMBER(placeLike)},
    {0x811E80, "ship_life", "leaveMap", GAME_MEMBER(leaveMap)},
    {0x826D70, "ship_life", "watchBorder", GAME_MEMBER(watchBorder)},
    {0x81BEB0, "ship_life", "leaveMission", GAME_MEMBER(leaveMission)},
    {0x77A650, "ship_life", "leaveInTime", GAME_MEMBER(leaveInTime)},
    {0x80F9F0, "ship_life", "hasPieces", GAME_MEMBER(hasPieces)},
    {0x814520, "ship_life", "breakUp", GAME_MEMBER(breakUp)},
    {0x814560, "ship_life", "fallApart", GAME_MEMBER(fallApart)},
    {0x8110F0, "ship_life", "sinkNow", GAME_MEMBER(sinkNow)},
    {0x827A90, "ship_life", "healthHasChanged", GAME_MEMBER(healthHasChanged)},
    {0x80E440, "ship_life", "dropPart", GAME_MEMBER(dropPart)},
    {0x77D1A0, "ship_life", "destroyAndTell", GAME_MEMBER(destroyAndTell)},
    {0x957450, "ship_life", "addLaunched", GAME_MEMBER(addLaunched)},
    {0x813830, "ship_life", "leaveShipyard", GAME_MEMBER(leaveShipyard)},
    {0x812960, "ship_life", "landingPlaceOf", GAME_MEMBER(landingPlaceOf)},
    {0x8128E0, "ship_life", "landAt", GAME_MEMBER(landAt)},
    {0x953CC0, "ship_life", "stepUnit", GAME_MEMBER(stepUnit)},
};
extern "C" const x32::Fn k3a_0077A650 = GAME_MEMBER(leaveInTime); extern "C" void k3_0077A650(x32::Cpu& c) { k3a_0077A650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00812960 = GAME_MEMBER(landingPlaceOf); extern "C" void k3_00812960(x32::Cpu& c) { k3a_00812960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00813830 = GAME_MEMBER(leaveShipyard); extern "C" void k3_00813830(x32::Cpu& c) { k3a_00813830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00827A90 = GAME_MEMBER(healthHasChanged); extern "C" void k3_00827A90(x32::Cpu& c) { k3a_00827A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00953CC0 = GAME_MEMBER(stepUnit); extern "C" void k3_00953CC0(x32::Cpu& c) { k3a_00953CC0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
