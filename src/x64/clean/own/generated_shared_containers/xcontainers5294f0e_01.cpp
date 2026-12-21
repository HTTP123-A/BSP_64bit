// xcontainers5294f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers5294f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout5294f0e {
namespace {
// 529980
void WordArray_Resize(WordArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::WordArray_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* p = self->field_0.get() + i;
        if (p) *p = 0;
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// 561250
s32 LeaderboardRowRange_Allocate(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 64u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 64)));
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_WordArray_Resize), "auto_shared_containers", "WordArray_Resize", GAME_MEMBER(WordArray_Resize)},
    {EXE_ROW(fn::network::fn_561250), "auto_shared_containers", "LeaderboardRowRange_Allocate", GAME_MEMBER(LeaderboardRowRange_Allocate)},
};
extern "C" const x32::Fn k3a_00529980 = GAME_MEMBER(WordArray_Resize); extern "C" void k3_00529980(x32::Cpu& c) { k3a_00529980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00561250 = GAME_MEMBER(LeaderboardRowRange_Allocate); extern "C" void k3_00561250(x32::Cpu& c) { k3a_00561250(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
