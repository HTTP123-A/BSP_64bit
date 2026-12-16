// xeffectsafec20_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsafec20_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsafec20 {
namespace {
// AFEC20
void TMPL_PointerArray_Resize(Object_1* self, s32 arg1) {
    if (arg1 > self->field_8) exe::TMPL_PointerArray_Reserve(self, arg1);
    s32 i = self->field_4;
    if (arg1 - i >= 4) {
        const s32 value = arg1 - 3;
        do {
            const s32 value2 = i * 4;
            float* p = pointer<float>(self->field_0 + value2);
            if (p) *p = 0.0f;
            float* p2 = pointer<float>(value2 + self->field_0 + 4);
            if (p2) *p2 = 0.0f;
            const s32 value3 = value2 + 12;
            float* p3 = pointer<float>(value3 + self->field_0 - 4);
            if (p3) *p3 = 0.0f;
            float* p4 = pointer<float>(self->field_0 + value3);
            if (p4) *p4 = 0.0f;
            i += 4;
        } while (i < value);
    }
    for (; i < arg1; ++i) {
        float* p5 = pointer<float>(self->field_0 + i * 4);
        if (p5) *p5 = 0.0f;
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// B00740
void ParticleTypeBase_NoOpWord(u32) {

}

// B00C20
void ParticleTypeRecords_Reserve(ParticleTypeRecords* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 28);
    const s32 value = new_;
    const s32 value2 = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (value + i * 28 != 0) std::memcpy(pointer<void>(value + i * 28), pointer<void>(self->field_0 + i * 28), 28u);
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TMPL_PointerArray_Resize_00afec20), "lanec_effects", "TMPL_PointerArray_Resize", GAME_MEMBER(TMPL_PointerArray_Resize)},
    {EXE_ROW(fn::effects::ParticleTypeBase_NoOpWord), "lanec_effects", "ParticleTypeBase_NoOpWord", GAME_STDCALL(ParticleTypeBase_NoOpWord)},
    {EXE_ROW(fn::effects::BSP_ParticleTypeRecords_Reserve), "lanec_effects", "ParticleTypeRecords_Reserve", GAME_MEMBER(ParticleTypeRecords_Reserve)},
};
extern "C" const x32::Fn k3a_00AFEC20 = GAME_MEMBER(TMPL_PointerArray_Resize); extern "C" void k3_00AFEC20(x32::Cpu& c) { k3a_00AFEC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B00C20 = GAME_MEMBER(ParticleTypeRecords_Reserve); extern "C" void k3_00B00C20(x32::Cpu& c) { k3a_00B00C20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
