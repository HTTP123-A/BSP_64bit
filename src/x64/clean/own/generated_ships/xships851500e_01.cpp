// xships851500e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships851500e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships851500e {
namespace {
// 851500
s32 StationaryClass_CreateEntity(StationaryClass* self) {
    auto* new_ = exe::operator_new(428);
    std::memset(new_, 0, 428u);
    s32 construct{};
    if (!new_) {
        construct = 0;
    }
    else {
        construct = exe::StationaryProp_Construct(new_);
    }
    exe::stationary_apply_class(construct, self);
    return construct;
}

// 851CB0
// to polish: 6 places without a name
Object_4* StationaryClass_GetOrCreate(StationaryClass* self) {
    auto* result = exe::function_851B40(game::exe::var::data::data_F87550, self);
    auto* result2 = (*result).get();
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    if (!result2) {
        exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject, 40));
        exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_StationaryClass);
        exe::LuaObject_GetByNativeString(advance(&luaObject, 20), &luaObject, self);
        result2 = as<Object_4>(allocate(60u));
        if (!result2) {
            result2 = nullptr;
        }
        else {
            result2->table = kTable_StationaryClass;
            result2->field_8.length = 0;
            result2->field_8.characters.address = 0;
            result2->field_10 = 0;
            result2->field_14 = 0;
            result2->field_28 = 0;
            result2->field_18 = 0;
            result2->field_1C = 0;
            result2->field_4 = 15.0f;
            result2->field_38 = -1;
        }
        auto* string = &result2->field_8;
        string->assign(*as<String>(self));
        callVirtual(result2, 2, {&luaObject});
        (*exe::function_851B40(game::exe::var::data::data_F87550, self)).address = addressOf(result2);
        exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, callVirtual<s32>(result2, 4))));
    }
    callVirtual(result2, 3);
    return result2;
}

// 852210
void UnitInstance_CreateMotionControllerVariantB(SubmarineUnit* self) {
    auto* allocate2 = as<UnitController>(allocate(924u));
    Object_8* constructVariantB{};
    if (!allocate2) {
        constructVariantB = nullptr;
    }
    else {
        constructVariantB = exe::UnitController_ConstructVariantB(allocate2, self);
    }
    self->field_1018.address = addressOf(constructVariantB);
    self->field_1210.address = 0;
    auto* result = exe::function_C31DC0(constructVariantB->field_2C);
    while (result) {
        if (exe::function_C32450(result) & 2) {
            self->field_1210.address = addressOf(result);
            return;
        }
        result = result->field_208.get();
    }
}

// 852FC0
s32 function_852FC0(SubmarineUnit* self) {
    return self->field_1268;
}

// 853010
SubmarineUnit* function_853010(SubmarineUnit* self, u32 arg1) {
    auto* submarineUnit = advance(self, -36);
    exe::SubmarineUnit_Destruct(submarineUnit);
    if (arg1 & 1) exe::free(submarineUnit);
    return submarineUnit;
}

// 853020
SubmarineUnit* function_853020(SubmarineUnit* self, u32 arg1) {
    auto* submarineUnit = advance(self, -1836);
    exe::SubmarineUnit_Destruct(submarineUnit);
    if (arg1 & 1) exe::free(submarineUnit);
    return submarineUnit;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::StationaryClass_CreateEntity), "auto_ships", "StationaryClass_CreateEntity", GAME_MEMBER(StationaryClass_CreateEntity)},
    {EXE_ROW(fn::other::BSP_StationaryClass_GetOrCreate), "auto_ships", "StationaryClass_GetOrCreate", GAME_MEMBER(StationaryClass_GetOrCreate)},
    {EXE_ROW(fn::ships::UnitInstance_CreateMotionControllerVariantB), "auto_ships", "UnitInstance_CreateMotionControllerVariantB", GAME_MEMBER(UnitInstance_CreateMotionControllerVariantB)},
    {EXE_ROW(fn::ships::function_852FC0), "auto_ships", "function_852FC0", GAME_MEMBER(function_852FC0)},
    {EXE_ROW(fn::ships::function_853010), "auto_ships", "function_853010", GAME_MEMBER(function_853010)},
    {EXE_ROW(fn::ships::function_853020), "auto_ships", "function_853020", GAME_MEMBER(function_853020)},
};
extern "C" const x32::Fn k3a_00851CB0 = GAME_MEMBER(StationaryClass_GetOrCreate); extern "C" void k3_00851CB0(x32::Cpu& c) { k3a_00851CB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
