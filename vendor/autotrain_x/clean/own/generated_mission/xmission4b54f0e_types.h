// xmission4b54f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission4b54f0e {
#pragma pack(push, 1)
struct ParticipantSlot;
struct Object_4;
struct Object_3;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Game;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct XenonSystemManager;

struct ParticipantSlot {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(ParticipantSlot) == 0xC);
struct Object_4 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_3 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x2];
    u8 field_B;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x36];
    Ref<Object_16> field_50;
    s32 field_54;
    u8 items_58[5];
    u8 unknown_5D[0x1B];
    u32 field_78;
    u8 unknown_7C[0x4];
    s32 field_80;
    s32 field_84;
    u8 field_88;
    u8 field_89;
    u8 unknown_8A[0x46];
    s32 field_D0;
    s32 field_D4;
    s32 field_D8;
    s32 field_DC;
    u8 unknown_E0[0x38];
    u32 field_118;
};
static_assert(sizeof(Object_3) == 0x11C);
struct Object_6 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 field_0;
    u8 unknown_1[0x2];
    u16 field_3;
    u8 unknown_5[0x6];
    u8 field_B;
    u8 unknown_C[0x2];
    u8 field_E;
    s32 field_F;
    s32 field_13;
    s32 field_17;
    s32 field_1B;
    u8 unknown_1F[0x8];
    s32 field_27;
    u8 unknown_2B[0x20];
    u8 items_4B[5];
    u8 unknown_50[0xC8];
    u32 field_118;
};
static_assert(sizeof(Object_5) == 0x11C);
struct Object_7 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
};
static_assert(sizeof(Object_7) == 0x2C);
struct Object_8 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
};
static_assert(sizeof(Object_8) == 0x2C);
struct Object_9 {
    Ref<void> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x102C];
    s32 field_102C;
    s32 field_1030;
};
static_assert(sizeof(Object_10) == 0x1034);
struct Game {
    u8 items_0[1680];
    u8 unknown_690[0xB8];
    Object_3 field_748;
    u8 unknown_864[0x7A4];
    u32 field_1008;
    u8 unknown_100C[0x9];
    Object_5 field_1015;
    u8 unknown_1131[0x107];
    Object_7 field_1238;
    u8 unknown_1264[0xEC];
    Object_8 field_1350;
    u8 unknown_137C[0xEC];
    u32 field_1468;
    u8 unknown_146C[0x114];
    u32 field_1580;
    u8 unknown_1584[0x114];
    u32 field_1698;
    u8 unknown_169C[0x114];
    u32 field_17B0;
    u8 unknown_17B4[0x114];
    s32 localSlot;
    Object_9 players;
    u8 unknown_18D4[0x10];
    Ref<void> field_18E4;
    Ref<void> field_18E8;
    s32 localPlayer;
    u8 unknown_18F0[0x9EC];
    u8 presenceDirty;
    u8 unknown_22DD[0x1];
    u32 field_22DE;
    u8 unknown_22E2[0x4D52];
    u32 field_7034;
};
static_assert(sizeof(Game) == 0x7038);
struct Object_11 {
    u8 unknown_0[0x988];
    s32 field_988;
};
static_assert(sizeof(Object_11) == 0x98C);
struct Object_12 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 field_0;
    u8 unknown_1[0x117];
    u32 field_118;
};
static_assert(sizeof(Object_14) == 0x11C);
struct Object_15 {
    u8 field_0;
    u8 unknown_1[0x2];
    u16 field_3;
    u8 unknown_5[0x6];
    u8 field_B;
    u8 unknown_C[0x2];
    u8 field_E;
    s32 field_F;
    s32 field_13;
    u8 unknown_17[0x8];
    s32 field_1F;
    u8 unknown_23[0x4];
    s32 field_27;
    u8 unknown_2B[0xED];
    u32 field_118;
};
static_assert(sizeof(Object_15) == 0x11C);
struct Object_16 {
    u8 unknown_0[0x8];
    Ref<Object_18> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x48];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_18) == 0x58);
struct Object_19 {
    u8 unknown_0[0x20];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_19) == 0x2C);
struct Object_20 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_20) == 0x2C);
struct Object_21 {
    Ref<Object_23> field_0;
    Ref<Object_7> field_4;
    Ref<Object_8> field_8;
    Ref<void> field_C;
    Ref<void> field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct Object_22 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
};
static_assert(sizeof(Object_22) == 0x2C);
struct Object_23 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
};
static_assert(sizeof(Object_23) == 0x2C);
struct Object_24 {
    u8 unknown_0[0x180];
    u8 field_180;
    u8 unknown_181[0x3];
};
static_assert(sizeof(Object_24) == 0x184);
struct Object_25 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
