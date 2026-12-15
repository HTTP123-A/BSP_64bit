// xshared415450e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared415450e {
#pragma pack(push, 1)
struct Object_1;
struct Math;
struct RefCountedHandle;
struct Object_4;
struct GameSettings;
struct CriticalSection;
struct Object_7;
struct CountedPtrArray;
struct CountedPtrArrayAt30;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct RefCountedHandle {
    s32 field_0;
};
static_assert(sizeof(RefCountedHandle) == 0x4);
struct Object_4 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct GameSettings {
    s32 language;
};
static_assert(sizeof(GameSettings) == 0x4);
struct CriticalSection {
    Ref<Object_7> field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct Object_7 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct CountedPtrArray {
    s32 field_0;
};
static_assert(sizeof(CountedPtrArray) == 0x4);
struct CountedPtrArrayAt30 {
    u8 unknown_0[0x30];
    CountedPtrArray field_30;
};
static_assert(sizeof(CountedPtrArrayAt30) == 0x34);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    float field_0;
    float field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
#pragma pack(pop)
}
