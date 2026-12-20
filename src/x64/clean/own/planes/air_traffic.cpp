// air_traffic.cpp - planes that come home: the runway, the circle where they wait, whose turn it is.
#include "air_base.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
constexpr s32 kAirfield = 9, kLevelBomber = 0x10, kFlyingBoat = 0x16;        // ? the last two
// ---- the runway
Unit* ownerOf(const Holder* h) { return h->base->owner.get(); }
float setback(const Holder* h) { return h->length * (isKind(ownerOf(h), kAirfield) ? 0.3f : 0.4f); }
bool isOverRunway(const Holder* h, const Vec3* world, float* height) {
    const Vec3 local = h->toLocal.pose().toWorld(*world);
    if (height) *height = local.y;
    return std::fabs(local.x) < h->width * 0.5f && std::fabs(local.z) < h->length * 0.5f;
}
void placeTouchdown(Holder* h) {                                             // 10 m behind the edge on an airfield, 35 m on a ship
    const bool isAirfield = isKind(ownerOf(h), kAirfield);
    const float side = isAirfield ? 0.0f : std::max((h->width - callVirtualFloat(h->base.get(), 4)) * 0.5f, 0.0f);
    h->touchdown = {side, 0.5f, h->length * -0.5f + (isAirfield ? 10.0f : 35.0f)};
}
float inset(const AirBase*) { return 35.0f; }
void followOwner(Holder* h, float) {
    h->pose = worldPose(ownerOf(h));
    h->pose.place.v += h->pose.turn().apply(h->offset);
    h->toLocal = rigidInverseOf(h->pose);                        // 85DEA0 in the exe
    h->heading = callVirtualFloat(ownerOf(h), 20);
}
Vec3* touchdownEntry(const Holder* h, Vec3* out) { *out = touchdownInWorld(h); return out; }
Vec3* fromTouchdown(const Holder* h, Vec3* out, const Vec3* world) { *out = h->toLocal.pose().toWorld(*world) - h->touchdown; return out; }
struct Foreseen { Vec3 place; float heading; };
void foresee(Holder* h, Foreseen* out, float seconds) {                      // where the touchdown point will be, when the ship goes on turning
    const float turn = h->turnRate * seconds;
    Vec3 local = h->touchdown;
    h->touchdown.z = std::min(h->touchdown.z, -20.0f);                       // ? for the next time, not for this one
    if (turn != 0.0f) {
        const auto complement = [](float angle) {
            const float result = 1.5707964f - angle;
            return result < 0.0f ? result + 6.2831855f : result;
        };
        const float away = flatLength(local);
        const float heading = complement(std::atan2(local.z, local.x));
        const float angle = complement(callFloat(::game::exe::fn::math::addWrappedAngle, 0, {heading, turn}));
        local = {away * std::cos(angle), local.y, away * std::sin(angle)};
    }
    out->place = h->pose.pose().toWorld(local) + velocityOf(ownerOf(h)) * seconds;
    out->heading = callFloat(::game::exe::fn::math::addWrappedAngle, 0, {h->heading, turn});
}
Holder* makeHolder(Holder* h, AirBase* base, const Vec3* offset, float width, float length) {
    h->table = ::game::exe::vtable::PlanesHolder;
    setRef(h->base, base);
    h->offset = *offset;
    h->width = width;
    h->length = length;
    call(::game::exe::fn::runway::followOwner, h, {0.0f});
    call(::game::exe::fn::planes::touchdown, h);
    auto& all = global<HolderList>(::game::exe::var::planes::holders);
    if (all.count == 0) setRef(all.first, h);
    else setRef(all.last->next, h);
    h->previous = all.last;
    setRef(all.last, h);
    h->next.address = 0;
    ++all.count;
    h->turnRate = 0.0f;
    h->headingAtStart = h->heading;
    h->unknown94 = 100.0f;
    return h;
}
void addHolder(AirBase* base, const Vec3* offset, float width, float length) {
    void* room = allocate(sizeof(Holder));
    setRef(base->holder, call<Holder*>(::game::exe::fn::planes::makeHolder, room, {base, offset, width, length}));
}
void setRunway(AirBase* base, float width, float length) {
    base->holder->width = width;
    base->holder->length = length;
    call(::game::exe::fn::planes::touchdown, base->holder.get());
}
void unlinkHolder(HolderList* all, Holder* h) {
    if (!h->previous && !h->next && all->count >= 2) return;                 // was not in the list
    (h->previous ? h->previous->next : all->first) = h->next;
    (h->next ? h->next->previous : all->last) = h->previous;
    h->previous.address = h->next.address = 0;
    --all->count;
}
Holder* endHolder(Holder* h, u32 alsoFree) {
    h->table = ::game::exe::vtable::PlanesHolder;
    call(::game::exe::fn::planes::unlinkHolder, &global<HolderList>(::game::exe::var::planes::holders), {h});
    if (alsoFree & 1) release(h);
    return h;
}

