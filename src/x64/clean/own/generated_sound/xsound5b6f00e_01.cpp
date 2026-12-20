// xsound5b6f00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5b6f00e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5b6f00e {
namespace {
// 5B6F00
// to polish: 2 places without a name
s32 function_5B6F00(Object_1* object, Object_1* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 12;
    const s32 value2 = arg3 + value * 12;
    Object_2* object3 = pointer<Object_2>(arg3 + 8);
    const s32 value3 = s32(addressOf(object)) - arg3;
    for (; object != object2; object = advance(object, 12)) {
        at<s32>(object3, -4) = object->field_4;
        object3->field_0 = at<s32>(object3, value3);
        object3 = advance(object3, 12);
    }
    return value2;
}

// 5B7050
Object_4* function_5B7050(VoiceLine* self, VoiceLine* voiceLine, Object_4* object, u32, u32, u32) {
    for (; self != voiceLine; self = advance(self, 12)) {
        if (object) {
            object->field_0 = kTable_VoiceLine;
            object->field_4 = part<s32>(self->record, 4);
            object->field_8 = part<s32>(self->record, 8);
        }
        object = advance(object, 12);
    }
    return object;
}

// 5B71D0
bool VoiceManager_CanPlay(VoiceManager* self, Object_7* object) {
    auto* child_21E4 = g_E188A8->field_21E4.get();
    if (child_21E4->field_34 != 0 || child_21E4->field_24 != 0 || self->waiting != 0) return false;
    for (u32 i = 0u; i < exe::function_5B5DF0(object); ++i) {
        checked::checkIndex<12>(object, i);
        auto* voiceSlot = &self->slots;
        s32 value = 0;
        while (exe::VoiceSlot_PollState(voiceSlot) != 0) {
            ++value;
            voiceSlot = advance(voiceSlot, 24);
            if (value >= 1) return false;
        }
        if (value == -1) return false;
    }
    return self->field_6C == 0;
}

// 5B7290
bool AttachedVoice_Update(AttachedVoice* self) {
    if (exe::VoiceSlot_PollState(self) != 0) {
        if (self->entityPose_2C) {
            auto* object_8 = g_E188A8.get();
            auto* transform_19FC = object_8->transform_19FC.get();
            if (!(transform_19FC->flags & 2)) object_8 = exe::Transform_RefreshWorldMatrix(transform_19FC);
            const float x_120 = transform_19FC->field_120;
            const float x_124 = transform_19FC->field_124;
            auto* entityPose_2C = self->entityPose_2C.get();
            const float x_128 = transform_19FC->field_128;
            if (entityPose_2C->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2C, object_8);
            Vector3 vector3{};
            vector3.field_0 = entityPose_2C->field_FC - x_120;
            vector3.field_4 = entityPose_2C->field_100 - x_124;
            vector3.field_8 = entityPose_2C->field_104 - x_128;
            const float x = (2e+03f - exe::Vector3_LengthFloatThreshold(&vector3)) / 2e+03f;
            if (!(0.25f > x) && x > 0.0f) {
                exe::VoiceSlot_SetVolume(self, x);
                return true;
            }
        }
        exe::VoiceSlot_Stop(self);
    }
    return false;
}

// 5B7920
void function_5B7920(Object_1* object, Object_1* object2, s32 arg3) {
    exe::function_5B6F00(object, object2, arg3);
}

// 5B8170
void* function_5B8170(u32 value, VoiceLine* voiceLine, s32 arg2, s32 arg3) {
    exe::function_5B7A20(voiceLine, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return as<void>(advance(voiceLine, arg2 * 12));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::fn_5B6F00), "auto_sound", "function_5B6F00", GAME_CDECL(function_5B6F00)},
    {EXE_ROW(fn::sound::fn_5B7050), "auto_sound", "function_5B7050", GAME_REGISTERS(function_5B7050)},
    {EXE_ROW(fn::sound::VoiceManager_CanPlay), "auto_sound", "VoiceManager_CanPlay", GAME_MEMBER(VoiceManager_CanPlay)},
    {EXE_ROW(fn::sound::AttachedVoice_Update), "auto_sound", "AttachedVoice_Update", GAME_MEMBER(AttachedVoice_Update)},
    {EXE_ROW(fn::sound::fn_5B7920), "auto_sound", "function_5B7920", GAME_CDECL(function_5B7920)},
    {EXE_ROW(fn::sound::fn_5B8170), "auto_sound", "function_5B8170", GAME_MEMBER(function_5B8170)},
};
extern "C" const x32::Fn k3a_005B7920 = GAME_CDECL(function_5B7920); extern "C" void k3_005B7920(x32::Cpu& c) { k3a_005B7920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B8170 = GAME_MEMBER(function_5B8170); extern "C" void k3_005B8170(x32::Cpu& c) { k3a_005B8170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B6F00 = GAME_CDECL(function_5B6F00); extern "C" void k3_005B6F00(x32::Cpu& c) { k3a_005B6F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B7050 = GAME_REGISTERS(function_5B7050); extern "C" void k3_005B7050(x32::Cpu& c) { k3a_005B7050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
