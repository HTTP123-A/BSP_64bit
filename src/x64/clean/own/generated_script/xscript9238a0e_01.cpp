// xscript9238a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript9238a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript9238a0e {
namespace {
// 9238A0
s32 SEntity_GetSavedEntityLuaData(SEntity* self, s32 arg1) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    auto* byName = exe::LuaObject_GetByName(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject3), &luaObject2, kText_savedata), &luaObject, kText_entities);
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_GetByIndex(byName, arg1, self->field_C0->field_8))));
    return arg1;
}

// 926B80
void StlListAssignRange(BSP* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* order = self->order.get();
    auto* child_0 = order->field_0.get();
    order->field_0.address = addressOf(order);
    auto* order2 = self->order.get();
    order2->field_4.address = addressOf(order2);
    self->field_8 = 0;
    if (child_0 != self->order.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->order.get()) break;
            child_0 = child_02;
        }
    }
    exe::STL_list_InsertRange(self, self, self->order->field_0, arg1, arg2, arg3, arg4, arg3);
}

// 927BF0
void Unit_PushLuaSelfSlot(Unit* self, LuaMachine* luaMachine) {
    exe::LuaMachine_GetGlobal(luaMachine, kText_thisTable);
    u32 local[4]{};
    exe::LuaMachine_PushString(luaMachine, exe::function_BF9010(self->number, local, 10));
    exe::LuaMachine_GetTable(luaMachine, -2);
    exe::LuaMachine_Remove(luaMachine, -2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::saved::data), "auto_script", "SEntity_GetSavedEntityLuaData", GAME_MEMBER(SEntity_GetSavedEntityLuaData)},
    {EXE_ROW(fn::other::BSP_StlListAssignRange), "auto_script", "StlListAssignRange", GAME_MEMBER(StlListAssignRange)},
    {EXE_ROW(fn::script::Unit_PushLuaSelfSlot), "auto_script", "Unit_PushLuaSelfSlot", GAME_MEMBER(Unit_PushLuaSelfSlot)},
};
extern "C" const x32::Fn k3a_009238A0 = GAME_MEMBER(SEntity_GetSavedEntityLuaData); extern "C" void k3_009238A0(x32::Cpu& c) { k3a_009238A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00926B80 = GAME_MEMBER(StlListAssignRange); extern "C" void k3_00926B80(x32::Cpu& c) { k3a_00926B80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