// ---- who waits
QueuedSquadron* findQueued(const AirBase* base, const Squadron* squadron) {   // with != as the exe (6BEFC9, 6BF0AC)
    return base->landingQueue.findWalking([squadron](const QueuedSquadron& one) { return one.squadron.get() == squadron; });
}
s32 placeInQueue(const AirBase* base, const Plane* plane) {
    const Squadron* squadron = plane->squadron.get();                     // read before the lock (6BEF75)
    Guard guard(base->queueLock.get());
    const QueuedSquadron* one = findQueued(base, squadron);
    return one ? one->place : -1;
}
bool isQueued(const AirBase* base, const Squadron* squadron) {
    Guard guard(base->queueLock.get());
    return findQueued(base, squadron) != nullptr;
}
Array<QueuedSquadron>& queueBehind(void* watcher) { return at<Array<QueuedSquadron>>(watcher, 0x14); }
QueuedSquadron* joinQueue(void* watcher, const QueuedSquadron* one) {       // eax = the place of the new one (6BF7B9)
    watch(one->squadron.get(), watcher);
    return &queueBehind(watcher).append(*one, Array<QueuedSquadron>::Growth::kTwicePlusTwo);   // 6BF739
}
QueuedSquadron* leaveQueue(void* watcher, QueuedSquadron* one) {             // the last one takes its place
    unwatch(one->squadron.get(), watcher);
    auto& queue = queueBehind(watcher);
    *one = queue[queue.count - 1];
    --queue.count;
    return one;
}
void setHeld(AirBase* base, const Plane* plane, bool held) {
    Guard guard(base->landingLock.get());
    for (Landing& one : base->landings) if (one.plane.get() == plane) one.isHeld = held;
}
void hold(AirBase* base, const Plane* plane) { setHeld(base, plane, true); }
void letGo(AirBase* base, const Plane* plane) { setHeld(base, plane, false); }
struct Found { u16 number, unknown02; float first, second; u8 isRight, isHeld, unknown0E[2]; s32 mode; };
static_assert(sizeof(Found) == 0x14);
bool findLanding(const AirBase* base, const Plane* plane, Found* out) {
    Guard guard(base->landingLock.get());
    const auto& all = base->landings;
    for (u32 i = 0; all.first && i < static_cast<u32>(all.size()); ++i) {   // as 6BD080: the signed size is compared without sign
        const Landing& one = all.first.get()[i];
        if (one.plane.get() != plane) continue;
        out->number = at<u16>(plane, 0x174);
        out->first = one.first;
        out->second = one.second;
        out->isRight = one.isRight;
        out->isHeld = one.isHeld;
        out->mode = one.mode;
        return true;
    }
    return false;
}
template <class TEST> void eraseLandings(AirBase* base, TEST isGone) {       // as 6C7540: one by one, those behind move up, the order of the others stays
    auto& all = base->landings;
    for (s32 i = 0; i < all.size(); ++i) {
        if (!isGone(all[i])) continue;
        Landing* gone = &all[i];
        const u32 behind = all.last.address - addressOf(gone + 1);
        if (static_cast<s32>(behind) > 0) std::memmove(static_cast<void*>(gone), gone + 1, behind);
        all.last.address -= sizeof(Landing);
        --i;
    }
}
void forgetLandingsOf(AirBase* base, const Squadron* squadron) {
    Guard guard(base->landingLock.get());
    eraseLandings(base, [=](const Landing& one) { return one.plane->squadron.get() == squadron; });
}
void forgetLostPlanes(AirBase* base) {
    Guard guard(base->landingLock.get());
    eraseLandings(base, [](const Landing& one) {
        const Unit* plane = one.plane.get();
        return !plane || !plane->inWorld || plane->dead || at<u8>(plane, 0x60) || plane->removed;
    });
}
void retire(AirBase* base, Squadron* squadron) {                             // it has landed or flies elsewhere
    Guard queueGuard(base->queueLock.get());
    QueuedSquadron* one = findQueued(base, squadron);
    if (!one) return;
    call(::game::exe::fn::planes::forgetLanding, &base->landingWatch, {one});
    call(::game::exe::fn::planes::eraseLandings, base, {squadron});
    Guard slotGuard(base->slotLock.get());
    for (s32 i = 0; i < base->slotCount; ++i) {
        Slot& s = *base->slot(i);
        if (s.squadron.get() != squadron) continue;
        if (s.state == kSlotQueued) s.wantedPlanes = s.planes;
        s.enter(kSlotAway);
        call(::game::exe::fn::planes::publishSlot, base, {i});
    }
}
void retireEverywhere(Squadron* squadron) {
    if (!squadron) return;
    for (Holder* h = global<HolderList>(::game::exe::var::planes::holders).first.get(); h; h = h->next.get())
        if (h->base && h->base->owner) call(::game::exe::fn::planes::retire, h->base.get(), {squadron});
}
bool isNotRefused(const AirBase* base, const Squadron* squadron) {
    if (!squadron) return false;
    for (const Ref<Squadron>& one : base->refused) if (one.get() == squadron) return false;
    return true;
}
bool accepts(const AirBase* base, const Squadron* squadron) {
    if (!squadron || !call<bool>(::game::exe::fn::planes::notRefused, base, {squadron})) return false;
    const Plane* leader = squadron->leader();
    if (call<bool>(::game::exe::fn::planes::turnsWell, leader) && (base->takes & 1)) return true;
    return (isKind(leader, kLevelBomber) || isKind(leader, kFlyingBoat)) && (base->takes & 2);
}
bool acceptsPlane(const AirBase* base, const Plane* plane) { return plane && call<bool>(::game::exe::fn::planes::accepts, base, {plane->squadron.get()}); }
void stepLandingQueue(AirBase* base, float seconds) {
    Guard guard(base->queueLock.get());
    for (QueuedSquadron* one = base->landingQueue.begin(); one != base->landingQueue.end(); ++one) {
        one->seconds -= seconds;
        if (!(one->seconds < 0.0f)) continue;
        one->seconds = one->wait;
        one->wait = callFloat(::game::exe::fn::planes::landingStep, base, {one->squadron.get(), one->wait});
        one->seconds = std::min(one->seconds, one->wait);
    }
}

