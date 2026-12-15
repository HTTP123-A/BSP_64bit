// xai41e960e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai41e960e {
#pragma pack(push, 1)
struct CriticalSection;
struct Object_3;
struct Object_4;
struct AvoidZoneManager;
struct Object_5;
struct Object_6;
struct DYN;
struct Object_7;
struct AvoidZoneRegistry;
struct Object_10;
struct Object_11;
struct Object_12;
struct TerrainGridLayer;
struct Object_14;
struct CharacterString;
struct Logic_error_std;
struct Object_17;

struct CriticalSection {
    s32 field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct Object_3 {
    Ref<Object_12> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct AvoidZoneManager {
    s32 vtable;
    CriticalSection criticalSection;
    Object_3 groupSlots;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 groupCount;
    u8 unknown_5C[0x4];
    Ref<Object_5> vectorFirst;
    Ref<Object_5> vectorLast;
    s32 vectorEnd;
    Object_4 field_6C;
};
static_assert(sizeof(AvoidZoneManager) == 0x78);
struct Object_5 {
    s32 items_0[1];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x18];
    Ref<DYN> dyn_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    DYN field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct AvoidZoneRegistry {
    s32 vtable;
    u32 field_4;
};
static_assert(sizeof(AvoidZoneRegistry) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    Ref<Object_10> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct TerrainGridLayer {
    s32 vtable;
    u8 unknown_4[0x18];
    s32 gridFirst;
    s32 gridLast;
    s32 gridEnd;
};
static_assert(sizeof(TerrainGridLayer) == 0x28);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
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
    Ref<Object_10> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
#pragma pack(pop)
}
