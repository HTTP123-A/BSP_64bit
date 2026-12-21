// xcontainers772af0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers772af0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout772af0e {
namespace {
// 774150
Object_21* Pod10Vector_CopyConstruct(Object_21* self, Object_22* object) {
    const u32 value_4 = object->field_4;
    Bad_alloc_std* bad_alloc_std{};
    if (value_4 == 0u) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>((object->field_8 - s32(value_4)) / 10);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x19999999)) exe::function_42A000();
    const s32 result = exe::function_429390(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 10;
    const s32 value_8 = object->field_8;
    const u32 value_42 = object->field_4;
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_76EB40(value_42, value_8, self->field_4, self, value, value);
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_774150), "auto_shared_containers", "Pod10Vector_CopyConstruct", GAME_MEMBER(Pod10Vector_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00774150 = GAME_MEMBER(Pod10Vector_CopyConstruct); extern "C" void k3_00774150(x32::Cpu& c) { k3a_00774150(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