// ---- the circle beside the runway
float circleOfPlane(const Plane* plane) {                                    // a level bomber needs a wider one, middle sizes lie between
    const float small = tuningNumber(0x4F8), wide = tuningNumber(0x4FC);
    const float range = at<float>(plane->cls.get(), 0x268);
    if (isKind(plane, kLevelBomber)) return range * wide;
    return range * (isKind(plane, 0x12) || isKind(plane, 0x14) || isKind(plane, 0x11) ? wide * 0.4f + small * 0.6f : small);
}
bool isAtJumpHeight(const Plane* plane) {                                    // paratroopers
    const float height = at<float>(plane, 0x9B4);
    return height >= tuningNumber(0x354) && height <= tuningNumber(0x358);
}
void requestRolling(Plane* plane, u32 brakes) { call(::game::exe::fn::planes::requestState, plane, {(brakes & 0xFF) != 0 ? kBraking : kTakingOffOrLanding, 0}); }
float circleRadius(const AirBase* base, const Plane* plane) {                // wider the more planes come
    if (!plane) return 500.0f;
    Guard guard(base->landingLock.get());
    const float crowd = interpolateClamped(tuningNumber(0x524), 1.0f, tuningNumber(0x528), 2.5f, static_cast<float>(base->landings.size()));
    return crowd * crowd * callFloat(::game::exe::fn::planes::planeCircle, plane);
}
Vec3* circlePoint(const Holder* h, Vec3* out, const Plane* plane, u32 onRight) {                     // later squadrons wait higher and farther behind
    const float place = static_cast<float>(call<s32>(::game::exe::fn::planes::placeInQueue, h->base.get(), {plane}));
    const float ahead = tuningNumber(0x4F0), height = tuningNumber(0x4F4), radius = callFloat(::game::exe::fn::planes::circleRadius, h->base.get(), {plane});
    float behind = ahead + place * 60.0f;
    if (isKind(plane, kLevelBomber) || isKind(plane, kFlyingBoat)) behind += 250.0f;
    const Vec3 local{h->touchdown.x + ((onRight & 0xFF) != 0 ? radius : -radius), height + place * 20.0f, -behind};
    *out = h->pose.pose().toWorld(local);
    return out;
}
float distanceToTouchdown(const AirBase* base, const Unit* plane) { return flatLength(placeOf(plane) - touchdownInWorld(base->holder.get())); }
bool isFar(const AirBase* base, const Unit* plane) { return distanceToTouchdown(base, plane) > tuningNumber(0x500); }
bool fliesFarAway(const AirBase* base, const Plane* plane) { return plane->isFlying() && distanceToTouchdown(base, plane) > tuningNumber(0x500) * 1.2f; }
Vec3 toCirclePoint(const AirBase* base, const Unit* plane, bool onRight) {
    Vec3 point;
    return *call<Vec3*>(::game::exe::fn::planes::circlePoint, base->holder.get(), {&point, plane, static_cast<u32>(onRight)}) - placeOf(plane);
}
float sideOf(const AirBase* base, const Unit* plane) {                       // > 0: right of the touchdown point
    const Vec3 place = placeOf(plane);
    Vec3 local;
    return call<Vec3*>(::game::exe::fn::planes::fromTouchdown, base->holder.get(), {&local, &place})->x;
}
bool isOnCircle(const AirBase* base, const Plane* plane) {                   // near it, and the nose along it
    if (!plane || plane->isLanding) return false;
    const bool onRight = sideOf(base, plane) > 0.0f;
    const Vec3 way = toCirclePoint(base, plane, onRight);
    const float distance = flatLength(way);
    const auto radius = [&] { return callFloat(::game::exe::fn::planes::circleRadius, base, {plane}); };
    if (distance > radius() * 1.6f) return false;
    constexpr float kQuarterTurn = 1.5707964f;
    const float off = std::fabs(wrapAngle(headingOf(way) - (onRight ? kQuarterTurn : -kQuarterTurn) - callVirtualFloat(plane, 20)));
    const float far_ = radius() * 0.8f, near_ = radius() * 0.25f;
    return off < interpolateClamped(near_, 0.7853982f, far_, 0.34906584f, distance);
}
bool isNearApproach(const AirBase* base, const Plane* plane) {               // on the runway, on the circle, or close and heading for it
    if (!plane) return false;
    if (call<bool>(::game::exe::fn::planes::overRunway, base, {plane}) || call<bool>(::game::exe::fn::planes::isOnCircle, base, {plane})) return true;
    if (distanceToTouchdown(base, plane) > tuningNumber(0x500)) return false;
    const Vec3 way = toCirclePoint(base, plane, sideOf(base, plane) >= 0.0f);
    const float off = std::fabs(wrapAngle(headingOf(way) - callVirtualFloat(plane, 20)));
    return off < interpolateClamped(tuningNumber(0x4F0), 1.3962634f, tuningNumber(0x500) * 0.6f, 0.5235988f, flatLength(way));
}
struct LandingPlan { Vec3 place; u8 onRight, unknown0D[3]; float radius, speed; s32 mode; };         // ? speed
void planLanding(const Holder* h, const Plane* plane, LandingPlan* out) {    // what the pilot asks when he wants to land
    Squadron* squadron = plane->squadron.get();
    if (!squadron) return;
    AirBase* base = h->base.get();
    if (!call<bool>(::game::exe::fn::planes::isQueued, base, {squadron})) call(::game::exe::fn::planes::joinLanding, base, {squadron});
    Found found{};
    call(::game::exe::fn::planes::findLanding, base, {plane, &found});
    if (found.number != 0) {
        out->speed = found.second;
        out->mode = found.mode;
        out->onRight = found.isRight;
    } else {                                                                 // the side where most of the squadron flies
        out->speed = 1.0f;
        out->mode = plane->isLanding ? kOnFinal : kFarAway;
        float side = 0.0f;
        for (const Ref<Plane>& one : squadron->planes) {
            if (!one) break;
            if (one->isFlying()) side += h->toLocal.pose().toWorld(placeOf(one.get())).x - h->touchdown.x;
        }
        out->onRight = side >= 0.0f;
    }
    out->radius = callFloat(::game::exe::fn::planes::circleRadius, base, {plane});
    Vec3 point;
    out->place = *call<Vec3*>(::game::exe::fn::planes::circlePoint, h, {&point, plane, static_cast<u32>(out->onRight)});
}
s32 nextMode(AirBase* base, const Landing* one, bool isNext, s32 wanted) {
    const Plane* plane = one->plane.get();
    const bool isHome = plane->squadron->isLanding != 0;
    const auto ask = [&](u32 question) { return call<bool>(question, base, {plane}); };
    if (isHome || isNext) {
        if (ask(::game::exe::fn::planes::overRunway)) return call<bool>(::game::exe::fn::planes::isReady, base) && one->second > 0.0f ? kOnFinal : kOnCircle;
        if (isHome || ask(::game::exe::fn::planes::isOnCircle)) return kOnCircle;
        return ask(::game::exe::fn::planes::isFar) ? kFarAway : kStandby;
    }
    if (wanted == kStandby) return !ask(::game::exe::fn::planes::isFar) && call<bool>(::game::exe::fn::planes::nearApproach, base, {plane->squadron->leader()}) ? kStandby : kFarAway;
    if (wanted == kFarAway) return kFarAway;
    return wanted != kOnCircle && call<bool>(::game::exe::fn::planes::isReady, base) && ask(::game::exe::fn::planes::overRunway) && one->second > 0.0f ? kOnFinal : kOnCircle;
}
void chooseMode(AirBase* base, Landing* one, u32 isNextByte, s32 wanted, float before) {
    const Plane* plane = one->plane.get();
    const bool isNext = (isNextByte & 0xFF) != 0;
    const auto keep = [one](s32 mode, float first) { one->mode = mode; one->first = first; one->second = 1.0f; };
    if (plane->isLanding) return keep(kOnFinal, -1.0f);
    if (!plane->isFlying() || one->isHeld) return keep(isNext ? kStandby : kFarAway, 999999.0f);
    one->mode = nextMode(base, one, isNext, wanted);
    call(::game::exe::fn::planes::recordState, base, {one});
    if (!isNext && !plane->squadron->isLanding) one->first = std::max(one->first, before + 1.0f);
}
bool isNearTarget(const Squadron* squadron) {                                // attackers on their way: within 1.2 times the range of their class
    if (!squadron) return false;
    const void* director = callVirtual<void*>(squadron, 69);
    if (call<u32>(::game::exe::fn::director::currentOrder, director) != ::game::exe::var::ai::moveOrder) return false;
    const Vec3 place = placeOf(squadron);
    Vec3 room;
    const Vec3* target = call<const Vec3*>(::game::exe::fn::orderTarget::position, call<void*>(::game::exe::fn::planes::orderedTarget, director), {&room});
    return length(place - *target) < at<float>(squadron->type.get(), 0x268) * 1.2f;
}

