// xmission702bd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission702bd0e {
#pragma pack(push, 1)
struct Object_2;
struct MessageRecord;
struct SizedStoragePool;
struct Object_5;
struct MessageTimedKey;
struct CharacterString;
struct Logic_error_std;
struct MessageTimedKeys;
struct Object_10;
struct CallbackOwner;
struct Object_13;
struct CommandControllerBase;
struct Object_14;
struct Object_15;
struct Object_16;
struct CommandTargetDescriptor;
struct Object_18;
struct CommandTarget;
struct Object_20;
struct BitCursor;

struct Object_2 {
    Ref<Object_5> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct MessageRecord {
    s32 left;
    s32 parent;
    s32 right;
    u8 unknown_C[0x14];
    Object_2 field_20;
};
static_assert(sizeof(MessageRecord) == 0x28);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct MessageTimedKey {
    s32 field_0;
    s32 field_4;
    String field_8;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(MessageTimedKey) == 0x1C);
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
struct MessageTimedKeys {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MessageTimedKeys) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_13 {
    Ref<Object_15> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct CommandControllerBase {
    u32 table;
    u8 unknown_4[0x18];
    CallbackOwner field_1C;
    u8 unknown_20[0x10];
    s32 field_30;
    Ref<Object_16> field_34;
    Ref<Object_14> field_38;
    u8 unknown_3C[0x4];
    float field_40;
    u8 field_44;
    u8 unknown_45[0x7];
    u8 field_4C;
    u8 unknown_4D[0x7];
    s32 field_54;
    u8 unknown_58[0x130];
    s32 field_188;
    u8 unknown_18C[0x18];
    Object_13 field_1A4;
};
static_assert(sizeof(CommandControllerBase) == 0x1AC);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x30];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_15) == 0x3C);
struct Object_16 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x1F83];
    s32 field_1FE4;
};
static_assert(sizeof(Object_16) == 0x1FE8);
struct CommandTargetDescriptor {
    s32 classOrdinal00;
    u8 field_4;
    u8 unknown_5[0x1];
    u16 field_6;
    u8 field_8;
    u8 unknown_9[0x3];
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(CommandTargetDescriptor) == 0x18);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct CommandTarget {
    u8 isUnit;
    u8 isPlace;
    u8 unknown_2[0x6];
    Vec3 place;
};
static_assert(sizeof(CommandTarget) == 0x14);
struct Object_20 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_20) == 0x178);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
