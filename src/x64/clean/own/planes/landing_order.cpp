// landing_order.cpp - squadrons that come home: the nearest place to land, how far each plane still has to fly, whose planes may come in. And the squadrons a base sends out: slots and stock.
#include "air_base.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
constexpr s32 kMotherShip = 9, kAirfieldKind = 0x45;
constexpr float kQuarterTurn = 1.5707964f;
// ---- where to land
bool belongsTo(const Unit* base, s32 side, bool isComputer) { return side < 0 || side > 1 || base->side == side || (isComputer && base->side == 2); }
bool isThere(const Unit* u) {                                                // and what carries it, too
    if (u->removed) return false;
    const Unit* carrier = call<const Unit*>(::game::exe::fn::entity::ancestor, u, {1});
    return !carrier || !carrier->removed;
}
Holder* siteBelow(const Plane* plane, bool& isOnBase, const Unit*& base) {   // of the ship or the airfield the plane stands on
    base = call<const Unit*>(::game::exe::fn::entity::ancestor, plane, {1});
    isOnBase = false;
    if (!base) return nullptr;
    const bool isField = isKind(base, kAirfieldKind) && isThere(base);
    isOnBase = isField || (isKind(base, kMotherShip) && isThere(base));
    return isOnBase ? at<Ref<Holder>>(base, isField ? 0x7AC : 0x1208).get() : nullptr;
}
struct Nearness { bool isOver; float value; };                               // over the runway: how far the nose is off its direction; else the distance, squared
Nearness nearnessOf(const Holder* h, const Plane* plane) {
    const Vec3 place = placeOf(plane);
    if (call<bool>(::game::exe::fn::planes::overRunwayAt, h, {&place, 0})) return {true, std::fabs(wrapAngle(h->heading - callVirtualFloat(plane, 20)))};
    Vec3 room, local = *call<const Vec3*>(::game::exe::fn::planes::fromTouchdown, h, {&room, &place});
    if (local.z > -1500.0f && local.z < 800.0f) local.z *= 0.3f;             // to the side of the runway counts more
    return {false, local.x * local.x + local.z * local.z};
}
Holder* nearestSite(s32 side, const Plane* plane, float* distance, u32 forBigPlanes, u32 mustLive) {
    const Squadron* squadron = plane ? plane->squadron.get() : nullptr;
    if (!squadron) return nullptr;
    const bool isComputer = !call<bool>(::game::exe::fn::planes::hasPlayer, squadron, {0});
    bool isOnBase;
    const Unit* below;
    if (Holder* site = siteBelow(plane, isOnBase, below); isOnBase) {
        if (distance) *distance = 0.0f;
        return belongsTo(below, side, isComputer) ? site : nullptr;
    }
    Holder* best = nullptr;
    Nearness least{false, -1.0f};
    for (Holder* h = global<HolderList>(::game::exe::var::planes::holders).first.get(); h; h = h->next.get()) {
        const Unit* owner = h->base ? h->base->owner.get() : nullptr;
        if (!owner || owner->removed || ((mustLive & 0xFF) != 0 && owner->dead) || ((forBigPlanes & 0xFF) != 0 && !(h->base->takes & 2))) continue;
        if (side >= 0 && owner->side != side && !(isComputer && owner->side >= 2)) continue;
        const Nearness now = nearnessOf(h, plane);
        const bool isBetter = !best || now.isOver != least.isOver ? !best || now.isOver : now.value < least.value;
        if (isBetter) { best = h; least = now; }
    }
    if (best && distance) *distance = least.isOver ? 0.0f : std::sqrt(least.value);
    return best;
}

