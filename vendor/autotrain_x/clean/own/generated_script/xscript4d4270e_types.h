// xscript4d4270e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript4d4270e {
#pragma pack(push, 1)
struct Object_1;
struct ReferencePointerRange;
struct Object_3;
struct Bad_alloc_std;
struct TacticalLibrary;
struct HudWeaponGroupScreen;
struct Object_8;
struct Object_9;
struct AwardTracker;
struct Object_11;
struct Object_12;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<ReferencePointerRange> referencePointerRange_4;
    Ref<ReferencePointerRange> referencePointerRange_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct ReferencePointerRange {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReferencePointerRange) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct TacticalLibrary {
    s32 field_0;
};
static_assert(sizeof(TacticalLibrary) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x1A];
    Ref<Object_8> entries;
    s32 field_24;
    u8 unknown_28[0x1C];
    s32 field_44;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x48);
struct Object_8 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    u8 unknown_0[0x3D0];
    Ref<Object_12> field_3D0;
};
static_assert(sizeof(Object_9) == 0x3D4);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Object_11 {
    u8 unknown_0[0x54];
    float field_54;
};
static_assert(sizeof(Object_11) == 0x58);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
