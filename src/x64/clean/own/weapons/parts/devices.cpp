#include "own/scene/world_state.h"
// devices.cpp - what units ask about their weapons, catapults when they come into the world, the steady effects of guns, the wake of a torpedo.
#include "own/ships/unit_state.h"
#include "own/ships/role_state.h"   // the visibility of a unit lives in the owner of the role owner layer
#include "../director/state/settings.h"
#include "../own_functions.h"
#include "../../shared/owners.h"
#include "../racks/racks_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../shared/strings.h"
#include "../torpedo_sight.h"
#include "own/effects/effect_parts.h"
#include "../clock.h"

namespace weapons::parts {
using namespace weapons::racks;
using game::u16;
namespace calls {
using namespace weapons::racks::calls;
}  // namespace calls
namespace {
template <class T> T& at(void* object, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset); }
template <class T> const T& at(const void* object, u32 offset) { return *reinterpret_cast<const T*>(static_cast<const u8*>(object) + offset); }

// ---- units
bool maySpend(const Unit* ship, const GunClass* cls) { return cls->category != kTorpedoTube || ship->spareTorpedoes != 0; }
void spend(Unit* ship, const GunClass* cls) { if (cls->category == kTorpedoTube && ship->spareTorpedoes > 0) --ship->spareTorpedoes; }
u32 lastLaunched(const void* ship) {
    const s32 place = ::units::stateOf(ship).launch.lastSlot;
    return place < 0 ? 0 : at<u32>(ship, 0x550 + 0x18 * static_cast<u32>(place));
}
bool isRocketPlane(const Unit* plane) {                                   // its class says so, or most of its many guns are rocket rails
    if (at<u8>(plane->cls.get(), 0x809)) return true;
    s32 guns = 0, rockets = 0;
    for (const s32 category : {2, 3, 4, 6}) {
        if (plane->guns[category].count == 0) continue;                   // the game looks at the count before the nodes
        for (const GunNode* node = plane->guns[category].first.get(); node; node = node->next.get()) {
            const Shot* shot = node->item->cls354->ammunition->shot.get();
            rockets += std::strncmp(at<game::String>(shot, 0x18).text(), "Rocket", 6) == 0;                    // strncmp of the C text, as the game
            ++guns;
        }
    }
    return guns > 7 && 2 * rockets > guns;
}
bool hasNoFiringSector(const Mount* mount) { return static_cast<u32>(mount->sectors.count) <= 1 && !(mount->sectors[0].allows & kMayTurn); }           // ?
bool flakRange(void* cls) {
    const bool isNew = own::deriveRange(cls);
    if (isNew) at<float>(cls, 0xD8) = at<float>(cls, 0x58) / at<float>(cls, 0x50);
    return isNew;
}
void initTorpedoBoat(Unit* boat) {
    constexpr u32 kHoldsFormation = 4;                                    // ? bit
    call(exe::fn::ship::init, boat);
    if (global<u8>(owners::game<u32>() + 0x19D0)) {
        void* director = at<Ref<void>>(boat, 0x738).get();
        own::sendOrderFlags(director, ::weapons::director::settingsOf(director).orderFlags & ~kHoldsFormation);
    }
    at<u8>(boat, 0x118C) = 0;
    at<float>(boat, 0x1188) = at<float>(boat->cls.get(), 0x808);
}
// a kamikaze squadron takes the place of the bomb with this number
void replaceFlyingBomb(Entity* plane, s32 number) {
    constexpr s32 kFollowsUnit = 38;                                    // ? a screen
    const auto takeFade = [](Entity* to, const Entity* from) {
        const ::units::RoleState& was = ::units::roleOf(from);              // both are role owners: the visibility lives in their owners
        const bool isWhole = global<u8>(exe::var::showsAll) || was.forcedVisible;
        ::units::roleOf(to).visibility = isWhole ? 1.0f : was.visibility;
        ::units::roleOf(to).visibilityTarget = isWhole ? 1.0f : was.visibilityTarget;
    };
    at<s32>(plane, 0x6B8) = number;
    using PlaceInList = ListNode<Entity>;
    const void* world = at<Ref<void>>(&global<u8>(owners::game<u32>()), 0x19CC).get();
    const PlaceInList* place = at<Ref<PlaceInList>>(world, 0x238).get();
    while (place && at<s32>(place->item.get(), 0x484) != number) place = place->next.get();
    if (!place) return;
    Entity* bomb = place->item.get();
    void* screens = owners::view<Ref<void>>().get();
    if (at<s32>(screens, 0x20) == kFollowsUnit) {
        const void* camera = at<Ref<void>>(at<Ref<void>>(screens, 0x8C).get(), 0x4C).get();
        if (camera && at<Ref<Entity>>(camera, 0x398).get() == bomb) call(exe::fn::unit::show, at<u32>(screens, 0x40), {callVirtual(plane, 80)});
    }
    takeFade(plane, bomb);
    own::showBomb(bomb, false);
    if (sessionMode() != kGuest) call(exe::fn::entity::remove, bomb, {2});
}

// ---- catapults
s32 setPlanes(Gun* catapult, s32 planes) { return catapultOf(catapult).stock = catapultOf(catapult).unknown484 = planes; }
Node* modelOf(const Gun* gun) { const auto* parts = at<Ref<void>>(gun, 0x360).get(); return parts ? at<Ref<Node>>(parts, 0x160).get() : nullptr; }
Node* newNode(const char* name) {
    const u32 memory = callRegisters(exe::fn::node::memory, 372, 0);
    const game::OwnedString text(name ? name : "");
    return memory ? call<Node*>(exe::fn::node::construct, memory, {&text}) : nullptr;
}
void putOnShip(Gun* catapult) {                                           // its node, with a model or without
    Matrix frame;
    const bool hasModel = catapult->cls->unknown38 != 0;
    Node* model = modelOf(catapult);
    catapult->muzzleNode.address = catapult->pitchNode.address = 0;
    setRef(catapult->yawNode, !hasModel ? newNode(at<Ref<const char>>(catapult->cls.get(), 0x54).get()) : model ? at<Ref<Node>>(model, 0xC).get() : nullptr);
    if (Node* node = catapult->yawNode.get()) {
        callVirtual(node, 14, {call(exe::fn::gun::mountFrame, catapult, {&frame})});
        call(exe::fn::node::putBelow, node, {callVirtual(catapult->parent.get(), 6)});
    }
    if (hasModel && model) {
        catapult->pitchNode.address = call(exe::fn::node::find, model, {"base"});       // exe_receivers: holder [[gun+360h]+160h], as the exe
        catapult->muzzleNode.address = call(exe::fn::node::find, model, {"barrel"});    // exe_receivers: holder [[gun+360h]+160h], as the exe
    }
    localOf(catapult) = *call<const Matrix*>(exe::fn::gun::mountFrame, catapult, {&frame});
    forgetWorld(catapult);
    callVirtual(catapult, 111, {at<s32>(catapult->unit->cls.get(), 0xC8)});
    if (at<u32>(catapult, 0x358)) {
        const game::OwnedString state("destroyed");
        callVirtual(catapult, 101, {&state, 0});
    }
}
void initCatapult(Gun* catapult) {
    CatapultState& c = catapultOf(catapult);
    call(exe::fn::device::setUp, catapult);
    catapult->barrelCount = 1;
    at<u32>(catapult, 0x44C) = 0;
    setRef(catapult->reloadLeft, static_cast<float*>(game::allocate(sizeof(float))));
    *catapult->reloadLeft.get() = -1.0f;
    at<float>(catapult, 0x450) = 0.0f;
    c.sledge = c.settledSledge = classOf(catapult)->sledgeStart;
    if (decidesHere()) call(exe::fn::gun::createBots, catapult);
    if (catapult->unit) {
        if (const Mount* mount = catapult->mount()) {
            const auto angle = [](float given) { return given == kNever ? 0.0f : given; };
            c.rest = c.now = c.settled = c.wanted = {angle(mount->restYaw), angle(mount->restPitch)};
        }
    }
    if (::world::stateOf(catapult->descriptor.get()).chainMode) putOnShip(catapult);
    at<Ref<Node>>(catapult, 0x3CC) = catapult->muzzleNode ? catapult->muzzleNode : catapult->pitchNode ? catapult->pitchNode : catapult->yawNode;
    for (s32 barrel = 0; barrel < catapult->barrelCount; ++barrel) call(exe::fn::gun::setReload, catapult, {barrel, 0.0f, 0});
    applyNodeFlags(catapult);
}

// ---- the wake of a torpedo: bubbles on the surface; below two depths of its run they are cut off
struct Torpedo : Entity {
    u8 unknown150[0x310 - 0x150];
    Flight flight;
    u8 unknown3E4[0x47C - 0x3E4];
    float depth;                                                          // it swims there, below 0
    u8 unknown480[0x498 - 0x480];
    float swimSeconds;
};
FIELD_AT(Torpedo, depth, 0x47C); FIELD_AT(Torpedo, swimSeconds, 0x498);
Vec3 placeIn(const Vec3& v, const Matrix& m) { return turned(v, m) + m.place; }
constexpr s32 kBubbles = 4;                                                  // the bubbles part of a torpedo's wake (its foam trail)
void firstBubbles(Effect* wake, Counted<Effect>& part) { call(exe::fn::effect::childOfKind, wake, {&part, kBubbles}); }
struct Strip : effects::Part { s32 isWaiting, startedForwards; float time, idleTime, startTime; };      // one foam strip (effects/foam_trail.cpp FoamPart)
FIELD_AT(Strip, isWaiting, 0x1C); FIELD_AT(Strip, startTime, 0x2C);
void leaveNoTrail(Effect* wake) {                                         // no strip draws from now on: torpedo_sight.h says why they are not all stopped
    auto* const effect = reinterpret_cast<effects::Effect*>(wake);
    const game::Guard guard(effects::effectLock());
    const auto place = [effect](s32 i) {
        effects::Part* const part = effect->running[i].get();
        return part && part->type == kBubbles ? static_cast<Strip*>(part) : nullptr;
    };
    torpedo_sight::leaveNoTrail(place, effect->running.count, [wake](Strip* strip) {
        Counted<Strip> hold{};
        hold.set(strip);
        call(exe::fn::effect::retireChild, wake, {hold});                    // lets go of our hold
        hold.address = 0;
    });
}
void updateWakeOf(Torpedo* torpedo, float seconds) {
    torpedo->swimSeconds += seconds;
    if (!torpedo->flight.swims()) return;
    const torpedo_sight::Settings& sight = torpedo_sight::settings();
    const torpedo_sight::Drive drive = sight.wake || sight.detect ? torpedo_sight::driveOfClass(torpedo->flight.cls.get()) : torpedo_sight::Drive::kSteam;
    if (sight.detect && torpedo->flight.side >= 0) {                      // ours [realism] torpedo_detect: the list of running torpedoes (torpedo_sight.h);
        const Matrix& world = worldOf(torpedo);                           // a shot without a side stays out of it (the game's rule)
        torpedo_sight::report(torpedo, torpedo->flight.side, world.place.x, world.place.y, world.place.z, world.forward.x, world.forward.z,
                              drive, ::weapons::gameTime());
    }
    Effect* wake = torpedo->flight.waterTrail.get();
    if (!wake) return;
    const Vec3 place = placeIn(torpedo->flight.trailPlace, worldOf(torpedo->flight.entity.get()));
    call(exe::fn::shot::touchWater, wake, {&place});
    at<float>(wake, 0x54) = callVirtualFloat(torpedo, 14);                // speed
    at<Vec3>(wake, 0x68) = worldOf(torpedo).forward;
    at<u32>(wake, 0x2C) = 0;
    if (sight.wake) {                                                     // ours [realism] torpedo_wake (torpedo_sight.h)
        if (!torpedo_sight::keepsTrail(drive, torpedo->swimSeconds)) {   // oxygen after its launch bubbles, electric: no foam trail
            leaveNoTrail(wake);
            return;                                                       // not the rule below: it stops the whole wake (sound, bubbles) without a trail
        }
    }
    if (!(at<float>(torpedo->flight.cls.get(), 0xF4) > 0.0f)) return;
    Counted<Effect> bubbles{};
    firstBubbles(wake, bubbles);
    if (2.0f * torpedo->depth > worldOf(torpedo).place.y) leaveNoTrail(wake);
    else if (!bubbles) {
        call(exe::fn::pointEffect::stopAllParts, wake);
        call(exe::fn::effect::stop, wake);
    }
    bubbles.set(nullptr);
}
void updateWake(Torpedo* torpedo, float seconds) {                       // the torpedo brings its own world matrix up to date before and after, whatever the wake does
    worldOf(torpedo);
    updateWakeOf(torpedo, seconds);
    worldOf(torpedo);
}

// ---- an effect that all guns of a kind share while they fire, one for each kind of ammunition; it ends when the last gun stops
struct SteadyAmmunition { u8 unknown00[0x18]; Counted<Effect> description; u8 unknown1C[0x1C]; Counted<Effect> effect; game::Tree<u32> users; };
static_assert(offsetof(SteadyAmmunition, effect) == 0x38 && sizeof(SteadyAmmunition) == sizeof(Ammunition));
void startSteadyEffect(SteadyAmmunition* ammunition, const Gun* gun) {
    static constexpr Matrix kNoTurn = {{1, 0, 0}, 0, {0, 1, 0}, 0, {0, 0, 1}, 0, {0, 0, 0}, 1};
    const u32 muzzle = at<u32>(gun, 0x3CC);
    const auto isBelow = [](u32 a, u32 b) { return a < b; };
    if (ammunition->users.find(muzzle, isBelow) != ammunition->users.endNode()) return;
    if (ammunition->users.count == 0) {
        Counted<Effect> made{}, description{};
        description.set(ammunition->description.get());                   // the callee lets go of it
        callRegisters(exe::fn::effect::startOnNode, &made, muzzle, {description, &kNoTurn, 1, 0, 0});
        ammunition->effect.set(made.get());
        made.set(nullptr);
    }
    ammunition->users.insert(muzzle, isBelow);
}

// ---- the rest
bool isBomberOnDeck(const void* cls) { return callVirtual<bool>(cls, 23, {16}) || callVirtual<bool>(cls, 23, {22}); }            // ? level and dive bombers
bool seesPlace(const void* lookout, float x, float y, float z) { return call<bool>(exe::fn::hit::traceLine, at<u32>(lookout, 0x68), {x, y, z}); }
bool hitsOnLine(void* hit, const Vec3* from, const Vec3* to, u32 filter, const Entity* only) {                                       // only: look at this unit alone
    return call<bool>(exe::fn::hit::lineThroughTree, call(exe::fn::hit::space, 0), {from, to, only ? only->collisionNode() : 0u, filter, hit});
}
s32 idOfClass(const void* cls) { return at<s32>(cls, 0x28); }             // ?
struct Hit { Ref<Entity> entity, shot; Vec3 place; float damage; };
void setShot(Hit* hit, Entity* shot) {
    setRef(hit->shot, shot);
    if (shot) hit->damage = callVirtualFloat(shot, 21);
}
u32 shooterOf(const Hit* hit) {
    const void* weapon = hit->shot ? callVirtual<const void*>(hit->shot.get(), 66) : nullptr;
    return weapon ? at<u32>(weapon, 0xAC) : 0;
}
Vec3* kamikazeAim(const void* approach, Vec3* out) {                      // a little above the deck, higher from far away
    *out = at<Vec3>(approach, 0x84);
    out->y = std::max(out->y, 1.0f) + ramp(8.0f, 40.0f, 2.0f, 0.0f, at<float>(approach, 0x60));
    return out;
}
s32 dropResult(const void* task) { return at<u8>(task, 0x4B9) ? 2 : 0; }
bool rocketHits(void* task, u32) { at<float>(task, 0x43C) = 0.0f; return true; }
float rocketWaits(void* task) {
    void* follows = &at<u8>(task, 0x520);
    return at<u32>(task, 0x310) == addressOf(follows) ? callFloat(exe::fn::shot::flightWait, follows) : -1.0f;
}
struct ScoreTable { u8 unknown0000[0x1428]; u32 pointsOfKind[15]; float factor; };
static_assert(offsetof(ScoreTable, factor) == 0x1464);
s32 pointsLeft(ScoreTable* table, s32 kind, s32 level) {
    const float points = *call<const float*>(exe::fn::score::ofKind, table->pointsOfKind, {&kind});
    const auto& factors = global<game::Vector<float>>(call(exe::fn::score::settings, 0) + 0x2C);
    return level >= 0 && level < factors.size() ? static_cast<s32>(std::rint(factors[level] * (table->factor * points))) : 0;
}

#define ROW(ADDRESS, NAME, F) {ADDRESS, "weapon_devices", NAME, GAME_MEMBER(F)}
x32::Rep rows[] = {
    ROW(0x810D80, "maySpend", maySpend),
    ROW(0x810DA0, "spend", spend),
    ROW(0x953A60, "lastLaunched", lastLaunched),
    ROW(0x74A8D0, "isRocketPlane", isRocketPlane),
    ROW(0x7F6CA0, "hasNoFiringSector", hasNoFiringSector),
    ROW(0x70C0B0, "flakRange", flakRange),
    ROW(0x857C80, "initTorpedoBoat", initTorpedoBoat),
    ROW(0x953A80, "replaceFlyingBomb", replaceFlyingBomb),
    ROW(0x6EB660, "setPlanes", setPlanes),
    ROW(0x6ECBE0, "initCatapult", initCatapult),
    ROW(0x8571F0, "updateWake", updateWake),
    ROW(0x732210, "startSteadyEffect", startSteadyEffect),
    ROW(0x47B850, "isBomberOnDeck", isBomberOnDeck),
    ROW(0x864BA0, "seesPlace", seesPlace),
    ROW(0x472520, "idOfClass", idOfClass),
    ROW(0x470350, "setShot", setShot),
    ROW(0x4704E0, "shooterOf", shooterOf),
    ROW(0x9ABA30, "kamikazeAim", kamikazeAim),
    ROW(0x9ADDB0, "dropResult", dropResult),
    ROW(0x7B6D00, "rocketHits", rocketHits),
    ROW(0x7B7270, "rocketWaits", rocketWaits),
    ROW(0x910500, "pointsLeft", pointsLeft), {0x904400, "weapon_devices", "hitsOnLine", GAME_STDCALL(hitsOnLine)},
};
extern "C" const x32::Fn k3a_0047B850 = (GAME_MEMBER(isBomberOnDeck)); extern "C" void k3_0047B850(x32::Cpu& c) { k3a_0047B850(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::parts
extern "C" const x32::Fn k3a_00470350 = &x32::FnT<decltype(&::weapons::parts::setShot)>::adapt<x32::CC_THISCALL, &::weapons::parts::setShot>; extern "C" void k3_00470350(x32::Cpu& c) { k3a_00470350(c); }   // K3 direct target (batch 6: adapter of this module)
namespace weapons::own {
s32 idOfClass(const void* cls) { return parts::idOfClass(cls); }
void setShot(void* hit, void* shot) { parts::setShot(static_cast<parts::Hit*>(hit), static_cast<parts::Entity*>(shot)); }
}  // namespace weapons::own
