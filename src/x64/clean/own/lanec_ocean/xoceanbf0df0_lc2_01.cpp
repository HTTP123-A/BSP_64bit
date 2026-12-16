// xoceanbf0df0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanbf0df0_lc2_calls.h"

namespace game::xoceanbf0df0_lc2 {
namespace {
// BF0DF0
// to polish: 4 places without a name
float RandomState_NormalFloat(RandomState* self, float mean, float sigma) {
    if (self->guardEnabled != 0 && self->guardAllowed == 0) g_0 = 3;
    for (;;) {
        if (self->guardEnabled != 0 && self->guardAllowed == 0) {
            g_0 = 3;
            g_0 = 3;
        }
        if (self->index >= 624u) exe::RandomState_Refill(self);
        const u32 index = self->index;
        const u32 value = at<s32>(self, s32(index) * 4 + 4);
        const u32 value2 = value ^ (value >> 11);
        const u32 value3 = value2 ^ (value2 & 0xFF3A58ADu) * 128;
        const u32 value4 = value3 ^ (value3 & 0xFFFFDF8Cu) * 32768;
        const s32 value5 = (value4 >> 18) ^ value4;
        const u32 value6 = index + 1;
        float x = float(value5);
        self->index = value6;
        if (value5 < 0) x += 4.2949673e+09f;
        const float x2 = x * 2.3283064e-10f * 2.0f - 1.0f;
        if (self->guardEnabled != 0 && self->guardAllowed == 0) {
            g_0 = 3;
            g_0 = 3;
        }
        if (value6 >= 624u) exe::RandomState_Refill(self);
        const u32 index2 = self->index;
        const u32 value7 = at<s32>(self, s32(index2) * 4 + 4);
        self->index = index2 + 1;
        const u32 value8 = value7 ^ (value7 >> 11);
        const u32 value9 = value8 ^ (value8 & 0xFF3A58ADu) * 128;
        const u32 value10 = value9 ^ (value9 & 0xFFFFDF8Cu) * 32768;
        const s32 value11 = (value10 >> 18) ^ value10;
        float x3 = float(value11);
        if (value11 < 0) x3 += 4.2949673e+09f;
        const float x4 = x3 * 2.3283064e-10f * 2.0f - 1.0f;
        const float x5 = x4 * x4 + x2 * x2;
        if (!(x5 >= 1.0f)) {
            const float x6 = std::sqrt(std::log(x5) * -2.0f / x5) * x2 * sigma + mean;
            return x6;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_RandomState_NormalFloat_00bf0df0), "lanec_ocean", "RandomState_NormalFloat", GAME_MEMBER(RandomState_NormalFloat)},
};
const bool installed = install(rows);
}  // namespace
}
