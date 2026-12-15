// xnetwork767b90_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork767b90 {
#pragma pack(push, 1)
struct SessionMessage;
struct SessionMessage2E;
struct Object_3;
struct Object_4;
struct SessionMessage2F;
struct HudMovieScreen;
struct BitCursor;
struct SessionMessage34;
struct Object_9;
struct Object_10;
struct Object_11;
struct LanHostRecord;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Length_error_std;
struct Object_19;
struct SizedStoragePool;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;

struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x48];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x68];
    s32 field_C0;
};
static_assert(sizeof(SessionMessage) == 0xC4);
struct SessionMessage2E {
    u8 unknown_0[0x18];
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(SessionMessage2E) == 0x1C);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct SessionMessage2F {
    u8 unknown_0[0x18];
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(SessionMessage2F) == 0x1C);
struct HudMovieScreen {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(HudMovieScreen) == 0x1C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage34 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u32 field_18;
};
static_assert(sizeof(SessionMessage34) == 0x1C);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Ref<Object_11>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct LanHostRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(LanHostRecord) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    s32 field_0;
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_17> field_0;
    Ref<Ref<Object_17>> field_4;
    String field_8;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_17>> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    u32 field_8;
    u8 unknown_C[0x4];
    Ref<Object_19> field_10;
    u32 field_14;
};
static_assert(sizeof(Length_error_std) == 0x18);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    s32 field_8;
    Ref<SizedStoragePool> sizedStoragePool_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_21 {
    u8 unknown_0[0xC];
    u32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 unknown_0[0xC];
    u32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
#pragma pack(pop)
}
