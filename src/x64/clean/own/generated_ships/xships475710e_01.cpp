// xships475710e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships475710e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships475710e {
namespace {
// 475710
// to polish: 6 places without a name
NamedClassBase* BuoyClass_GetOrCreate(BuoyClass* self) {
    auto* index = exe::BuoyClassRegistry_Index(&exe::BuoyClassRegistry_GetSingleton(self)->field_4, self);
    auto* index2 = (*index).get();
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    if (!index2) {
        exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject, 40));
        exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_BuoyClass);
        s32 value_4 = self->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_E1869C;
        exe::LuaObject_GetByName(advance(&luaObject, 20), &luaObject, value_4);
        index2 = as<NamedClassBase>(allocate(40u));
        if (!index2) {
            index2 = nullptr;
        }
        else {
            exe::NamedClassBase_Construct(index2);
            index2->table = kText__0AG;
        }
        auto* string = &index2->field_4;
        string->assign(*as<String>(self));
        callVirtual(index2, 1 /* ReadLua */, {&luaObject});
        auto* index3 = exe::BuoyClassRegistry_Index(&exe::BuoyClassRegistry_GetSingleton(0)->field_4, self);
        (*index3).address = addressOf(index2);
        exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, index3)));
    }
    callVirtual(index2, 3);
    return index2;
}

// 475860
void BuoyClassRegistry_DeleteAllClasses(BuoyClassRegistry* self) {
    auto* singleton = exe::BuoyClassRegistry_GetSingleton(self);
    auto* child_4 = singleton->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* child_02 = &singleton->field_4;
    Object_8 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    for (;;) {
        auto* singleton2 = exe::BuoyClassRegistry_GetSingleton(0);
        auto* child_42 = singleton2->field_4.field_4.get();
        checked::checkIteratorOwner(addressOf(child_02), addressOf(&singleton2->field_4));
        if (child_0 == child_42) break;
        checked::checkIteratorNode(addressOf(child_02), addressOf(child_0));
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        exe::function_474420(&local);
        child_0 = local.field_4.get();
        child_02 = local.field_0.get();
    }
    auto* singleton3 = exe::BuoyClassRegistry_GetSingleton(0);
    auto* object = &singleton3->field_4;
    exe::function_474CF0(object, singleton3->field_4.field_4->field_4);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    object->field_8 = 0;
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_8.address = addressOf(child_45);
}

// 47C090
s32 function_47C090(Object_11* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 28;
    return value2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BuoyClass_GetOrCreate), "auto_ships", "BuoyClass_GetOrCreate", GAME_MEMBER(BuoyClass_GetOrCreate)},
    {EXE_ROW(fn::other::BSP_BuoyClassRegistry_DeleteAllClasses), "auto_ships", "BuoyClassRegistry_DeleteAllClasses", GAME_MEMBER(BuoyClassRegistry_DeleteAllClasses)},
    {EXE_ROW(fn::ships::fn_47C090), "auto_ships", "function_47C090", GAME_MEMBER(function_47C090)},
};
extern "C" const x32::Fn k3a_00475710 = GAME_MEMBER(BuoyClass_GetOrCreate); extern "C" void k3_00475710(x32::Cpu& c) { k3a_00475710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00475860 = GAME_MEMBER(BuoyClassRegistry_DeleteAllClasses); extern "C" void k3_00475860(x32::Cpu& c) { k3a_00475860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047C090 = GAME_MEMBER(function_47C090); extern "C" void k3_0047C090(x32::Cpu& c) { k3a_0047C090(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
