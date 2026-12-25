// landing_ship.cpp - a landing craft: it asks the nearest base of the enemy for a place on the beach, lowers its ramp, lets the soldiers out and leaves the game.
#include "../shared/owners.h"
#include "site_types.h"
#include "beach.h"
#include "settlements.h"
#include "own/shared/mission_end.h"
#include "../physics/physics_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace ships {
namespace {
constexpr u32 kVehiclePart = 0x310;
bool isGuestNow() { return owners::game<Ref<Game>>().get()->sessionMode == 2; }

// ---- the place on the beach
enum Refusal : s32 { kHasPlace = -8, kBaseIsFull = -4, kAccepted = 1 };      // below -4: no base near enough
s32 askForLanding(LandingShip* ship) {
    if (ship->landingPlace) return kHasPlace;
    s32 reason = 0;
    Unit* const base = fastcall<Unit*, ::game::exe::fn::base::nearestLandingPlace>(&ship->place(), static_cast<u32>(ship->side), 2, &reason);
    if (!base) return reason - 8;
    auto* const place = thiscall<LandingPlace*, ::game::exe::fn::base::takeLandingPlace>(base, ship);
    if (!place) return kBaseIsFull;
    setRef(ship->landingPlace, place);
    u32 message[16];
    send(ship, *thiscall<const Message*, ::game::exe::fn::sessionMessage::landAtPadConstruct>(message, place, base), kToAll);
    return kAccepted;
}
struct MoveTarget { u8 unknown00, hasPlace, unknown02[2]; Ref<Unit> unit; Vec3 place; float unknown14; };
void beginLanding(LandingShip* ship, Unit* landingPlace, Unit* base) {
    constexpr float kSecondsPerCraft = 1.5f;                                 // they land one after the other
    auto* const lock = reinterpret_cast<const Ref<game::Lock>*>(reinterpret_cast<const u8*>(base) + 0x764)->get();
    const game::Guard guard(lock);
    setRef(ship->landingBase, base);
    ship->landingPlace.address = game::addressOf(landingPlace);
    thiscall<void, ::game::exe::fn::buildingPad::setOccupant>(landingPlace, ship);
    ship->landingDelay = (static_cast<float>(ship->number) + randomBetween(0.0f, 0.75f)) * kSecondsPerCraft;
    thiscall<void, ::game::exe::fn::landingTroopManager::launchTroops>(reinterpret_cast<const Ref<void>*>(reinterpret_cast<const u8*>(owners::game<Ref<Game>>().get()) + 0x21D0)->get(), landingPlace, base, ship);       // the soldiers
    if (isGuestNow()) return;
    const MoveTarget target{0, 1, {}, {}, landingPlace->place(), 0.0f};
    thiscall<void, ::game::exe::fn::unit::orderGiven>(ship, exe::var::ship::moveCommand, &target, 1);
}
struct LandingEntry { Ref<u8> unit, unknown04, otherUnit; };
void leaveLandingPlace(const u8* place) {                                    // its craft is gone: the soldiers of every entry stop
    auto* const soldiers = reinterpret_cast<const Ref<void>*>(reinterpret_cast<const u8*>(owners::game<Ref<Game>>().get()) + 0x21D0)->get();
    if (!soldiers) return;
    struct Node { Ref<Node> next, previous; Ref<LandingEntry> entry; };
    const Node* const end = reinterpret_cast<const Ref<Node>*>(place + 0x200)->get();
    for (const Node* node = end->next.get(); node != end; node = node->next.get()) {
        u8* const unit = node->entry->unit ? node->entry->unit.get() : node->entry->otherUnit.get();
        thiscall<void, ::game::exe::fn::manager21D0::clearEntryActive>(soldiers, unit ? unit + 0x1E4 : nullptr);
    }
}
void isWrecked(LandingShip* ship) {
    if (ship->landingPlace) thiscall<void, ::game::exe::fn::ship::isWrecked>(ship->landingPlace.get());
    thiscall<void, ::game::exe::fn::unitInstance::onWrecked>(ship);
}

// ---- on the beach
struct Settlement {
    Matrix start, end;
    float since, gapBefore, gapAfter;
    int type;
    bool finished;
};
Settlements<LandingShip, Settlement> settling;
const ::game::mission_end::Registered kMissionEnd("landing_ship", nullptr, +[] { settling.clear(); });

const beach::Hull* hullOf(int type) {
    return type == 40 ? &beach::higgins : type == 90 ? &beach::daihatsu : nullptr;
}
int craftType(LandingShip* ship) {
    return vcall<s32, 0>(&valueAt<u32>(ship, 0x170));
}
bool intact(LandingShip* ship) {
    return !ship->isDead && !isLeaving(ship) && ship->sinkingSeconds == 0 && ship->health >= ship->fullHealth;
}
void settle(LandingShip* ship) {
    if (!ship->rampIsDown || !intact(ship)) return;
    Settlement* known = settling.find(ship);
    if (known) {                                                             // another craft stood at this address: a loaded game comes with its ramp down, without lowerRamp
        const Vec3 &now = ship->standPose.place, &then = known->start.place;
        if (gameTime() < known->since || std::fabs(now.x - then.x) + std::fabs(now.z - then.z) > 1.0f) settling.forget(ship), known = nullptr;
    }
    if (!known) {
        const int type = craftType(ship);
        const auto* hull = hullOf(type);
        if (!hull) return;
        const Matrix start = ship->standPose;
        auto* world = owners::game<Ref<Game>>()->world.get();
        auto* land = thiscall<u8*, exe::fn::ocean::BSP_World_LandscapeAt>(world, &start.place);
        if (!land) return;
        auto ground = [land](float x, float z) {
            return thiscall<float, exe::fn::ocean::BSP_Landscape_ForwardLocalHeight>(land, x, z)
                - *reinterpret_cast<const float*>(land + 0xA8);
        };
        const Matrix end = beach::rest(start, *hull, ground);
        known = settling.remember(ship, Settlement{start, end, gameTime(), beach::gap(start,*hull,ground),
                                  beach::gap(end,*hull,ground), type, false});
    }
    auto& state = *known;
    const float elapsed = gameTime() - state.since;
    if (!state.finished) {
        ship->standPose = beach::interpolate(state.start, state.end, elapsed);
        if (elapsed >= 1.5f) {
            state.finished = true;
            x32::glog("landing id=%d class=%d gap_m=%.3f->%.3f roll_deg=%.2f->%.2f",
                      int(ship->Unit::number), state.type, state.gapBefore, state.gapAfter,
                      beach::angles(state.start).roll*180/kPi, beach::angles(state.end).roll*180/kPi);
        }
    }
    const Matrix& m = ship->standPose;
    if (ship->ramps) ship->rampPlace = transformed(ship->ramps->pose.place, m);
    auto* controller = bodyOf(ship);
    if (!controller || !controller->physics) return;
    auto* body = static_cast<game::physics::Body*>(controller->physics.get());
    body->pose = {{axis(m.right), axis(m.up), axis(m.forward)}, m.place};
    if (body->motion && !body->is(game::physics::kFixed)) {
        body->motion->before = body->pose;
        body->motion->speed = body->motion->spin = {};
    }
}
void lowerRamp(LandingShip* ship) {
    struct Node { union { FIELD(0x5C, u8, freshness); FIELD(0x120, Vec3, worldPlace); }; };
    ship->rampIsDown = ship->standsStill = 1;
    auto* const node = reinterpret_cast<Node*>(ship->ramps->node.get());
    if (!(node->freshness & 2)) thiscall<void, ::game::exe::fn::node::refreshWorld>(node);
    ship->rampPlace = node->worldPlace;
    ship->standPose = ship->placeInParent;
    settling.forget(ship);
}
void showPlace(u8* vehiclePart, float seconds) {
    auto* const ship = reinterpret_cast<LandingShip*>(vehiclePart - kVehiclePart);
    if (!ship->standsStill) return thiscall<void, ::game::exe::fn::vehicle::showPlace>(vehiclePart, seconds);
    settle(ship);
    ship->placeInParent = ship->standPose;                                   // the waves do not move it
    ship->worldIsFresh = ship->inverseIsFresh = 0;
    for (Unit* part = ship->firstPart.get(); part; part = part->nextPart.get()) forgetPose(part);
}
void move(u8* vehiclePart, float seconds) {                                  // as a ship, and then: its soldiers fight the base
    thiscall<void, ::game::exe::fn::vehicle::move>(vehiclePart, seconds);
    auto* const ship = reinterpret_cast<LandingShip*>(vehiclePart - kVehiclePart);
    if (isGuestNow()) return;
    constexpr DeathWay kVanishes{2};
    if (ship->isDead) { if (ship->isFinished) kill(ship, kVanishes); return; }
    Unit* const base = ship->landingBase.get();
    if (!base) return;
    if (base->side == ship->side) return kill(ship, kVanishes);              // the base is taken
    if (!ship->rampIsDown || fastcall<s32, ::game::exe::fn::side::relation>(reinterpret_cast<const void*>(static_cast<uintptr_t>(ship->side)), game::addressOf(base)) != kEnemy) return;
    const s32 strength = *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(ship->shipClass.get()) + 0x80C);
    const float perSecond = static_cast<float>(strength) - static_cast<Living*>(base)->armour;
    if (perSecond > 0.0f) damage(base, perSecond * seconds);
}
void finishLanding(LandingShip* ship) {                                      // thisTable[ship].LandingFinished = true
    const game::Guard guard(unitsLock());
    const game::OwnedString key("LandingFinished");
    {
        lua_cpp::LuaValue self;
        thiscall<void, ::game::exe::fn::lua::setBool>(thiscall<const void*, ::game::exe::fn::scriptArgs::thisTableOf>(ship, static_cast<lua_cpp::LuaObject*>(&self)), &key, 1);
    }
    ship->isFinished = 1;
    if (owners::missionEvents<Ref<void>>().get()) thiscall<void, ::game::exe::fn::missionEvents::reportShipLanded>(owners::missionEvents<Ref<void>>().get(), ship);
}

