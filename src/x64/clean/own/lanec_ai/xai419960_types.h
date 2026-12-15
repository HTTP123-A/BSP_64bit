// xai419960_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai419960 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct CharacterString;
struct Logic_error_std;
struct Object_9;
struct SceneRecordList;
struct Object_11;
struct Metric;
struct Object_13;
struct Object_14;
struct Object_15;
struct SessionMessage;
struct SizedStoragePool;
struct Object_19;
struct Object_20;
struct DYN;
struct Object_21;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct XLiveHostQos;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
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
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct SceneRecordList {
    s32 field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(SceneRecordList) == 0xC);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Metric {
    u8 unknown_0[0x8];
    Ref<Object_14> field_8;
};
static_assert(sizeof(Metric) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_15) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    String name;
};
static_assert(sizeof(SessionMessage) == 0x20);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct Object_21 {
    Ref<Object_21> field_0;
    Ref<Object_21> field_4;
    DYN field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_23 {
    s32 field_0;
    Ref<Ref<Object_25>> field_4;
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    Ref<Object_25> field_0;
    Ref<Ref<Object_25>> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_25>> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct XLiveHostQos {
    u8 unknown_0[0x78];
    s32 field_78;
    u8 unknown_7C[0xC];
    s32 field_88;
    s32 field_8C;
    s32 field_90;
};
static_assert(sizeof(XLiveHostQos) == 0x94);
#pragma pack(pop)
}
