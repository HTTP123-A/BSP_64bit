// xnetwork786be0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork786be0e {
#pragma pack(push, 1)
struct GamePeerRows;
struct NetworkPacketStatistics;
struct Object_3;
struct Object_5;
struct CharacterString;
struct Logic_error_std;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Bad_alloc_std;
struct Object_13;
struct Object_14;
struct Out_of_range_std;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_26;
struct SessionMessage;
struct BitCursor;
struct Object_28;
struct NetPath;

struct GamePeerRows {
    s32 field_0;
    u8 unknown_4[0x18];
    u32 field_1C;
    u8 unknown_20[0xC0];
    u8 field_E0;
    u8 unknown_E1[0x3];
    float field_E4;
};
static_assert(sizeof(GamePeerRows) == 0xE8);
struct NetworkPacketStatistics {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(NetworkPacketStatistics) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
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
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_8) == 0x24);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    Ref<Object_10> field_0;
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    Ref<Object_10> field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_16 {
    s32 field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    s32 field_0;
    Object_14 field_4;
};
static_assert(sizeof(Object_19) == 0x14);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_13 field_10;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_20) == 0x24);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 field_0;
    Object_13 field_4;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xD];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_23) == 0x24);
struct Object_24 {
    Ref<Object_21> field_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x10C];
    Object_26 field_110;
};
static_assert(sizeof(SessionMessage) == 0x120);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_28 {
    u8 unknown_0[0x318];
    Ref<Ref<Vec3>> field_318;
    s32 field_31C;
};
static_assert(sizeof(Object_28) == 0x320);
struct NetPath {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0x4];
    s32 field_318;
    s32 field_31C;
    s32 field_320;
    Ref<NetPath> netPath_324;
    u8 field_328;
    u8 unknown_329[0x3];
    float field_32C;
    s32 field_330;
};
static_assert(sizeof(NetPath) == 0x334);
#pragma pack(pop)
}
