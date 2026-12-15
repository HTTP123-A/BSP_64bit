// xmission4bcaa0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission4bcaa0e {
#pragma pack(push, 1)
struct PlayerProfile;
struct Game;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct SingletonLifetime;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct UnitList;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Unit;
struct Object_20;
struct GamePointerBlocks;
struct Object_22;
struct InGameHudRoot;
struct HudSupportManagerScreen;
struct Object_25;

struct PlayerProfile {
    u8 unknown_0[0xEC];
    s32 field_EC;
    s32 field_F0;
};
static_assert(sizeof(PlayerProfile) == 0xF4);
struct Game {
    u8 unknown_0[0x5D4];
    s32 state;
    u8 unknown_5D8[0x78];
    PlayerProfile profile;
    u8 unknown_744[0x1188];
    Ref<Object_22> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x8A4];
    u8 field_2194;
    u8 unknown_2195[0x3];
};
static_assert(sizeof(Game) == 0x2198);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0x13];
    u32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x614];
    s32 field_614;
    u8 unknown_618[0x4];
    u8 field_61C;
    u8 unknown_61D[0x19C7];
    s32 field_1FE4;
};
static_assert(sizeof(Object_6) == 0x1FE8);
struct Object_7 {
    u8 unknown_0[0x40];
    Ref<InGameHudRoot> inGameHudRoot_40;
    u8 unknown_44[0x74];
    Ref<Object_20> field_B8;
    Ref<HudSupportManagerScreen> hudSupportManagerScreen_BC;
};
static_assert(sizeof(Object_7) == 0xC0);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_9> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct UnitList {
    s32 count;
    Ref<Object_16> last;
    Ref<Object_16> first;
};
static_assert(sizeof(UnitList) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_18 {
    Ref<Object_18> field_0;
    u8 unknown_4[0x4];
    Ref<Unit> unit_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_20 {
    u8 unknown_0[0x10];
    Ref<Object_25> field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct GamePointerBlocks {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(GamePointerBlocks) == 0x14);
struct Object_22 {
    u8 unknown_0[0x19];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_22) == 0x1C);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
struct HudSupportManagerScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudSupportManagerScreen) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
