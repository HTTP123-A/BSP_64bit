// xships651350_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships651350 {
#pragma pack(push, 1)
struct HudSubmarineScreen;
struct SessionMessage130;
struct SessionMessageA8;
struct BitCursor;
struct SessionMessageA9;
struct SessionMessage167;
struct Object_7;
struct Object_9;
struct Object_8;
struct AirOps;
struct Object_11;
struct Observer;
struct LegacySboString;
struct Length_error_std;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct HudTacticalSheetScreen;

struct HudSubmarineScreen {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(HudSubmarineScreen) == 0xC);
struct SessionMessage130 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage130) == 0x4);
struct SessionMessageA8 {
    s32 field_0;
    u8 unknown_4[0x18];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(SessionMessageA8) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessageA9 {
    s32 field_0;
    u8 unknown_4[0x18];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(SessionMessageA9) == 0x28);
struct SessionMessage167 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage167) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    Object_9 field_8;
};
static_assert(sizeof(Object_8) == 0x1C);
struct AirOps {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(AirOps) == 0x18);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(LegacySboString) == 0x20);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_15 {
    Ref<Object_16> field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_17>> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x1F8];
    Length_error_std field_1F8;
};
static_assert(sizeof(Object_18) == 0x200);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_19>> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct Object_22 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u16 field_0;
    u8 unknown_2[0x2];
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u16 field_C;
    u8 unknown_E[0x2];
    s32 field_10;
    u32 field_14;
    u8 unknown_18[0x8];
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_26) == 0x24);
struct Object_27 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_27) == 0x1FE8);
struct HudTacticalSheetScreen {
    u8 unknown_0[0xC];
    u32 buffers;
};
static_assert(sizeof(HudTacticalSheetScreen) == 0x10);
#pragma pack(pop)
}