x32::Rep rows[] = {
    {0x74A4C0, "ship_landing", "askForLanding", GAME_MEMBER(askForLanding)},
    {0x74A990, "ship_landing", "beginLanding", GAME_MEMBER(beginLanding)},
    {0x6AC550, "ship_landing", "leaveLandingPlace", GAME_MEMBER(leaveLandingPlace)},
    {0x7497F0, "ship_landing", "isWrecked", GAME_MEMBER(isWrecked)},
    {0x74A420, "ship_landing", "lowerRamp", GAME_MEMBER(lowerRamp)},
    {0x74AC30, "ship_landing", "showPlace", GAME_MEMBER(showPlace)},
    {0x749B20, "ship_landing", "move", GAME_MEMBER(move)},
    {0x74AD90, "ship_landing", "finishLanding", GAME_MEMBER(finishLanding)},
};
extern "C" const x32::Fn k3a_0074A420 = GAME_MEMBER(lowerRamp); extern "C" void k3_0074A420(x32::Cpu& c) { k3a_0074A420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074A990 = GAME_MEMBER(beginLanding); extern "C" void k3_0074A990(x32::Cpu& c) { k3a_0074A990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074AD90 = GAME_MEMBER(finishLanding); extern "C" void k3_0074AD90(x32::Cpu& c) { k3a_0074AD90(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace

float landingFootHeight(void* entity, float x, float z, float ground) {
    auto* ship = static_cast<LandingShip*>(entity);
    if (ship->kind != 12 || !ship->standsStill || !ship->rampIsDown || !ship->ramps || !intact(ship)) return ground;
    const auto* hull = hullOf(craftType(ship));
    if (!hull) return ground;
    const auto& ramp = *ship->ramps.get();
    const float hinge = ramp.pose.place.z > 0 ? ramp.pose.place.z : hull->hinge;
    const float deck = valueAt<Vec3>(ship, 0x1220).y;
    return beach::feet(ship->standPose,*hull,deck,hinge,ramp.angle,x,z,ground);
}
}  // namespace ships
