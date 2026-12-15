// xrenderb34080_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb34080_calls.h"

namespace game::xrenderb34080 {
namespace {
// B34080
s32 NativeTaggedB3_ZeroPop08(u32, u32) {
    return 0;
}

// B346E0
void ShaderInterpolatorWordArray_Reserve(ShaderInterpolatorWordArray* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 2);
    auto* p = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (p) p[i] = self->field_0.get()[i];
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B34C70
ShaderBinaryCacheRecord* ShaderBinaryCacheRecord_InitializePrefix(ShaderBinaryCacheRecord* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    return self;
}

// B3C4F0
void NativeTaggedB3_noop_B3C4F0() {

}

// B3C500
void NativeTaggedB3_noop_B3C500() {

}

// B3C510
void NativeTaggedB3_noop_B3C510() {

}

x32::Rep rows[] = {
    {0xB34080, "lanec_render", "NativeTaggedB3_ZeroPop08", GAME_STDCALL(NativeTaggedB3_ZeroPop08)},
    {0xB346E0, "lanec_render", "ShaderInterpolatorWordArray_Reserve", GAME_MEMBER(ShaderInterpolatorWordArray_Reserve)},
    {0xB34C70, "lanec_render", "ShaderBinaryCacheRecord_InitializePrefix", GAME_MEMBER(ShaderBinaryCacheRecord_InitializePrefix)},
    {0xB3C4F0, "lanec_render", "NativeTaggedB3_noop_B3C4F0", GAME_STDCALL(NativeTaggedB3_noop_B3C4F0)},
    {0xB3C500, "lanec_render", "NativeTaggedB3_noop_B3C500", GAME_STDCALL(NativeTaggedB3_noop_B3C500)},
    {0xB3C510, "lanec_render", "NativeTaggedB3_noop_B3C510", GAME_STDCALL(NativeTaggedB3_noop_B3C510)},
};
const bool installed = install(rows);
}  // namespace
}
