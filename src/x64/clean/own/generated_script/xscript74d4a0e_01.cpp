// xscript74d4a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript74d4a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript74d4a0e {
namespace {
// 74D4A0
s32 WreckableClass_ReadLuaFields(VehicleClass* self, char* to) {
    EffectHandle effectHandle2{};
    effectHandle2.luaObject_0.address = addressOf(to);
    auto* luaObject_0 = effectHandle2.luaObject_0.get();
    exe::VehicleClass_ReadLuaFields(self, luaObject_0);
    char local[20]{};
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle2, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject_0, local, kText_ExplosionEfx)), 1);
    auto* acquire2 = (*acquire).get();
    auto* child_138 = self->field_138.get();
    if (child_138 != acquire2) {
        self->field_138.address = addressOf(acquire2);
        hold(acquire2);
        if (child_138 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_138->field_4}) == 0) callVirtual(child_138, 0);
    }
    auto* luaObject_02 = effectHandle2.luaObject_0.get();
    char* result{};
    if (!luaObject_02) {
        result = luaObject_02;
    }
    else {
        result = call<char*>(imported(kImport_InterlockedDecrement), 0, {luaObject_02 + 4});
        if (!result) result = callVirtual<char*>(luaObject_02, 0);
        effectHandle2.luaObject_0.address = 0;
    }
    exe::LuaObject_Destruct(local, result);
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByName(luaObject_0, local, kText_Wreck));
    exe::LuaObject_Destruct(local, isNil);
    if (!isNil) {
        String string{};
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject_0, local, kText_Wreck)));
        self->length = exe::WreckClass_GetOrCreateActivated(&string);
        auto* characters = string.characters.get();
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        }
        exe::LuaObject_Destruct(local, characters);
    }
    else {
        self->length = 0;
    }
    const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(luaObject_0, local, kText_Smoke));
    const s32 destruct = exe::LuaObject_Destruct(local, isInteger);
    if (!isInteger) return destruct;
    EffectHandle effectHandle{};
    char local2[20]{};
    auto* acquire3 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject_0, local2, kText_Smoke)), 1);
    auto* acquire32 = (*acquire3).get();
    auto* child_14C = self->field_14C.get();
    if (child_14C != acquire32) {
        self->field_14C.address = addressOf(acquire32);
        hold(acquire32);
        if (child_14C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_14C->field_4}) == 0) callVirtual(child_14C, 0);
    }
    auto* luaObject_03 = effectHandle.luaObject_0.get();
    char* result2{};
    if (!luaObject_03) {
        result2 = luaObject_03;
    }
    else {
        result2 = call<char*>(imported(kImport_InterlockedDecrement), 0, {luaObject_03 + 4});
        if (!result2) result2 = callVirtual<char*>(luaObject_03, 0);
        effectHandle.luaObject_0.address = 0;
    }
    const s32 destruct2 = exe::LuaObject_Destruct(local2, result2);
    return destruct2;
}

// 74FB30
void MissionLuaVariant_InitTag6(MissionLuaVariant* self) {
    exe::variant_clear(self);
    self->field_4 = 6;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::WreckableClass_ReadLuaFields), "auto_script", "WreckableClass_ReadLuaFields", GAME_MEMBER(WreckableClass_ReadLuaFields)},
    {EXE_ROW(fn::script::BSP_MissionLuaVariant_InitTag6), "auto_script", "MissionLuaVariant_InitTag6", GAME_MEMBER(MissionLuaVariant_InitTag6)},
};
extern "C" const x32::Fn k3a_0074FB30 = GAME_MEMBER(MissionLuaVariant_InitTag6); extern "C" void k3_0074FB30(x32::Cpu& c) { k3a_0074FB30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
