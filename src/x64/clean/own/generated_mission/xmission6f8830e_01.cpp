// xmission6f8830e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission6f8830e_calls.h"

namespace game::xmission6f8830e {
namespace {
// 6F8830
s32 CommandClass_Follow_Name() {
    return kText_follow;
}

// 6F8920
s32 CommandClass_MoveTo_Name() {
    return kText_moveto;
}

// 6F8A30
s32 CommandClass_Cruise_Name() {
    return kText_cruise;
}

// 6F8AA0
CommandClass* CommandClass_Tutorial_Construct(CommandClass* self) {
    self->table = kTable_CommandClass;
    const s32 value = g_E19A68 + 1;
    g_E19A68 = value;
    self->field_4 = value;
    exe::CommandList_Append(game::exe::var::data::data_E19A6C, self);
    self->table = kTable_CommandClass_;
    return self;
}

// 6F8AD0
s32 CommandClass_Tutorial_Name() {
    return kText_tutorial;
}

// 6F8C00
s32 CommandClass_Stop_Name() {
    return kText_stop;
}

// 6F8C90
s32 CommandClass_Retreat_Name() {
    return kText_retreat;
}

// 6F8D20
s32 CommandClass_ReturnToBase_Name() {
    return kText_returntobase;
}

// 6F8DB0
s32 CommandClass_Land_Name() {
    return kText_land;
}

// 6F9000
s32 CommandClass_Leave_Name() {
    return kText_Leave;
}

// 6F90A0
s32 CommandClass_Disband_Name() {
    return kText_disband;
}

// 6F9110
void CommandRegistry_CollectByCategory(CommandRegistry* self, s32 extra, CommandList* commandList) {
    exe::TMPL_NodeList_Clear(commandList);
    auto* object_4 = g_E19A70.get();
    while (object_4) {
        if (callVirtual<bool>(self, 23, {2}) && callVirtual<s32>(object_4->commandClass_8.get(), 3 /* Category */) == extra) {
            s32* p = pointer<s32>(self->table + 360);
            const s32 result = callVirtual<s32>(object_4->commandClass_8.get(), 1 /* Name */);
            if (call<bool>(u32(*p), self, {result})) exe::CommandList_Append(commandList, object_4->commandClass_8);
        }
        object_4 = object_4->field_4.get();
    }
    exe::CommandRegistry_CollectMatching(commandList, kFunction_CommandClass_CompareFourthConstant);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::CommandClass_Follow_Name), "auto_mission", "CommandClass_Follow_Name", GAME_STDCALL(CommandClass_Follow_Name)},
    {EXE_ROW(fn::mission::CommandClass_MoveTo_Name), "auto_mission", "CommandClass_MoveTo_Name", GAME_STDCALL(CommandClass_MoveTo_Name)},
    {EXE_ROW(fn::mission::CommandClass_Cruise_Name), "auto_mission", "CommandClass_Cruise_Name", GAME_STDCALL(CommandClass_Cruise_Name)},
    {EXE_ROW(fn::mission::CommandClass_Tutorial_Construct), "auto_mission", "CommandClass_Tutorial_Construct", GAME_MEMBER(CommandClass_Tutorial_Construct)},
    {EXE_ROW(fn::mission::CommandClass_Tutorial_Name), "auto_mission", "CommandClass_Tutorial_Name", GAME_STDCALL(CommandClass_Tutorial_Name)},
    {EXE_ROW(fn::mission::CommandClass_Stop_Name), "auto_mission", "CommandClass_Stop_Name", GAME_STDCALL(CommandClass_Stop_Name)},
    {EXE_ROW(fn::mission::CommandClass_Retreat_Name), "auto_mission", "CommandClass_Retreat_Name", GAME_STDCALL(CommandClass_Retreat_Name)},
    {EXE_ROW(fn::mission::CommandClass_ReturnToBase_Name), "auto_mission", "CommandClass_ReturnToBase_Name", GAME_STDCALL(CommandClass_ReturnToBase_Name)},
    {EXE_ROW(fn::mission::CommandClass_Land_Name), "auto_mission", "CommandClass_Land_Name", GAME_STDCALL(CommandClass_Land_Name)},
    {EXE_ROW(fn::mission::CommandClass_Leave_Name), "auto_mission", "CommandClass_Leave_Name", GAME_STDCALL(CommandClass_Leave_Name)},
    {EXE_ROW(fn::mission::CommandClass_Disband_Name), "auto_mission", "CommandClass_Disband_Name", GAME_STDCALL(CommandClass_Disband_Name)},
    {EXE_ROW(fn::mission::CommandRegistry_CollectByCategory), "auto_mission", "CommandRegistry_CollectByCategory", GAME_REGISTERS(CommandRegistry_CollectByCategory)},
};
const bool installed = install(rows);
}  // namespace
}