x32::Rep rows[] = {
    {0x6BA620, "planes_traffic", "setback", GAME_MEMBER(setback)}, {0x6BC530, "planes_traffic", "isOverRunway", GAME_MEMBER(isOverRunway)}, {0x6BC5E0, "planes_traffic", "isNearTarget", GAME_MEMBER(isNearTarget)},
    {0x6BC960, "planes_traffic", "placeTouchdown", GAME_MEMBER(placeTouchdown)}, {0x6BCA40, "planes_traffic", "touchdown", GAME_MEMBER(touchdownEntry)}, {0x6BCA80, "planes_traffic", "foresee", GAME_MEMBER(foresee)},
    {0x6BCC90, "planes_traffic", "fromTouchdown", GAME_MEMBER(fromTouchdown)}, {0x6BCD80, "planes_traffic", "hold", GAME_MEMBER(hold)}, {0x6BCE60, "planes_traffic", "letGo", GAME_MEMBER(letGo)},
    {0x6BD080, "planes_traffic", "findLanding", GAME_MEMBER(findLanding)}, {0x6BEE40, "planes_traffic", "followOwner", GAME_MEMBER(followOwner)}, {0x6BEF70, "planes_traffic", "placeInQueue", GAME_MEMBER(placeInQueue)},
    {0x6BF060, "planes_traffic", "isQueued", GAME_MEMBER(isQueued)}, {0x6BF0D0, "planes_traffic", "setRunway", GAME_MEMBER(setRunway)}, {0x6BF720, "planes_traffic", "joinQueue", GAME_MEMBER(joinQueue)},
    {0x6BF7F0, "planes_traffic", "leaveQueue", GAME_MEMBER(leaveQueue)}, {0x6BF880, "planes_traffic", "unlinkHolder", GAME_MEMBER(unlinkHolder)}, {0x6C0750, "planes_traffic", "makeHolder", GAME_MEMBER(makeHolder)},
    {0x6C0D20, "planes_traffic", "addHolder", GAME_MEMBER(addHolder)}, {0x6C23D0, "planes_traffic", "endHolder", GAME_MEMBER(endHolder)}, {0x6C3E50, "planes_traffic", "circleRadius", GAME_MEMBER(circleRadius)},
    {0x6C45C0, "planes_traffic", "fliesFarAway", GAME_MEMBER(fliesFarAway)}, {0x6C46B0, "planes_traffic", "isFar", GAME_MEMBER(isFar)}, {0x6C4790, "planes_traffic", "isNotRefused", GAME_MEMBER(isNotRefused)},
    {0x6C5380, "planes_traffic", "circlePoint", GAME_MEMBER(circlePoint)}, {0x6C54C0, "planes_traffic", "planLanding", GAME_MEMBER(planLanding)}, {0x6C5640, "planes_traffic", "accepts", GAME_MEMBER(accepts)},
    {0x6C56B0, "planes_traffic", "acceptsPlane", GAME_MEMBER(acceptsPlane)}, {0x6C5C40, "planes_traffic", "isOnCircle", GAME_MEMBER(isOnCircle)}, {0x6C5E20, "planes_traffic", "isNearApproach", GAME_MEMBER(isNearApproach)},
    {0x6C7540, "planes_traffic", "forgetLandingsOf", GAME_MEMBER(forgetLandingsOf)}, {0x6C7680, "planes_traffic", "retire", GAME_MEMBER(retire)}, {0x6C77E0, "planes_traffic", "forgetLostPlanes", GAME_MEMBER(forgetLostPlanes)},
    {0x6C7960, "planes_traffic", "chooseMode", GAME_MEMBER(chooseMode)}, {0x6C8800, "planes_traffic", "retireEverywhere", GAME_MEMBER(retireEverywhere)}, {0x6CA5A0, "planes_traffic", "inset", GAME_MEMBER(inset)},
    {0x7C3C90, "planes_traffic", "requestRolling", GAME_MEMBER(requestRolling)}, {0x7C4D90, "planes_traffic", "isAtJumpHeight", GAME_MEMBER(isAtJumpHeight)}, {0x7C6760, "planes_traffic", "circleOfPlane", GAME_MEMBER(circleOfPlane)},
    {0x6CD240, "planes_traffic", "stepLandingQueue", GAME_MEMBER(stepLandingQueue)},
};
extern "C" const x32::Fn k3a_006BA620 = GAME_MEMBER(setback); extern "C" void k3_006BA620(x32::Cpu& c) { k3a_006BA620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BC530 = GAME_MEMBER(isOverRunway); extern "C" void k3_006BC530(x32::Cpu& c) { k3a_006BC530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BC5E0 = GAME_MEMBER(isNearTarget); extern "C" void k3_006BC5E0(x32::Cpu& c) { k3a_006BC5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BCC90 = GAME_MEMBER(fromTouchdown); extern "C" void k3_006BCC90(x32::Cpu& c) { k3a_006BCC90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BCD80 = GAME_MEMBER(hold); extern "C" void k3_006BCD80(x32::Cpu& c) { k3a_006BCD80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BCE60 = GAME_MEMBER(letGo); extern "C" void k3_006BCE60(x32::Cpu& c) { k3a_006BCE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BF0D0 = GAME_MEMBER(setRunway); extern "C" void k3_006BF0D0(x32::Cpu& c) { k3a_006BF0D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C0D20 = GAME_MEMBER(addHolder); extern "C" void k3_006C0D20(x32::Cpu& c) { k3a_006C0D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C4790 = GAME_MEMBER(isNotRefused); extern "C" void k3_006C4790(x32::Cpu& c) { k3a_006C4790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C54C0 = GAME_MEMBER(planLanding); extern "C" void k3_006C54C0(x32::Cpu& c) { k3a_006C54C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C8800 = GAME_MEMBER(retireEverywhere); extern "C" void k3_006C8800(x32::Cpu& c) { k3a_006C8800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C4D90 = GAME_MEMBER(isAtJumpHeight); extern "C" void k3_007C4D90(x32::Cpu& c) { k3a_007C4D90(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
