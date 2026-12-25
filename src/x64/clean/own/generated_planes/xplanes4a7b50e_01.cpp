// xplanes4a7b50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes4a7b50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/scene/property_or_zero.h"

namespace game::xplanes4a7b50e {
namespace {
// 4A7B50
PlanePart* PlanePart_Construct(PlanePart* self, PlanePartClass* planePartClass) {
    exe::ClassEntity37_ConstructBase(self);
    self->field_0 = kTable_PlanePart;
    self->field_10 = kTable_PlanePart_;
    self->field_24 = kTable_PlanePart__;
    self->pointEffect_188.address = 0;
    self->planePartClass_170.address = addressOf(planePartClass);
    self->field_C4 = 63;
    self->field_18C = 1.0f;
    return self;
}

// 4A7C10
// to polish: 2 places without a name
void PlanePartClass_Destruct(PlanePartClass* self) {
    self->field_0 = kTable_PlanePartClass;
    auto* child_60 = self->field_60.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_60) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_60, 4)}) == 0) callVirtual(child_60, 0);
        self->field_60.address = 0;
    }
    auto* child_5C = self->field_5C.get();
    if (child_5C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_5C, 4)}) == 0) callVirtual(child_5C, 0);
        self->field_5C.address = 0;
    }
    exe::NamedClassBase_Destroy(self);
}

// 4A7CB0
PlanePart* PlanePartClass_CreateInstance(PlanePartClass* self) {
    auto* new_ = exe::operator_new(400);
    std::memset(new_, 0, 400u);
    if (!new_) return nullptr;
    return exe::PlanePart_Construct(new_, self);
}

// 4A82C0
void PlanePart_Destruct(PlanePart* self, s32 extra) {
    self->field_0 = kTable_PlanePart;
    self->field_10 = kTable_PlanePart_;
    self->field_24 = kTable_PlanePart__;
    auto* pointEffect_188 = self->pointEffect_188.get();
    if (pointEffect_188) {
        exe::PointEffect_StopChildren(pointEffect_188);
        pointEffect_188->field_9 = 1;
    }
    auto* pointEffect_1882 = self->pointEffect_188.get();
    if (pointEffect_1882) {
        letGo(pointEffect_1882);
        self->pointEffect_188.address = 0;
    }
    exe::ClassEntity37_DestructBase(self, extra);
}

// 4A8670
void function_4A8670() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4A8710
s32 function_4A8710(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::function_4A85E0(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 4A9790
GameClassRegistry* GameClassRegistry_Construct(GameClassRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_GameClassRegistry;
    auto* allocateNode = exe::STL_ClassKeyTree_AllocateNode();
    object->field_4.address = addressOf(allocateNode);
    allocateNode->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 4A9960
// to polish: 6 places without a name
NamedClassBase* PlanePartClass_LoadFromGlobals(PlanePartClass* self) {
    auto* result = exe::function_4A95F0(exe::GameClassRegistry_GetSingleton(self) + 4, self);
    auto* result2 = (*result).get();
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    if (!result2) {
        exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject, 40));
        exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_PlanePartClass);
        s32 value_4 = self->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_E187C0;
        exe::LuaObject_GetByName(advance(&luaObject, 20), &luaObject, value_4);
        result2 = as<NamedClassBase>(allocate(100u));
        if (!result2) {
            result2 = nullptr;
        }
        else {
            exe::NamedClassBase_Construct(result2);
            result2->table = kTable_PlanePartClass;
            result2->field_5C = 0;
            result2->field_60 = 0;
        }
        auto* string = &result2->field_4;
        string->assign(*as<String>(self));
        callVirtual(result2, 1 /* ReadLua */, {&luaObject});
        auto* result3 = exe::function_4A95F0(exe::GameClassRegistry_GetSingleton(0) + 4, self);
        (*result3).address = addressOf(result2);
        exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, result3)));
    }
    callVirtual(result2, 3);
    return result2;
}

// 4B4940
void Game_SetCameraNearPlane(Game* self, float x1) {
    auto* camera = self->camera.get();
    if (camera) exe::Camera_SetNearPlane(camera, x1);
}

// 4BEAD0
Unit* Unit_CastIfClassFlag0F(Unit* self) {
    if (self && callVirtual<bool>(self, 23, {15})) return self;
    return nullptr;
}

