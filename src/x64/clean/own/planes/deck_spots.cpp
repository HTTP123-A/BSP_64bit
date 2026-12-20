// deck_spots.cpp - who uses the deck of a carrier or the runway of an airfield: which plane has to wait for which, the place where the next one gets ready, the elevator.
#include "../shared/owners.h"
#include "air_base.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
float speedOf(const Unit* u) { return callVirtualFloat(u, 14); }
Vec3 localPlace(const Unit* to, const Unit* u) { const Vec3 place = placeOf(u); return worldInverse(to).pose().toWorld(place); }

// ---- one plane stands still, the other comes down behind it: does the second one have to wait?
bool isInTheWay(const Plane* behind, const Plane* ahead) {
    if (!behind || !ahead || behind == ahead || (!behind->isLanding && ahead->isLanding)) return false;
    const auto isBomber = [ahead] { return call<bool>(::game::exe::fn::planes::isParkBomber, ahead); };   // needs more room; the exe asks three times (6CDFDB, 6CE00A, 6CE039)
    (void)callVirtualFloat(behind, 20);                                        // 6CDFB2: asked, the answer is dropped
    (void)placeOf(behind);                                                     // 6CDFC1: its place in the world is brought up to date
    const float faster = speedOf(behind) - 4.1666667f;                        // 6CDFCD: the speed comes before the question what plane is ahead
    const float rolls = std::max(isBomber() ? 1.8f : 0.0f, faster);
    const float braked = rolls * (isBomber() ? 5.0f : 2.0f);
    const float room = std::max(isBomber() ? 12.0f : 2.0f, braked);
    const auto size = [](const Plane* p, u32 offset) { return at<float>(p->cls.get(), offset); };
    const float reach = (size(behind, 0xA0) + size(ahead, 0xA0)) * 0.5f + room;    // how far ahead of its middle it needs the deck to be free
    const Vec3 local = localPlace(behind, ahead);
    if (local.z >= 0.0f && local.z < 1.0f && behind->squadron.address == ahead->squadron.address && behind->index < ahead->index) return false;                          // side by side: the first one goes first
    return local.z >= 0.0f && local.z < reach && std::fabs(local.x) < size(ahead, 0xA4) * 0.8f + size(behind, 0xA4) * 0.5f;
}

bool isInTheWayOf(const void*, const Plane* behind, const Plane* ahead) { return isInTheWay(behind, ahead); }

