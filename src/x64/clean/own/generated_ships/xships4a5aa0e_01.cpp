// xships4a5aa0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4a5aa0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4a5aa0e {
namespace {
// 4A6580
void ShipIdleActors_Destruct(ShipIdleActors* self) {
    self->field_0 = kText_PkJ;
    exe::TrafficGroup_FlushPendingVisibility(self);
    exe::function_4A5B30(g_E188A8->field_21D0, self->field_20, self);
    self->field_80 = 0;
    const s32 value_88 = self->field_88;
    if (value_88 != 0) exe::free(value_88);
    self->field_88 = 0;
    self->field_8C = 0;
    self->field_90 = 0;
    const s32 value_74 = self->field_74;
    if (value_74 != 0) exe::free(value_74);
    auto* object = &self->field_60;
    self->field_74 = 0;
    self->field_78 = 0;
    self->field_7C = 0;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_54 = self->field_54;
    if (value_54 != 0) exe::free(value_54);
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    const s32 value_44 = self->field_44;
    if (value_44 != 0) exe::free(value_44);
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_28 = 0;
    const s32 value_30 = self->field_30;
    if (value_30 != 0) exe::free(value_30);
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    exe::ListNode_Destruct(self);
}

// 4A66B0
LandingLane* LandingLane_Construct(LandingLane* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::UnitPathRuntime_Construct(self, arg1, arg2, arg3);
    auto* pathObject_20 = self->pathObject_20.get();
    self->field_0 = kText_pkJ;
    self->field_180 = 0;
    self->field_D8 = 0;
    const s32 value_8 = pathObject_20->field_8;
    const s32 value = value_8 == 0 ? 0 : pathObject_20->field_C - value_8 >> 2;
    const float result = exe::function_7B05E0(pathObject_20, value - 1);
    self->field_18C = result;
    const float x_38 = self->field_38;
    self->field_188 = 0.25f;
    const float x = result + 2.0f;
    self->field_30 = s32(result / x_38 * 0.5f);
    self->field_184 = x;
    self->field_84 = 0.0f;
    self->field_190 = x + 42.0f;
    self->field_194 = x_38 * 3.0f;
    self->field_198 = self->field_3C * 5.0f;
    return self;
}

// 4A67C0
void LandingLane_Destruct(LandingLane* self) {
    self->field_0 = kText_pkJ;
    if (self->field_180 != 0) exe::MissionEntity_Kill(exe::PathObject_GetEntity(self->pathObject_20), 2);
    exe::OwnedPathRuntime_Destruct(self);
}

// 4AC870
ShipPart* ShipPart_Construct(ShipPart* self, s32 arg1) {
    exe::ClassEntity37_ConstructBase(self);
    self->field_0 = kTable_ShipPart;
    self->field_10 = kTable_ShipPart_;
    self->field_24 = kTable_ShipPart__;
    self->field_188 = 0;
    self->field_170 = arg1;
    self->field_C4 = 64;
    self->field_18C = 1.0f;
    return self;
}

// 4AC910
ShipPartClass* ShipPartClass_Construct(ShipPartClass* self) {
    exe::NamedClassBase_Construct(self);
    self->field_0 = kTable_ShipPartClass;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_2C = 1e+02f;
    self->field_28 = 1e+02f;
    self->field_30 = 0.5f;
    self->field_34 = 1.2f;
    self->field_3C = 0.0f;
    self->field_38 = 0.0f;
    self->field_44 = 0.0f;
    self->field_40 = 0.0f;
    self->field_4C = 0.0f;
    self->field_48 = 0.0f;
    self->field_50 = 1.0f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ShipIdleActors_Destruct), "auto_ships", "ShipIdleActors_Destruct", GAME_MEMBER(ShipIdleActors_Destruct)},
    {EXE_ROW(fn::planes::BSP_LandingLane_Construct), "auto_ships", "LandingLane_Construct", GAME_MEMBER(LandingLane_Construct)},
    {EXE_ROW(fn::ships::LandingLane_Destruct), "auto_ships", "LandingLane_Destruct", GAME_MEMBER(LandingLane_Destruct)},
    {EXE_ROW(fn::ships::BSP_ShipPart_Construct), "auto_ships", "ShipPart_Construct", GAME_MEMBER(ShipPart_Construct)},
    {EXE_ROW(fn::ships::BSP_ShipPartClass_Construct), "auto_ships", "ShipPartClass_Construct", GAME_MEMBER(ShipPartClass_Construct)},
};
extern "C" const x32::Fn k3a_004A66B0 = GAME_MEMBER(LandingLane_Construct); extern "C" void k3_004A66B0(x32::Cpu& c) { k3a_004A66B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004AC870 = GAME_MEMBER(ShipPart_Construct); extern "C" void k3_004AC870(x32::Cpu& c) { k3a_004AC870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004AC910 = GAME_MEMBER(ShipPartClass_Construct); extern "C" void k3_004AC910(x32::Cpu& c) { k3a_004AC910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
