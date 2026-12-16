// xscript74fbb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript74fbb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript74fbb0e {
namespace {
// 74FC40
void LuaTrigger_Destruct(LuaTrigger* self) {
    self->table = kTable_LuaTrigger;
    self->field_28.destroy();
    self->field_1C.destroy();
    exe::TickSubnode_BaseCleanup(self);
}

// 74FCD0
bool Stub_ArgIsOne(s32 value) {
    return value == 1;
}

// 74FDD0
void LuaTrigger_FireCallback(LuaTrigger* self) {
    LuaVariantVector luaVariantVector{};
    luaVariantVector.data = 0;
    luaVariantVector.size = 0;
    luaVariantVector.capacity = 0;
    struct { MissionLua part; u8 rest[16]; } missionLua_{};
    MissionLua& missionLua = missionLua_.part;
    exe::LuaVariantVector_PushBack(&luaVariantVector, exe::variant_construct_entity(&missionLua, self->field_4->field_28));
    exe::variant_destruct(&missionLua);
    struct { MissionLuaVariant part; u8 rest[12]; } missionLuaVariant_{};
    MissionLuaVariant& missionLuaVariant = missionLuaVariant_.part;
    exe::MissionLuaVariant_InitializeRaw20(&missionLuaVariant);
    if (self->field_24 == 0) {
        exe::variant_clear(&missionLuaVariant);
        missionLuaVariant.field_4 = 6;
    }
    else {
        exe::variant_set_string(&missionLuaVariant, &self->field_1C);
    }
    exe::LuaVariantVector_PushBack(&luaVariantVector, &missionLuaVariant);
    exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, &self->field_28, &luaVariantVector, 0, -1);
    callVirtual(self, 4 /* stub */);
    exe::variant_destruct(&missionLuaVariant);
    exe::LuaVariantVector_Resize(&luaVariantVector, 0);
    exe::free(luaVariantVector.data);
}

// 74FEE0
ProximityTrigger* ProximityTrigger_Construct(ProximityTrigger* self, u32 arg1, s32 arg2, float x3, float x4, float x5, float x6, float x7) {
    self->rangeSq48 = 0;
    self->timer4c = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_18 = 2;
    self->field_11 = 1;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_14 = 1;
    auto* object = as<Object_11>(self->items_30);
    object->field_0 = kTable_EntityWarning;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    self->kind = kTable_ProximityTrigger;
    object->field_0 = kTable_ProximityTrigger_;
    at<u16>(&self->field_44, 0) = u16(arg1);
    auto* commandTarget = &self->field_44;
    commandTarget->unitId = u16(arg1 >> 16);
    commandTarget->unit = arg2;
    commandTarget->place = x3;
    commandTarget->field_C = x4;
    commandTarget->field_10 = x5;
    commandTarget->radius = x6;
    self->field_5C = x7 * x7;
    if (commandTarget->isUnit != 0) exe::Observer_RegisterPair(exe::CommandTarget_ResolveObject(commandTarget), object);
    return self;
}

// 74FFD0
ProximityTrigger* function_74FFD0(ProximityTrigger* self, u32 arg1) {
    auto* proximityTrigger = advance(self, -48);
    exe::ProximityTrigger_DestructBody(proximityTrigger);
    if (arg1 & 1) exe::free_BF65AC(proximityTrigger);
    return proximityTrigger;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaTrigger_Destruct), "auto_script", "LuaTrigger_Destruct", GAME_MEMBER(LuaTrigger_Destruct)},
    {EXE_ROW(fn::script::Stub_ArgIsOne), "auto_script", "Stub_ArgIsOne", GAME_STDCALL(Stub_ArgIsOne)},
    {EXE_ROW(fn::script::BSP_LuaTrigger_FireCallback), "auto_script", "LuaTrigger_FireCallback", GAME_MEMBER(LuaTrigger_FireCallback)},
    {EXE_ROW(fn::other::BSP_ProximityTrigger_Construct), "auto_script", "ProximityTrigger_Construct", GAME_MEMBER(ProximityTrigger_Construct)},
    {EXE_ROW(fn::script::function_74FFD0), "auto_script", "function_74FFD0", GAME_MEMBER(function_74FFD0)},
};
extern "C" const x32::Fn k3a_0074FC40 = GAME_MEMBER(LuaTrigger_Destruct); extern "C" void k3_0074FC40(x32::Cpu& c) { k3a_0074FC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074FDD0 = GAME_MEMBER(LuaTrigger_FireCallback); extern "C" void k3_0074FDD0(x32::Cpu& c) { k3a_0074FDD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074FEE0 = GAME_MEMBER(ProximityTrigger_Construct); extern "C" void k3_0074FEE0(x32::Cpu& c) { k3a_0074FEE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