struct Spot {                                                                // table: 1 step, 5 put a plane there, 6 is it free, 7 has somebody landed, 9 and 10 comes and leaves ...
    union {
        u32 table;
        FIELD(0x04, u8, readyWatch);
        FIELD(0x18, Ref<Plane>, ready);                                      // stands there and waits for the start
        FIELD(0x1C, u8, hasStrangers);                                       // ? some planes have gone to another base
        FIELD(0x20, u8, usersWatch);
        FIELD(0x34, Array<Ref<Plane>>, users);                               // all that are on the deck or on their way down
        FIELD(0x40, float, landingTime);
        FIELD(0x44, Ref<Unit>, field);                                       // of an airfield
    };
    const Holder* holder() const { return callVirtual<const AirBase*>(this, 19)->holder.get(); }
    void dropReady() { if (ready) { unwatch(ready.get(), &readyWatch); ready.address = 0; } }
};
AT(Spot, users, 0x34);
bool isFree(const Spot* s) { return !s->ready; }
void noteLanding(Spot* s) { s->landingTime = global<float>(::game::exe::var::gameTime); }
bool hasLanded(const Spot* s) {
    return std::any_of(s->users.begin(), s->users.end(), [](const auto& p) { return p && p->isLanding && p->unknown910; });
}
bool isClear(const Spot* s, const Plane* p, u32, float, float) {             // may it go on rolling
    if (!p) return false;
    for (const auto& one : s->users) {
        const Plane* other = one.get();
        if (!call<bool>(::game::exe::fn::planes::isInTheWay, s, {p, other})) continue;
        if (call<bool>(::game::exe::fn::planes::isInTheWay, s, {other, p})) {                 // each waits for the other: the one that is farther down the deck goes
            const Holder* holder = s->holder();
            if (!holder) continue;
            const auto onDeck = [holder](const Plane* of) { Vec3 room; const Vec3 place = placeOf(of); return *call<const Vec3*>(::game::exe::fn::airOpsHolder::takeoffLocalPoint, holder, {&room, &place}); };
            const Vec3 here = onDeck(p), there = onDeck(other);
            if (there.z < here.z - 1.5f) return false;
            if (there.z > here.z + 1.5f || std::fabs(here.x) < std::fabs(there.x)) continue;
        }
        return false;
    }
    return true;
}
Spot* spotOf(u8* usersWatch) { return reinterpret_cast<Spot*>(usersWatch - 0x20); }
void appendUser(u8* usersWatch, Plane* p) {
    watch(p, usersWatch);
    spotOf(usersWatch)->users.append({addressOf(p)}, Array<Ref<Plane>>::Growth::kTwicePlusTwo);   // 6CE929
}
void addUser(Spot* s, Plane* p) {
    const u32 end = s->users.items.address + static_cast<u32>(s->users.count) * 4u;   // as 6CED90: std::find over 32-bit addresses (until equal; wraps)
    for (u32 at = s->users.items.address; at != end; at += 4u) {
        Ref<Ref<Plane>> slot; slot.address = at;
        if (slot.get()->get() == p) return;
    }
    appendUser(&s->usersWatch, p);
}
void removeAt(Spot* s, s32 i) {
    unwatch(s->users[i].get(), &s->usersWatch);
    for (; i < s->users.count - 1; ++i) s->users[i] = s->users[i + 1];
    --s->users.count;
}
void removeUser(Spot* s, const Plane* p) {
    for (s32 i = 0; i < s->users.count; ++i) if (s->users[i].get() == p) { removeAt(s, i); return; }
}
void removeUserOfList(u8* usersWatch, const Plane* p) { removeUser(spotOf(usersWatch), p); }
void dropStrangers(Spot* s) {
    for (s32 i = 0; i < s->users.count;) {
        const Plane* p = s->users[i].get();
        if (p && p->site.address != addressOf(s->holder())) removeAt(s, i);
        else ++i;
    }
    s->hasStrangers = 0;
}
void setReady(Spot* s, Plane* p) {
    if (s->ready.get() == p) return;
    s->dropReady();
    setRef(s->ready, p);
    if (p) watch(p, &s->readyWatch);
}


