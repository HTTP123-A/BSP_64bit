// formation_members_on_station.cpp - a ship formation asks whether every member stands near its station: the station lies
// on the leader's wake at the member's distance behind, moved sideways by the member's offset.
#include "ai_calls.h"
#include "units.h"

namespace ai_formation_members_on_station {
namespace {
using namespace ::game;
using namespace ::game::ai;

struct Slot {                       // one member of the formation, 0x34 bytes
    Ref<Unit> unit;
    u8 unknown04[0xC];
    float side[4];                  // sideways offset, one per formation shape
    float behind[4];                // distance along the wake, one per formation shape
    u8 unknown30[4];
};
static_assert(sizeof(Slot) == 0x34 && offsetof(Slot, side) == 0x10 && offsetof(Slot, behind) == 0x20);
struct FormationSlots {
    u8 unknown00[0x14];
    Ref<Unit> leader;
    Slot slots[24];
    s32 count;
    u8 unknown4FC[4];
    s32 shape;                      // which of the four offsets is in use
};
static_assert(offsetof(FormationSlots, leader) == 0x14 && offsetof(FormationSlots, slots) == 0x18);
static_assert(offsetof(FormationSlots, count) == 0x4F8 && offsetof(FormationSlots, shape) == 0x500);

// 70EB00
// true when the leader is a ship and no member is farther than range from its station. The answer is al; the rest of eax
// stays as the last call left it (as in the exe)
u32 membersOnStation(FormationSlots* self, float range) {
    Cpu& c = cpu();
    u32 eax = c.eax;
    const auto answer = [&](bool ok) { return (eax & ~0xFFu) | (ok ? 1u : 0u); };
    const float rangeSquared = range * range;
    Unit* const leader = self->leader.get();
    *x32::gp<u32>(c.esp + 4) = self->leader.address;                         // the exe keeps the leader in its argument slot
    if (!leader) return answer(false);
    eax = callVirtual<u32>(leader, 23, {kShip});                             // isKind
    if ((eax & 0xFF) == 0) return answer(false);
    for (s32 i = 0; i < self->count; ++i) {
        const Slot& slot = self->slots[i];
        Unit* const member = slot.unit.get();
        if (!member || member == leader) continue;
        Vec3 station, heading;
        float unused;
        eax = call(::game::exe::fn::ocean::BSP_Unit_WakePointAtDistance, leader, {slot.behind[self->shape], &station, &heading, &unused});
        Vec3 across{heading.z, 0.0f, -0.0f - heading.x};                     // the wake's direction turned a quarter round, flat
        eax = call(::game::exe::fn::math::normalize, &across);
        const float side = slot.side[self->shape];
        station.x += side * across.x;
        station.y += side * across.y;
        station.z += side * across.z;
        if (member->poseIsFresh == 0) eax = call(::game::exe::fn::entity::refreshWorld, member);
        const Vec3& at = member->place;
        const float dx = station.x - at.x, dy = station.y - at.y, dz = station.z - at.z;
        const float distanceSquared = static_cast<float>(double(dy) * dy + double(dx) * dx + double(dz) * dz);
        if (distanceSquared > rangeSquared) return answer(false);
    }
    return answer(true);
}

x32::Rep rows[] = {
    {0x70EB00, "ai_formation_members_on_station", "membersOnStation", GAME_MEMBER(membersOnStation)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_formation_members_on_station
