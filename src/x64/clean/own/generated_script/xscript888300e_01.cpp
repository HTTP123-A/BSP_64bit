// xscript888300e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript888300e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript888300e {
namespace {
// 888300
void MissionLuaHost_Destruct(MissionLuaHost* self) {
    self->vptr = kTable_MissionLuaHost;
    if (self->luaMachine) {
        auto* luaMachine = self->luaMachine.get();
        if (luaMachine) {
            callVirtual(luaMachine, 0, {1});
            self->luaMachine.address = 0;
        }
    }
    auto* missionLuaCallQueue = &self->deferredCalls;
    exe::MissionLuaCallQueue_Clear(missionLuaCallQueue);
    exe::free(missionLuaCallQueue->prev);
    missionLuaCallQueue->prev = 0;
}

// 888760
LuaObject* LuaObject_ReadVector3(LuaObject* self, LuaObject* object) {
    struct { LuaObject part; u8 rest[8]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_IterateFirst(object, &luaObject, &luaObject2);
    s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject);
    float number{};
    float number2{};
    float number3{};
    while (u8(isUnbound) == 0) {
        if (!exe::LuaObject_EqualsCString(&luaObject, s32(game::exe::var::rdata::rdata_CEB488))) {
            if (!exe::LuaObject_EqualsCString(&luaObject, s32(game::exe::var::rdata::rdata_D045F8))) {
                if (exe::LuaObject_EqualsCString(&luaObject, s32(game::exe::var::rdata::rdata_CFD718))) number = exe::LuaObject_GetNumber(&luaObject2);
            }
            else {
                number2 = exe::LuaObject_GetNumber(&luaObject2);
            }
        }
        else {
            number3 = exe::LuaObject_GetNumber(&luaObject2);
        }
        exe::LuaObject_IterateNext(object, &luaObject, &luaObject2);
        isUnbound = exe::LuaObject_IsUnbound(&luaObject);
    }
    self->words = number3;
    self->kind = number2;
    self->index = number;
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound));
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::MissionLuaHost_Destruct), "auto_script", "MissionLuaHost_Destruct", GAME_MEMBER(MissionLuaHost_Destruct)},
    {EXE_ROW(fn::script::BSP_LuaObject_ReadVector3), "auto_script", "LuaObject_ReadVector3", GAME_REGISTERS(LuaObject_ReadVector3)},
};
extern "C" const x32::Fn k3a_00888760 = GAME_REGISTERS(LuaObject_ReadVector3); extern "C" void k3_00888760(x32::Cpu& c) { k3a_00888760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
