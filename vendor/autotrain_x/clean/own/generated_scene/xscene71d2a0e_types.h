// xscene71d2a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene71d2a0e {
#pragma pack(push, 1)
struct Object_2;
struct DirectorPathObject;
struct Object_3;
struct SessionMessage;
struct Object_5;
struct PathFollowMode;
struct Object_7;
struct EntityCommand;
struct RefPtr;
struct Object_10;
struct Object_11;
struct RefHolderDB04;
struct Object_13;
struct Vec3Vector;
struct Session;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct DirectorPathObject {
    u32 table;
    Ref<Object_5> followMode08;
    s32 startMode0c;
    s32 source14;
    s32 cursor18;
    Ref<Object_3> field_14;
    s32 flag20;
    s32 owner24;
    u8 flag28;
    u8 unknown_21[0x3];
    Ref<Object_5> field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
    u8 unknown_30[0xC];
    float field_3C;
    Object_2 field_40;
    s32 field_4C;
};
static_assert(sizeof(DirectorPathObject) == 0x50);
struct Object_3 {
    u8 unknown_0[0x4];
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
    float entries;
    float field_24;
    float field_28;
    u8 position;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(SessionMessage) == 0x30);
struct Object_5 {
    u8 unknown_0[0x34];
    Ref<Session> session_34;
};
static_assert(sizeof(Object_5) == 0x38);
struct PathFollowMode {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PathFollowMode) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct EntityCommand {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x24];
    u32 field_58;
    u8 unknown_5C[0x130];
    u32 field_18C;
};
static_assert(sizeof(EntityCommand) == 0x190);
struct RefPtr {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(RefPtr) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct RefHolderDB04 {
    s32 field_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(RefHolderDB04) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Vec3Vector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Vec3Vector) == 0x10);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
#pragma pack(pop)
}
