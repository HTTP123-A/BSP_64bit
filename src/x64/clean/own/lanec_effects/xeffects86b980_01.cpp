// xeffects86b980_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects86b980_calls.h"
#include "../auto/plain_support.h"

namespace game::xeffects86b980 {
namespace {
// 86B980
bool function_86B980(u32, u32) {
    return false;
}

// 86B990
s32 EffectTracer_GetCategory() {
    return 3;
}

// 86BC50
s32 EffectParticle_GetCategory() {
    return 1;
}

// 86BD10
s32 EffectWaterTracer_GetCategory() {
    return 4;
}

// 86BD20
bool EffectWaterTracer_RestartTrue() {
    return true;
}

// 86BD60
s32 EffectShake_GetCategory() {
    return 6;
}

// 86BDB0
s32 EffectFlare_GetCategory() {
    return 5;
}

// 86BDF0
s32 EffectWaterdrops_GetCategory() {
    return 0;
}

// 86BE30
s32 EffectLight_GetCategory() {
    return 0;
}

// 86BE70
s32 EffectSplash_GetCategory() {
    return 0;
}

// 86CF70
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_86CF70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::effects::BSP_EffectTracer_Destruct, game::exe::fn::shared::fn_86CF70 + 0x8);  // EffectTracer_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at86CF88;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_86CF70 + 0x15);  // _free
at86CF88:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 86D010
s32 EffectSlopeRumble_GetCategory() {
    return 6;
}

// 86D060
s32 EffectSquareRumble_GetCategory() {
    return 6;
}

// 86FA80
s32 EffectSound_GetCategory() {
    return 2;
}

// 86FC20
s32 EffectThunderStorm_GetCategory() {
    return 0;
}

// 871400
Object_1* ParticleResourceCache_RetainResource(Object_1* actualResource) {
    hold(actualResource);
    return actualResource;
}

// 871420
void ParticleResourceCache_ReleaseResource(Object_2* actualResource) {
    letGo(actualResource);
}

// 872100
void EffectThunderStormInstance_Stop() {

}

// 872110
bool EffectThunderStormInstance_IsComplete() {
    return false;
}

// 872150
void ForceEvent_CallbackNoop(u32, u32) {

}

// 872310
s32 GamepadForce_ConstantRequestChannel(GamepadForce* self) {
    return self->field_8;
}

// 8723A0
s32 GamepadForce_FadingRequestChannel(GamepadForce* self) {
    return self->field_8;
}

// 872460
s32 GamepadForce_AlternatingRequestChannel(GamepadForce* self) {
    return self->field_8;
}

// 8724E0
GamepadForce* GamepadForce_ConstantRequestDeletingDestructor(GamepadForce* self, u32 arg1) {
    self->field_0 = kTable_GamepadForce;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 872500
GamepadForce* GamepadForce_FadingRequestDeletingDestructor(GamepadForce* self, u32 arg1) {
    self->field_0 = kTable_GamepadForce;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::function_86B980), "lanec_effects", "function_86B980", GAME_STDCALL(function_86B980)},
    {EXE_ROW(fn::effects::EffectTracer_GetCategory), "lanec_effects", "EffectTracer_GetCategory", GAME_STDCALL(EffectTracer_GetCategory)},
    {EXE_ROW(fn::effects::EffectParticle_GetCategory), "lanec_effects", "EffectParticle_GetCategory", GAME_STDCALL(EffectParticle_GetCategory)},
    {EXE_ROW(fn::effects::EffectWaterTracer_GetCategory), "lanec_effects", "EffectWaterTracer_GetCategory", GAME_STDCALL(EffectWaterTracer_GetCategory)},
    {EXE_ROW(fn::effects::EffectWaterTracer_RestartTrue), "lanec_effects", "EffectWaterTracer_RestartTrue", GAME_STDCALL(EffectWaterTracer_RestartTrue)},
    {EXE_ROW(fn::effects::EffectShake_GetCategory), "lanec_effects", "EffectShake_GetCategory", GAME_STDCALL(EffectShake_GetCategory)},
    {EXE_ROW(fn::effects::EffectFlare_GetCategory), "lanec_effects", "EffectFlare_GetCategory", GAME_STDCALL(EffectFlare_GetCategory)},
    {EXE_ROW(fn::effects::EffectWaterdrops_GetCategory), "lanec_effects", "EffectWaterdrops_GetCategory", GAME_STDCALL(EffectWaterdrops_GetCategory)},
    {EXE_ROW(fn::effects::EffectLight_GetCategory), "lanec_effects", "EffectLight_GetCategory", GAME_STDCALL(EffectLight_GetCategory)},
    {EXE_ROW(fn::effects::EffectSplash_GetCategory), "lanec_effects", "EffectSplash_GetCategory", GAME_STDCALL(EffectSplash_GetCategory)},
    {s32(game::exe::fn::shared::fn_86CF70), "lanec_effects", "sub_86CF70", enter_86CF70},
    {EXE_ROW(fn::effects::EffectSlopeRumble_GetCategory), "lanec_effects", "EffectSlopeRumble_GetCategory", GAME_STDCALL(EffectSlopeRumble_GetCategory)},
    {EXE_ROW(fn::effects::EffectSquareRumble_GetCategory), "lanec_effects", "EffectSquareRumble_GetCategory", GAME_STDCALL(EffectSquareRumble_GetCategory)},
    {EXE_ROW(fn::effects::EffectSound_GetCategory), "lanec_effects", "EffectSound_GetCategory", GAME_STDCALL(EffectSound_GetCategory)},
    {EXE_ROW(fn::effects::EffectThunderStorm_GetCategory), "lanec_effects", "EffectThunderStorm_GetCategory", GAME_STDCALL(EffectThunderStorm_GetCategory)},
    {EXE_ROW(fn::effects::ParticleResourceCache_RetainResource), "lanec_effects", "ParticleResourceCache_RetainResource", GAME_STDCALL(ParticleResourceCache_RetainResource)},
    {EXE_ROW(fn::effects::ParticleResourceCache_ReleaseResource), "lanec_effects", "ParticleResourceCache_ReleaseResource", GAME_STDCALL(ParticleResourceCache_ReleaseResource)},
    {EXE_ROW(fn::effects::EffectThunderStormInstance_Stop), "lanec_effects", "EffectThunderStormInstance_Stop", GAME_STDCALL(EffectThunderStormInstance_Stop)},
    {EXE_ROW(fn::effects::EffectThunderStormInstance_IsComplete), "lanec_effects", "EffectThunderStormInstance_IsComplete", GAME_STDCALL(EffectThunderStormInstance_IsComplete)},
    {EXE_ROW(fn::effects::ForceEvent_CallbackNoop), "lanec_effects", "ForceEvent_CallbackNoop", GAME_STDCALL(ForceEvent_CallbackNoop)},
    {EXE_ROW(fn::effects::GamepadForce_ConstantRequestChannel), "lanec_effects", "GamepadForce_ConstantRequestChannel", GAME_MEMBER(GamepadForce_ConstantRequestChannel)},
    {EXE_ROW(fn::effects::GamepadForce_FadingRequestChannel), "lanec_effects", "GamepadForce_FadingRequestChannel", GAME_MEMBER(GamepadForce_FadingRequestChannel)},
    {EXE_ROW(fn::effects::GamepadForce_AlternatingRequestChannel), "lanec_effects", "GamepadForce_AlternatingRequestChannel", GAME_MEMBER(GamepadForce_AlternatingRequestChannel)},
    {EXE_ROW(fn::effects::GamepadForce_ConstantRequestDeletingDestructor), "lanec_effects", "GamepadForce_ConstantRequestDeletingDestructor", GAME_MEMBER(GamepadForce_ConstantRequestDeletingDestructor)},
    {EXE_ROW(fn::effects::GamepadForce_FadingRequestDeletingDestructor), "lanec_effects", "GamepadForce_FadingRequestDeletingDestructor", GAME_MEMBER(GamepadForce_FadingRequestDeletingDestructor)},
};
const bool installed = install(rows);
}  // namespace
}
