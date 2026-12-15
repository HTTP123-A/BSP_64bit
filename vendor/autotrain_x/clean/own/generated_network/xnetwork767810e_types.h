// xnetwork767810e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork767810e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct BitCursor;
struct Object_4;
struct Object_5;
struct Object_6;
struct MNetworkClient;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    Object_2 direction;
    s32 field_28;
    s32 position;
    u8 unknown_30[0xE0];
    s32 field_110;
    s32 field_114;
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    u8 field_128;
    u8 field_129;
    u8 field_12A;
    u8 unknown_12B[0x1];
    s32 field_12C;
    s32 field_130;
    s32 field_134;
    s32 field_138;
    s32 field_13C;
};
static_assert(sizeof(SessionMessage) == 0x140);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u8 unknown_C[0x25];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_4) == 0x34);
struct Object_5 {
    u8 unknown_0[0x18C];
    Ref<MNetworkClient> mNetworkClient_18C;
};
static_assert(sizeof(Object_5) == 0x190);
struct Object_6 {
    u8 unknown_0[0x18C];
    Ref<MNetworkClient> mNetworkClient_18C;
};
static_assert(sizeof(Object_6) == 0x190);
struct MNetworkClient {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MNetworkClient) == 0x4);
#pragma pack(pop)
}
