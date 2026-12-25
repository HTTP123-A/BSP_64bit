// xshared47b3c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared47b3c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared47b3c0e {
namespace {
// 47B3C0
// to polish: 6 places without a name
Object_4* VehicleVisualClass_GetOrCreate(VehicleVisualClass* self) {
    if (!self) return nullptr;                                             // memreview: a vehicle class whose Type is none (964790 said so in the log)
    Object_2 local{};
    local.vehicleVisualClass_0.address = addressOf(self);
    auto* index = exe::VehicleVisualClassRegistry_Index(exe::VehicleVisualClassRegistry_GetSingleton(self) + 4, &local);
    auto* index2 = (*index).get();
    if (index2) return index2;
    auto* allocate2 = as<VehicleVisualClass>(allocate(44u));
    local.vehicleVisualClass_4.address = addressOf(allocate2);
    Object_4* result{};
    if (!allocate2) {
        result = nullptr;
    }
    else {
        result = exe::VehicleVisualClass_ConstructFromVehicleClass(allocate2, self);
    }
    (*exe::VehicleVisualClassRegistry_Index(exe::VehicleVisualClassRegistry_GetSingleton(0) + 4, &local)).address = addressOf(result);
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject, 40));
    exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_VehicleClass);
    exe::LuaObject_ArgumentAt(advance(&luaObject, 20), &luaObject, self->field_70);
    exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, callVirtual<s32>(result, 1, {&luaObject}))));
    return result;
}

// 47B780
s32 function_47B780() {
    return kText_GamePath;
}

// 47B790
s32 path_class_kind() {
    return 18;
}

// 47B960
s32 opaque_word_at_08(BSP* self) {
    return self->field_8;
}

// 47B9D0
s32 function_47B9D0(Object_6* self, s32 arg1) {
    self->field_174 = arg1;
    return arg1;
}

// 47C120
void SoldierGlobals_ClearSingletonPointer(SoldierGlobals* self) {
    g_F87544 = 0;
    self->shadowClipDistance = kText_A;
}

// 480BE0
void scene_disable_if_byte5c_clear(BSP* self) {
    if (self->field_5C == 0) exe::SceneNode_Enable(self, 0);
}

// 483E90
void function_483E90(s32 arg1, Object_8* child_02, s32 arg3, Object_8* object, s32* to) {
    for (;;) {
        checked::checkIteratorOwner(arg1, arg3);
        if (child_02 == object) return;
        ++*to;
        checked::checkIteratorNode(arg1, addressOf(child_02));
        child_02 = child_02->field_0.get();
    }
}

// 488B80
Object_9* function_488B80(Object_9* self, Object_10* object) {
    self->field_0 = 0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    checked::checkIterator(object->field_0 != 0);
    self->field_0 = object->field_0;
    return self;
}

// 489C40
s32 function_489C40(World* self, s32 arg1) {
    Object_12 local{};
    local.field_0.address = 0;
    local.field_4.address = 0;
    exe::World_BorderZoneAtPoint(self, arg1, &local);
    checked::checkIteratorNode(local.field_0.address, local.field_4.address);
    return local.field_4->field_8;
}

// 489E60
NamedClassBase* NamedClassBase_Construct(NamedClassBase* self) {
    self->field_0 = kTable_NamedClassBase;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    return self;
}

// 48CE70
Object_16* function_48CE70(Object_16* self) {
    self->field_4 = exe::function_485410();
    self->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_VehicleVisualClass_GetOrCreate), "auto_mixed", "VehicleVisualClass_GetOrCreate", GAME_MEMBER(VehicleVisualClass_GetOrCreate)},
    {EXE_ROW(fn::mixed::function_47B780), "auto_mixed", "function_47B780", GAME_STDCALL(function_47B780)},
    {EXE_ROW(fn::mixed::path_class_kind), "auto_mixed", "path_class_kind", GAME_STDCALL(path_class_kind)},
    {EXE_ROW(fn::mixed::opaque_word_at_08), "auto_mixed", "opaque_word_at_08", GAME_MEMBER(opaque_word_at_08)},
    {EXE_ROW(fn::mixed::function_47B9D0), "auto_mixed", "function_47B9D0", GAME_MEMBER(function_47B9D0)},
    {EXE_ROW(fn::mixed::SoldierGlobals_ClearSingletonPointer), "auto_mixed", "SoldierGlobals_ClearSingletonPointer", GAME_MEMBER(SoldierGlobals_ClearSingletonPointer)},
    {EXE_ROW(fn::mixed::scene_disable_if_byte5c_clear), "auto_mixed", "scene_disable_if_byte5c_clear", GAME_MEMBER(scene_disable_if_byte5c_clear)},
    {EXE_ROW(fn::mixed::function_483E90), "auto_mixed", "function_483E90", GAME_CDECL(function_483E90)},
    {EXE_ROW(fn::shared::fn_488B80), "auto_mixed", "function_488B80", GAME_MEMBER(function_488B80)},
    {EXE_ROW(fn::border::exitAt), "auto_mixed", "function_489C40", GAME_MEMBER(function_489C40)},
    {EXE_ROW(fn::other::NamedClassBase_Construct_00489E60), "auto_mixed", "NamedClassBase_Construct", GAME_MEMBER(NamedClassBase_Construct)},
    {EXE_ROW(fn::shared::fn_48CE70), "auto_mixed", "function_48CE70", GAME_MEMBER(function_48CE70)},
};
extern "C" const x32::Fn k3a_0047B3C0 = GAME_MEMBER(VehicleVisualClass_GetOrCreate); extern "C" void k3_0047B3C0(x32::Cpu& c) { k3a_0047B3C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00488B80 = GAME_MEMBER(function_488B80); extern "C" void k3_00488B80(x32::Cpu& c) { k3a_00488B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00489C40 = GAME_MEMBER(function_489C40); extern "C" void k3_00489C40(x32::Cpu& c) { k3a_00489C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00489E60 = GAME_MEMBER(NamedClassBase_Construct); extern "C" void k3_00489E60(x32::Cpu& c) { k3a_00489E60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