// ---- airfields: planes come out of hangars on paths
Vec3 pointOfPath(const void* path, s32 i) { Vec3 room; return *call<const Vec3*>(::game::exe::fn::planes::pointOfPath, path, {&room, i}); }
void* baseOfField(const Spot* s) { return s->field ? &at<u8>(s->field.get(), 0x72C) : nullptr; }
Vec3* taxiTarget(const Spot* s, Vec3* out, const Plane* p) {                  // the end of the path into the hangar
    const Unit* field = s->field.get();
    const void* path = field ? call<const void*>(::game::exe::fn::planes::pathIn, field) : nullptr;
    *out = path ? worldInverse(field).pose().toWorld(pointOfPath(path, at<Vector<u32>>(path, 4).size() - 1)) : placeOf(p);
    return out;
}
bool mayTaxi(const Spot* s, const Plane* p, u32 isCareful, float, float z) {                          // z: where it wants to go
    if ((isCareful & 0xFF) != 0 && p && p->isLanding && !p->unknown910) {
        const float behind = localPlace(s->field.get(), p).z - z, stop = speedOf(p);
        if (behind < -15.0f && behind > -35.0f - stop)                    // the last moment to stop
            for (const auto& other : s->users)
                if (other.get() != p && !other->isLanding && std::fabs(localPlace(s->field.get(), other.get()).z - z) < 30.0f) return false;                 // somebody is about to start there
    }
    return call<bool>(::game::exe::fn::planes::isClear, s, {p, 0, 0.0f, 0.0f});
}
Matrix* poseInHangar(const Spot* s, Matrix* out, const Plane* p) {           // the planes of a squadron stand one behind the other on the way out
    const Unit* field = s->field.get();
    const void* path = call<const void*>(::game::exe::fn::planes::pathOut, field);
    const Vec3 first = pointOfPath(path, 0), way = pointOfPath(path, 1) - first;
    const Turn turn = squareToUp({{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, way});
    Vec3 place = first + unit(way) * (at<float>(p->cls.get(), 0x158) + 1.0f - static_cast<float>(p->index) * 0.2f);
    const void* runway = at<Ref<void>>(field, 0x7AC).get();
    if (runway) place.y = at<float>(runway, 0x9C);
    else call(::game::exe::fn::planes::groundHeight, at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x19CC).get(), {&place, &place.y});
    const Matrix& toField = worldInverse(field);
    const Turn inverse = toField.turn();
    *out = Matrix::of({{inverse.apply(turn.right), inverse.apply(turn.up), inverse.apply(turn.front)}, toField.pose().toWorld(place)});
    return out;
}
void stepField(Spot* s, float) {
    if (s->hasStrangers) call(::game::exe::fn::planes::dropStrangers, s);
    if (!s->ready) return;
    u32 room[16];
    call(::game::exe::fn::message::sendToHost, s->field.get(), {call<void*>(::game::exe::fn::planes::readyMessage, room, {s->ready.get()}), kOthers, 0});
}
void putReady(Spot* s, Plane* p) {
    Unit* field = s->field.get();
    if (field) if (const Unit* owner = at<Ref<Unit>>(field, 0x7A8).get(); owner && !owner->dead) {
        call(::game::exe::fn::planes::placeOnDeck, p, {&at<u8>(field, 0x72C)});
        call(::game::exe::fn::planes::requestRolling, p, {1});
        call(::game::exe::fn::entity::forgetWorld, p);
        callVirtual(&at<u32>(p, 0x310), 2, {0.0f});
    }
    s->dropReady();
}

