// xscript6fb550e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6fb550e_calls.h"

namespace game::xscript6fb550e {
namespace {
// 6FB550
Object_5* CruiserClass_ReadLuaFields(VehicleClass* self, s32 arg1) {
    exe::ShipClass_ReadLuaFields(self, arg1);
    struct { LuaObject part; u8 rest[12]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(arg1, &luaObject, kText_HeavyCruiser), 0);
    self->isHeavyCruiser = booleanOrDefault;
    exe::LuaObject_Destruct(&luaObject, booleanOrDefault);
    if (self->isHeavyCruiser == 0) {
        auto* singleton = exe::GameSettings_GetSingleton(0);
        auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(singleton);
        const s32 value_3C = shipTuningBlock->field_3C;
        self->field_56C = value_3C;
        self->field_568 = value_3C;
        self->field_564 = value_3C;
        self->field_560 = value_3C;
        auto* shipTuningBlock2 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton));
        self->field_570 = shipTuningBlock2->field_38;
        return shipTuningBlock2;
    }
    auto* singleton2 = exe::GameSettings_GetSingleton(0);
    auto* shipTuningBlock3 = exe::GameplaySettings_GetShipTuningBlock(singleton2);
    const s32 value_44 = shipTuningBlock3->field_44;
    self->field_56C = value_44;
    self->field_568 = value_44;
    self->field_564 = value_44;
    self->field_560 = value_44;
    auto* shipTuningBlock4 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton2));
    self->field_570 = shipTuningBlock4->field_40;
    return shipTuningBlock4;
}

// 6FD400
void DepthChargeClass_ReadLuaFields(DepthChargeClass* self, s32 arg1) {
    EffectHandle effectHandle{};
    effectHandle.field_0 = floatOf(arg1);
    const s32 value_0 = bitsOf(effectHandle.field_0);
    exe::BombClass_ReadLuaFields(self, value_0);
    struct { LuaObject part; u8 rest[12]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    self->field_EC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(value_0, &luaObject, kText_MaxWaterHitVel));
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_F4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(value_0, &luaObject, kText_MaxFall));
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_D8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(value_0, &luaObject, kText_V0RandomFactor));
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_DC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(value_0, &luaObject, kText_DiveSpeed));
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_E0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(value_0, &luaObject, kText_DiveMinDepth), 0x7f7fffff);
    exe::LuaObject_Destruct(&luaObject, 0);
    self->field_E4 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(value_0, &luaObject, kText_DiveMaxDepth), 0x7f7fffff);
    exe::LuaObject_Destruct(&luaObject, 0);
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(value_0, &luaObject, kText_WaterSplashEfx), 0), 1);
    auto* acquire2 = (*acquire).get();
    auto* child_E8 = self->field_E8.get();
    if (child_E8 != acquire2) {
        self->field_E8.address = addressOf(acquire2);
        hold(acquire2);
        if (child_E8 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_E8->field_4}) == 0) callVirtual(child_E8, 0);
    }
    const s32 value_02 = bitsOf(effectHandle.field_0);
    s32 result{};
    if (value_02 == 0) {
        result = value_02;
    }
    else {
        result = call<s32>(imported(kImport_InterlockedDecrement), 0, {value_02 + 4});
        if (result == 0) result = callVirtual<s32>(pointer<void>(value_02), 0);
        effectHandle.field_0 = 0.0f;
    }
    exe::LuaObject_Destruct(&luaObject, result);
    const float x_F4 = self->field_F4;
    effectHandle.field_0 = (x_F4 + x_F4) * 9.81f;
    effectHandle.field_0 = std::sqrt(effectHandle.field_0);
    self->field_F0 = effectHandle.field_0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::CruiserClass_ReadLuaFields), "auto_script", "CruiserClass_ReadLuaFields", GAME_MEMBER(CruiserClass_ReadLuaFields)},
    {EXE_ROW(fn::script::DepthChargeClass_ReadLuaFields), "auto_script", "DepthChargeClass_ReadLuaFields", GAME_MEMBER(DepthChargeClass_ReadLuaFields)},
};
const bool installed = install(rows);
}  // namespace
}