// 4CF620
void function_4CF620() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4E6BC0
void SceneSquadron_RegisterStock(SceneSquadron* self) {
    auto* find = ::scene::orZero(exe::ScenePropertyBag_Find(self, kText_Type), "Type");
    auto* vehicleClass_C = find->vehicleClass_C.get();
    if (!vehicleClass_C) return;                                            // memreview: a squadron without a Type has no stock
    auto* find2 = ::scene::orZero(exe::ScenePropertyBag_Find(self, kText_Party), "Party");
    exe::VehicleClass_MarkPartyRequired(vehicleClass_C, find2->vehicleClass_C);
    exe::SceneEntity_RegisterHiddenStockUnit(g_E18680, vehicleClass_C);
}

// ---- functions whose arguments come in registers
void enter_4A82C0(Cpu& c) { enterPrivate(c, 0, [&] { return PlanePart_Destruct(incoming<PlanePart*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlanePart_Construct), "auto_planes", "PlanePart_Construct", GAME_MEMBER(PlanePart_Construct)},
    {EXE_ROW(fn::planes::PlanePartClass_Destruct), "auto_planes", "PlanePartClass_Destruct", GAME_MEMBER(PlanePartClass_Destruct)},
    {EXE_ROW(fn::planes::PlanePartClass_CreateInstance), "auto_planes", "PlanePartClass_CreateInstance", GAME_MEMBER(PlanePartClass_CreateInstance)},
    {s32(game::exe::fn::planes::BSP_PlanePart_Destruct), "auto_planes", "PlanePart_Destruct", enter_4A82C0},
    {EXE_ROW(fn::planes::function_4A8670), "auto_planes", "function_4A8670", GAME_STDCALL(function_4A8670)},
    {EXE_ROW(fn::planes::function_4A8710), "auto_planes", "function_4A8710", GAME_STDCALL(function_4A8710)},
    {EXE_ROW(fn::planes::GameClassRegistry_Construct), "auto_planes", "GameClassRegistry_Construct", GAME_MEMBER(GameClassRegistry_Construct)},
    {EXE_ROW(fn::planes::BSP_PlanePartClass_LoadFromGlobals), "auto_planes", "PlanePartClass_LoadFromGlobals", GAME_MEMBER(PlanePartClass_LoadFromGlobals)},
    {EXE_ROW(fn::planes::BSP_Game_SetCameraNearPlane), "auto_planes", "Game_SetCameraNearPlane", GAME_MEMBER(Game_SetCameraNearPlane)},
    {EXE_ROW(fn::other::BSP_Unit_CastIfClassFlag0F), "auto_planes", "Unit_CastIfClassFlag0F", GAME_MEMBER(Unit_CastIfClassFlag0F)},
    {EXE_ROW(fn::planes::fn_4CF620), "auto_planes", "function_4CF620", GAME_STDCALL(function_4CF620)},
    {EXE_ROW(fn::ai::BSP_SceneSquadron_RegisterStock), "auto_planes", "SceneSquadron_RegisterStock", GAME_MEMBER(SceneSquadron_RegisterStock)},
};
extern "C" const x32::Fn k3a_004A9960 = GAME_MEMBER(PlanePartClass_LoadFromGlobals); extern "C" void k3_004A9960(x32::Cpu& c) { k3a_004A9960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A7B50 = GAME_MEMBER(PlanePart_Construct); extern "C" void k3_004A7B50(x32::Cpu& c) { k3a_004A7B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B4940 = GAME_MEMBER(Game_SetCameraNearPlane); extern "C" void k3_004B4940(x32::Cpu& c) { k3a_004B4940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BEAD0 = GAME_MEMBER(Unit_CastIfClassFlag0F); extern "C" void k3_004BEAD0(x32::Cpu& c) { k3a_004BEAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CF620 = GAME_STDCALL(function_4CF620); extern "C" void k3_004CF620(x32::Cpu& c) { k3a_004CF620(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004A82C0 = &::game::xplanes4a7b50e::enter_4A82C0; extern "C" void k3_004A82C0(x32::Cpu& c) { k3a_004A82C0(c); }   // K3 direct target (batch 6: adapter of this module)
