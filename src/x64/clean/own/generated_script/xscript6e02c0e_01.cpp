// xscript6e02c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6e02c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6e02c0e {
namespace {
// 6E02C0
LuaObject* MultipleBombPlatformClass_ReadLuaFields(BSP* self, LuaObject* luaObject) {
    exe::BombPlatformClass_ReadLuaFields(self, luaObject);
    self->field_188 = 0;
    struct { LuaObject part; u8 rest[12]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject4, kText_Platforms);
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    struct { LuaObject part; u8 rest[12]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_Assign(&luaObject2, exe::LuaObject_ArgumentAt(&luaObject4, &luaObject3, 1)));
    auto* destruct = exe::LuaObject_Destruct(&luaObject3, isNil);
    struct { LuaObject part; u8 rest[12]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    if (!isNil) {
        s32 value = 1;
        bool isNil2{};
        do {
            auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&luaObject2, &luaObject5, kText_platform));
            if (self->field_188 < 40) at<s32>(self, self->field_188++ * 4 + 232) = addressOf(integer);
            else x32::glog("device classes: a MultiBombPlatform holds 40 Platforms, number %d is left out", value);   // memreview: their count and the end of the class follow
            exe::LuaObject_Destruct(&luaObject5, integer);
            ++value;
            isNil2 = exe::LuaObject_IsNil(exe::LuaObject_Assign(&luaObject2, exe::LuaObject_ArgumentAt(&luaObject4, &luaObject3, value)));
            destruct = exe::LuaObject_Destruct(&luaObject3, isNil2);
        } while (!isNil2);
    }
    return exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject2, destruct));
}

// 6E1BE0
void BombClass_ReadLuaFields(BombClass* self, LuaObject* luaObject) {
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(luaObject);
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    exe::BulletClass_ReadLuaFields(self, luaObject_0);
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_TimeOutEfx), 0), 1);
    auto* acquire2 = (*acquire).get();
    auto* child_D4 = self->field_D4.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_D4 != acquire2) {
        self->field_D4.address = addressOf(acquire2);
        hold(acquire2);
        if (child_D4 && call<s32>(u32(global_CE2220), 0, {&child_D4->field_4}) == 0) callVirtual(child_D4, 0);
    }
    auto* luaObject_02 = effectHandle.luaObject_0.get();
    LuaObject* result{};
    if (!luaObject_02) {
        result = luaObject_02;
    }
    else {
        result = call<LuaObject*>(u32(global_CE2220), 0, {&luaObject_02->kind});
        if (!result) result = callVirtual<LuaObject*>(luaObject_02, 0);
        effectHandle.luaObject_0.address = 0;
    }
    exe::LuaObject_Destruct(&luaObject2, result);
}

// 6E6210
s32 Skill_FromCrewLevel(Skill* self) {
    if (!self) return g_E188A8->field_1FE4 != 0;
    if (self == pointer<Skill>(0x1)) return (g_E188A8->field_1FE4 != 0) * 2 + 1;
    if (self != pointer<Skill>(0x2)) return (self == pointer<Skill>(0x3)) * 4 + 1;
    return (g_E188A8->field_1FE4 != 0) * 2 + 2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::MultipleBombPlatformClass_ReadLuaFields), "auto_script", "MultipleBombPlatformClass_ReadLuaFields", GAME_MEMBER(MultipleBombPlatformClass_ReadLuaFields)},
    {EXE_ROW(fn::weapons::BSP_BombClass_ReadLuaFields), "auto_script", "BombClass_ReadLuaFields", GAME_MEMBER(BombClass_ReadLuaFields)},
    {EXE_ROW(fn::units::skillOfCrew), "auto_script", "Skill_FromCrewLevel", GAME_MEMBER(Skill_FromCrewLevel)},
};
extern "C" const x32::Fn k3a_006E1BE0 = GAME_MEMBER(BombClass_ReadLuaFields); extern "C" void k3_006E1BE0(x32::Cpu& c) { k3a_006E1BE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
