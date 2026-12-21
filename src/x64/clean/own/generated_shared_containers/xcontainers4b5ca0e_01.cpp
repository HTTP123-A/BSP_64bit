// xcontainers4b5ca0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers4b5ca0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4b5ca0e {
namespace {
// 4B8B00
s32 LocalisedEntryRange_Allocate(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 96u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 96)));
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_4B8B00), "auto_shared_containers", "LocalisedEntryRange_Allocate", GAME_MEMBER(LocalisedEntryRange_Allocate)},
};
extern "C" const x32::Fn k3a_004B8B00 = GAME_MEMBER(LocalisedEntryRange_Allocate); extern "C" void k3_004B8B00(x32::Cpu& c) { k3a_004B8B00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