// ---- how far it still is
bool isOnFinalWay(const AirBase* base, const Plane* plane) {                 // low, in front of the runway and with the nose on it: it need not fly the circle
    if (!plane || (!plane->isLanding && (plane->state == kShown || plane->state == kTakingOffOrLanding))) return false;
    if (!plane->isFlying()) return true;
    const auto below = [plane] { return call<const Unit*>(::game::exe::fn::entity::ancestor, plane, {1}); };                                // 6C3B65, 6C3B72, 6C3B8A: asked each time
    if (below() && (isKind(below(), kAirfieldKind) || isKind(below(), kMotherShip))) return true;
    const Holder* h = base->holder.get();
    const Vec3 place = placeOf(plane);
    Vec3 room, local = *call<const Vec3*>(::game::exe::fn::planes::fromTouchdown, h, {&room, &place});
    const auto back = [h] { return callFloat(::game::exe::fn::planes::setback, h); };                                                             // 6C3BD2, 6C3C80, 6C3D52: asked each time
    local.z -= back() * 1.5f;
    if (local.y > 5.0f - 2.0f * std::tan(tuningNumber(0x4E4)) * local.z) return false;
    const float half = h->width * 0.5f;
    local.x = local.x > 0.0f ? std::max(0.0f, local.x - half) : std::min(0.0f, local.x + half);
    const float away = length(local) - back() * 1.5f;
    if (away > tuningNumber(0x4F0) * 1.1f) return false;
    const float nose = callVirtualFloat(plane, 20);
    const bool isAhead = std::fabs(local.x) < 1.0f && local.z > -2.0f * back();
    const float way = isAhead ? h->heading : headingOf(*call<const Vec3*>(::game::exe::fn::planes::touchdownInWorld, h, {&room}) - place);
    if (std::fabs(wrapAngle(nose - h->heading)) >= kQuarterTurn) return false;
    return std::fabs(wrapAngle(nose - way)) < interpolateClamped(0.0f, 0.5235988f, tuningNumber(0x4F0) * 1.25f, kQuarterTurn, away);
}
Vec3 flat(Vec3 v) { return {v.x, 0.0f, v.z}; }
float xOf(const Holder* h, const Plane* plane) { const Vec3 place = placeOf(plane); Vec3 room; return call<const Vec3*>(::game::exe::fn::planes::fromTouchdown, h, {&room, &place})->x; }
bool isOnRight(const Holder* h, const Landing* one) {
    const Plane* plane = one->plane.get();
    if (one->mode == kOnFinal || one->mode == kOnCircle) return xOf(h, plane) >= 0.0f;
    float side = 0.0f;                                                       // before that the squadron keeps together
    for (const Ref<Plane>& other : plane->squadron->planes) if (other && other->isFlying()) side += xOf(h, other.get());
    return side > 0.0f;
}
void updateWay(AirBase* base, Landing* one) {                                // straight to the circle, along it, and then in
    const Plane* plane = one->plane.get();
    if (plane->isLanding) { one->first = -1.0f; return; }
    if (!plane->isFlying() || one->isHeld) { one->first = 999999.0f; return; }
    const Holder* h = base->holder.get();
    one->isRight = isOnRight(h, one);
    const Vec3 place = placeOf(plane);
    const float direct = flatLength(place - touchdownInWorld(h));
    one->first = direct;
    if (one->mode == kOnFinal) return;
    const float radius = callFloat(::game::exe::fn::planes::circleRadius, base, {plane});
    Vec3 middle;
    call(::game::exe::fn::planes::circlePoint, h, {&middle, plane, static_cast<u32>(one->isRight)});
    const Vec3 fromMiddle = flat(place - middle);
    const float away = std::max(1.0f, flatLength(fromMiddle)), share = std::acos(std::min(1.0f, radius / away));
    const float end = wrapAngle(h->heading + (one->isRight ? -kQuarterTurn : kQuarterTurn));
    const float start = wrapAngle(headingOf(fromMiddle) + (one->isRight ? share : -share));       // where the straight way touches the circle
    float turn = wrapAngle(one->isRight ? end - start : start - end);
    if (turn < -0.08726647f && !call<bool>(::game::exe::fn::planes::overRunway, base, {plane})) turn += 6.2831855f;
    float way = std::min(radius, away) * turn + tuningNumber(0x4F0);
    if (radius < away) way += flatLength(place - (middle + Vec3{std::sin(start), 0.0f, std::cos(start)} * radius));
    one->first = std::max(direct, way);
}

