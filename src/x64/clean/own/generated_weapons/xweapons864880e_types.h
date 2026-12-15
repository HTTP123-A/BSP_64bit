// xweapons864880e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons864880e {
#pragma pack(push, 1)
struct Object_2;
struct DamageableClass;
struct Object_3;
struct ReferencePayload;
struct Object_5;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct DamageableClass {
    s32 vptr;
    s32 refCount;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    s32 pointsCapacitySign;
    s32 pointsBuf;
    s32 str38Len;
    s32 str3cData;
    s32 ref50;
    s32 buf54;
    u8 unknown_34[0x4];
    s32 str5cData;
    s32 frameTree;
    s32 field_40;
    u8 field_44;
    u8 unknown_45[0xB];
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    s32 field_5C;
    Object_2 field_60;
};
static_assert(sizeof(DamageableClass) == 0x6C);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x49];
    u8 field_55;
    u8 unknown_56[0x2];
};
static_assert(sizeof(Object_3) == 0x58);
struct ReferencePayload {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(ReferencePayload) == 0x8);
struct Object_5 {
    s32 field_0;
    Ref<String> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
