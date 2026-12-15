// xscene6f8840_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene6f8840_calls.h"

namespace game::xscene6f8840 {
namespace {
// 6F8840
s32 EntityOrderCommand_Follow_Category() {
    return 3;
}

// 6F8850
s32 EntityOrderCommand_Follow_Slot10() {
    return 0;
}

// 6F8860
bool EntityOrderCommand_Follow_RequiresTarget() {
    return true;
}

// 6F8930
s32 EntityOrderCommand_MoveTo_Category() {
    return 3;
}

// 6F8940
bool EntityOrderCommand_MoveTo_RequiresTarget() {
    return true;
}

// 6F8950
s32 EntityOrderCommand_MoveTo_Slot10() {
    return 0;
}

// 6F8A40
s32 EntityOrderCommand_Cruise_Category() {
    return 3;
}

// 6F8A50
bool EntityOrderCommand_Cruise_RequiresTarget() {
    return false;
}

// 6F8A60
s32 EntityOrderCommand_Cruise_Slot10() {
    return 0;
}

// 6F8AE0
s32 EntityOrderCommand_Tutorial_Category() {
    return 3;
}

// 6F8AF0
bool EntityOrderCommand_Tutorial_RequiresTarget() {
    return false;
}

// 6F8B00
s32 EntityOrderCommand_Tutorial_Slot10() {
    return 0;
}

// 6F8B70
s32 EntityOrderCommand_AttackMove_Category() {
    return 2;
}

// 6F8B80
bool EntityOrderCommand_AttackMove_RequiresTarget() {
    return true;
}

// 6F8B90
s32 CommandClass_AttackMove_FourthConstant() {
    return 0;
}

// 6F8C10
bool EntityOrderCommand_Stop_RequiresTarget() {
    return false;
}

// 6F8C20
s32 CommandClass_Stop_Category() {
    return 3;
}

// 6F8CA0
bool EntityOrderCommand_Retreat_RequiresTarget() {
    return false;
}

// 6F8CB0
s32 CommandClass_Retreat_Category() {
    return 3;
}

// 6F8D30
bool EntityOrderCommand_ReturnToBase_RequiresTarget() {
    return false;
}

// 6F8D40
s32 CommandClass_ReturnToBase_Category() {
    return 3;
}

// 6F8DC0
s32 EntityOrderCommand_Land_Category() {
    return 3;
}

// 6F8DD0
bool EntityOrderCommand_Land_RequiresTarget() {
    return true;
}

// 6F8DE0
s32 EntityOrderCommand_Land_Slot10() {
    return 0;
}

// 6F8E60
s32 CommandCloseToShip_Category() {
    return 3;
}

x32::Rep rows[] = {
    {0x6F8840, "lanec_scene", "EntityOrderCommand_Follow_Category", GAME_STDCALL(EntityOrderCommand_Follow_Category)},
    {0x6F8850, "lanec_scene", "EntityOrderCommand_Follow_Slot10", GAME_STDCALL(EntityOrderCommand_Follow_Slot10)},
    {0x6F8860, "lanec_scene", "EntityOrderCommand_Follow_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Follow_RequiresTarget)},
    {0x6F8930, "lanec_scene", "EntityOrderCommand_MoveTo_Category", GAME_STDCALL(EntityOrderCommand_MoveTo_Category)},
    {0x6F8940, "lanec_scene", "EntityOrderCommand_MoveTo_RequiresTarget", GAME_STDCALL(EntityOrderCommand_MoveTo_RequiresTarget)},
    {0x6F8950, "lanec_scene", "EntityOrderCommand_MoveTo_Slot10", GAME_STDCALL(EntityOrderCommand_MoveTo_Slot10)},
    {0x6F8A40, "lanec_scene", "EntityOrderCommand_Cruise_Category", GAME_STDCALL(EntityOrderCommand_Cruise_Category)},
    {0x6F8A50, "lanec_scene", "EntityOrderCommand_Cruise_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Cruise_RequiresTarget)},
    {0x6F8A60, "lanec_scene", "EntityOrderCommand_Cruise_Slot10", GAME_STDCALL(EntityOrderCommand_Cruise_Slot10)},
    {0x6F8AE0, "lanec_scene", "EntityOrderCommand_Tutorial_Category", GAME_STDCALL(EntityOrderCommand_Tutorial_Category)},
    {0x6F8AF0, "lanec_scene", "EntityOrderCommand_Tutorial_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Tutorial_RequiresTarget)},
    {0x6F8B00, "lanec_scene", "EntityOrderCommand_Tutorial_Slot10", GAME_STDCALL(EntityOrderCommand_Tutorial_Slot10)},
    {0x6F8B70, "lanec_scene", "EntityOrderCommand_AttackMove_Category", GAME_STDCALL(EntityOrderCommand_AttackMove_Category)},
    {0x6F8B80, "lanec_scene", "EntityOrderCommand_AttackMove_RequiresTarget", GAME_STDCALL(EntityOrderCommand_AttackMove_RequiresTarget)},
    {0x6F8B90, "lanec_scene", "CommandClass_AttackMove_FourthConstant", GAME_STDCALL(CommandClass_AttackMove_FourthConstant)},
    {0x6F8C10, "lanec_scene", "EntityOrderCommand_Stop_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Stop_RequiresTarget)},
    {0x6F8C20, "lanec_scene", "CommandClass_Stop_Category", GAME_STDCALL(CommandClass_Stop_Category)},
    {0x6F8CA0, "lanec_scene", "EntityOrderCommand_Retreat_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Retreat_RequiresTarget)},
    {0x6F8CB0, "lanec_scene", "CommandClass_Retreat_Category", GAME_STDCALL(CommandClass_Retreat_Category)},
    {0x6F8D30, "lanec_scene", "EntityOrderCommand_ReturnToBase_RequiresTarget", GAME_STDCALL(EntityOrderCommand_ReturnToBase_RequiresTarget)},
    {0x6F8D40, "lanec_scene", "CommandClass_ReturnToBase_Category", GAME_STDCALL(CommandClass_ReturnToBase_Category)},
    {0x6F8DC0, "lanec_scene", "EntityOrderCommand_Land_Category", GAME_STDCALL(EntityOrderCommand_Land_Category)},
    {0x6F8DD0, "lanec_scene", "EntityOrderCommand_Land_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Land_RequiresTarget)},
    {0x6F8DE0, "lanec_scene", "EntityOrderCommand_Land_Slot10", GAME_STDCALL(EntityOrderCommand_Land_Slot10)},
    {0x6F8E60, "lanec_scene", "CommandCloseToShip_Category", GAME_STDCALL(CommandCloseToShip_Category)},
};
const bool installed = install(rows);
}  // namespace
}