// ---- whose turn it is
float seeTo(AirBase* base, Landing* one, bool isLeader, s32 mode, float before) {
    call(::game::exe::fn::planes::chooseMode, base, {one, static_cast<u32>(isLeader), mode, before});
    call(::game::exe::fn::planes::followOthers, base, {one});
    return one->first;
}
void beginLanding(AirBase* base, const Squadron* squadron, const Plane* leader) {
    const Holder* h = base->holder.get();
    const u8 isRight = h->toLocal.pose().toWorld(placeOf(leader)).x - h->touchdown.x >= 0.0f;
    const Guard guard(base->landingLock.get());
    for (const Ref<Plane>& one : squadron->planes)
        base->landings.append({one, tuningNumber(0x500), 1.0f, 0, isRight, {}, one.get() == leader ? kOnCircle : kFarAway});
}
float landingStep(AirBase* base, Squadron* squadron, float) {                // answers after how many seconds to look again
    const Plane* leader = squadron->planes.items[0].get();
    bool isKnown = false, hasGone = false;
    s32 mode = 0;
    float before = 0.0f;
    {
        const Guard guard(base->landingLock.get());
        for (Landing& one : base->landings) {
            if (one.plane.get() != leader) continue;
            before = seeTo(base, &one, true, kOnFinal, -1.0f);
            mode = one.mode;
            isKnown = true;
            hasGone = call<bool>(::game::exe::fn::planes::fliesFarAway, base, {leader});
            break;
        }
    }
    if (hasGone) { call(::game::exe::fn::planes::eraseLandings, base, {squadron}); return 1.0f; }
    if (isKnown) {
        for (Landing& one : base->landings) if (one.plane->squadron.get() == squadron && one.plane.get() != leader) seeTo(base, &one, false, mode, before);
        return mode == kOnFinal || mode == kOnCircle ? 0.25f : 1.0f;
    }
    if (call<bool>(::game::exe::fn::planes::isFar, base, {leader})) return 1.0f;
    beginLanding(base, squadron, leader);
    return 0.0f;
}
void onSquadronEnded(void* watcher, const void* news) {                      // it waited to land
    const void* ended = callVirtual<const void*>(news, 1);
    auto& queue = at<Array<QueuedSquadron>>(watcher, 0x14);
    constexpr u32 stride = sizeof(QueuedSquadron);
    const u32 end = queue.items.address + queue.count * stride;
    Ref<QueuedSquadron> left = queue.items;
    for (auto item = queue.items; item.address != end; item.address += stride) {
        if (item.get()->squadron.get() == ended) continue;
        if (left.address != item.address) *left.get() = *item.get();
        left.address += stride;
    }
    unwatch(ended, watcher);
    const u32 after = queue.items.address + queue.count * stride;
    queue.count -= static_cast<s32>(after - left.address) / static_cast<s32>(stride);
}

