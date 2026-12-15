// xshared6f3230_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6f3230_calls.h"

namespace game::xshared6f3230 {
namespace {
// 6F3230
CommandBuilding* function_6F3230(CommandBuilding* self, u32 arg1) {
    self->word18 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6F3250
CommandBuilding* function_6F3250(CommandBuilding* self, u32 arg1) {
    self->word18 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6F5790
void* LandFort_VSlot30_Sub72C(LandFort* self) {
    if (!self) return nullptr;
    return &self->field_72C;
}

// 6F57B0
s32 SensorCategory_SurfaceLandFort() {
    return 1;
}

// 6F57D0
bool LandFort_ShowsOnMinimap_False() {
    return false;
}

// 6F57E0
bool function_6F57E0(u32) {
    return false;
}

// 6F5810
void function_6F5810(u32) {

}

// 6F5820
void function_6F5820(u32) {

}

// 6F5830
s32 CommandBuildingClass_ReconCategory15() {
    return 15;
}

// 6F7F40
bool CommandClass_BaseRequiresTarget() {
    return false;
}

// 6F7F50
s32 CommandClass_BaseFourthConstant() {
    return 0;
}

// 6F8020
s32 EntityOrderCommand_SetTarget_Category() {
    return 1;
}

// 6F8030
s32 CommandClass_SetTarget_FourthConstant() {
    return 0;
}

// 6F8040
bool EntityOrderCommand_SetTarget_RequiresTarget() {
    return true;
}

// 6F80C0
s32 EntityOrderCommand_ClearTarget_Category() {
    return 0;
}

// 6F80D0
s32 CommandClass_ClearTarget_FourthConstant() {
    return 0;
}

// 6F80E0
bool EntityOrderCommand_ClearTarget_RequiresTarget() {
    return false;
}

// 6F8160
s32 EntityOrderCommand_ClearOrders_Category() {
    return 0;
}

// 6F8170
s32 CommandClass_ClearOrders_FourthConstant() {
    return 0;
}

// 6F8180
bool EntityOrderCommand_ClearOrders_RequiresTarget() {
    return false;
}

// 6F8200
s32 EntityOrderCommand_Artillery_Category() {
    return 1;
}

// 6F8210
s32 EntityOrderCommand_Artillery_Slot10() {
    return 0;
}

// 6F8220
bool EntityOrderCommand_Artillery_RequiresTarget() {
    return true;
}

// 6F82A0
s32 EntityOrderCommand_Torpedo_Category() {
    return 2;
}

// 6F82B0
s32 EntityOrderCommand_Torpedo_Slot10() {
    return 0;
}

x32::Rep rows[] = {
    {0x6F3230, "lanec_shared", "function_6F3230", GAME_MEMBER(function_6F3230)},
    {0x6F3250, "lanec_shared", "function_6F3250", GAME_MEMBER(function_6F3250)},
    {0x6F5790, "lanec_shared", "LandFort_VSlot30_Sub72C", GAME_MEMBER(LandFort_VSlot30_Sub72C)},
    {0x6F57B0, "lanec_shared", "SensorCategory_SurfaceLandFort", GAME_STDCALL(SensorCategory_SurfaceLandFort)},
    {0x6F57D0, "lanec_shared", "LandFort_ShowsOnMinimap_False", GAME_STDCALL(LandFort_ShowsOnMinimap_False)},
    {0x6F57E0, "lanec_shared", "function_6F57E0", GAME_STDCALL(function_6F57E0)},
    {0x6F5810, "lanec_shared", "function_6F5810", GAME_STDCALL(function_6F5810)},
    {0x6F5820, "lanec_shared", "function_6F5820", GAME_STDCALL(function_6F5820)},
    {0x6F5830, "lanec_shared", "CommandBuildingClass_ReconCategory15", GAME_STDCALL(CommandBuildingClass_ReconCategory15)},
    {0x6F7F40, "lanec_shared", "CommandClass_BaseRequiresTarget", GAME_STDCALL(CommandClass_BaseRequiresTarget)},
    {0x6F7F50, "lanec_shared", "CommandClass_BaseFourthConstant", GAME_STDCALL(CommandClass_BaseFourthConstant)},
    {0x6F8020, "lanec_shared", "EntityOrderCommand_SetTarget_Category", GAME_STDCALL(EntityOrderCommand_SetTarget_Category)},
    {0x6F8030, "lanec_shared", "CommandClass_SetTarget_FourthConstant", GAME_STDCALL(CommandClass_SetTarget_FourthConstant)},
    {0x6F8040, "lanec_shared", "EntityOrderCommand_SetTarget_RequiresTarget", GAME_STDCALL(EntityOrderCommand_SetTarget_RequiresTarget)},
    {0x6F80C0, "lanec_shared", "EntityOrderCommand_ClearTarget_Category", GAME_STDCALL(EntityOrderCommand_ClearTarget_Category)},
    {0x6F80D0, "lanec_shared", "CommandClass_ClearTarget_FourthConstant", GAME_STDCALL(CommandClass_ClearTarget_FourthConstant)},
    {0x6F80E0, "lanec_shared", "EntityOrderCommand_ClearTarget_RequiresTarget", GAME_STDCALL(EntityOrderCommand_ClearTarget_RequiresTarget)},
    {0x6F8160, "lanec_shared", "EntityOrderCommand_ClearOrders_Category", GAME_STDCALL(EntityOrderCommand_ClearOrders_Category)},
    {0x6F8170, "lanec_shared", "CommandClass_ClearOrders_FourthConstant", GAME_STDCALL(CommandClass_ClearOrders_FourthConstant)},
    {0x6F8180, "lanec_shared", "EntityOrderCommand_ClearOrders_RequiresTarget", GAME_STDCALL(EntityOrderCommand_ClearOrders_RequiresTarget)},
    {0x6F8200, "lanec_shared", "EntityOrderCommand_Artillery_Category", GAME_STDCALL(EntityOrderCommand_Artillery_Category)},
    {0x6F8210, "lanec_shared", "EntityOrderCommand_Artillery_Slot10", GAME_STDCALL(EntityOrderCommand_Artillery_Slot10)},
    {0x6F8220, "lanec_shared", "EntityOrderCommand_Artillery_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Artillery_RequiresTarget)},
    {0x6F82A0, "lanec_shared", "EntityOrderCommand_Torpedo_Category", GAME_STDCALL(EntityOrderCommand_Torpedo_Category)},
    {0x6F82B0, "lanec_shared", "EntityOrderCommand_Torpedo_Slot10", GAME_STDCALL(EntityOrderCommand_Torpedo_Slot10)},
};
const bool installed = install(rows);
}  // namespace
}
