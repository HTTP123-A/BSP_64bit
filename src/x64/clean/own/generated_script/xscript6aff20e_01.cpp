// xscript6aff20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6aff20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6aff20e {
namespace {
// 6AFF20
MissionLuaFunctionNames* MissionLuaFunctionNames_Construct(MissionLuaFunctionNames* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_MissionLuaFunctionNames;
    auto* result = exe::function_5FD1B0();
    object->field_4.address = addressOf(result);
    result->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 6B7E30
LuaStateHolder* LuaStateHolder_Construct(LuaStateHolder* self, Object_5* luaState) {
    self->vtable = kTable_LuaStateHolder;
    self->code.address = addressOf(luaState);
    self->field_8 = 0;
    return self;
}

// 6B7E50
void LuaStateHolder_Destruct(LuaStateHolder* self) {
    self->vtable = kTable_LuaStateHolder;
    if (self->field_8 == 0) return;
    auto* code = self->code.get();
    auto* child_70 = code->field_10->field_70.get();
    exe::luaF_close(child_70, child_70->field_20);
    exe::luaC_separateudata(child_70, 1);
    child_70->field_74 = 0;
    for (;;) {
        auto* child_28 = child_70->field_28.get();
        child_70->field_14.address = addressOf(child_28);
        const s32 child_282 = *child_28;
        child_70->field_8 = child_282;
        child_70->field_C = child_282;
        child_70->field_34 = 0;
        if (exe::function_A68B80(child_70, kFunction_callallgcTM, 0) == 0) {
            exe::close_state(child_70);
            return;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::MissionLuaFunctionNames_Construct), "auto_script", "MissionLuaFunctionNames_Construct", GAME_MEMBER(MissionLuaFunctionNames_Construct)},
    {EXE_ROW(fn::luaStateHolder::construct), "auto_script", "LuaStateHolder_Construct", GAME_MEMBER(LuaStateHolder_Construct)},
    {EXE_ROW(fn::luaStateHolder::destruct), "auto_script", "LuaStateHolder_Destruct", GAME_MEMBER(LuaStateHolder_Destruct)},
};
extern "C" const x32::Fn k3a_006B7E50 = GAME_MEMBER(LuaStateHolder_Destruct); extern "C" void k3_006B7E50(x32::Cpu& c) { k3a_006B7E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B7E30 = GAME_MEMBER(LuaStateHolder_Construct); extern "C" void k3_006B7E30(x32::Cpu& c) { k3a_006B7E30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