// ---- slots
s32 leftOf(const AirBase* base, const PlaneClass* cls) { Stock stock; return call<Stock*>(::game::exe::fn::planes::stockOf, base, {&stock, cls})->left; }
void empty(Slot& s) {
    if (s.cls) { s.cls.address = 0; s.ordnance = 0; }
    s.planes = 0;
}
void returnSlots(AirBase* base, Squadron* squadron) {                        // the squadron is at home again: its slot can be filled anew
    {
        const Guard guard(base->queueLock.get());
        for (QueuedSquadron& one : base->landingQueue) if (one.squadron.get() == squadron) { call(::game::exe::fn::planes::forgetLanding, &base->landingWatch, {&one}); break; }
    }
    const Guard guard(base->slotLock.get());
    for (s32 i = 0; i < base->slotCount; ++i) {
        Slot& s = *base->slot(i);
        if (s.squadron.get() != squadron) continue;
        PlaneClass* cls = s.cls.get();
        s.enter(kSlotFree);
        watchInstead(s.squadron, nullptr, s.squadronWatch);
        empty(s);
        const s32 left = leftOf(base, cls), room = base->mostPlanes - call<s32>(::game::exe::fn::planes::committed, base);
        setClass(&s, cls, std::min({s.wantedPlanes, left, room}));
        publishSlot(base, i);
    }
}
s32 freeSlot(AirBase* base) {                                                // makes one when all are in use
    const Guard guard(base->slotLock.get());
    for (s32 i = 0; i < base->slotCount; ++i) if (base->slot(i)->isFree()) return i;
    s32& capacity = at<s32>(base, 0x54);
    if (base->slotCount == capacity) {
        capacity = capacity * 2 + 2;
        auto* larger = allocateArray<Slot>(capacity);
        for (s32 i = 0; i < base->slotCount; ++i) {
            call(::game::exe::fn::planes::copySlot, larger + i, {base->slot(i)});
            callVirtual(base->slot(i), 0, {0});
        }
        release(base->slots.get());
        setRef(base->slots, larger);
    }
    Slot made{};
    made.unknown00 = ::game::exe::vtable::PlanesSlot;
    at<u32>(made.squadronWatch, 0) = ::game::exe::vtable::SquadronWatcher;
    at<u32>(made.targetWatch, 0) = ::game::exe::vtable::SlotTarget;
    made.squadronWatch[0x10] = made.targetWatch[0x10] = 1;                   // ? of the object that hears
    made.wantedPlanes = 3;
    made.state = kSlotFree;
    made.unknown50 = 9;                                                      // ? belongs to no player
    setRef(made.base, base);
    if (Slot* to = base->slot(base->slotCount)) call(::game::exe::fn::planes::copySlot, to, {&made});                                          // 6C73CB: the placement new skips a null place
    callVirtual(&made, 0, {0});                                              // as 6C7210: the model slot ends; its two watchers say goodbye to the observer list
    return base->slotCount++;
}
void setSlot(AirBase* base, s32 number, PlaneClass* cls, s32 planes, s32 ordnance) {                 // what the player chooses in the hangar menu
    const Guard guard(base->slotLock.get());
    Slot& s = *base->slot(number);
    if (s.state == kSlotFilled) {                                            // filled by itself: first take back what it had
        if (PlaneClass* had = s.cls.get()) {
            const s32 room = base->mostPlanes - call<s32>(::game::exe::fn::planes::committed, base);
            const s32 count = std::min({call<s32>(::game::exe::fn::planes::leftOf, base, {had}), room, s.wantedPlanes});
            s.enter(kSlotFree);
            if (count > 0) call(::game::exe::fn::planes::setClassOfSlot, &s, {had, count});
            else empty(s);
        }
        call(::game::exe::fn::planes::publishSlot, base, {number});
    }
    call(::game::exe::fn::planes::fillSlot, base, {number, cls, planes});
    if (ordnance >= 0) s.ordnance = ordnance;
    u32 room[16];
    call(::game::exe::fn::message::sendToHost, base->owner.get(), {call<void*>(::game::exe::fn::planes::slotIsSetMessage, room, {base, number}), 0, 0});
}
void removeStock(AirBase* base, const PlaneClass* cls, s32 planes) {         // more than is left: slots of this class must give theirs back
    for (StockItem& item : base->stock) if (item.cls.get() == cls) { item.planes -= std::min(item.planes, planes); break; }
    {
        const Guard guard(base->slotLock.get());
        while (leftOf(base, cls) < 0) {
            s32 number = base->slotCount - 1;
            while (number >= 0 && !(base->slot(number)->isFree() && base->slot(number)->cls.get() == cls)) --number;
            if (number < 0) break;                                           // the game would look for ever
            empty(*base->slot(number));
            base->slot(number)->enter(kSlotFree);
            call(::game::exe::fn::planes::removeFromQueue, &base->startQueue, {&number});
            publishSlot(base, number);
        }
    }
    warnOfStock(base, cls);
}

