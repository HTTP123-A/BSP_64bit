// xrenderb229d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb229d0e {
#pragma pack(push, 1)
struct RendererRecords24;
struct Object_2;
struct Object_3;
struct RendererRecords40;
struct Object_5;
struct Object_6;
struct RendererCapabilityRecords;
struct Object_8;
struct PhysicalIndexBuffer;
struct Renderer;
struct Matrix4f;
struct RendererRecordGuard;
struct RendererRecords20;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct HardwareLayoutPair;
struct Object_24;
struct RendererSingletonSubobject;
struct SingletonLifetime;
struct Object_27;
struct Object_28;

struct RendererRecords24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords24) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct RendererRecords40 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords40) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_6) == 0x28);
struct RendererCapabilityRecords {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererCapabilityRecords) == 0xC);
struct Object_8 {
    s32 field_0;
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
};
static_assert(sizeof(Object_8) == 0x8);
struct PhysicalIndexBuffer {
    u8 unknown_0[0x8];
    Ref<Ref<Object_28>> field_8;
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
};
static_assert(sizeof(PhysicalIndexBuffer) == 0x28);
struct Renderer {
    u8 unknown_0[0xC];
    s32 batches;
};
static_assert(sizeof(Renderer) == 0x10);
struct Matrix4f {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    u8 unknown_28[0x4];
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix4f) == 0x3C);
struct RendererRecordGuard {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(RendererRecordGuard) == 0x8);
struct RendererRecords20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords20) == 0xC);
struct Object_14 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_18 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_18) == 0x28);
struct Object_19 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_19) == 0x28);
struct Object_20 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct HardwareLayoutPair {
    s32 items_0[1];
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(HardwareLayoutPair) == 0x18);
struct Object_24 {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_24) == 0x18);
struct RendererSingletonSubobject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererSingletonSubobject) == 0x4);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_27> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_27 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_27) == 0x1C);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
