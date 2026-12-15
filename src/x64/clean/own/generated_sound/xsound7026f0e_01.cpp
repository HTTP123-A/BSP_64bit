// xsound7026f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound7026f0e_calls.h"

namespace game::xsound7026f0e {
namespace {
// 7026F0
void VoiceSlot_Stop(VoiceSlot* self) {
    if (self->words != 0) exe::SoundManager_PushPopSpeechDuck(g_F8BBD8, 0, 0);
    auto* child_8 = self->field_8.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_8) {
        callVirtual(child_8, 2, {0});
        auto* child_82 = self->field_8.get();
        if (child_82) {
            if (call<s32>(u32(global_CE2220), 0, {&child_82->field_4}) == 0) callVirtual(child_82, 0);
            self->field_8.address = 0;
        }
        self->field_8.address = 0;
    }
    const s32 words = self->words;
    if (words != 1) {
        if (words == 2) {
            if (exe::StreamedDialogManager_IsDialogPlaying(g_F8BBCC)) exe::StreamedDialogManager_EndDialogStream(g_F8BBCC);
            self->words = 0;
        }
        return;
    }
    callVirtual(self->field_4.get(), 2, {0});
    auto* child_4 = self->field_4.get();
    if (child_4) {
        if (call<s32>(u32(global_CE2220), 0, {&child_4->field_4}) == 0) callVirtual(child_4, 0);
        self->field_4.address = 0;
    }
    self->field_4.address = 0;
    self->words = 0;
}

// 72B540
void Gun_SetControlledAudioMix(Gun* self, s32 arg1) {
    auto* continuousEffect = self->continuousEffect.get();
    if (continuousEffect) {
        if (u8(arg1) == 0) {
            exe::GunEffectSet_SetMix(continuousEffect, 1.0f);
            return;
        }
        exe::GunEffectSet_SetMix(continuousEffect, 0);
    }
}

// 735B50
void SoundFrame_ServiceInline() {
    auto* interface = g_E198C4.get();
    Object_6 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    Vec3 place{};
    place.x = 0.0f;
    place.y = 0.0f;
    place.z = 0.0f;
    if (interface) exe::Interface_GetSoundListener(interface, &local, &place);
    callVirtual(g_F8BBD8.get(), 1, {&local, place.x, place.y, place.z});
}

// 76C420
void stamp_local_voice_time(s32 arg1) {
    auto* object_8 = g_E188A8.get();
    const s32 value_18C8 = object_8->field_18C8;
    if (value_18C8 >= 0) exe::PlayerRecord_StampVoiceTime(advance(object_8, value_18C8 * 280 + 1864), arg1);
}

// 7785D0
s32 VoiceMuteTable_Find(VoiceMuteTable* self, s32 arg1, s32 arg2) {
    auto* object = &self->xuid;
    s32 value = 0;
    for (;;) {
        if (self->active[value] != 0 && object->field_0 == arg1 && object->field_4 == arg2) return value;
        ++value;
        object = advance(object, 8);
        if (value >= 8) return -1;
    }
}

// 778620
// to polish: 3 places without a name
void VoiceMuteTable_Add(VoiceMuteTable* self, s32 arg1, s32 arg2) {
    if (exe::VoiceMuteTable_Find(self, arg1, arg2) >= 0) return;
    s32 value = 0;
    while (self->active[value] != 0) {
        ++value;
        if (value >= 8) return;
    }
    at<s32>(&self->xuid, value * 8 + 4) = arg2;
    auto* object = as<Object_12>(&self->muted[value]);
    at<s32>(&self->xuid, value * 8) = arg1;
    object->field_80 = 1;
    auto* p = as<u8>(advance(self, value * 8));
    s32 value2 = 0;
    for (;;) {
        object->field_0 = 0;
        p[value2] = 0;
        ++value2;
        object = advance(object, 8);
        if (value2 >= 8) return;
    }
}

x32::Rep rows[] = {
    {0x7026F0, "auto_sound", "VoiceSlot_Stop", GAME_MEMBER(VoiceSlot_Stop)},
    {0x72B540, "auto_sound", "Gun_SetControlledAudioMix", GAME_MEMBER(Gun_SetControlledAudioMix)},
    {0x735B50, "auto_sound", "SoundFrame_ServiceInline", GAME_STDCALL(SoundFrame_ServiceInline)},
    {0x76C420, "auto_sound", "stamp_local_voice_time", GAME_STDCALL(stamp_local_voice_time)},
    {0x7785D0, "auto_sound", "VoiceMuteTable_Find", GAME_MEMBER(VoiceMuteTable_Find)},
    {0x778620, "auto_sound", "VoiceMuteTable_Add", GAME_MEMBER(VoiceMuteTable_Add)},
};
const bool installed = install(rows);
}  // namespace
}
