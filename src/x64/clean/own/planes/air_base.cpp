// air_base.cpp - stock and slots of a carrier or an airfield, and the squadrons that wait to leave the hangar.
#include "../shared/owners.h"
#include "air_base.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
// ---- telling others
void publishStock(AirBase* base, const StockItem& item) {
    u32 room[16];
    call(::game::exe::fn::unit::sendToOthers, base->owner.get(), {call<void*>(::game::exe::fn::planes::stockMessage, room, {item.cls.get(), item.planes}), 0});
}
void tellQueued(AirBase* base, s32 slot) {
    Message m(0x89, ::game::exe::vtable::QueueMessage);
    m.words[0] = static_cast<u32>(slot);
    route(base->owner.get(), m, 1);
}
void orderForSquadron(AirBase* base, s32 slot, s32 order) {                  // 0 = start, 1 = put back ?
    const void* director = callVirtual<void*>(base->owner.get(), 69);
    const Unit* target = director ? callVirtual<Unit*>(director, 6) : nullptr;
    const auto planesAt = [&](const Slot& s) { return (s.isFree() && s.planes > 0) || s.state == kSlotLost; };
    const bool hasPlanes = (order == 0 || order == 1) && planesAt(*base->slot(slot));                                          // other orders may come without a slot
    Message m(0x82, ::game::exe::vtable::OrderMessage);
    m.words[0] = static_cast<u32>(slot);
    m.words[1] = order == 0 ? (hasPlanes ? 3u : 2u) : order == 1 ? (hasPlanes ? 1u : 2u) : 0u;
    m.words[2] = target ? at<u16>(target, 0x174) : 0u;
    m.words[3] = 9;
    route(base->owner.get(), m, 0);
}
void* objectOf(u32 number) {                                                 // the number in a message
    struct Entry { u32 unknown[3]; Ref<void> object; };
    struct Numbers { s32 first, end; u8 unknown08[0x40]; Ref<Entry> entries; };
    if (number == 0) return nullptr;
    const auto& low = global<Numbers>(::game::exe::var::planes::lowNumbers);
    const auto& table = static_cast<s32>(number) < low.end ? low : global<Numbers>(::game::exe::var::planes::highNumbers);
    return table.entries.get()[static_cast<s32>(number) - table.first].object.get();
}
void receiveSlotOrder(AirBase* base, const Message* m) {
    call(::game::exe::fn::planes::slotCommand, base, {m->words[0], m->words[1], objectOf(m->words[2] & 0xFFFF), m->words[3], 1});
}
void setOrders(AirBase* base, u32 a, u32 b, s32 number) {
    if (base->orderA == static_cast<u8>(a) && base->orderB == static_cast<u8>(b) && base->orderNumber == number) return;
    base->orderA = static_cast<u8>(a);
    base->orderB = static_cast<u8>(b);
    base->orderNumber = number;
    Message m(0x88, ::game::exe::vtable::OrdersMessage);
    m.bytes[0] = base->orderA;
    m.bytes[1] = base->orderB;
    m.words[1] = static_cast<u32>(number);
    route(base->owner.get(), m, kEverybody);
}

