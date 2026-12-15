// xshared990d60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared990d60e {
#pragma pack(push, 1)
struct Vtable_D1D50C;
struct Vtable_D1D20C;
struct Object_2;
struct StdBasicStreambuf;
struct Object_5;
struct ContentPackageArray;
struct Object_7;
struct ContentPackageList;
struct TargetObserver;
struct BotConditionTurnTo;
struct Vt00D1FDB8;

struct Vtable_D1D50C {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vtable_D1D50C) == 0x4);
struct Vtable_D1D20C {
    s32 field_0;
};
static_assert(sizeof(Vtable_D1D20C) == 0x4);
struct Object_2 {
    u8 unknown_0[0x58];
    Vtable_D1D20C field_58;
};
static_assert(sizeof(Object_2) == 0x5C);
struct StdBasicStreambuf {
    u8 unknown_0[0x3C];
    Ref<Object_5> field_3C;
};
static_assert(sizeof(StdBasicStreambuf) == 0x40);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct ContentPackageArray {
    s32 data;
};
static_assert(sizeof(ContentPackageArray) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct ContentPackageList {
    s32 vtable00;
    ContentPackageArray field_4;
    u8 unknown_8[0x8];
    ContentPackageArray field_10;
};
static_assert(sizeof(ContentPackageList) == 0x14);
struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct BotConditionTurnTo {
    s32 field_0;
    TargetObserver field_4;
};
static_assert(sizeof(BotConditionTurnTo) == 0x8);
struct Vt00D1FDB8 {
    s32 field_0;
};
static_assert(sizeof(Vt00D1FDB8) == 0x4);
#pragma pack(pop)
}
