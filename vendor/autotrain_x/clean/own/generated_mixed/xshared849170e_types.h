// xshared849170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared849170e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct LuaBinding;
struct BitCursor;
struct StationaryClass;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct StationaryProp;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Vt00D0D314;
struct CG;
struct EffectSquareRumble;
struct AlternatingForceEvent;
struct Object_22;
struct Object_23;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct LuaBinding {
    u8 unknown_0[0x1C];
    s32 count;
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(LuaBinding) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct StationaryClass {
    s32 field_0;
    u8 unknown_4[0x4];
    String field_8;
    String field_10;
    Ref<Object_7> field_18;
    u8 unknown_1C[0xC];
    Ref<Object_8> field_28;
};
static_assert(sizeof(StationaryClass) == 0x2C);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    Ref<Object_9> field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_15> field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_15> field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct StationaryProp {
    u8 unknown_0[0x19C];
    Ref<Object_15> field_19C;
};
static_assert(sizeof(StationaryProp) == 0x1A0);
struct Object_14 {
    u8 unknown_0[0x30];
    Ref<Object_9> field_30;
};
static_assert(sizeof(Object_14) == 0x34);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    float field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Vt00D0D314 {
    s32 field_0;
};
static_assert(sizeof(Vt00D0D314) == 0x4);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct EffectSquareRumble {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectSquareRumble) == 0x4);
struct AlternatingForceEvent {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AlternatingForceEvent) == 0x4);
struct Object_22 {
    Ref<Object_23> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