// ---- the base as a whole
AirBase* baseOf(Unit* unit, u32 mustLive) {                                  // nullptr: this unit has none
    if (!unit) return nullptr;
    AirBase* base = isKind(unit, 9) ? &at<AirBase>(unit, 0x1188) : isKind(unit, 0x45) ? &at<AirBase>(unit, 0x72C) : nullptr;
    return base && (mustLive & 0xFF) != 0 && (!base->owner || base->owner->dead) ? nullptr : base;
}
bool isClosed(const AirBase* base) { return !base->isOpen(); }
bool isOpen(const AirBase* base) { return base->isOpen(); }
bool canStartNow(const AirBase* base) { return base->isOpen() && !base->starting; }
s32 statusOf(const AirBase* base) {                                          // -1 closed, 0 idle, 1 busy
    if (!base->isOpen()) return -1;
    Guard guard(base->queueLock.get());
    return !base->landingQueue.isEmpty() || base->starting ? 1 : 0;
}
void setDeck(AirBase* base, u8* deck) { setRef(base->deck, deck); }
Vec3* endOfDeck(const AirBase* base, Vec3* out) {
    if (base->deck) callVirtual(base->deck.get(), 17, {out});
    else *out = global<Vec3>(::game::exe::var::nowhere);
    return out;
}
void readTraffic(AirBase* base, void* reader) {
    callVirtual(reader, 1, {0, ::game::exe::var::planes::nameTraffic});
    callVirtual(base->deck.get(), 3, {reader});
    callVirtual(reader, 2);
}
template <class NAME> void* valueOf(const void* bag, NAME name) { return call<void*>(::game::exe::fn::scenePropertyBag::find, bag, {name}); }
void registerPartyStock(void* properties) {                                  // the classes in PlaneStock 1 .. 12 of a scene must be loaded
    const u32 party = at<u32>(valueOf(properties, ::game::exe::var::planes::nameParty), 0x0C);
    for (int i = 1; i <= 12; ++i) {
        char name[32];
        std::snprintf(name, sizeof name, "PlaneStock %d", i);
        const void* stock = valueOf(properties, name);
        constexpr s32 kGroup = 6;                                            // kind of a property that has more inside
        if (!stock || at<s32>(stock, 4) != kGroup || !at<Ref<void>>(stock, 0x0C)) continue;
        const u32 type = at<u32>(valueOf(at<Ref<void>>(stock, 0x0C).get(), ::game::exe::var::planes::nameType), 0x0C);
        callRegisters(::game::exe::fn::mission::needUnitClass, type, party);
        call(::game::exe::fn::mission::addToStock, owners::unitStock<Ref<void>>().get(), {type});
    }
}

// ---- stock
StockItem* find(const AirBase* base, const PlaneClass* cls) {
    for (StockItem& item : base->stock) if (item.cls.get() == cls) return &item;
    return nullptr;
}
StockItem* nth(const AirBase* base, u32 number) {
    for (StockItem& item : base->stock) if (number-- == 0) return &item;
    return nullptr;
}
s32 stockKinds(const AirBase* base) { return base->stock.count; }
PlaneClass* classOfStock(const AirBase* base, u32 number) { const StockItem* item = nth(base, number); return item ? item->cls.get() : nullptr; }
s32 planesOfStock(const AirBase* base, u32 number) { const StockItem* item = nth(base, number); return item ? item->planes : 0; }                        // the game answered rubbish past the end
s32 ordnanceOfStock(const AirBase* base, const PlaneClass* cls) { const StockItem* item = find(base, cls); return item ? item->ordnance : 0; }
void setOrdnanceOfStock(AirBase* base, const PlaneClass* cls, s32 ordnance) {
    for (StockItem& item : base->stock) if (item.cls.get() == cls) item.ordnance = ordnance;
}
s32 stockOfKind(const AirBase* base, s32 kind) {
    s32 planes = 0;
    for (const StockItem& item : base->stock) if (item.cls->number == kind) planes += item.planes;
    return planes;
}
Stock* stockOf(const AirBase* base, Stock* out, const PlaneClass* cls) {
    s32 all = 0;
    for (const StockItem& item : base->stock) if (item.cls.get() == cls) all += item.planes;
    s32 left = all;
    for (s32 i = 0;; ++i) {                                                   // the exe asks for the count and the slots again every time, the lock held while it reads the count
        s32 most;
        { Guard guard(base->slotLock.get()); most = base->slotCount; }
        if (i >= most) break;
        const Slot& s = base->slots.get()[i];
        if (s.cls.get() == cls && s.isFree()) left -= s.planesOut();
    }
    *out = {left, all};
    return out;
}
s32 allOf(const AirBase* base, const PlaneClass* cls) { Stock stock; return call<Stock*>(::game::exe::fn::planes::stockOf, base, {&stock, cls})->all; }
s32 leftOf(const AirBase* base, const PlaneClass* cls) { Stock stock; return call<Stock*>(::game::exe::fn::planes::stockOf, base, {&stock, cls})->left; }
void consumeStock(AirBase* base, const PlaneClass* cls, s32 planes) {
    if (StockItem* item = find(base, cls)) {
        item->planes -= std::min(item->planes, planes);
        publishStock(base, *item);
    }
    warnOfStock(base, cls);
}
void addStock(AirBase* base, PlaneClass* cls, s32 planes) {
    StockItem* item = find(base, cls);
    if (item) item->planes += planes;
    else item = &base->stock.append({{addressOf(cls)}, planes, 5});
    publishStock(base, *item);
    warnOfStock(base, cls);
}
void removeAllStock(AirBase* base) {
    for (const StockItem& item : base->stock) call(::game::exe::fn::planes::removeStock, base, {item.cls.get(), item.planes});
    base->stock.clear();
}

