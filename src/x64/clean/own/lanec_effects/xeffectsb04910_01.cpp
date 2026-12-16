// xeffectsb04910_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb04910_calls.h"

namespace game::xeffectsb04910 {
namespace {
// B04910
void NativeParticleEmitterRow_Destroy() {

}

// B04AB0
// to polish: 2 places without a name
Object_1* NativeParticleEmitterRow_VectorDeletingDtor(Object_1* self, s32 arg1) {
    const u32 value = u8(arg1);
    if (!(value & 2)) {
        if (value & 1) exe::free(self);
        return self;
    }
    auto* object = advance(self, -4);
    exe::destroyArray(self, 8, at<s32>(self, -4), kFunction_NativeParticleEmitterRow_Destroy);
    if (value & 1) exe::free_BF6989(object);
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_NativeParticleEmitterRow_Destroy), "lanec_effects", "NativeParticleEmitterRow_Destroy", GAME_STDCALL(NativeParticleEmitterRow_Destroy)},
    {EXE_ROW(fn::effects::NativeParticleEmitterRow_VectorDeletingDtor), "lanec_effects", "NativeParticleEmitterRow_VectorDeletingDtor", GAME_MEMBER(NativeParticleEmitterRow_VectorDeletingDtor)},
};
const bool installed = install(rows);
}  // namespace
}
