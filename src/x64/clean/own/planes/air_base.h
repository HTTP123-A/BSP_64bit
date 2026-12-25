// air_base.h - the part of a carrier or an airfield that keeps its planes: the stock, the slots a player sees in the hangar menu, who waits to start and who waits to land.
#pragma once
#include "../shared/owners.h"
#include "planes_types.h"
#include "../shared/containers.h"
#include "../exe/addresses.h"

namespace game::planes {
// more than one thread of the game looks at a base; the game guards the lists with the locks of Windows
class Guard {
    void* lock;
public:
    explicit Guard(void* l) : lock(l) {
        if (!lock) return;
        call(global<u32>(::game::exe::var::imports::enterCriticalSection), 0, {lock});
        ++at<s32>(lock, 0x18);
    }
    ~Guard() {
        if (!lock) return;
        --at<s32>(lock, 0x18);
        call(global<u32>(::game::exe::var::imports::leaveCriticalSection), 0, {lock});
    }
    Guard(const Guard&) = delete;
};

enum SlotState : s32 { kSlotFree = 1, kSlotQueued = 2, kSlotAway = 3, kSlotLost = 4, kSlotFilled = 5, kSlotReturned = 6 };                                         // ? 4 and 6
struct Slot {                                                                // one squadron of the hangar menu
    u32 unknown00;
    Ref<PlaneClass> cls;
    s32 planes, wantedPlanes, ordnance;
    u8 squadronWatch[0x14];                                                  // the object that hears when the squadron ends
    Ref<Squadron> squadron;
    s32 state;
    float seconds;                                                           // in this state
    u8 startsLate, unknown35[3];                                             // the next state begins with 5 seconds
    u8 targetWatch[0x14];
    Ref<Unit> target;
    u32 unknown50;
    Ref<struct AirBase> base;

