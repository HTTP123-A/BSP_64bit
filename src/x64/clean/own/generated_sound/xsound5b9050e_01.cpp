// xsound5b9050e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5b9050e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5b9050e {
namespace {
// 5B9050
void VoiceManager_StartClip(VoiceManager* self, s32 arg1, s32 arg2, Object_3* object, s32 arg4, VoiceManager* voiceManager) {
    Object_5& local2 = argumentObject<Object_5>(2);
    auto* voiceManager_C = local2.voiceManager_C.get();
    Ref<VoiceManager> local{};
    local.address = addressOf(self);
    local.address = 0;
    if (voiceManager_C) {
        local.address = addressOf(voiceManager_C);
        hold(voiceManager_C);
    }
    VoiceSlot voiceSlot{};
    const s32 constructAndStart = exe::VoiceSlot_ConstructAndStart(&voiceSlot, &local2, local);
    auto* voiceSlot2 = as<VoiceSlot>(advance(self, arg1 * 24 + 8));
    exe::VoiceSlot_Assign(voiceSlot2, constructAndStart);
    exe::VoiceSlot_Destroy(&voiceSlot);
    if (exe::VoiceSlot_PollState(voiceSlot2) == 0) {
        auto* child_4 = local2.field_4.get();
        const s32 value = child_4->field_4 == 0 ? s32(game::exe::var::data::data_E1952E) : child_4->field_4;
        exe::function_4254B0(value, kText_Message_sound_NOT_FOUND_for_s_d, value, local2.field_8);
    }
    auto* child_42 = local2.field_4.get();
    const s32 value2 = child_42->field_4 == 0 ? s32(game::exe::var::data::data_E1952E) : child_42->field_4;
    exe::function_4254B0(value2, kText_Message_sound_played_for_s_d, value2, local2.field_8);
    if (voiceManager_C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&voiceManager_C->field_4}) == 0) {
        callVirtual(voiceManager_C, 0);
    }
}

// 5B9160
void VoiceLine_Destroy(VoiceLine* self) {
    self->record = kTable_VoiceLine;
    if (self->field_14) {
        auto* child_14 = self->field_14.get();
        if (child_14) {
            callVirtual(child_14, 1, {1});
            self->field_14.address = 0;
        }
        g_E198C4->field_A4->field_60 = 1;
    }
    const s32 value_8 = self->field_8;
    if (value_8 != 0) exe::free(value_8);
    self->field_8 = 0;
    self->duration = 0;
    self->field_10 = 0;
}

// 5B9300
void VoiceManager_StartScheduledRecord(VoiceManager* self, Object_3* object) {
    if (object->field_8 >= 0) exe::VoiceManager_StartClip(self, self->playing, kTable_VoiceLine_, object, 0, 0);
    const s32 value_84 = self->field_84;
    checked::checkIndex<52>(advance(self, 0x90), value_84);
    Object_10* object2 = pointer<Object_10>(u32(value_84) * 52 + self->field_94);
    object2->field_30 = self->playing;
    s32 value_4 = object->field_30.field_4;
    if (value_4 != 0) {
        const s32 value = object->field_30.field_8 - value_4;
        const s32 value2 = value / 28;
        value_4 = value2;
    }
    const bool yes = value_4 != 0;
    object2->field_20 = yes;
    if (yes) {
        object2->field_24.address = addressOf(object);
        object2->field_28 = 0;
        object2->field_2C = g_F876A4;
    }
}

// 5B93D0
void VoiceManager_AdmitScheduledRecord(VoiceManager* self, Object_3* object) {
    if (object->field_8 < 0) {
        exe::VoiceManager_StartScheduledRecord(self, object);
        return;
    }
    auto* voiceSlot = &self->slots;
    s32 value = 0;
    bool leave = false;
    do {
        if (exe::VoiceSlot_PollState(voiceSlot) == 0) {
            leave = true;
            break;
        }
        ++value;
        voiceSlot = advance(voiceSlot, 24);
    } while (value < 1);
    if (!leave) {
        value = -1;
        self->playing = value;
        if (value >= 0) {
            exe::VoiceManager_StartScheduledRecord(self, object);
            return;
        }
    }
    else {
        self->playing = value;
        if (value >= 0) {
            exe::VoiceManager_StartScheduledRecord(self, object);
            return;
        }
    }
    self->waiting.address = addressOf(object);
}

// 5B9490
void VoicePanel_ResetRows(VoicePanel* self) {
    u32 value = 0u;
    for (;;) {
        const s32 value_94 = self->field_94;
        if (value_94 == 0) break;
        const u32 value2 = (self->field_98 - value_94) / 52;
        if (value >= value2) break;
        exe::VoicePanel_ResetRow(self, value);
        ++value;
    }
}

