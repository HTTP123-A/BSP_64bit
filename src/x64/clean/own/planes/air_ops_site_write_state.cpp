// by hand: fix_rest, 15.12.2026; the judge: proven
#include "air_ops_site_write_state_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes_air_ops_site_write_state {
namespace {
// 6CF2A0
constexpr s32 kSlotBegin = 1, kSlotEnd = 2, kSlotValue = 3;

// the copy must not move, other observers point at it; who gets it also ends it
void writeReadyPlane(AirOpsSite* self, SaveWriter* writer) {
    OnGameStack<FollowObserverMember, sizeof(FollowObserverMember)> copy;
    exe::FollowObserverMember_CopyConstruct(copy.get(), &self->field_4);
    copy.get()->table = game::exe::vtable::Watcher;
    exe::SaveWriter_WriteObserverRef_placed(writer, 0, game::exe::var::text::readyPlane, copy.get());
}

// 6CF2A0
void AirOpsSite_WriteState(AirOpsSite* self, SaveWriter* writer) {
    writeReadyPlane(self, writer);
    callVirtual(writer, kSlotValue, {0, game::exe::var::text::lastLandingTime, 2, self->field_40});
    callVirtual(writer, kSlotBegin, {0, game::exe::var::text::planes});
    const u32* planes = pointer<u32>(self->field_34.address);
    for (s32 i = 0; planes + i != pointer<u32>(self->field_34.address) + self->field_38; ++i) callVirtual(writer, kSlotValue, {1, i, 4, planes[i]});
    callVirtual(writer, kSlotEnd);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_AirOpsSite_WriteState), "planes_air_ops_site_write_state", "AirOpsSite_WriteState", GAME_MEMBER(AirOpsSite_WriteState)},
};
extern "C" const x32::Fn k3a_006CF2A0 = GAME_MEMBER(AirOpsSite_WriteState); extern "C" void k3_006CF2A0(x32::Cpu& c) { k3a_006CF2A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