// ---- slots
void countPlanes(Slot* s) {
    s->planes = s->squadron ? call<s32>(::game::exe::fn::planes::planesUnderWay, s->squadron.get()) : 0;
    if (s->planes == 0) s->state = kSlotFree;
}
void setTarget(Slot* s, Unit* target) {
    if (s->target.get() == target) return;
    if (s->target) unwatch(s->target.get(), s->targetWatch);
    setRef(s->target, target);
    if (target) watch(target, s->targetWatch);
}
void emptySlots(AirBase* base) {
    Guard guard(base->slotLock.get());
    for (Slot& s : *base) {
        s.enter(kSlotFree);
        if (s.cls) { s.cls.address = 0; s.ordnance = 0; }
        s.planes = 0;
    }
}
s32 committedPlanes(const AirBase* base) {
    Guard guard(base->slotLock.get());
    s32 planes = 0;
    for (const Slot& s : *base) planes += s.planesOut();
    return planes;
}
s32 roomInSlot(const AirBase* base, u32 number) {                            // planes the limit of the base leaves for this slot
    Guard guard(base->slotLock.get());
    s32 room = base->mostPlanes;
    for (const Slot& s : *base) {
        if (static_cast<u32>(&s - base->begin()) == number) continue;
        room -= s.squadron || !s.isFree() ? s.planesOut() : 0;
    }
    return room;
}
s32 freeSlots(const AirBase* base) { return static_cast<s32>(std::count_if(base->begin(), base->end(), [](const Slot& s) { return s.isFree(); })); }
bool stepSlot(Slot* s, float seconds) {                                      // true: others must be told
    s->seconds += seconds;
    if (s->startsLate) { s->seconds = s->seconds > 5.0f ? s->seconds : 5.0f; s->startsLate = 0; }   // 6C0534: an unordered time becomes 5
    if (s->squadron) {
        const s32 planes = s->squadron->planes.count;
        if (planes == s->planes) return false;
        s->planes = planes;
        return true;
    }
    if (s->state != kSlotAway && s->state != kSlotLost) return false;
    AirBase* base = s->base.get();                                           // the squadron is gone: the slot fills itself again from the stock
    s->planes = 0;
    const s32 room = base->mostPlanes - call<s32>(::game::exe::fn::planes::committed, base);
    Stock stock;
    const s32 left = call<Stock*>(::game::exe::fn::planes::stockOf, base, {&stock, s->cls.get()})->left;
    s->planes = std::min(std::min(left, room), s->wantedPlanes);
    s->state = kSlotFilled;
    return true;
}
void stepSlots(AirBase* base, float seconds) {
    Guard guard(base->slotLock.get());
    for (s32 i = 0; i < base->slotCount; ++i) if (call<bool>(::game::exe::fn::planes::stepSlot, base->slot(i), {seconds})) publishSlot(base, i);
}
void releaseSlotOf(AirBase* base, const Squadron* squadron) {
    const s32 count = base->slotCount;                                       // as 6C65B0: the count is read once, nothing when it is 0 or less
    for (s32 i = 0; i < count; ++i) {
        Slot& s = *base->slot(i);
        if (s.squadron.get() != squadron) continue;
        watchInstead(s.squadron, nullptr, s.squadronWatch);
        s.planes = 0;
        s.state = kSlotFree;
        s.seconds = 5.0f;
        s.startsLate = 0;
    }
}
void assignToSlot(AirBase* base, Squadron* squadron) {                       // a squadron that came from elsewhere takes a slot that suits
    Guard guard(base->slotLock.get());
    Slot* free = nullptr;
    for (Slot& s : *base) {
        if (s.squadron.get() == squadron) break;
        const bool isEmpty = s.state == kSlotReturned || s.state == kSlotFree;
        if (!free && isEmpty && s.cls.address == squadron->type.address && s.planes == squadron->planes.count) free = &s;
    }
    if (!free) return;
    const s32 number = static_cast<s32>(free - base->begin());
    free->enter(kSlotFree);
    call(::game::exe::fn::planes::fillSlot, base, {number, squadron->leader()->cls.get(), squadron->fullCount});
    if (free->state == kSlotQueued) free->wantedPlanes = free->planes;
    free->enter(kSlotAway);
    watchInstead(free->squadron, squadron, free->squadronWatch);
    publishSlot(base, number);
}
void assignReturned(AirBase* base) {                                         // the last one first
    while (base->returned.count != 0) {
        auto* node = base->returned.head->previous.get();
        Squadron* squadron = node->value.get();
        call(::game::exe::fn::planes::assignToSlot, base, {squadron});
        unwatch(squadron, &base->returnedWatch);
        base->returned.erase(node);
    }
}

