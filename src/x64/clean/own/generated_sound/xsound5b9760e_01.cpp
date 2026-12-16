// xsound5b9760e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5b9760e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5b9760e {
namespace {
// 5B9760
void VoiceManager_BeginSoundFade(VoiceManager* self, float x1, float x2, String* string) {
    self->field_D4 = g_F8BBD8->field_6C;
    self->field_D8 = x1;
    if (!(x2 > 0.0001f)) x2 = 0.0001f;
    auto* string2 = &self->field_E0;
    self->field_DC = 1.0f / x2;
    string2->assign(*string);
    exe::VoiceManager_UpdateSoundFade(self, self, s32(floatBits(0.0001f)));
}

// 5B9AF0
void EffectSoundSamples_AppendRetained(EffectSoundSamples* self, Ref<Object_5>* slot) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::EffectSoundSamples_Reserve(self, value);
    }
    Ref<Object_5>* p = pointer<Ref<Object_5>>(self->field_0 + self->field_4 * 4);
    if (p) {
        (*p).address = 0;
        auto* slot2 = (*slot).get();
        if (slot2) {
            (*p).address = addressOf(slot2);
            hold(slot2);
        }
    }
    ++self->field_4;
}

// 5B9C60
void function_5B9C60() {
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

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_VoiceManager_BeginSoundFade), "auto_sound", "VoiceManager_BeginSoundFade", GAME_MEMBER(VoiceManager_BeginSoundFade)},
    {EXE_ROW(fn::sound::BSP_EffectSoundSamples_AppendRetained), "auto_sound", "EffectSoundSamples_AppendRetained", GAME_MEMBER(EffectSoundSamples_AppendRetained)},
    {EXE_ROW(fn::sound::fn_5B9C60), "auto_sound", "function_5B9C60", GAME_STDCALL(function_5B9C60)},
};
extern "C" const x32::Fn k3a_005B9760 = GAME_MEMBER(VoiceManager_BeginSoundFade); extern "C" void k3_005B9760(x32::Cpu& c) { k3a_005B9760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B9AF0 = GAME_MEMBER(EffectSoundSamples_AppendRetained); extern "C" void k3_005B9AF0(x32::Cpu& c) { k3a_005B9AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B9C60 = GAME_STDCALL(function_5B9C60); extern "C" void k3_005B9C60(x32::Cpu& c) { k3a_005B9C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
