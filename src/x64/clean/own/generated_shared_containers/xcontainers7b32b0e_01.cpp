// xcontainers7b32b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers7b32b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout7b32b0e {
namespace {
// 7B8550
void IndexBlock_DecrementAll(IndexBlock* self) {
    --self->field_18;
    --self->field_1C;
    --self->field_20;
    --self->field_24;
    --self->field_70;
    --self->field_28;
    --self->field_3C;
    --self->field_40;
    --self->field_44;
    --self->field_54;
    --self->field_58;
    --self->field_5C;
    --self->field_6C;
    --self->field_74;
    const s32 value_24 = self->field_24;
    const s32 value_70 = self->field_70;
    const s32 value_1C = self->field_1C;
    const s32 value_20 = self->field_20;
    if (self->field_18 < -2) self->field_18 = 20;
    if (value_1C < -2) self->field_18 = 20;
    if (value_20 < -2) self->field_18 = 20;
    if (value_24 < -2) self->field_18 = 20;
    if (self->field_28 < -2) self->field_18 = 20;
    if (self->field_3C < -2) self->field_3C = 16;
    if (self->field_40 < -2) self->field_40 = 16;
    if (self->field_44 < -2) self->field_44 = 16;
    if (self->field_6C < -2) self->field_6C = 12;
    if (value_70 < -2) self->field_70 = 12;
    if (self->field_74 < -2) self->field_74 = 12;
    if (self->field_54 < -2) self->field_54 = 16;
    if (self->field_58 < -2) self->field_58 = 16;
    if (self->field_5C < -2) self->field_5C = 16;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_IndexBlock_DecrementAll_007b8550), "auto_shared_containers", "IndexBlock_DecrementAll", GAME_MEMBER(IndexBlock_DecrementAll)},
};
extern "C" const x32::Fn k3a_007B8550 = GAME_MEMBER(IndexBlock_DecrementAll); extern "C" void k3_007B8550(x32::Cpu& c) { k3a_007B8550(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
