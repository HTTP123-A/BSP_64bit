// xrenderb32920f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb32920f {
#pragma pack(push, 1)
struct RendererSingletonSubobject;
struct Object_3;
struct CriticalSection;
struct Object_5;
struct Object_6;
struct MaterialEffectCache;
struct RendererCapabilityHeaders;
struct Object_8;
struct RendererRecords16;
struct RendererRecords20;
struct RendererRecords24;
struct RendererRecords40;
struct RendererWorkerRecord;
struct D3D9Renderer;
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
struct Node;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;

struct RendererSingletonSubobject {
    s32 field_0;
};
static_assert(sizeof(RendererSingletonSubobject) == 0x4);
struct Object_3 {
    Ref<Object_18> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct MaterialEffectCache {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(MaterialEffectCache) == 0x8);
struct RendererCapabilityHeaders {
    s32 field_0;
};
static_assert(sizeof(RendererCapabilityHeaders) == 0x4);
struct Object_8 {
    u8 unknown_0[0x44];
    Ref<Object_34> field_44;
    s32 field_48;
    s32 field_4C;
    RendererCapabilityHeaders field_50;
};
static_assert(sizeof(Object_8) == 0x54);
struct RendererRecords16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords16) == 0xC);
struct RendererRecords20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords20) == 0xC);
struct RendererRecords24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererRecords24) == 0xC);
struct RendererRecords40 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(RendererRecords40) == 0x8);
struct RendererWorkerRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererWorkerRecord) == 0x4);
struct D3D9Renderer {
    s32 field_0;
    u8 unknown_4[0x8];
    RendererSingletonSubobject field_C;
    u8 unknown_10[0xC];
    Ref<Object_44> field_1C;
    s32 field_20;
    s32 field_24;
    Ref<Object_43> field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x193C];
    Ref<Object_15> field_1970;
    Ref<Object_32> field_1974;
    Ref<Object_33> field_1978;
    Object_3 field_197C;
    u8 unknown_1984[0x8];
    Ref<Object_19> field_198C;
    Ref<Object_31> field_1990;
    u8 unknown_1994[0x8];
    CriticalSection field_199C;
    Ref<Object_16> field_19A0;
    s32 field_19A4;
    s32 field_19A8;
    u8 unknown_19AC[0x4];
    Ref<Object_42> field_19B0;
    s32 field_19B4;
    s32 field_19B8;
    u8 unknown_19BC[0x8];
    Ref<Object_41> field_19C4;
    s32 field_19C8;
    s32 field_19CC;
    u8 unknown_19D0[0x10];
    Ref<Node> node_19E0;
    Ref<Node> node_19E4;
    Ref<Node> node_19E8;
    u8 unknown_19EC[0x8];
    Object_5 field_19F4;
    Ref<Object_30> field_1A10;
    u8 unknown_1A14[0x4C];
    Object_6 field_1A60;
    u8 unknown_1A68[0x30];
    MaterialEffectCache field_1A98;
    u8 unknown_1AA0[0xC];
    Ref<Object_40> field_1AAC;
    s32 field_1AB0;
    s32 field_1AB4;
    Ref<Object_39> field_1AB8;
    s32 field_1ABC;
    s32 field_1AC0;
    Ref<Object_38> field_1AC4;
    s32 field_1AC8;
    s32 field_1ACC;
    Ref<Object_37> field_1AD0;
    s32 field_1AD4;
    s32 field_1AD8;
    Ref<Object_20> field_1ADC;
    s32 field_1AE0;
    s32 field_1AE4;
    Ref<Object_24> field_1AE8;
    s32 field_1AEC;
    s32 field_1AF0;
    Ref<Object_22> field_1AF4;
    s32 field_1AF8;
    s32 field_1AFC;
    Ref<Object_36> field_1B00;
    s32 field_1B04;
    s32 field_1B08;
    Ref<Object_35> field_1B0C;
    s32 field_1B10;
    s32 field_1B14;
    Object_8 field_1B18;
    u8 unknown_1B6C[0x188];
    RendererRecords16 field_1CF4;
    RendererRecords20 field_1D00;
    RendererRecords24 field_1D0C;
    RendererRecords40 field_1D18;
    s32 field_1D20;
    u8 unknown_1D24[0x8];
    RendererWorkerRecord field_1D2C;
};
static_assert(sizeof(D3D9Renderer) == 0x1D30);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    s32 items_0[1];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 items_0[1];
};
static_assert(sizeof(Object_20) == 0x1);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 items_0[1];
};
static_assert(sizeof(Object_22) == 0x1);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 items_0[1];
};
static_assert(sizeof(Object_24) == 0x1);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    u8 items_0[1];
};
static_assert(sizeof(Object_34) == 0x1);
struct Object_35 {
    u8 items_0[1];
};
static_assert(sizeof(Object_35) == 0x1);
struct Object_36 {
    u8 items_0[1];
};
static_assert(sizeof(Object_36) == 0x1);
struct Object_37 {
    u8 items_0[1];
};
static_assert(sizeof(Object_37) == 0x1);
struct Object_38 {
    u8 items_0[1];
};
static_assert(sizeof(Object_38) == 0x1);
struct Object_39 {
    u8 items_0[1];
};
static_assert(sizeof(Object_39) == 0x1);
struct Object_40 {
    u8 items_0[1];
};
static_assert(sizeof(Object_40) == 0x1);
struct Object_41 {
    u8 items_0[1];
};
static_assert(sizeof(Object_41) == 0x1);
struct Object_42 {
    u8 items_0[1];
};
static_assert(sizeof(Object_42) == 0x1);
struct Object_43 {
    u8 items_0[1];
};
static_assert(sizeof(Object_43) == 0x1);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
#pragma pack(pop)
}
