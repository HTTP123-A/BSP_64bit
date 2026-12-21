// xcontainers428df0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers428df0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout428df0e {
namespace {
// 429390
s32 Pod10Range_Allocate(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 10u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 10)));
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_429390), "auto_shared_containers", "Pod10Range_Allocate", GAME_MEMBER(Pod10Range_Allocate)},
};
extern "C" const x32::Fn k3a_00429390 = GAME_MEMBER(Pod10Range_Allocate); extern "C" void k3_00429390(x32::Cpu& c) { k3a_00429390(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
