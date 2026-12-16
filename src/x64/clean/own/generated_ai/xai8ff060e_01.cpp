// xai8ff060e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai8ff060e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai8ff060e {
namespace {
// 8FF060
s32 GunBot_ReadPropertiesBallisticClass(GunBot* self, Object_2* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_ReadBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 4, {0, kText_horzAngleError, 2, &self->field_58});
    callVirtual(object, 4, {0, kText_vertAngleError, 2, &self->field_5C});
    const s32 result = callVirtual<s32>(object, 4, {0, kText_distError, 2, &self->field_60});
    self->field_68 = self->field_50;
    return result;
}

// 8FF130
s32 GunBot_WritePropertiesBallisticClass(GunBot* self, Object_3* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_WriteBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_horzAngleError, 2, self->field_58});
    callVirtual(object, 3, {0, kText_vertAngleError, 2, self->field_5C});
    return callVirtual<s32>(object, 3, {0, kText_distError, 2, self->field_60});
}

// 8FF200
// to polish: 2 places without a name
void GunBot_SetFireTargetBallisticClass(GunBot* self, s32 arg1) {
    exe::GunBot_SetFireTarget(self, arg1);
    if (arg1 != 0) {
        const s32 value = at<s32>(pointer<u8>(self->field_50), 428);
        if (value == 8 || exe::PartySlot_IsAiHeld(value)) {
            const s32 value_68 = self->field_68;
            if (pointer<Gun>(value_68)->gunClass->field_80 == 6) exe::Gun_SelectFireMode(value_68, 1, 0);
            exe::AAFlakBot_RollError(self);
        }
    }
}

// 8FF260
GunBot* GunBot_ConstructTorpedoClass(GunBot* self) {
    exe::GunBot_ConstructBase(self, g_E1998C);
    self->field_0 = kTable_GunBot;
    self->field_1C = kTable_GunBot_;
    self->field_68 = bitsOf(1e+04f);
    return self;
}

// 8FF2B0
// to polish: 2 places without a name
void GunBot_ClearFireTargetTorpedoClass(GunBot* self) {
    exe::GunBot_ClearFireTarget(self);
    const s32 value = at<s32>(pointer<u8>(self->field_50), 428);
    if (value == 8 || exe::PartySlot_IsAiHeld(value)) callVirtual(pointer<void>(self->field_58), 122, {0});
    self->field_6C = 0;
}

// 8FF310
s32 GunBot_AttachTorpedoClass(GunBot* self, s32 arg1) {
    exe::GunBot_Attach(self, arg1);
    const s32 value_50 = self->field_50;
    self->field_58 = value_50;
    self->field_5C = 0.0f;
    if (value_50 != 0) {
        const s32 result = callVirtual<s32>(pointer<void>(value_50), 23, {8});
        if (u8(result) != 0) {
            self->field_64 = value_50;
            return result;
        }
    }
    self->field_64 = 0;
    return 0;
}

// 8FF360
s32 GunBot_ReadPropertiesTorpedoClass(GunBot* self, Object_2* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_ReadBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 4, {0, kText_thinkTimeLeft, 2, &self->field_5C});
    const s32 result = callVirtual<s32>(object, 4, {0, kText_targetAngle, 2, &self->field_60});
    self->field_58 = self->field_50;
    return result;
}

// 8FF400
s32 GunBot_WritePropertiesTorpedoClass(GunBot* self, Object_3* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_WriteBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_thinkTimeLeft, 2, self->field_5C});
    return callVirtual<s32>(object, 3, {0, kText_targetAngle, 2, self->field_60});
}

// 8FF4A0
GunBot* GunBot_ConstructDepthChargeClass(GunBot* self) {
    exe::GunBot_ConstructBase(self, g_E19988);
    self->field_0 = kTable_GunBot__;
    self->field_1C = kTable_GunBot___;
    self->field_58 = 0;
    self->field_60 = -1.0f;
    return self;
}

