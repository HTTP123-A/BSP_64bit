// xscene41c7b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene41c7b0 {
#pragma pack(push, 1)
struct InstanceGenerator;
struct ShaderConstant;
struct Color;
struct Object_4;
struct Direction;
struct Viewport;
struct Object_8;
struct PlaneSet;
struct Object_9;
struct Vector3f;
struct Object_11;
struct RendererVertexPointerArray;
struct Object_13;
struct PointerArray;
struct Object_15;
struct PhysicalVertexBuffer;
struct Renderer;
struct Object_18;
struct Geometry;
struct CommandBuilding;
struct Object_21;
struct Object_22;
struct Object_23;
struct EntityPose;
struct Entity;
struct EffectReference;
struct Object_27;
struct Object_28;
struct Object_29;
struct Math;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;

struct InstanceGenerator {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(InstanceGenerator) == 0x18);
struct ShaderConstant {
    s32 field_0;
};
static_assert(sizeof(ShaderConstant) == 0x4);
struct Color {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Color) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Direction {
    float x;
    float y;
    float field_8;
};
static_assert(sizeof(Direction) == 0xC);
struct Viewport {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x4];
    u32 width;
    u8 unknown_14[0x10];
    u32 field_24;
};
static_assert(sizeof(Viewport) == 0x28);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    s32 field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    s32 field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    s32 field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    s32 field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    s32 field_84;
    u8 unknown_88[0x18];
    u32 field_A0;
};
static_assert(sizeof(Object_8) == 0xA4);
struct PlaneSet {
    u8 unknown_0[0x18];
    Object_8 field_18;
};
static_assert(sizeof(PlaneSet) == 0xBC);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct RendererVertexPointerArray {
    Ref<Object_13> field_0;
    s32 field_4;
};
static_assert(sizeof(RendererVertexPointerArray) == 0x8);
struct Object_13 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct PointerArray {
    Ref<Object_15> block;
    s32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct Object_15 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct PhysicalVertexBuffer {
    u8 unknown_0[0x8];
    PointerArray field_8;
};
static_assert(sizeof(PhysicalVertexBuffer) == 0x10);
struct Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Renderer) == 0x4);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Geometry {
    float field_0;
    float field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct CommandBuilding {
    float word18;
    float field_4;
    float byte1a;
};
static_assert(sizeof(CommandBuilding) == 0xC);
struct Object_21 {
    u8 unknown_0[0x19CC];
    Ref<Object_22> field_19CC;
};
static_assert(sizeof(Object_21) == 0x19D0);
struct Object_22 {
    u8 unknown_0[0x16C];
    Ref<Object_23> field_16C;
};
static_assert(sizeof(Object_22) == 0x170);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct EntityPose {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x698];
    s32 field_7A0;
    u8 unknown_7A4[0x20];
    s32 field_7C4;
    s32 field_7C8;
};
static_assert(sizeof(EntityPose) == 0x7CC);
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x10FC];
    float field_1200;
    float field_1204;
};
static_assert(sizeof(Entity) == 0x1208);
struct EffectReference {
    Ref<Object_27> field_0;
};
static_assert(sizeof(EffectReference) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Math {
    float field_0;
    float field_4;
};
static_assert(sizeof(Math) == 0x8);
struct Object_31 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    float field_0;
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_37) == 0x8);
#pragma pack(pop)
}
