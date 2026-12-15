// xnetwork784f90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork784f90e {
#pragma pack(push, 1)
struct Length_error_std;
struct MNetwork;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct PointerVector;
struct MNetworkClient;
struct Object_9;
struct Game;
struct Object_11;
struct Object_12;
struct Object_13;
struct CharacterString;
struct Logic_error_std;
struct SessionTarget;
struct Object_17;
struct SessionMessage;
struct BitCursor;
struct Object_18;
struct Object_21;
struct Object_22;
struct Object_23;
struct NetworkConsoleSend;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct MNetwork {
    s32 field_0;
    Ref<Object_3> field_4;
    Length_error_std field_8;
    s32 field_14;
    Length_error_std field_18;
    Ref<Object_5> field_24;
    Length_error_std field_28;
    Ref<Object_5> field_34;
    Length_error_std field_38;
    Ref<Object_5> field_44;
    float field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 items_8C[3];
};
static_assert(sizeof(MNetwork) == 0x98);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_17> field_4;
    Ref<SessionTarget> sessionTarget_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct PointerVector {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(PointerVector) == 0xC);
struct MNetworkClient {
    u32 table;
    u8 unknown_4[0x8];
    Ref<Ref<Object_9>> field_C;
    s32 field_10;
    u8 unknown_14[0x88];
    s32 field_9C;
    Object_7 field_A0;
    PointerVector field_B0;
    s32 field_BC;
    Ref<Object_5> field_C0;
    u8 field_C4;
    u8 unknown_C5[0x3];
};
static_assert(sizeof(MNetworkClient) == 0xC8);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Game {
    u8 unknown_0[0x207C];
    Ref<Object_23> field_207C;
    u8 unknown_2080[0xF8];
    s32 field_2178;
};
static_assert(sizeof(Game) == 0x217C);
struct Object_11 {
    Ref<Object_12> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    Ref<Object_12> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct SessionTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTarget) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_17>> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
struct BitCursor {
    s32 field_0;
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_18 {
    u16 field_0;
    u8 unknown_2[0x2];
    u16 field_4;
    u8 unknown_6[0x2];
    Ref<MNetwork> mNetwork_8;
    Ref<Object_22> field_C;
    SessionMessage field_10;
    BitCursor field_14;
    u32 field_18;
    s32 field_1C;
    u32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_18) == 0x28);
struct Object_21 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x8];
    Ref<SessionTarget> sessionTarget_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
#pragma pack(pop)
}