// 8FF500
// to polish: 2 places without a name
void GunBot_ClearFireTargetDepthChargeClass(GunBot* self) {
    exe::GunBot_ClearFireTarget(self);
    const s32 value = at<s32>(pointer<u8>(self->field_50), 428);
    if (value == 8 || exe::PartySlot_IsAiHeld(value)) callVirtual(pointer<void>(self->field_58), 122, {0});
}

// 8FF560
s32 GunBot_ReadPropertiesDepthChargeClass(GunBot* self, Object_2* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_ReadBaseProperties(self, object);
    callVirtual(object, 2);
    const s32 result = callVirtual<s32>(object, 4, {0, kText_thinkTimeLeft, 2, &self->field_5C});
    self->field_58 = self->field_50;
    return result;
}

// 8FF5D0
s32 GunBot_WritePropertiesDepthChargeClass(GunBot* self, Object_3* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_WriteBaseProperties(self, object);
    callVirtual(object, 2);
    return callVirtual<s32>(object, 3, {0, kText_thinkTimeLeft, 2, self->field_5C});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::GunBot_ReadPropertiesBallisticClass), "auto_ai", "GunBot_ReadPropertiesBallisticClass", GAME_MEMBER(GunBot_ReadPropertiesBallisticClass)},
    {EXE_ROW(fn::ai::GunBot_WritePropertiesBallisticClass), "auto_ai", "GunBot_WritePropertiesBallisticClass", GAME_MEMBER(GunBot_WritePropertiesBallisticClass)},
    {EXE_ROW(fn::ai::GunBot_SetFireTargetBallisticClass), "auto_ai", "GunBot_SetFireTargetBallisticClass", GAME_MEMBER(GunBot_SetFireTargetBallisticClass)},
    {EXE_ROW(fn::weapons::BSP_GunBot_ConstructTorpedoClass), "auto_ai", "GunBot_ConstructTorpedoClass", GAME_MEMBER(GunBot_ConstructTorpedoClass)},
    {EXE_ROW(fn::ai::GunBot_ClearFireTargetTorpedoClass), "auto_ai", "GunBot_ClearFireTargetTorpedoClass", GAME_MEMBER(GunBot_ClearFireTargetTorpedoClass)},
    {EXE_ROW(fn::ai::GunBot_AttachTorpedoClass), "auto_ai", "GunBot_AttachTorpedoClass", GAME_MEMBER(GunBot_AttachTorpedoClass)},
    {EXE_ROW(fn::ai::GunBot_ReadPropertiesTorpedoClass), "auto_ai", "GunBot_ReadPropertiesTorpedoClass", GAME_MEMBER(GunBot_ReadPropertiesTorpedoClass)},
    {EXE_ROW(fn::ai::GunBot_WritePropertiesTorpedoClass), "auto_ai", "GunBot_WritePropertiesTorpedoClass", GAME_MEMBER(GunBot_WritePropertiesTorpedoClass)},
    {EXE_ROW(fn::weapons::BSP_GunBot_ConstructDepthChargeClass), "auto_ai", "GunBot_ConstructDepthChargeClass", GAME_MEMBER(GunBot_ConstructDepthChargeClass)},
    {EXE_ROW(fn::ai::GunBot_ClearFireTargetDepthChargeClass), "auto_ai", "GunBot_ClearFireTargetDepthChargeClass", GAME_MEMBER(GunBot_ClearFireTargetDepthChargeClass)},
    {EXE_ROW(fn::ai::GunBot_ReadPropertiesDepthChargeClass), "auto_ai", "GunBot_ReadPropertiesDepthChargeClass", GAME_MEMBER(GunBot_ReadPropertiesDepthChargeClass)},
    {EXE_ROW(fn::ai::GunBot_WritePropertiesDepthChargeClass), "auto_ai", "GunBot_WritePropertiesDepthChargeClass", GAME_MEMBER(GunBot_WritePropertiesDepthChargeClass)},
};
extern "C" const x32::Fn k3a_008FF260 = GAME_MEMBER(GunBot_ConstructTorpedoClass); extern "C" void k3_008FF260(x32::Cpu& c) { k3a_008FF260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FF4A0 = GAME_MEMBER(GunBot_ConstructDepthChargeClass); extern "C" void k3_008FF4A0(x32::Cpu& c) { k3a_008FF4A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
