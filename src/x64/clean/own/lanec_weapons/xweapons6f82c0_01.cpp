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
    {0x6F82C0, "lanec_weapons", "EntityOrderCommand_Torpedo_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Torpedo_RequiresTarget)},
    {0x6F8340, "lanec_weapons", "EntityOrderCommand_DiveBomb_Category", GAME_STDCALL(EntityOrderCommand_DiveBomb_Category)},
    {0x6F8350, "lanec_weapons", "EntityOrderCommand_DiveBomb_Slot10", GAME_STDCALL(EntityOrderCommand_DiveBomb_Slot10)},
    {0x6F8360, "lanec_weapons", "EntityOrderCommand_DiveBomb_RequiresTarget", GAME_STDCALL(EntityOrderCommand_DiveBomb_RequiresTarget)},
    {0x6F83E0, "lanec_weapons", "EntityOrderCommand_LevelBomb_Category", GAME_STDCALL(EntityOrderCommand_LevelBomb_Category)},
    {0x6F83F0, "lanec_weapons", "EntityOrderCommand_LevelBomb_Slot10", GAME_STDCALL(EntityOrderCommand_LevelBomb_Slot10)},
    {0x6F8400, "lanec_weapons", "EntityOrderCommand_LevelBomb_RequiresTarget", GAME_STDCALL(EntityOrderCommand_LevelBomb_RequiresTarget)},
    {0x6F8480, "lanec_weapons", "EntityOrderCommand_DropKamikaze_Category", GAME_STDCALL(EntityOrderCommand_DropKamikaze_Category)},
    {0x6F8490, "lanec_weapons", "EntityOrderCommand_DropKamikaze_Slot10", GAME_STDCALL(EntityOrderCommand_DropKamikaze_Slot10)},
    {0x6F84A0, "lanec_weapons", "EntityOrderCommand_DropKamikaze_RequiresTarget", GAME_STDCALL(EntityOrderCommand_DropKamikaze_RequiresTarget)},
    {0x6F8520, "lanec_weapons", "EntityOrderCommand_DepthCharge_Category", GAME_STDCALL(EntityOrderCommand_DepthCharge_Category)},
    {0x6F8530, "lanec_weapons", "EntityOrderCommand_DepthCharge_Slot10", GAME_STDCALL(EntityOrderCommand_DepthCharge_Slot10)},
    {0x6F8540, "lanec_weapons", "EntityOrderCommand_DepthCharge_RequiresTarget", GAME_STDCALL(EntityOrderCommand_DepthCharge_RequiresTarget)},
    {0x6F85C0, "lanec_weapons", "EntityOrderCommand_Rocket_Category", GAME_STDCALL(EntityOrderCommand_Rocket_Category)},
    {0x6F85D0, "lanec_weapons", "EntityOrderCommand_Rocket_Slot10", GAME_STDCALL(EntityOrderCommand_Rocket_Slot10)},
    {0x6F85E0, "lanec_weapons", "EntityOrderCommand_Rocket_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Rocket_RequiresTarget)},
    {0x6F8660, "lanec_weapons", "EntityOrderCommand_Strafe_Category", GAME_STDCALL(EntityOrderCommand_Strafe_Category)},
    {0x6F8670, "lanec_weapons", "EntityOrderCommand_Strafe_Slot10", GAME_STDCALL(EntityOrderCommand_Strafe_Slot10)},
    {0x6F8680, "lanec_weapons", "EntityOrderCommand_Strafe_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Strafe_RequiresTarget)},
    {0x6F8700, "lanec_weapons", "EntityOrderCommand_Kamikaze_Category", GAME_STDCALL(EntityOrderCommand_Kamikaze_Category)},
    {0x6F8710, "lanec_weapons", "EntityOrderCommand_Kamikaze_Slot10", GAME_STDCALL(EntityOrderCommand_Kamikaze_Slot10)},
    {0x6F8720, "lanec_weapons", "EntityOrderCommand_Kamikaze_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Kamikaze_RequiresTarget)},
    {0x6F87A0, "lanec_weapons", "EntityOrderCommand_Dogfight_Category", GAME_STDCALL(EntityOrderCommand_Dogfight_Category)},
    {0x6F87B0, "lanec_weapons", "EntityOrderCommand_Dogfight_Slot10", GAME_STDCALL(EntityOrderCommand_Dogfight_Slot10)},
    {0x6F87C0, "lanec_weapons", "EntityOrderCommand_Dogfight_RequiresTarget", GAME_STDCALL(EntityOrderCommand_Dogfight_RequiresTarget)},
};
const bool installed = install(rows);
}  // namespace
}
