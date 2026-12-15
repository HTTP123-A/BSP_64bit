#pragma once
#include "../auto/auto_support.h"

namespace game::h66dd00 {
#pragma pack(push, 1)
struct SupportSites;
struct ObjectList;
struct SiteEntry;
struct Length_error_std;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;

struct SupportSites {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(SupportSites) == 0x8);
struct ObjectList {
    u32 unknown_0;
    Ref<Object_9> head;
    s32 count;
};
static_assert(sizeof(ObjectList) == 0xC);
struct SiteEntry {
    u32 site;
    ObjectList units;
};
static_assert(sizeof(SiteEntry) == 0x10);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_4 {
    u8 unknown_0[0x344];
    s32 field_344;
    u8 unknown_348[0x43C];
    Length_error_std field_784;
    s32 field_78C;
};
static_assert(sizeof(Object_4) == 0x790);
struct Object_6 {
    u8 unknown_0[0x19CC];
    Ref<Object_7> field_19CC;
};
static_assert(sizeof(Object_6) == 0x19D0);
struct Object_7 {
    u8 unknown_0[0x16C];
    Ref<Object_8> field_16C;
    u8 unknown_170[0x248];
    Ref<Object_13> field_3B8;
};
static_assert(sizeof(Object_7) == 0x3BC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
    Ref<Object_4> field_8;
    Length_error_std field_C;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    s32 field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_14>> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
#pragma pack(pop)
}