// ---- the queue of slots that shall start
void removeFromQueue(AirBase* base, s32 slot) {
    call(::game::exe::fn::planes::removeFromQueue, &base->startQueue, {&slot});
}
void queueSlot(AirBase* base, s32 number) {
    Slot& s = *base->slot(number);
    if (!s.isFree()) return;
    s.enter(kSlotQueued);
    bool isQueued = false;
    for (s32 one : base->startQueue) isQueued |= one == number;
    if (isQueued) removeFromQueue(base, number);
    else call(::game::exe::fn::planes::consumeStock, base, {s.cls.get(), s.planes});
    base->startQueue.append(number);
    call(::game::exe::fn::planes::publishSlot, base, {number});
}
void startOrQueue(AirBase* base, s32 number, u32 now) {                      // what a message of the host says
    Slot& s = *base->slot(number);
    if ((now & 0xFF) != 0) call(::game::exe::fn::planes::startSlot, base, {number, 1});
    else {
        s.enter(kSlotQueued);
        removeFromQueue(base, number);
        base->startQueue.append(number);
        call(::game::exe::fn::planes::publishSlot, base, {number});
    }
    call(::game::exe::fn::planes::consumeStock, base, {s.cls.get(), s.planes});
}
void cancelQueued(AirBase* base, s32 number) {
    Guard guard(base->slotLock.get());
    Slot& s = *base->slot(number);
    if (s.state != kSlotQueued) return;
    s.enter(kSlotFree);
    call(::game::exe::fn::planes::addStock, base, {s.cls.get(), s.planes});
    removeFromQueue(base, number);
    call(::game::exe::fn::planes::publishSlot, base, {number});
}
s32 launch(AirBase* base, s32 kind, s32 planes, s32 ordnance) {              // of the Lua function LaunchSquadron; answers the slot
    Guard guard(base->slotLock.get());
    const s32 number = call<s32>(::game::exe::fn::planes::freeSlot, base);
    Slot& s = *base->slot(number);
    auto* cls = call<PlaneClass*>(::game::exe::fn::plane::classOf, kind);
    setClass(&s, cls, planes);
    s.ordnance = ordnance;
    if (base->starting) {
        call(::game::exe::fn::planes::addStock, base, {cls, planes});
        call(::game::exe::fn::planes::queueSlot, base, {number});
    } else call(::game::exe::fn::planes::startSlot, base, {number, 0});
    return number;
}
void stepQueue(AirBase* base, float) {
    if (base->startQueue.count == 0) return;
    const s32 number = base->startQueue.head->next->value;
    const Slot& s = *base->slot(number);
    if (s.state == kSlotQueued) {
        if (!(s.seconds > 1.0f) || base->starting || !call<bool>(::game::exe::fn::planes::isReady, base)) return;
        call(::game::exe::fn::planes::tellQueued, base, {number});
    }
    base->startQueue.erase(base->startQueue.head->next.get());
}
void dropFirst(void* watcher) {                                              // of a list that stands behind its watcher
    auto& list = at<List<Ref<Squadron>>>(watcher, 0x14);
    auto* first = list.head->next.get();
    unwatch(first->value.get(), watcher);
    list.erase(first);
}
void pullReady(AirBase* base, float) {
    if (base->starting || base->ready.count == 0) return;
    Squadron* next = base->ready.head->next->value.get();
    call(::game::exe::fn::planes::dropWatched, &base->readyWatch);
    watchInstead(base->starting, next, &base->startingWatch);
    call(::game::exe::fn::planes::enableNode, next, {0});
}
void pushReady(AirBase* base, Squadron* squadron) {
    watch(squadron, &base->readyWatch);
    base->ready.append({addressOf(squadron)});
}
void pushReturned(AirBase* base, Squadron* squadron) {
    watch(squadron, &base->returnedWatch);
    base->returned.append({addressOf(squadron)});
}
void endStart(AirBase* base, float) {                                        // all planes are off the deck: the next squadron may come
    Squadron* squadron = base->starting.get();
    if (!squadron || !call<bool>(::game::exe::fn::planes::allFlyOrStand, squadron)) return;
    Guard guard(base->slotLock.get());
    for (s32 i = 0; i < base->slotCount; ++i) if (base->slot(i)->squadron.get() == squadron) call(::game::exe::fn::planes::publishSlot, base, {i});
    watchInstead(base->starting, nullptr, &base->startingWatch);
}
void refuse(AirBase* base, Squadron* squadron) { base->refused.append({addressOf(squadron)}); }

