// xscript7a3100e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript7a3100e_calls.h"

namespace game::xscript7a3100e {
namespace {
// 7A3100
// to polish: long
s32 GoAroundModifier_ParseLua(GoAroundModifier* self, LuaObject* table) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    struct { LuaObject part; u8 rest[13]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Construct(&luaObject3);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(table, &luaObject2, kText_radius)));
    Object_4 local{};
    Object_4 local2{};
    u32 value{};
    if (exe::LuaObject_IsNil(&luaObject) == 0) {
        if (exe::LuaObject_IsNumber(&luaObject) == 0) {
            const float number = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 1));
            exe::LuaObject_Destruct(&luaObject2, 0);
            local.field_4 = number;
            auto* modifierCurve = &self->field_14;
            local.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(modifierCurve, &local);
            const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 2));
            value = !isNil * 0x1000000;
            exe::LuaObject_Destruct(&luaObject2, isNil);
            s32 value2 = 2;
            while (value >> 24 != 0u) {
                local.field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value2));
                exe::LuaObject_Destruct(&luaObject2, 0);
                const float number2 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value2 + 1));
                exe::LuaObject_Destruct(&luaObject2, 0);
                local2.field_0 = local.field_0;
                local2.field_4 = number2;
                exe::ModifierCurve_PushBack(modifierCurve, &local2);
                value2 += 2;
                const bool isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value2));
                value = (value & 0xFFFFFFu) | !isNil2 * 0x1000000;
                exe::LuaObject_Destruct(&luaObject2, isNil2);
            }
        }
        else {
            local.field_4 = exe::LuaObject_GetNumber(&luaObject);
            local.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(&self->field_14, &local);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(table, &luaObject2, kText_theta)));
    if (exe::LuaObject_IsNil(&luaObject) == 0) {
        if (exe::LuaObject_IsNumber(&luaObject) == 0) {
            const float number3 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 1));
            exe::LuaObject_Destruct(&luaObject2, 0);
            local2.field_4 = number3 * 0.017453292f;
            auto* modifierCurve2 = &self->field_24;
            local2.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(modifierCurve2, &local2);
            const bool isNil3 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 2));
            value = (value & 0xFFFFFFu) | !isNil3 * 0x1000000;
            exe::LuaObject_Destruct(&luaObject2, isNil3);
            s32 value3 = 2;
            while (value >> 24 != 0u) {
                local.field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value3));
                exe::LuaObject_Destruct(&luaObject2, 0);
                const float number4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value3 + 1));
                exe::LuaObject_Destruct(&luaObject2, 0);
                local2.field_0 = local.field_0;
                local2.field_4 = number4 * 0.017453292f;
                exe::ModifierCurve_PushBack(modifierCurve2, &local2);
                value3 += 2;
                const bool isNil4 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value3));
                value = (value & 0xFFFFFFu) | !isNil4 * 0x1000000;
                exe::LuaObject_Destruct(&luaObject2, isNil4);
            }
        }
        else {
            local2.field_4 = exe::LuaObject_GetNumber(&luaObject) * 0.017453292f;
            local2.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(&self->field_24, &local2);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(table, &luaObject2, kText_rho)));
    if (exe::LuaObject_IsNil(&luaObject) == 0) {
        if (exe::LuaObject_IsNumber(&luaObject) == 0) {
            const float number5 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 1));
            exe::LuaObject_Destruct(&luaObject2, 0);
            local2.field_4 = number5 * 0.017453292f;
            auto* modifierCurve3 = &self->field_34;
            local2.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(modifierCurve3, &local2);
            const bool isNil5 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 2));
            value = (value & 0xFFFFFFu) | !isNil5 * 0x1000000;
            exe::LuaObject_Destruct(&luaObject2, isNil5);
            s32 value4 = 2;
            while (value >> 24 != 0u) {
                local.field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value4));
                exe::LuaObject_Destruct(&luaObject2, 0);
                const float number6 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value4 + 1));
                exe::LuaObject_Destruct(&luaObject2, 0);
                local2.field_0 = local.field_0;
                local2.field_4 = number6 * 0.017453292f;
                exe::ModifierCurve_PushBack(modifierCurve3, &local2);
                value4 += 2;
                const bool isNil6 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value4));
                value = (value & 0xFFFFFFu) | !isNil6 * 0x1000000;
                exe::LuaObject_Destruct(&luaObject2, isNil6);
            }
        }
        else {
            local2.field_4 = exe::LuaObject_GetNumber(&luaObject) * 0.017453292f;
            local2.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(&self->field_34, &local2);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(table, &luaObject2, kText_zoom)));
    if (exe::LuaObject_IsNil(&luaObject) == 0) {
        if (exe::LuaObject_IsNumber(&luaObject) == 0) {
            const float number7 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 1));
            exe::LuaObject_Destruct(&luaObject2, 0);
            local2.field_4 = number7;
            auto* modifierCurve4 = &self->field_44;
            local2.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(modifierCurve4, &local2);
            const bool isNil7 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 2));
            value = (value & 0xFFFFFFu) | !isNil7 * 0x1000000;
            exe::LuaObject_Destruct(&luaObject2, isNil7);
            s32 value5 = 2;
            while (value >> 24 != 0u) {
                local.field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value5));
                exe::LuaObject_Destruct(&luaObject2, 0);
                const float number8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value5 + 1));
                exe::LuaObject_Destruct(&luaObject2, 0);
                local2.field_0 = local.field_0;
                local2.field_4 = number8;
                exe::ModifierCurve_PushBack(modifierCurve4, &local2);
                value5 += 2;
                const bool isNil8 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value5));
                value = (value & 0xFFFFFFu) | !isNil8 * 0x1000000;
                exe::LuaObject_Destruct(&luaObject2, isNil8);
            }
        }
        else {
            local2.field_4 = exe::LuaObject_GetNumber(&luaObject);
            local2.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(&self->field_44, &local2);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(table, &luaObject2, kText_patterntime)));
    if (exe::LuaObject_IsNil(&luaObject) == 0) {
        if (exe::LuaObject_IsNumber(&luaObject) == 0) {
            const float number9 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 1));
            exe::LuaObject_Destruct(&luaObject2, 0);
            local2.field_4 = number9;
            auto* modifierCurve5 = &self->field_54;
            local2.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(modifierCurve5, &local2);
            const bool isNil9 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, 2));
            u32 value6 = (value & 0xFFFFFFu) | !isNil9 * 0x1000000;
            exe::LuaObject_Destruct(&luaObject2, isNil9);
            s32 value7 = 2;
            while (value6 >> 24 != 0u) {
                local.field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value7));
                exe::LuaObject_Destruct(&luaObject2, 0);
                const float number10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value7 + 1));
                exe::LuaObject_Destruct(&luaObject2, 0);
                local2.field_0 = local.field_0;
                local2.field_4 = number10;
                exe::ModifierCurve_PushBack(modifierCurve5, &local2);
                value7 += 2;
                const bool isNil10 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, &luaObject2, value7));
                value6 = (value6 & 0xFFFFFFu) | !isNil10 * 0x1000000;
                exe::LuaObject_Destruct(&luaObject2, isNil10);
            }
        }
        else {
            local2.field_4 = exe::LuaObject_GetNumber(&luaObject);
            local2.field_0 = 0.0f;
            exe::ModifierCurve_PushBack(&self->field_54, &local2);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(table, &luaObject2, kText_radiuslinearblend)));
    if (exe::LuaObject_IsNumber(&luaObject) != 0) self->thetaLinearC = exe::LuaObject_GetNumber(&luaObject);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(table, &luaObject2, kText_thetalinearblend)));
    if (exe::LuaObject_IsNumber(&luaObject) != 0) self->rhoLinear10 = exe::LuaObject_GetNumber(&luaObject);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(table, &luaObject2, kText_rholinearblend)));
    const bool isNumber = exe::LuaObject_IsNumber(&luaObject);
    if (isNumber) self->field_10 = exe::LuaObject_GetNumber(&luaObject);
    return exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject3, isNumber));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::GoAroundModifier_ParseLua), "auto_script", "GoAroundModifier_ParseLua", GAME_MEMBER(GoAroundModifier_ParseLua)},
};
const bool installed = install(rows);
}  // namespace
}