// 5B94D0
void VoicePanel_BeginRecord(VoicePanel* self, s32 arg1, Object_3* object, float x3) {
    self->field_84 = arg1;
    checked::checkIndex<52>(advance(self, 0x90), arg1);
    Object_13* object2 = pointer<Object_13>(u32(arg1) * 52 + self->field_94);
    auto* object3 = as<Object_14>(advance(object2, 16));
    object2->field_C = self->field_78;
    object3->field_0 = self->field_44;
    object3->field_4 = self->field_48;
    object3->field_8 = self->field_4C;
    object3->field_C = self->field_50;
    exe::VoiceManager_AdmitScheduledRecord(self, object);
    auto* object4 = &object->field_30;
    self->field_88 = x3;
    const s32 value_4 = object4->field_4;
    struct { Object_12 part; u8 rest[8]; } local_{};
    Object_12& local = local_.part;
    if (value_4 != 0) {
        const s32 value = object4->field_8 - value_4;
        const s32 value2 = value / 28;
        if (value2 != 0) {
            const s32 value_8 = object4->field_8;
            checked::checkIteratorRange(object4->field_4, value_8);
            local.field_4 = floatOf(value_8);
            Object_15* object5 = pointer<Object_15>(u32(value_8) - 28);
            checked::checkIteratorPoint(object4, addressOf(object5));
            checked::checkIterator(addressOf(object5) < u32(object4->field_8));
            self->field_8C = object5->field_14;
            return;
        }
    }
    if (object->field_0 != 0 && g_F88989 != 0) {
        callVirtual(self->field_30.get(), 13, {1});
        callVirtual(self->guiWidget_3C.get(), 13 /* SetVisible */, {1});
        callVirtual(self->guiWidget_40.get(), 13 /* SetVisible */, {1});
        exe::GuiText_SetLocalisedSource(self->guiText_34, object, object, 1);
        exe::GuiText_SetLocalisedSource(self->guiText_38, object, object, 1);
        auto* guiText_34 = self->guiText_34.get();
        const float x = guiText_34->width / 9.6e+02f;
        const float normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(guiText_34);
        auto* guiWidget_3C = self->guiWidget_3C.get();
        local.field_0 = x + 0.0625f;
        local.field_4 = normalizedTextHeight + 0.00833333333f;
        callVirtual(guiWidget_3C, 22 /* SetSize */, {&local});
        auto* guiWidget_3C2 = self->guiWidget_3C.get();
        const float x2 = self->guiText_34->width / 9.6e+02f * 0.5f + 0.029166667f;
        local.field_C = x2;
        u32 local2[3]{};
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget_3C2, local2);
        auto* guiWidget_40 = self->guiWidget_40.get();
        const float x4 = resolvedPosition->y - 0.0f;
        const float x5 = resolvedPosition->z - 1.0f;
        local.field_0 = resolvedPosition->x - local.field_C;
        local.field_4 = x4;
        local.field_8 = x5;
        exe::GuiWidget_SetResolvedPosition(guiWidget_40, &local);
    }
    else {
        callVirtual(self->field_30.get(), 13, {0});
        callVirtual(self->guiWidget_3C.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_40.get(), 13 /* SetVisible */, {0});
        exe::GuiText_SetLocalisedCString(self->guiText_34, object, s32(game::exe::var::strings::empty), 1);
        exe::GuiText_SetLocalisedCString(self->guiText_38, object, s32(game::exe::var::strings::empty), 1);
    }
    if (exe::VoiceManager_PollScheduledPlayback(self)) {
        self->field_8C = 0.0f;
        return;
    }
    const float x_80 = self->field_80;
    const float x6 = float(self->guiText_34->text) * self->field_7C + x_80;
    self->field_8C = x6;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_VoiceManager_StartClip), "auto_sound", "VoiceManager_StartClip", GAME_MEMBER(VoiceManager_StartClip)},
    {EXE_ROW(fn::sound::VoiceLine_Destroy), "auto_sound", "VoiceLine_Destroy", GAME_MEMBER(VoiceLine_Destroy)},
    {EXE_ROW(fn::sound::BSP_VoiceManager_StartScheduledRecord), "auto_sound", "VoiceManager_StartScheduledRecord", GAME_MEMBER(VoiceManager_StartScheduledRecord)},
    {EXE_ROW(fn::sound::BSP_VoiceManager_AdmitScheduledRecord), "auto_sound", "VoiceManager_AdmitScheduledRecord", GAME_MEMBER(VoiceManager_AdmitScheduledRecord)},
    {EXE_ROW(fn::sound::VoicePanel_ResetRows), "auto_sound", "VoicePanel_ResetRows", GAME_MEMBER(VoicePanel_ResetRows)},
    {EXE_ROW(fn::sound::VoicePanel_BeginRecord), "auto_sound", "VoicePanel_BeginRecord", GAME_MEMBER(VoicePanel_BeginRecord)},
};
extern "C" const x32::Fn k3a_005B9050 = GAME_MEMBER(VoiceManager_StartClip); extern "C" void k3_005B9050(x32::Cpu& c) { k3a_005B9050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B9300 = GAME_MEMBER(VoiceManager_StartScheduledRecord); extern "C" void k3_005B9300(x32::Cpu& c) { k3a_005B9300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B93D0 = GAME_MEMBER(VoiceManager_AdmitScheduledRecord); extern "C" void k3_005B93D0(x32::Cpu& c) { k3a_005B93D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
