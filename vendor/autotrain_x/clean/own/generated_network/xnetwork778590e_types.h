// xnetwork778590e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork778590e {
#pragma pack(push, 1)
struct GamePeerPairs;
struct Object_3;
struct SessionMessage;
struct Object_4;
struct Object_5;
struct Replication;
struct Object_7;
struct Transform;
struct Object_9;
struct Session;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_14;
struct UnitGroup;
struct Object_16;
struct BitCursor;

struct GamePeerPairs {
    s32 field_0;
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x34];
    s32 field_40;
    s32 field_44;
    u8 unknown_48[0x38];
    u8 items_80[1];
    u8 unknown_81[0x3];
};
static_assert(sizeof(GamePeerPairs) == 0x84);
struct Object_3 {
    u32 field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    Object_3 entries;
    Object_3 field_24;
    Ref<Object_4> field_28;
    Ref<Object_4> position;
    u8 field_30;
    u8 unknown_31[0x3];
};
static_assert(sizeof(SessionMessage) == 0x34);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    u8 unknown_C[0x4];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_5) == 0x14);
struct Replication {
    u32 table;
    u8 unknown_4[0xBC];
    Ref<Object_7> field_C0;
};
static_assert(sizeof(Replication) == 0xC4);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Transform> transform_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Transform {
    u8 unknown_0[0x20];
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Transform) == 0x24);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Session {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Session) == 0x178);
struct Object_10 {
    u8 unknown_0[0x19CC];
    s32 field_19CC;
    u8 unknown_19D0[0x520];
    u8 items_1EF0[374];
    u8 unknown_2066[0x2];
};
static_assert(sizeof(Object_10) == 0x2068);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x18];
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_13) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_14) == 0x14);
struct UnitGroup {
    u8 unknown_0[0x4F8];
    u32 memberCount;
    u8 unknown_4FC[0x4];
    u32 field_500;
};
static_assert(sizeof(UnitGroup) == 0x504);
struct Object_16 {
    u8 unknown_0[0x10];
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_16) == 0x30);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
