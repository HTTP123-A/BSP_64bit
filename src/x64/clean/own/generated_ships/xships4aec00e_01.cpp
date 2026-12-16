// xships4aec00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4aec00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4aec00e {
namespace {
// 4AEC00
// to polish: 7 places without a name
Object_3* ShipPartClass_LoadFromGlobals(ShipPartClass* self) {
    auto* result = exe::function_4AE7F0(exe::ShipPartClassRegistry_GetSingleton(self) + 4, self);
    auto* result2 = (*result).get();
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    if (!result2) {
        exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject, 40));
        exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_ShipPartClass);
        s32 value_4 = self->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_E187EC;
        exe::LuaObject_GetByName(advance(&luaObject, 20), &luaObject, value_4);
        auto* allocate2 = as<ShipPartClass>(allocate(92u));
        if (!allocate2) {
            result2 = nullptr;
        }
        else {
            result2 = exe::ShipPartClass_Construct(allocate2);
        }
        auto* string = as<String>(advance(result2, 4));
        string->assign(*as<String>(self));
        callVirtual(result2, 1, {&luaObject});
        auto* result3 = exe::function_4AE7F0(exe::ShipPartClassRegistry_GetSingleton(0) + 4, self);
        (*result3).address = addressOf(result2);
        exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, result3)));
    }
    callVirtual(result2, 3);
    return result2;
}

// 4B11A0
SoldierRegistry* SoldierRegistry_Construct(SoldierRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_SoldierRegistry;
    auto* allocateBlankNode = exe::STL_SoldierRegistry_AllocateBlankNode();
    object->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 4B1210
void SoldierRegistry_Destroy(SoldierRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::STL_SoldierRegistry_EraseRange(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    g_E187F0 = 0;
    self->field_0 = kText_A;
}

// 4B12A0
SoldierClass* SoldierClass_Construct(SoldierClass* self) {
    exe::NamedClassBase_Construct(self);
    auto* object = &self->field_28;
    self->field_0 = kTable_SoldierClass;
    auto* allocateBlankNode = exe::STL_StringFloatMap_AllocateBlankNode();
    object->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 4C14C0
s32* DiagnosticSink_GetOrCreate() {
    auto* global_109CF14 = g_109CF14.get();
    if (global_109CF14) return global_109CF14;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_109CF14) {
        auto* allocate2 = as<s32>(allocate(4u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            *allocate2 = kTable_DiagnosticSink;
        }
        g_109CF14.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_109CF14);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* global_109CF142 = g_109CF14.get();
    return global_109CF142;
}

// 4C8CD0
s32 function_4C8CD0(s32 arg1, s32 arg2, s32 arg3) {
    exe::TMPL_RefPtrRange_Copy(arg1, arg2, arg3);
    return arg3 + (arg2 - arg1 >> 2) * 4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipPartClass_LoadFromGlobals), "auto_ships", "ShipPartClass_LoadFromGlobals", GAME_MEMBER(ShipPartClass_LoadFromGlobals)},
    {EXE_ROW(fn::ships::SoldierRegistry_Construct), "auto_ships", "SoldierRegistry_Construct", GAME_MEMBER(SoldierRegistry_Construct)},
    {EXE_ROW(fn::ships::SoldierRegistry_Destroy), "auto_ships", "SoldierRegistry_Destroy", GAME_MEMBER(SoldierRegistry_Destroy)},
    {EXE_ROW(fn::units::soldierClass), "auto_ships", "SoldierClass_Construct", GAME_MEMBER(SoldierClass_Construct)},
    {EXE_ROW(fn::ships::BSP_DiagnosticSink_GetOrCreate), "auto_ships", "DiagnosticSink_GetOrCreate", GAME_STDCALL(DiagnosticSink_GetOrCreate)},
    {EXE_ROW(fn::ships::fn_4C8CD0), "auto_ships", "function_4C8CD0", GAME_CDECL(function_4C8CD0)},
};
extern "C" const x32::Fn k3a_004AEC00 = GAME_MEMBER(ShipPartClass_LoadFromGlobals); extern "C" void k3_004AEC00(x32::Cpu& c) { k3a_004AEC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C14C0 = GAME_STDCALL(DiagnosticSink_GetOrCreate); extern "C" void k3_004C14C0(x32::Cpu& c) { k3a_004C14C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C8CD0 = GAME_CDECL(function_4C8CD0); extern "C" void k3_004C8CD0(x32::Cpu& c) { k3a_004C8CD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