x32::Rep rows[] = {
    {0x6BC6F0, "planes_base", "setClass", GAME_MEMBER(setClass)}, {0x6BC730, "planes_base", "countPlanes", GAME_MEMBER(countPlanes)},
    {0x6BA690, "planes_base", "setDeck", GAME_MEMBER(setDeck)}, {0x6BC890, "planes_base", "endOfDeck", GAME_MEMBER(endOfDeck)},
    {0x6BC8E0, "planes_base", "tellQueued", GAME_MEMBER(tellQueued)}, {0x6BCD20, "planes_base", "baseOf", GAME_REGISTERS(baseOf)},
    {0x6BCF40, "planes_base", "registerPartyStock", GAME_MEMBER(registerPartyStock)}, {0x6BD230, "planes_base", "orderForSquadron", GAME_MEMBER(orderForSquadron)},
    {0x6BD360, "planes_base", "emptySlots", GAME_MEMBER(emptySlots)}, {0x6BD3F0, "planes_base", "committedPlanes", GAME_MEMBER(committedPlanes)},
    {0x6BD460, "planes_base", "roomInSlot", GAME_MEMBER(roomInSlot)}, {0x6BDC30, "planes_base", "freeSlots", GAME_MEMBER(freeSlots)},
    {0x6BED30, "planes_base", "isClosed", GAME_MEMBER(isClosed)}, {0x6BED60, "planes_base", "isOpen", GAME_MEMBER(isOpen)}, {0x6BEF30, "planes_base", "readTraffic", GAME_MEMBER(readTraffic)},
    {0x6BF100, "planes_base", "stockOfKind", GAME_MEMBER(stockOfKind)}, {0x6BF150, "planes_base", "publishSlot", GAME_MEMBER(publishSlot)}, {0x6BF1B0, "planes_base", "classOfStock", GAME_MEMBER(classOfStock)},
    {0x6BF230, "planes_base", "stockOf", GAME_MEMBER(stockOf)}, {0x6BF310, "planes_base", "allOf", GAME_MEMBER(allOf)}, {0x6BF330, "planes_base", "leftOf", GAME_MEMBER(leftOf)},
    {0x6BF3E0, "planes_base", "ordnanceOfStock", GAME_MEMBER(ordnanceOfStock)}, {0x6BF430, "planes_base", "setOrdnanceOfStock", GAME_MEMBER(setOrdnanceOfStock)},
    {0x6BF5C0, "planes_base", "statusOf", GAME_MEMBER(statusOf)}, {0x6BF620, "planes_base", "canStartNow", GAME_MEMBER(canStartNow)}, {0x6BF650, "planes_base", "setOrders", GAME_MEMBER(setOrders)},
    {0x6C0510, "planes_base", "stepSlot", GAME_MEMBER(stepSlot)}, {0x6C0DA0, "planes_base", "stepSlots", GAME_MEMBER(stepSlots)}, {0x6C4A70, "planes_base", "dropFirst", GAME_MEMBER(dropFirst)},
    {0x6C4F70, "planes_base", "setTarget", GAME_MEMBER(setTarget)}, {0x6C56D0, "planes_base", "assignToSlot", GAME_MEMBER(assignToSlot)}, {0x6C58A0, "planes_base", "assignReturned", GAME_MEMBER(assignReturned)},
    {0x6C5B70, "planes_base", "endStart", GAME_MEMBER(endStart)}, {0x6C64B0, "planes_base", "stepQueue", GAME_MEMBER(stepQueue)}, {0x6C6540, "planes_base", "pullReady", GAME_MEMBER(pullReady)},
    {0x6C65B0, "planes_base", "releaseSlotOf", GAME_MEMBER(releaseSlotOf)}, {0x6C7D10, "planes_base", "consumeStock", GAME_MEMBER(consumeStock)}, {0x6C8840, "planes_base", "removeAllStock", GAME_MEMBER(removeAllStock)},
    {0x6CA5C0, "planes_base", "stockKinds", GAME_MEMBER(stockKinds)}, {0x6CA5D0, "planes_base", "planesOfStock", GAME_MEMBER(planesOfStock)}, {0x6CA640, "planes_base", "queueSlot", GAME_MEMBER(queueSlot)},
    {0x6CA730, "planes_base", "refuse", GAME_MEMBER(refuse)}, {0x6CA770, "planes_base", "addStock", GAME_MEMBER(addStock)}, {0x6CA8E0, "planes_base", "startOrQueue", GAME_MEMBER(startOrQueue)},
    {0x6CC5C0, "planes_base", "cancelQueued", GAME_MEMBER(cancelQueued)}, {0x6CC690, "planes_base", "launch", GAME_MEMBER(launch)}, {0x6CC760, "planes_base", "pushReady", GAME_MEMBER(pushReady)},
    {0x6CC7B0, "planes_base", "pushReturned", GAME_MEMBER(pushReturned)}, {0x6CD160, "planes_base", "receiveSlotOrder", GAME_MEMBER(receiveSlotOrder)},
};
extern "C" const x32::Fn k3a_006BC890 = GAME_MEMBER(endOfDeck); extern "C" void k3_006BC890(x32::Cpu& c) { k3a_006BC890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BCD20 = GAME_REGISTERS(baseOf); extern "C" void k3_006BCD20(x32::Cpu& c) { k3a_006BCD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BCF40 = GAME_MEMBER(registerPartyStock); extern "C" void k3_006BCF40(x32::Cpu& c) { k3a_006BCF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BD360 = GAME_MEMBER(emptySlots); extern "C" void k3_006BD360(x32::Cpu& c) { k3a_006BD360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BEF30 = GAME_MEMBER(readTraffic); extern "C" void k3_006BEF30(x32::Cpu& c) { k3a_006BEF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BF310 = GAME_MEMBER(allOf); extern "C" void k3_006BF310(x32::Cpu& c) { k3a_006BF310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BF650 = GAME_MEMBER(setOrders); extern "C" void k3_006BF650(x32::Cpu& c) { k3a_006BF650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C4F70 = GAME_MEMBER(setTarget); extern "C" void k3_006C4F70(x32::Cpu& c) { k3a_006C4F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C8840 = GAME_MEMBER(removeAllStock); extern "C" void k3_006C8840(x32::Cpu& c) { k3a_006C8840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CA730 = GAME_MEMBER(refuse); extern "C" void k3_006CA730(x32::Cpu& c) { k3a_006CA730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CA8E0 = GAME_MEMBER(startOrQueue); extern "C" void k3_006CA8E0(x32::Cpu& c) { k3a_006CA8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CD160 = GAME_MEMBER(receiveSlotOrder); extern "C" void k3_006CD160(x32::Cpu& c) { k3a_006CD160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BA690 = GAME_MEMBER(setDeck); extern "C" void k3_006BA690(x32::Cpu& c) { k3a_006BA690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BDC30 = GAME_MEMBER(freeSlots); extern "C" void k3_006BDC30(x32::Cpu& c) { k3a_006BDC30(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