    void enter(SlotState next) {
        state = next;
        seconds = startsLate ? 5.0f : 0.0f;
        startsLate = 0;
    }
    bool isFree() const { return state == kSlotFree || state == kSlotFilled; }
    s32 planesOut() const { return squadron ? squadron->planes.count : planes; }
};
AT(Slot, squadron, 0x28); AT(Slot, state, 0x2C); AT(Slot, target, 0x4C); AT(Slot, base, 0x54);
static_assert(sizeof(Slot) == 0x58);

struct StockItem { Ref<PlaneClass> cls; s32 planes, ordnance; };
struct QueuedSquadron { Ref<Squadron> squadron; u32 unknown04; s32 place; float seconds, wait; };                // waits for its turn to land; looked at again when seconds is over
struct Landing { Ref<Plane> plane; float first, second; u8 isHeld, isRight, unknown0E[2]; s32 mode; };           // ? first, second
enum LandingMode : s32 { kFarAway = 1, kStandby = 2, kOnCircle = 3, kOnFinal = 4 };                              // ? names
struct Holder;
struct AirBase {
    union {
        FIELD(0x004, Ref<void>, queueLock);
        FIELD(0x008, Ref<void>, landingLock);
        FIELD(0x00C, Ref<void>, slotLock);
        FIELD(0x010, List<s32>, startQueue);                                 // numbers of slots
        FIELD(0x01C, u8, isClosed);                                          // ? both
        FIELD(0x01D, u8, isBlocked);
        FIELD(0x020, u32, takes);                                            // 1 = planes of a carrier, 2 = all others
        FIELD(0x024, u8, startingWatch);
        FIELD(0x038, Ref<Squadron>, starting);                               // the squadron that leaves the hangar now
        FIELD(0x03C, Ref<u8>, deck);
        FIELD(0x040, List<StockItem>, stock);
        FIELD(0x04C, Ref<Slot>, slots);
        FIELD(0x050, s32, slotCount);
        FIELD(0x058, s32, mostPlanes);
        FIELD(0x05C, u8, returnedWatch);
        FIELD(0x070, List<Ref<Squadron>>, returned);                         // to be put into slots
        FIELD(0x07C, Ref<Unit>, owner);
        FIELD(0x080, Ref<Holder>, holder);
        FIELD(0x084, u8, landingWatch);
        FIELD(0x098, Array<QueuedSquadron>, landingQueue);
        FIELD(0x0A4, Vector<Landing>, landings);
        FIELD(0x0B4, List<Ref<Squadron>>, refused);
        FIELD(0x0C0, u8, readyWatch);
        FIELD(0x0D4, List<Ref<Squadron>>, ready);
        FIELD(0x0E0, u8, orderA);                                            // ? of the Lua function SetAirbaseOrders
        FIELD(0x0E1, u8, orderB);
        FIELD(0x0E4, s32, orderNumber);
    };
    Slot* slot(s32 i) const { return slots.get() + i; }
    Slot* begin() const { return slots.get(); }
    Slot* end() const { return slots.get() + slotCount; }
    bool isOpen() const { return !isClosed && !isBlocked && owner && !owner->dead; }
};
// an object that hears of the end of what it watches; behind it stands the pointer it guards
inline void watchInstead(Ref<Squadron>& place, Squadron* next, void* watcher) {
    if (place.get() == next) return;
    if (place) unwatch(place.get(), watcher);
    setRef(place, next);
    if (next) watch(next, watcher);
}

struct Holder {                                                              // where planes come down: the runway and the circle they fly while they wait
    u32 table;
    Ref<AirBase> base;
    Matrix pose, toLocal;
    float heading, turnRate, headingAtStart, unknown94;                      // ?
    Vec3 offset;                                                             // of the runway from the middle of the ship
    Vec3 touchdown;                                                          // inside pose
    float width, length;
    Ref<Holder> previous, next;                                              // all of the world
};
AT(Holder, toLocal, 0x48); AT(Holder, heading, 0x88); AT(Holder, touchdown, 0xA4); AT(Holder, width, 0xB0); AT(Holder, next, 0xBC);
struct HolderList { Ref<Holder> first, last; s32 count; };
inline Vec3 touchdownInWorld(const Holder* h) { return h->pose.pose().toWorld(h->touchdown); }
inline Vec3 placeOf(const Unit* u) { return worldPose(u).place.v; }
inline float flatLength(Vec3 v) { const float square = v.x * v.x + v.z * v.z; return square > 1e-10f ? std::sqrt(square) : 0.0f; }
inline float headingOf(Vec3 v) { const float angle = std::atan2(v.x, v.z); return angle < 0.0f ? angle + 6.2831855f : angle; }        // 0 .. 2 pi
inline HolderList& landingHolders() { return global<HolderList>(::game::exe::var::planes::holders); }
inline bool baseReady(const AirBase* base) { return call<bool>(::game::exe::fn::planes::isReady, base); }
inline float approachRadius(const AirBase* base, const Plane* plane) { return callFloat(::game::exe::fn::planes::circleRadius, base, {plane}); }
inline s32 availableSpace(const AirBase* base) { return base->mostPlanes - call<s32>(::game::exe::fn::planes::committed, base); }
inline float tuningNumber(u32 offset) { return at<float>(flightSettings(), offset); }
inline void setLuaNumber(const Unit* u, std::string_view name, u32 number) {        // a field of the table the mission scripts know this unit by
    const OwnedString text(name);
    u32 room[8];
    call(::game::exe::fn::scriptArgs::setField, call<void*>(::game::exe::fn::scriptArgs::thisTableOf, u, {room}), {&text, number});
    call(::game::exe::fn::lua::end, room);
}

// ---- slots and stock, for all files of the base
inline void publishSlot(AirBase* base, s32 number) {
    callRegisters(::game::exe::fn::entity::runsOut, base->owner.get(), 4, {0});
    u32 room[16];                                                            // the game fills it
    call(::game::exe::fn::unit::sendToOthers, base->owner.get(), {call<void*>(::game::exe::fn::planes::slotMessage, room, {base, number}), 0});
}
inline void warnOfStock(AirBase* base, const PlaneClass* cls) {                     // "only a few fighters left"
    const s32 left = call<s32>(::game::exe::fn::planes::stockOfKind, base, {cls->number});
    call(::game::exe::fn::planes::warnOfStock, owners::missionEvents<Ref<void>>().get(), {base->owner.get(), cls->number, left});
}
struct Stock { s32 left, all; };                                             // left: what no filled slot has taken yet
inline void setClass(Slot* s, PlaneClass* cls, s32 planes) {
    if (s->cls.get() != cls) {
        setRef(s->cls, cls);
        s->ordnance = cls ? at<s32>(cls, 0x134) : 0;                         // ? what planes of this class usually carry
    }
    s->planes = std::min(planes, kMostInFormation);                          // memreview: LaunchSquadron, SetAirBaseSlot or a hangar with SquadLimit 6
}
}  // namespace game::planes
