// xcontainers688c70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers688c70e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout688c70e {
namespace {
// 695C50
void DwordVector_Reserve(Object_20* self, Bad_alloc_std* bad_alloc_std) {
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_695940();
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (value >= addressOf(bad_alloc_std)) return;
    const s32 result = exe::function_693830(bad_alloc_std);
    const s32 value_8 = self->field_8;
    const s32 value_42 = self->field_4;
    const s32 value2 = value_8 - value_42 >> 2;
    if (value2 != 0) {
        const s32 value3 = value2 * 4;
        exe::memmove_s(result, value3, value_42, value3);
    }
    const s32 value_43 = self->field_4;
    const s32 value4 = value_43 != 0 ? self->field_8 - value_43 >> 2 : 0;
    if (value_43 != 0) exe::free(value_43);
    self->field_4 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    self->field_8 = result + value4 * 4;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_695C50), "auto_shared_containers", "DwordVector_Reserve", GAME_MEMBER(DwordVector_Reserve)},
};
extern "C" const x32::Fn k3a_00695C50 = GAME_MEMBER(DwordVector_Reserve); extern "C" void k3_00695C50(x32::Cpu& c) { k3a_00695C50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
