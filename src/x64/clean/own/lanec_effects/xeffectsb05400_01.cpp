// xeffectsb05400_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb05400_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsb05400 {
namespace {
// B05400
void NativeParticleEmitterContainer_UnusedSlot00(u32) {

}

// B057C0
void* Particle_RandomIntInclusive(Particle* self, s32 extra) {
    return as<void>(&self->items_0[s32(exe::RandomThreads_NextU32(0) % u32(extra - s32(addressOf(self)) + 1))]);
}

// B0A040
void NativeParticleTracer_SetShaderNoop(u32) {

}

// B0A0F0
void ParticleTracer_PrepareNoop() {

}

// B0A100
void ParticleTracer_ClampNoop() {

}

// B0D540
void function_B0D540() {

}

// B100B0
Object_10* function_B100B0(Object_9* self, Object_10* object) {
    const s32 value_8 = self->field_8;
    object->field_0.address = 0;
    object->field_0.address = addressOf(self);
    object->field_4 = value_8;
    return object;
}

// B135C0
void STL_xlen_throw() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// B13720
void MaterialRecords_AssignBackwardHead(s32 arg1, s32 arg2, s32 arg3) {
    exe::MaterialRecords_AssignBackward(arg1, arg2, arg3);
}

// B13AD0
void MaterialRecords_FillAssign(RendererRecord* rendererRecord, RendererRecord* rendererRecord2, s32 arg3) {
    for (; rendererRecord != rendererRecord2; rendererRecord += 75) exe::RendererRecord_Assign(rendererRecord, arg3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::NativeParticleEmitterContainer_UnusedSlot00), "lanec_effects", "NativeParticleEmitterContainer_UnusedSlot00", GAME_STDCALL(NativeParticleEmitterContainer_UnusedSlot00)},
    {EXE_ROW(fn::effects::Particle_RandomIntInclusive), "lanec_effects", "Particle_RandomIntInclusive", GAME_REGISTERS(Particle_RandomIntInclusive)},
    {EXE_ROW(fn::effects::NativeParticleTracer_SetShaderNoop), "lanec_effects", "NativeParticleTracer_SetShaderNoop", GAME_STDCALL(NativeParticleTracer_SetShaderNoop)},
    {EXE_ROW(fn::effects::ParticleTracer_PrepareNoop), "lanec_effects", "ParticleTracer_PrepareNoop", GAME_STDCALL(ParticleTracer_PrepareNoop)},
    {EXE_ROW(fn::effects::ParticleTracer_ClampNoop), "lanec_effects", "ParticleTracer_ClampNoop", GAME_STDCALL(ParticleTracer_ClampNoop)},
    {EXE_ROW(fn::effects::function_B0D540), "lanec_effects", "function_B0D540", GAME_STDCALL(function_B0D540)},
    {EXE_ROW(fn::effects::function_B100B0), "lanec_effects", "function_B100B0", GAME_MEMBER(function_B100B0)},
    {EXE_ROW(fn::other::STL_xlen_throw_00b135c0), "lanec_effects", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::effects::MaterialRecords_AssignBackwardHead), "lanec_effects", "MaterialRecords_AssignBackwardHead", GAME_CDECL(MaterialRecords_AssignBackwardHead)},
    {EXE_ROW(fn::render::BSP_MaterialRecords_FillAssign), "lanec_effects", "MaterialRecords_FillAssign", GAME_CDECL(MaterialRecords_FillAssign)},
};
extern "C" const x32::Fn k3a_00B135C0 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_00B135C0(x32::Cpu& c) { k3a_00B135C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13AD0 = GAME_CDECL(MaterialRecords_FillAssign); extern "C" void k3_00B13AD0(x32::Cpu& c) { k3a_00B13AD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
