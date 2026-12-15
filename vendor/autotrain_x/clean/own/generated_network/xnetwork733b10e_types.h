// xnetwork733b10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork733b10e {
#pragma pack(push, 1)
struct SessionMessage;
struct XLiveApplication;
struct BitCursor;
struct Object_5;
struct PathObject;
struct Object_7;
struct Object_8;
struct Object_10;
struct LandConvoy;
struct Object_12;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct SizedStoragePool;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Vt00CFF354;
struct XenonSystemManager;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    String name;
    u8 unknown_20[0xF0];
    u16 field_110;
    u8 unknown_112[0x2];
    s32 field_114;
    s32 field_118;
    float field_11C;
    float field_120;
    float field_124;
    Ref<u16> field_128;
    u8 field_12C;
    u8 unknown_12D[0x3];
    float field_130;
};
static_assert(sizeof(SessionMessage) == 0x134);
struct XLiveApplication {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveApplication) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_5 {
    u8 unknown_0[0x344];
    Ref<PathObject> pathObject_344;
    u8 unknown_348[0xC];
    s32 field_354;
    s32 field_358;
    float field_35C;
    float field_360;
    float field_364;
    float field_368;
    u8 unknown_36C[0x2C];
    Ref<Ref<Object_8>> field_398;
    u8 unknown_39C[0xD];
    u8 field_3A9;
    u8 unknown_3AA[0x2];
};
static_assert(sizeof(Object_5) == 0x3AC);
struct PathObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PathObject) == 0x4);
struct Object_7 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_7) == 0x178);
struct Object_8 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_8) == 0x178);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_18> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct LandConvoy {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x8];
    s32 field_3C;
    u8 unknown_40[0x14];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x18];
    u32 field_74;
    u8 unknown_78[0x48];
    Ref<Object_13> field_C0;
    u8 unknown_C4[0x290];
    s32 field_354;
    s32 field_358;
    float field_35C;
    float field_360;
    float field_364;
    float field_368;
    u8 unknown_36C[0x28];
    Object_10 field_394;
    u8 unknown_3A4[0x4];
    u8 field_3A8;
    u8 field_3A9;
    u8 unknown_3AA[0x2];
    float field_3AC;
    u8 unknown_3B0[0x8];
    s32 field_3B8;
    s32 field_3BC;
};
static_assert(sizeof(LandConvoy) == 0x3C0);
struct Object_12 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    s32 field_0;
    String field_4;
    Ref<Object_15> field_C;
    String field_10;
    String field_18;
    String field_20;
    String field_28;
    String field_30;
    u8 items_38[5];
    u8 unknown_3D[0x3];
};
static_assert(sizeof(Object_11) == 0x40);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 items_0[1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct SizedStoragePool {
    u8 config[1];
    u8 unknown_1[0x3];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_18 {
    Ref<char> entity_0;
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x344];
    s32 field_344;
    u8 unknown_348[0xC];
    s32 field_354;
    s32 field_358;
    float field_35C;
    float field_360;
    float field_364;
    float field_368;
    u8 unknown_36C[0x28];
    Object_10 field_394;
    u8 unknown_3A4[0x5];
    u8 field_3A9;
    u8 unknown_3AA[0x2];
};
static_assert(sizeof(Object_21) == 0x3AC);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Vt00CFF354 {
    s32 field_0;
};
static_assert(sizeof(Vt00CFF354) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