// ---- a squadron for a slot
struct Properties {                                                          // the same bag of names and values a mission file has for a unit
    u32 room[0x45];
    Properties() { call(::game::exe::fn::bag::make, room, {0}); }
    ~Properties() { call(::game::exe::fn::bag::end, room); }
    Properties(const Properties&) = delete;
    void add(u32 name, s32 value) { call(::game::exe::fn::bag::addInt, room, {name, value}); }
    void add(u32 name, float value) { call(::game::exe::fn::bag::addFloat, room, {name, value}); }
};
void addHome(Properties& bag, const Unit* owner) {
    String room{};
    const String* path = callRegisters<String*>(::game::exe::fn::planes::pathOfUnit, &room, owner);
    call(::game::exe::fn::planes::addReference, bag.room, {::game::exe::var::planes::nameHomeBase, path->characters ? path->characters.address : ::game::exe::var::planes::emptyText, owner, 0});
    room.destroy();
}
Squadron* buildSquadron(AirBase* base, u32 inAirByte, u32, s32 kind, s32 planes, s32 equipment, const Unit* target, s32 player) {
    const bool inAir = (inAirByte & 0xFF) != 0;
    if (!inAir && base->starting) return nullptr;
    const Unit* owner = base->owner.get();
    const auto* cls = call<const PlaneClass*>(::game::exe::fn::plane::classOf, kind);
    Properties bag;
    bag.add(::game::exe::var::planes::nameType, kind);
    bag.add(::game::exe::var::planes::nameWingCount, planes);
    bag.add(::game::exe::var::planes::nameSkill, callVirtual<s32>(owner, 75));
    bag.add(::game::exe::var::planes::nameRace, at<s32>(owner, 0x58));
    bag.add(::game::exe::var::planes::nameParty, owner->side);
    bag.add(::game::exe::var::planes::nameOwnerPlayer, player == 9 ? at<s32>(owner, 0x188) : player);              // 9: whoever leads the base
    addHome(bag, owner);
    bag.add(::game::exe::var::planes::nameState, inAir ? static_cast<s32>(kFlying) : static_cast<s32>(kStowed));
    bag.add(::game::exe::var::planes::nameVelocity, inAir ? cls->cruiseSpeed : 0.0f);
    bag.add(::game::exe::var::planes::nameInvincible, 0.0f);
    if (equipment > 0) bag.add(::game::exe::var::planes::nameEquipment, equipment);
    if (target) bag.add(::game::exe::var::planes::nameAutoAttack, static_cast<s32>(at<u16>(target, 0x174)));
    Matrix pose = worldPose(owner);
    if (inAir) pose.place.v.y = callFloat(::game::exe::fn::random::between, 1, {100.0f, 300.0f}) + tuningNumber(0x210);
    const u32 name = at<u32>(cls, 0x13C);
    auto* squadron = callRegisters<Squadron*>(::game::exe::fn::squadron::create, kind, name != 0 ? name : ::game::exe::var::planes::emptyText, {0, &pose, bag.room, 0});
    at<u32>(squadron, 0xC0) = call(::game::exe::fn::bag::keep, allocate(0xC), {bag.room});
    if (!inAir) watchInstead(base->starting, squadron, &base->startingWatch);
    return squadron;
}

x32::Rep rows[] = {
    {0x6C0840, "planes_landing", "nearestSite", GAME_REGISTERS(nearestSite)},
    {0x6C3B10, "planes_landing", "isOnFinalWay", GAME_MEMBER(isOnFinalWay)},
    {0x6C4B30, "planes_landing", "onSquadronEnded", GAME_MEMBER(onSquadronEnded)},
    {0x6C5050, "planes_landing", "buildSquadron", GAME_MEMBER(buildSquadron)},
    {0x6C5950, "planes_landing", "returnSlots", GAME_MEMBER(returnSlots)},
    {0x6C6020, "planes_landing", "updateWay", GAME_MEMBER(updateWay)},
    {0x6C7210, "planes_landing", "freeSlot", GAME_MEMBER(freeSlot)},
    {0x6C7B10, "planes_landing", "removeStock", GAME_MEMBER(removeStock)},
    {0x6CC9F0, "planes_landing", "landingStep", GAME_MEMBER(landingStep)},
    {0x6CD350, "planes_landing", "setSlot", GAME_MEMBER(setSlot)},
};
extern "C" const x32::Fn k3a_006C4B30 = GAME_MEMBER(onSquadronEnded); extern "C" void k3_006C4B30(x32::Cpu& c) { k3a_006C4B30(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
