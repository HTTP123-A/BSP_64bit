// xsceneaedd00_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaedd00_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneaedd00 {
namespace {
// AEDD00
TerrainBlock* function_AEDD00(TerrainBlock* self, u32 arg1) {
    self->field_0 = kTable_TerrainBlock;
    const s32 value_20 = self->field_20;
    if (value_20 != 0) {
        exe::free(value_20);
        self->field_20 = 0;
    }
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_0 = kTable_TerrainBlock_;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// AF7FB0
float ParticleEmitter_RandomSign(ParticleEmitter* self) {
    if (self->field_29 != 0 && !(exe::RandomThreads_DrawUnsignedFraction(0) >= 0.5f)) return -1.0f;
    return 1.0f;
}

// AF80E0
void NativeParticleObject_SetShaderNoop(u32) {

}

// AF8A30
void ParticleObject_PrepareNoop() {

}

// AFCDA0
void NativeParticleArrayByte_Destroy() {

}

// AFEB60
void TMPL_PointerArray_Reserve(Object_3* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 4);
    auto* p = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (p) p[i] = self->field_0.get()[i];
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_AEDD00), "lanec_scene", "function_AEDD00", GAME_MEMBER(function_AEDD00)},
    {EXE_ROW(fn::scene::ParticleEmitter_RandomSign), "lanec_scene", "ParticleEmitter_RandomSign", GAME_MEMBER(ParticleEmitter_RandomSign)},
    {EXE_ROW(fn::scene::NativeParticleObject_SetShaderNoop), "lanec_scene", "NativeParticleObject_SetShaderNoop", GAME_STDCALL(NativeParticleObject_SetShaderNoop)},
    {EXE_ROW(fn::scene::ParticleObject_PrepareNoop), "lanec_scene", "ParticleObject_PrepareNoop", GAME_STDCALL(ParticleObject_PrepareNoop)},
    {EXE_ROW(fn::scene::NativeParticleArrayByte_Destroy), "lanec_scene", "NativeParticleArrayByte_Destroy", GAME_STDCALL(NativeParticleArrayByte_Destroy)},
    {EXE_ROW(fn::other::TMPL_PointerArray_Reserve_00afeb60), "lanec_scene", "TMPL_PointerArray_Reserve", GAME_MEMBER(TMPL_PointerArray_Reserve)},
};
extern "C" const x32::Fn k3a_00AFEB60 = GAME_MEMBER(TMPL_PointerArray_Reserve); extern "C" void k3_00AFEB60(x32::Cpu& c) { k3a_00AFEB60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
