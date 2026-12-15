// xaia03b00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia03b00e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct VehicleClassRegistry;
struct AiMappedCache;
struct CharacterString;
struct Logic_error_std;
struct Object_17;
struct Bad_alloc_std;
struct Object_19;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    Ref<Object_2> field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0xC];
    u32 field_C;
    s32 field_10;
    u32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_8) == 0x20);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct VehicleClassRegistry {
    Ref<s32> slots;
};
static_assert(sizeof(VehicleClassRegistry) == 0x4);
struct AiMappedCache {
    u8 unknown_0[0x4];
    VehicleClassRegistry field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 items_10[1];
};
static_assert(sizeof(AiMappedCache) == 0x14);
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
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_19 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_19) == 0x20);
#pragma pack(pop)
}
