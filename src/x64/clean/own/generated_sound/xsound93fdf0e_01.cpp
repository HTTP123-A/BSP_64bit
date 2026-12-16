// xsound93fdf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound93fdf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound93fdf0e {
namespace {
// 93FDF0
// to polish: 17 places without a name
SoundSampleOptions* SoundSampleOptions_CopyConstruct(SoundSampleOptions* self, Object_3* source) {
    self->field_0 = source->field_0;
    self->field_4 = source->field_4;
    auto* soundSampleParameters = &source->field_3C;
    self->field_8 = at<float>(soundSampleParameters, -52);
    self->field_C = at<float>(soundSampleParameters, -48);
    self->field_10 = at<float>(soundSampleParameters, -44);
    self->field_14 = at<u8>(soundSampleParameters, -40);
    self->field_15 = at<u8>(soundSampleParameters, -39);
    self->field_16 = at<u8>(soundSampleParameters, -38);
    self->field_18 = at<float>(soundSampleParameters, -36);
    self->field_1C = at<float>(soundSampleParameters, -32);
    self->field_20 = at<u8>(soundSampleParameters, -28);
    self->field_21 = at<u8>(soundSampleParameters, -27);
    self->field_22 = at<u8>(soundSampleParameters, -26);
    self->field_24 = at<s32>(soundSampleParameters, -24);
    self->field_28 = at<s32>(soundSampleParameters, -20);
    auto* soundSampleParameters2 = &self->field_3C;
    self->field_2C = at<float>(soundSampleParameters, -16);
    self->field_30 = at<float>(soundSampleParameters, -12);
    self->field_34 = at<float>(soundSampleParameters, -8);
    self->field_38 = at<u8>(soundSampleParameters, -4);
    soundSampleParameters2->field_0 = 0;
    soundSampleParameters2->field_4 = 0;
    soundSampleParameters2->field_8 = 0;
    exe::SoundSampleParameters_Assign(soundSampleParameters2, soundSampleParameters);
    return self;
}

// 93FE90
void SoundOverlay_ApplySampleSettings(SoundOverlay* self, s32 arg1, float x2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18) {
    Object_3& local = argumentObject<Object_3>(1);
    OnGameStack<SoundSampleOptions, 72> soundSampleOptions_;
    SoundSampleOptions& soundSampleOptions = *soundSampleOptions_.get();
    exe::SoundSampleOptions_CopyConstruct(&soundSampleOptions, &local);
    auto* soundSample_4C = self->soundSample_4C.get();
    exe::SoundSample_ApplySettings_placed(soundSample_4C, &soundSampleOptions);
    callVirtual(self, 15);
    exe::SoundSampleParameters_Resize(&local.field_3C, 0);
    exe::free(local.field_3C.field_0);
}

// 940D80
void singleton_base_destruct(s32* self) {
    g_F89B34 = 0;
    *self = kText_A;
}

// 940E40
void GuiSoundSet_DestroyBody(GuiSoundSet* self) {
    self->vtable = kTable_GuiSoundSet;
    exe::destroyArray(&self->samples, 4, 5, kFunction_RefCountedPointerSlot_Destroy);
    g_F89B34 = 0;
    self->vtable = kText_A;
}

// 941070
// to polish: 3 places without a name
void GuiSoundSet_PlaySlot(GuiSoundSet* self, Object_7* object) {
    Ref<Object_7> local{};
    local.address = addressOf(object);
    auto* local2 = local.get();
    if (local2 != pointer<Object_7>(0x5)) {
        String string{};
        exe::NativeString_Assign(&string, kText_Normal);
        auto* soundManager = g_F8BBD8.get();
        const s32 value = at<s32>(&self->samples, s32(addressOf(local2)) * 4);
        const s32 typeByName = exe::SoundManager_FindTypeByName(soundManager, &string);
        exe::SoundManager_CreateTrackedSound(soundManager, &local, value, self->field_24, typeByName, 1);
        string.destroy();
        auto* local3 = local.get();
        if (local3 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local3, 4)}) == 0) callVirtual(local3, 0);
    }
}

// 954990
void Unit_BroadcastControlledAudioFlag(Unit* self, s32 arg1) {
    if (callVirtual<bool>(self, 23, {6})) {
        auto* child_BBC = self->field_BBC.get();
        if (child_BBC) {
            const float x = u8(arg1) == 0 ? 1.0f : 0.0f;
            callVirtual(child_BBC, 8, {x});
        }
    }
    auto* child_428 = self->field_428.get();
    while (child_428) {
        exe::Gun_SetControlledAudioMix(child_428->gun_8, arg1);
        child_428 = child_428->field_4.get();
    }
    self->silentGuns = u8(arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundSampleOptions_CopyConstruct), "auto_sound", "SoundSampleOptions_CopyConstruct", GAME_MEMBER(SoundSampleOptions_CopyConstruct)},
    {EXE_ROW(fn::sound::BSP_SoundOverlay_ApplySampleSettings), "auto_sound", "SoundOverlay_ApplySampleSettings", GAME_MEMBER(SoundOverlay_ApplySampleSettings)},
    {EXE_ROW(fn::sound::singleton_base_destruct_940D80), "auto_sound", "singleton_base_destruct", GAME_MEMBER(singleton_base_destruct)},
    {EXE_ROW(fn::sound::GuiSoundSet_DestroyBody), "auto_sound", "GuiSoundSet_DestroyBody", GAME_MEMBER(GuiSoundSet_DestroyBody)},
    {EXE_ROW(fn::sound::GuiSoundSet_PlaySlot), "auto_sound", "GuiSoundSet_PlaySlot", GAME_MEMBER(GuiSoundSet_PlaySlot)},
    {EXE_ROW(fn::sound::Unit_BroadcastControlledAudioFlag), "auto_sound", "Unit_BroadcastControlledAudioFlag", GAME_MEMBER(Unit_BroadcastControlledAudioFlag)},
};
extern "C" const x32::Fn k3a_0093FDF0 = GAME_MEMBER(SoundSampleOptions_CopyConstruct); extern "C" void k3_0093FDF0(x32::Cpu& c) { k3a_0093FDF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
