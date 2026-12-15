#pragma once
#include "../auto/auto_support.h"

namespace game::h780670 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct ReconDetection;
struct Session;

struct Object_1 {
    u32 table;
    u8 unknown_4[0x8];
    s32 field_C;
    u8 unknown_10[0x8];
    u16 field_18;
    u8 unknown_1A[0x6];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_1) == 0x28);
struct Object_2 {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
};
static_assert(sizeof(Object_2) == 0x5D8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_4>> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct ReconDetection {
    u8 unknown_0[0x34];
};
static_assert(sizeof(ReconDetection) == 0x34);
struct Session {
    u8 unknown_0[0xBD];
    u8 field_BD;
    u8 unknown_BE[0x12A];
    ReconDetection items_1E8[1];
};
static_assert(sizeof(Session) == 0x21C);
#pragma pack(pop)
}
