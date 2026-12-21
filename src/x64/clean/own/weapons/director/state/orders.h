// orders.h - the orders of a unit: the queue, the direct order that goes before it, and their paths. Native state, found by the shell of the director.
#pragma once
#include "own/shared/exe_frame.h"
#include "own/shared/limits.h"
#include <algorithm>
#include <array>

namespace weapons {
using namespace ::game;
struct OrderObject;
struct Entity;
struct UserPath;

// What an order is about: an entity, a place, or nothing. The exe's layout: messages and the calls of the game carry it, too.
struct OrderTarget {
    u8 isEntity, isPlace;
    u16 id;
    mutable Ref<Entity> entity;                                           // looked up by id when it is first asked for
    Vec3 place;
    float unknown14;

    Entity* resolve() const {
        if (!isEntity) return nullptr;
        if (!entity) {
            namespace data = ::game::exe::var::data;
            namespace planes = ::game::exe::var::planes;
            const bool isLow = id < global<s32>(data::endOfFirstUnits);
            constexpr u32 entryBytes = 16, entityAt = 12;
            const u32 entry = id - global<u32>(isLow ? planes::lowNumbers : planes::highNumbers);
            entity = global<Ref<Entity>>(global<u32>(isLow ? data::firstUnitTable : data::secondUnitTable) + entryBytes * entry + entityAt);
        }
        return entity.get();
    }
    Ref<Entity> found() const { return resolve() ? entity : Ref<Entity>{0}; }   // the same as the game writes it down
    Vec3 position() const;                                                // where it is now; "nowhere" for nothing
    static OrderTarget none() { return {0, 0, 0, {0}, global<Vec3>(::game::exe::var::nowhere), 0.0f}; }
    static OrderTarget at(const Vec3& place) { return {0, 1, 0, {0}, place, 0.0f}; }
    static OrderTarget of(Entity* e);
};
static_assert(sizeof(OrderTarget) == 0x18);
struct OrderSlot { Ref<OrderObject> order; OrderTarget target; };
static_assert(sizeof(OrderSlot) == 0x1C);

// A target for a call of the game that takes it by address and may change it: a copy on the game's stack, taken back at the end.
class LentTarget {
    OrderTarget& home;
    const ExeFrame frame{sizeof(OrderTarget)};
    const u32 at = cpu().esp;
    OrderTarget& lent = frameWord<OrderTarget>(at, 0);
public:
    explicit LentTarget(OrderTarget& target) : home(target) { lent = target; }
    ~LentTarget() { home = lent; }
    LentTarget(const LentTarget&) = delete;
    LentTarget& operator=(const LentTarget&) = delete;
    OrderTarget* get() const { return &lent; }
    u32 address() const { return at; }                                    // for a call that is handed numbers
};
inline Vec3 OrderTarget::position() const {
    const ExeFrame frame(sizeof(OrderTarget) + sizeof(Vec3));
    auto& lent = frameWord<OrderTarget>(cpu().esp, 0);
    auto& answer = frameWord<Vec3>(cpu().esp, sizeof(OrderTarget));
    lent = *this;
    call(::game::exe::fn::orderTarget::position, &lent, {&answer});
    return answer;
}
}  // namespace weapons

namespace weapons::director {
struct Orders {
    static constexpr int kSlots = ::game::limits::kOrdersInQueue;

    std::array<OrderSlot, kSlots + 1> slots;                              // the sentinel keeps the removed head
    OrderSlot override;                                                   // the direct order
    std::array<Ref<UserPath>, kSlots> paths;                              // one for each slot, for an order "move on path"

    Orders() : override{{0}, OrderTarget::none()}, paths{} { slots.fill(override); }
    int filled() const { int n = 0; while (n < kSlots && slots[n].order) ++n; return n; }
    const OrderObject* current() const { return slots[0].order.get(); }
    UserPath* lastPath() const { const int n = filled(); return n > 0 ? paths[n - 1].get() : nullptr; }
    UserPath* pathOf(u32 slot) const { return slot < static_cast<u32>(kSlots) ? paths[slot].get() : nullptr; }
};

Orders& ordersOf(u32 director);
Orders& ordersOf(const void* director);
void beginOrders(const void* director);
const OrderTarget& activeTarget(u32 director);                            // of the order the unit follows now
const OrderTarget& activeTarget(const void* director);
const OrderTarget& newestAttackTarget(const void* director);              // what a new attack order would replace
}  // namespace weapons::director
