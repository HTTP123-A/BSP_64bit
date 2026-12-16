// xweapons6f82c0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6f82c0_calls.h"

namespace game::xweapons6f82c0 {
namespace {
// 6F82C0
bool EntityOrderCommand_Torpedo_RequiresTarget() {
    return true;
}

// 6F8340
s32 EntityOrderCommand_DiveBomb_Category() {
    return 2;
}

// 6F8350
s32 EntityOrderCommand_DiveBomb_Slot10() {
    return 0;
}

// 6F8360
bool EntityOrderCommand_DiveBomb_RequiresTarget() {
    return true;
}

// 6F83E0
s32 EntityOrderCommand_LevelBomb_Category() {
    return 2;
}

// 6F83F0
s32 EntityOrderCommand_LevelBomb_Slot10() {
    return 0;
}

// 6F8400
bool EntityOrderCommand_LevelBomb_RequiresTarget() {
    return true;
}

// 6F8480
s32 EntityOrderCommand_DropKamikaze_Category() {
    return 2;
}

// 6F8490
s32 EntityOrderCommand_DropKamikaze_Slot10() {
    return 0;
}

// 6F84A0
bool EntityOrderCommand_DropKamikaze_RequiresTarget() {
    return true;
}

// 6F8520
s32 EntityOrderCommand_DepthCharge_Category() {
    return 2;
}

// 6F8530
s32 EntityOrderCommand_DepthCharge_Slot10() {
    return 0;
}

// 6F8540
bool EntityOrderCommand_DepthCharge_RequiresTarget() {
    return true;
}

// 6F85C0
s32 EntityOrderCommand_Rocket_Category() {
    return 2;
}

// 6F85D0
s32 EntityOrderCommand_Rocket_Slot10() {
    return 0;
}

// 6F85E0
bool EntityOrderCommand_Rocket_RequiresTarget() {
    return true;
}

// 6F8660
s32 EntityOrderCommand_Strafe_Category() {
    return 1;
}

// 6F8670
s32 EntityOrderCommand_Strafe_Slot10() {
    return 0;
}

// 6F8680
bool EntityOrderCommand_Strafe_RequiresTarget() {
    return true;
}

// 6F8700
s32 EntityOrderCommand_Kamikaze_Category() {
    return 2;
}

// 6F8710
s32 EntityOrderCommand_Kamikaze_Slot10() {
    return 0;
}

// 6F8720
bool EntityOrderCommand_Kamikaze_RequiresTarget() {
    return true;
}

// 6F87A0
s32 EntityOrderCommand_Dogfight_Category() {
    return 1;
}

// 6F87B0
s32 EntityOrderCommand_Dogfight_Slot10() {
    return 0;
}

// 6F87C0
bool EntityOrderCommand_Dogfight_RequiresTarget() {
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::EntityOrderCommand_Torpedo_RequiresTarget), "lanec_weapons", "EntityOrderCommand_Torpedo_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Torpedo_RequiresTarget)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DiveBomb_Category), "lanec_weapons", "EntityOrderCommand_DiveBomb_Category", GAME_STDCALL(EntityOrderCommand_DiveBomb_Category)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DiveBomb_Slot10), "lanec_weapons", "EntityOrderCommand_DiveBomb_Slot10", GAME_STDCALL(EntityOrderCommand_DiveBomb_Slot10)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DiveBomb_RequiresTarget), "lanec_weapons", "EntityOrderCommand_DiveBomb_RequiresTarget", GAME_STDCALL(EntityOrderCommand_DiveBomb_RequiresTarget)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_LevelBomb_Category), "lanec_weapons", "EntityOrderCommand_LevelBomb_Category", GAME_STDCALL(EntityOrderCommand_LevelBomb_Category)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_LevelBomb_Slot10), "lanec_weapons", "EntityOrderCommand_LevelBomb_Slot10", GAME_STDCALL(EntityOrderCommand_LevelBomb_Slot10)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_LevelBomb_RequiresTarget), "lanec_weapons", "EntityOrderCommand_LevelBomb_RequiresTarget", GAME_STDCALL(EntityOrderCommand_LevelBomb_RequiresTarget)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DropKamikaze_Category), "lanec_weapons", "EntityOrderCommand_DropKamikaze_Category", GAME_STDCALL(EntityOrderCommand_DropKamikaze_Category)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DropKamikaze_Slot10), "lanec_weapons", "EntityOrderCommand_DropKamikaze_Slot10", GAME_STDCALL(EntityOrderCommand_DropKamikaze_Slot10)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DropKamikaze_RequiresTarget), "lanec_weapons", "EntityOrderCommand_DropKamikaze_RequiresTarget", GAME_STDCALL(EntityOrderCommand_DropKamikaze_RequiresTarget)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DepthCharge_Category), "lanec_weapons", "EntityOrderCommand_DepthCharge_Category", GAME_STDCALL(EntityOrderCommand_DepthCharge_Category)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DepthCharge_Slot10), "lanec_weapons", "EntityOrderCommand_DepthCharge_Slot10", GAME_STDCALL(EntityOrderCommand_DepthCharge_Slot10)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_DepthCharge_RequiresTarget), "lanec_weapons", "EntityOrderCommand_DepthCharge_RequiresTarget", GAME_STDCALL(EntityOrderCommand_DepthCharge_RequiresTarget)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Rocket_Category), "lanec_weapons", "EntityOrderCommand_Rocket_Category", GAME_STDCALL(EntityOrderCommand_Rocket_Category)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Rocket_Slot10), "lanec_weapons", "EntityOrderCommand_Rocket_Slot10", GAME_STDCALL(EntityOrderCommand_Rocket_Slot10)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Rocket_RequiresTarget), "lanec_weapons", "EntityOrderCommand_Rocket_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Rocket_RequiresTarget)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Strafe_Category), "lanec_weapons", "EntityOrderCommand_Strafe_Category", GAME_STDCALL(EntityOrderCommand_Strafe_Category)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Strafe_Slot10), "lanec_weapons", "EntityOrderCommand_Strafe_Slot10", GAME_STDCALL(EntityOrderCommand_Strafe_Slot10)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Strafe_RequiresTarget), "lanec_weapons", "EntityOrderCommand_Strafe_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Strafe_RequiresTarget)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Kamikaze_Category), "lanec_weapons", "EntityOrderCommand_Kamikaze_Category", GAME_STDCALL(EntityOrderCommand_Kamikaze_Category)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Kamikaze_Slot10), "lanec_weapons", "EntityOrderCommand_Kamikaze_Slot10", GAME_STDCALL(EntityOrderCommand_Kamikaze_Slot10)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Kamikaze_RequiresTarget), "lanec_weapons", "EntityOrderCommand_Kamikaze_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Kamikaze_RequiresTarget)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Dogfight_Category), "lanec_weapons", "EntityOrderCommand_Dogfight_Category", GAME_STDCALL(EntityOrderCommand_Dogfight_Category)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Dogfight_Slot10), "lanec_weapons", "EntityOrderCommand_Dogfight_Slot10", GAME_STDCALL(EntityOrderCommand_Dogfight_Slot10)},
    {EXE_ROW(fn::weapons::EntityOrderCommand_Dogfight_RequiresTarget), "lanec_weapons", "EntityOrderCommand_Dogfight_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Dogfight_RequiresTarget)},
};
const bool installed = install(rows);
}  // namespace
}
