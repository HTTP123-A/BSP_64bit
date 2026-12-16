// xscript6e9c50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6e9c50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6e9c50e {
namespace {
// 6E9C50
void BulletClasses_ReloadFromLua() {
    struct { Object_1 part; u8 rest[16]; } local_{};
    Object_1& local = local_.part;
    local.field_4.address = 0;
    local.field_8 = 0;
    local.field_C = 0;
    exe::LuaObject_Destruct(&local.field_50, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(advance(g_E188A8.get(), 6668), &local.field_50), &local.field_28, kText_Bullets));
    exe::LuaObject_Construct(&local.field_14);
    exe::LuaObject_Construct(&local.field_3C);
    exe::LuaObject_IterateFirst(&local.field_28, &local.field_14, &local.field_3C);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    while (!exe::LuaObject_IsUnbound(&local.field_14)) {
        const bool isBoolean = exe::LuaObject_IsBoolean(exe::LuaObject_GetByName(&local.field_3C, &luaObject, kText_Got));
        exe::LuaObject_Destruct(&luaObject, isBoolean);
        if (!isBoolean) {
            local.field_10 = exe::LuaObject_GetInteger(&local.field_14);
            exe::function_442190(&local, &local.field_10);
        }
        exe::LuaObject_IterateNext(&local.field_28, &local.field_14, &local.field_3C);
    }
    auto* result = exe::function_415450(&local);
    u32 value = 0u;
    u32 local2[11]{};
    while (value < addressOf(result)) {
        auto* child_4 = local.field_4.get();
        if (!child_4 || value >= u32(local.field_8 - s32(addressOf(child_4)) >> 2)) child_4 = local.field_4.get();
        exe::String_FormatBuffer2A(local2, kText_Bullets_d_nil, child_4[s32(value)]);
        exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, local2, 0, 0, 2);
        ++value;
        result = exe::function_415450(&local);
    }
    exe::LuaObject_Destruct(&local.field_28, exe::LuaObject_Destruct(&local.field_14, exe::LuaObject_Destruct(&local.field_3C, result)));
    auto* child_42 = local.field_4.get();
    if (child_42) exe::free(child_42);
}

// 6EB4A0
LuaObject* CargoClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    exe::ShipClass_ReadLuaFields(self, luaObject);
    auto* singleton = exe::GameSettings_GetSingleton(0);
    auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(singleton);
    const s32 value_34 = shipTuningBlock->field_34;
    self->field_56C = value_34;
    self->field_568 = value_34;
    self->field_564 = value_34;
    self->field_560 = value_34;
    auto* shipTuningBlock2 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton));
    self->field_570 = shipTuningBlock2->field_30;
    self->field_809 = 0;
    self->isHeavyCruiser = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject2, kText_SubType);
    LuaObject* isString = pointer<LuaObject>(exe::LuaObject_IsString(&luaObject2));
    String string{};
    if (u8(addressOf(isString)) != 0) {
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject2));
        self->isHeavyCruiser = exe::NativeString_EqualsCStringInsensitive(&string, kText_Junk);
        isString = pointer<LuaObject>(exe::NativeString_EqualsCStringInsensitive(&string, kText_TroopTransport));
        auto* characters = string.characters.get();
        self->field_809 = addressOf(isString);
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters);
            isString = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value, 1);
        }
    }
    return exe::LuaObject_Destruct(&luaObject2, isString);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BulletClasses_ReloadFromLua), "auto_script", "BulletClasses_ReloadFromLua", GAME_STDCALL(BulletClasses_ReloadFromLua)},
    {EXE_ROW(fn::script::CargoClass_ReadLuaFields), "auto_script", "CargoClass_ReadLuaFields", GAME_MEMBER(CargoClass_ReadLuaFields)},
};
extern "C" const x32::Fn k3a_006E9C50 = GAME_STDCALL(BulletClasses_ReloadFromLua); extern "C" void k3_006E9C50(x32::Cpu& c) { k3a_006E9C50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
