// xoceanbf0d20_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanbf0d20_lc2_calls.h"

namespace game::xoceanbf0d20_lc2 {
namespace {
// BF0D20
// to polish: 10 places without a name
void RandomState_Refill(RandomState* self) {
    Object_2 local{};
    local.items_0[0] = 0u;
    local.items_0[1] = 0x9908B0DFu;
    self->index = 0u;
    u32 index{};
    do {
        const u32 index2 = self->index;
        const u32 value = at<s32>(self, s32(index2) * 4 + 8) ^ at<s32>(self, s32(index2) * 4 + 4);
        const u32 value2 = (value & 0x7FFFFFFFu) ^ at<s32>(self, s32(index2) * 4 + 4);
        const u32 value3 = at<s32>(self, s32(index2) * 4 + 1592) ^ local.items_0[s32(value2 & 1)];
        at<s32>(self, s32(index2) * 4 + 4) = value3 ^ (value2 >> 1);
        ++self->index;
        index = self->index;
    } while (index < 227u);
    while (index < 623u) {
        const u32 value4 = at<s32>(self, s32(index) * 4 + 8) ^ at<s32>(self, s32(index) * 4 + 4);
        const u32 value5 = (value4 & 0x7FFFFFFFu) ^ at<s32>(self, s32(index) * 4 + 4);
        const u32 value6 = at<s32>(self, s32(index) * 4 + -904) ^ local.items_0[s32(value5 & 1)];
        at<s32>(self, s32(index) * 4 + 4) = value6 ^ (value5 >> 1);
        ++self->index;
        index = self->index;
    }
    const u32 value7 = ((self->words[0] ^ self->field_9C0) & 0x7FFFFFFFu) ^ self->field_9C0;
    self->index = 0u;
    const u32 value8 = (local.items_0[s32(value7 & 1)] ^ self->field_634) ^ (value7 >> 1);
    self->field_9C0 = value8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_RandomState_Refill), "lanec_ocean", "RandomState_Refill", GAME_MEMBER(RandomState_Refill)},
};
const bool installed = install(rows);
}  // namespace
}