// ---- the elevator of a carrier
struct Elevator {
    union {
        FIELD(0x0C, Vec3, place);                                            // in the ship, when it is up
        FIELD(0x18, float, depth);                                           // < 0: it is up, > deepest: it is down
        FIELD(0x1C, float, speed);
        FIELD(0x20, u8, planeWatch);
        FIELD(0x34, Ref<Plane>, plane);
        FIELD(0x38, Vec3, offset);                                           // of the plane
        FIELD(0x48, float, deepest);
        FIELD(0x50, s32, motion);
        FIELD(0x54, Ref<void>, sound);
    };
    void take(Plane* next) {
        if (plane.get() == next) return;
        if (plane) unwatch(plane.get(), &planeWatch);
        setRef(plane, next);
        if (next) watch(next, &planeWatch);
    }
    void startSound() { if (sound) callVirtual(sound.get(), 3, {1.0f}); }
};
enum Motion : s32 { kRests = 0, kGoesUp = 1, kGoesDown = 2 };
void carry(Elevator* e) {                                                    // the plane stands on it
    Plane* p = e->plane.get();
    if (!p) return;
    const float depth = e->depth < 0.0f ? 0.0f : e->depth > e->deepest ? e->deepest : e->depth;
    const Vec3 place = e->place - Vec3{0.0f, depth, 0.0f} + e->offset;
    call(::game::exe::fn::planes::foldWings, p);
    p = e->plane.get();
    at<Matrix>(p, 0x74).place.v = place;
    call(::game::exe::fn::entity::forgetWorld, p);
    callVirtual(&at<u32>(p, 0x310), 3);
    callVirtual(p, 54);
    call(::game::exe::fn::plane::setElevatorAttachment, p, {1});
}
Plane* letGo(Elevator* e) {
    call(::game::exe::fn::ship::carryPlane, e);
    Plane* p = e->plane.get();
    e->take(nullptr);
    if (p && e->motion == kRests && e->deepest < e->depth) call(::game::exe::fn::plane::setElevatorAttachment, p, {0});
    return p;
}
void bringDown(Elevator* e, Plane* p) {
    if (e->plane.get() == p) return;
    e->motion = kRests;
    e->depth = -e->speed;
    if (e->plane) { call(::game::exe::fn::ship::carryPlane, e); e->take(nullptr); }
    e->take(p);
    e->offset = at<Matrix>(p, 0x74).place.v - e->place;
    call(::game::exe::fn::planes::requestShown, p);
    e->startSound();
    e->motion = kGoesDown;
}
void bringUp(Elevator* e, Plane* p) {
    if (e->plane.get() == p) return;
    e->motion = kRests;
    e->depth = e->deepest + e->speed;
    if (e->plane) { call(::game::exe::fn::ship::carryPlane, e); call(::game::exe::fn::plane::setElevatorAttachment, e->plane.get(), {0}); e->take(nullptr); }
    e->take(p);
    e->offset = {0.0f, at<float>(p->cls.get(), 0x1FC), -at<float>(p->cls.get(), 0x158)};
    e->startSound();
    call(::game::exe::fn::ship::carryPlane, e);
    e->motion = kGoesUp;
}
struct CarrierSpot : Spot {
    Elevator& elevator() const { return at<Elevator>(this, 0x44); }
    float& idleSeconds() const { return at<float>(this, 0x9C); }
    const Unit* ship() const { return at<Ref<Unit>>(this, 0xB8).get(); }
    const Vec3& liftPlace() const { return at<Vec3>(static_cast<const Plane*>(ship())->cls.get(), 0x808); }
    const AirBase* airSide() const { return &at<AirBase>(ship(), 0x1188); }
};
float nose(const Plane* p) { return at<float>(p->cls.get(), 0x158); }
void stepElevator(const CarrierSpot* s, float seconds) { if (seconds != 0.0f && s->ship()) call(::game::exe::fn::planes::stepElevator, &s->elevator(), {seconds}); }
float noseToLift(const CarrierSpot* s, const Plane* p) { return flatLength(localPose(p).pose().toWorld({0.0f, 0.0f, nose(p)}) - s->elevator().place); }
bool liftIsUp(const CarrierSpot* s) { return s->elevator().motion == kRests && s->elevator().depth < 0.0f; }
bool mayBringUp(const CarrierSpot* s) { return liftIsUp(s) && !s->ready; }
bool standsOnLift(const CarrierSpot* s, const Plane* p) { return p && callFloat(::game::exe::fn::deck::distanceToLift, s, {p}) < 3.0f - speedOf(p); }
Vec3* liftTarget(const CarrierSpot* s, Vec3* out, const Plane* p) { *out = s->liftPlace() - Vec3{0.0f, 0.0f, nose(p)}; return out; }
Vec3* liftPlaceOf(const CarrierSpot* s, Vec3* out) { *out = s->liftPlace(); return out; }
bool liftIsFreeFor(const CarrierSpot* s, const Plane* p) {
    return liftIsUp(s) && std::none_of(s->users.begin(), s->users.end(), [&](const auto& other) {
        return callFloat(::game::exe::fn::deck::distanceToLift, s, {other.get()}) < global<float>(::game::exe::var::liftRoom) && other.get() != p;
    });
}
bool mayRollToLift(const CarrierSpot* s, const Plane* p, u32, float, float) {
    if (!call<bool>(::game::exe::fn::planes::isClear, s, {p, 0, 0.0f, 0.0f})) return false;
    const float room = global<float>(::game::exe::var::liftRoom), left = s->liftPlace().z - localPose(p).place.v.z;            // to the lift, along the deck
    if (left <= room - 2.0f) return true;                                    // it is on the lift already
    const float stop = 2.0f * std::max(0.0f, speedOf(p) - 1.0f);
    return left >= stop + room + 5.0f || call<bool>(::game::exe::fn::planes::liftIsFree, s, {p});
}
bool runwayIsFree(const CarrierSpot* s) {                                    // all have rolled far enough for one more to come down
    const u32 end = s->users.items.address + static_cast<u32>(s->users.count) * static_cast<u32>(sizeof(Ref<Plane>));   // 6D0540 / 6D05E6: a walk until the address equals the end (jne), 32 bits
    for (u32 at = s->users.items.address; at != end; at += sizeof(Ref<Plane>)) {
        const Ref<Plane>& one = *reinterpret_cast<const Ref<Plane>*>(static_cast<uintptr_t>(at));
        const Vec3 place = placeOf(one.get());
        Vec3 room;
        if (call<const Vec3*>(::game::exe::fn::planes::fromTouchdown, s->airSide()->holder.get(), {&room, &place})->z < tuningNumber(0x520)) return false;
    }
    return true;
}
Matrix* poseInLift(const CarrierSpot* s, Matrix* out, const Plane* p) {      // still below the deck
    *out = Matrix::of({{{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, s->liftPlace() - Vec3{0.0f, at<float>(call<void*>(::game::exe::fn::settings::get, 0), 0x4DC) + nose(p), 0.0f}});
    return out;
}
enum class Lift : s32 { kTakeDown = 0, kBringUp = 1 };
void orderLift(const CarrierSpot* s, Lift what, const Plane* p) { call(::game::exe::fn::planes::orderLift, s, {static_cast<s32>(what), p}); }
void stepLiftUp(CarrierSpot* s) {                                            // it is up: let the new plane go, look for one that has landed
    s->idleSeconds() = 0.0f;
    if (Plane* p = s->elevator().plane.get()) {
        call(::game::exe::fn::planes::releaseFromLift, &s->elevator());
        s->dropReady();
        if (!p->dead) call(::game::exe::fn::planes::requestRolling, p, {0});
    }
    const Unit* owner = s->airSide()->owner.get();
    if (!owner || owner->dead) return;
    const Plane* landed = nullptr;
    for (const auto& one : s->users) {
        const Plane* p = one.get();
        if (p && p->isLanding && callVirtual<bool>(s, 15, {p}) && speedOf(p) < 1.388889f && call<bool>(::game::exe::fn::planes::wingsAreIn, p)) landed = p;
    }
    if (landed || (s->ready && !call<bool>(::game::exe::fn::planes::liftIsBlocked, s))) orderLift(s, Lift::kTakeDown, landed);
}
void stepLiftDown(CarrierSpot* s, float seconds) {
    if (const Plane* p = s->elevator().plane.get()) {
        call(::game::exe::fn::planes::enterHangar, p);
        call(::game::exe::fn::planes::releaseFromLift, &s->elevator());
        s->idleSeconds() = 0.0f;
    } else s->idleSeconds() += seconds;
    if (s->idleSeconds() <= tuningNumber(0x510) || s->elevator().plane) return;
    orderLift(s, Lift::kBringUp, s->ready.get());                            // nobody: it goes up empty
    s->idleSeconds() = 0.0f;
}
void stepCarrier(CarrierSpot* s, float seconds) {
    if (seconds == 0.0f || !s->ship()) return;
    if (s->hasStrangers) call(::game::exe::fn::planes::dropStrangers, s);
    const Elevator& e = s->elevator();
    if (e.motion != kRests) return;
    if (e.depth < 0.0f) stepLiftUp(s);
    else if (e.depth > e.deepest) stepLiftDown(s, seconds);
}

x32::Rep rows[] = {
    {0x6CDF60, "planes_spots", "isFree", GAME_MEMBER(isFree)},
    {0x6CDF70, "planes_spots", "isInTheWay", GAME_MEMBER(isInTheWayOf)},
    {0x6CE230, "planes_spots", "noteLanding", GAME_MEMBER(noteLanding)},
    {0x6CE4A0, "planes_spots", "hasLanded", GAME_MEMBER(hasLanded)},
    {0x6CE610, "planes_spots", "isClear", GAME_MEMBER(isClear)},
    {0x6CE910, "planes_spots", "appendUser", GAME_MEMBER(appendUser)},
    {0x6CED90, "planes_spots", "addUser", GAME_MEMBER(addUser)},
    {0x6CEDD0, "planes_spots", "dropStrangers", GAME_MEMBER(dropStrangers)},
    {0x6CEF80, "planes_spots", "removeUserOfList", GAME_MEMBER(removeUserOfList)},
    {0x6CF180, "planes_spots", "removeUser", GAME_MEMBER(removeUser)},
    {0x6CF190, "planes_spots", "setReady", GAME_MEMBER(setReady)},
    {0x6CF3E0, "planes_spots", "baseOfField", GAME_MEMBER(baseOfField)},
    {0x6CF420, "planes_spots", "taxiTarget", GAME_MEMBER(taxiTarget)},
    {0x6CF5B0, "planes_spots", "mayTaxi", GAME_MEMBER(mayTaxi)},
    {0x6CF730, "planes_spots", "poseInHangar", GAME_MEMBER(poseInHangar)},
    {0x6CF980, "planes_spots", "stepField", GAME_MEMBER(stepField)},
    {0x6CF9F0, "planes_spots", "putReady", GAME_MEMBER(putReady)},
    {0x6CFE40, "planes_spots", "stepElevator", GAME_MEMBER(stepElevator)},
    {0x6CFE90, "planes_spots", "noseToLift", GAME_MEMBER(noseToLift)},
    {0x6CFF40, "planes_spots", "mayBringUp", GAME_MEMBER(mayBringUp)},
    {0x6CFF70, "planes_spots", "standsOnLift", GAME_MEMBER(standsOnLift)},
    {0x6D00E0, "planes_spots", "liftTarget", GAME_MEMBER(liftTarget)},
    {0x6D0120, "planes_spots", "liftPlaceOf", GAME_MEMBER(liftPlaceOf)},
    {0x6D0150, "planes_spots", "liftIsFreeFor", GAME_MEMBER(liftIsFreeFor)},
    {0x6D0390, "planes_spots", "mayRollToLift", GAME_MEMBER(mayRollToLift)},
    {0x6D0530, "planes_spots", "runwayIsFree", GAME_MEMBER(runwayIsFree)},
    {0x6D0600, "planes_spots", "stepCarrier", GAME_MEMBER(stepCarrier)},
    {0x6D0930, "planes_spots", "poseInLift", GAME_MEMBER(poseInLift)},
    {0x6FC0D0, "planes_spots", "carry", GAME_MEMBER(carry)},
    {0x6FC250, "planes_spots", "letGo", GAME_MEMBER(letGo)},
    {0x6FC720, "planes_spots", "bringDown", GAME_MEMBER(bringDown)},
    {0x6FC810, "planes_spots", "bringUp", GAME_MEMBER(bringUp)},
};
extern "C" const x32::Fn k3a_006FC810 = GAME_MEMBER(bringUp); extern "C" void k3_006FC810(x32::Cpu& c) { k3a_006FC810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CE910 = GAME_MEMBER(appendUser); extern "C" void k3_006CE910(x32::Cpu& c) { k3a_006CE910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FC0D0 = GAME_MEMBER(carry); extern "C" void k3_006FC0D0(x32::Cpu& c) { k3a_006FC0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FC720 = GAME_MEMBER(bringDown); extern "C" void k3_006FC720(x32::Cpu& c) { k3a_006FC720(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
