#pragma once
#include "../auto/auto_support.h"

namespace game::physics_dyn_lcp_solver_store_contact_impulses {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_5;
struct Object_4;
struct Object_6;

struct Object_1 {
    u8 unknown_0[0xEA68];
    Ref<Object_2> field_EA68;
    u8 unknown_EA6C[0x20];
    s32 field_EA8C;
    u8 unknown_EA90[0x4];
    s32 field_EA94;
};
static_assert(sizeof(Object_1) == 0xEA98);
struct Object_2 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_4> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_5 {
    float field_0;
    u8 unknown_4[0x2C];
    u32 field_30;
};
static_assert(sizeof(Object_5) == 0x34);
struct Object_4 {
    u8 unknown_0[0x30];
    Object_5 field_30;
    u8 unknown_64[0x64];
    s32 field_C8;
};
static_assert(sizeof(Object_4) == 0xCC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
