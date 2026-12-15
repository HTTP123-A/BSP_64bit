// xcamera_and_inputb1bf40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_inputb1bf40e {
#pragma pack(push, 1)
struct RenderCommand;
struct Object_2;
struct PlaneSet;
struct D3D9Renderer;
struct Camera;
struct Color;
struct Object_7;
struct Matrix;
struct Object_8;
struct Matrix4f;
struct Object_11;
struct Plane;
struct AmbientLight;
struct PointerArray;
struct ShaderBuilder;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct LogicalTextureBase;
struct DestroyNativeInstanceGeneratorBinding_2;
struct Object_25;
struct InstanceGeneratorBinding;
struct Object_27;
struct PixelShader;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct TypeInfo;
struct Object_38;
struct TypeId;
struct ResourceInstance;
struct ResourceInstanceTypeTree;
struct Object_42;
struct Object_43;
struct Object_45;
struct Object_44;
struct CameraParser;

struct RenderCommand {
    u8 unknown_0[0x28];
    Ref<Object_2> field_28;
};
static_assert(sizeof(RenderCommand) == 0x2C);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct PlaneSet {
    u8 unknown_0[0x140];
    s32 count;
};
static_assert(sizeof(PlaneSet) == 0x144);
struct D3D9Renderer {
    u8 unknown_0[0x17C0];
    PlaneSet field_17C0;
    u8 unknown_1904[0xE8];
    u32 field_19EC;
    u32 field_19F0;
    u8 unknown_19F4[0x15D];
    u8 field_1B51;
    u8 unknown_1B52[0x2];
};
static_assert(sizeof(D3D9Renderer) == 0x1B54);
struct Camera {
    u8 unknown_0[0x184];
    Ref<AmbientLight> ambientLight_184;
    u8 unknown_188[0x10];
    u32 drawKind;
    s32 shows;
};
static_assert(sizeof(Camera) == 0x1A0);
struct Color {
    u32 field_0;
};
static_assert(sizeof(Color) == 0x4);
struct Object_7 {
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
static_assert(sizeof(Object_7) == 0x3C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_8 {
    u8 unknown_0[0x10];
    Matrix field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Matrix4f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix4f) == 0x4);
struct Object_11 {
    u8 unknown_0[0x140];
    s32 field_140;
};
static_assert(sizeof(Object_11) == 0x144);
struct Plane {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Plane) == 0x4);
struct AmbientLight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AmbientLight) == 0x4);
struct PointerArray {
    Ref<Object_18> block;
    u32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct ShaderBuilder {
    u8 unknown_0[0x4];
    PointerArray field_4;
    u32 field_C;
    u8 unknown_10[0x3C];
    u32 field_4C;
    u8 unknown_50[0x20];
    Ref<Object_17> field_70;
    Ref<Object_21> field_74;
};
static_assert(sizeof(ShaderBuilder) == 0x78);
struct Object_17 {
    u8 unknown_0[0x1F];
    u8 field_1F;
    u32 field_20;
    u8 unknown_24[0xAC];
    Ref<Object_20> field_D0;
    u32 field_D4;
};
static_assert(sizeof(Object_17) == 0xD8);
struct Object_18 {
    u8 items_0[1];
};
static_assert(sizeof(Object_18) == 0x1);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0xD0];
    Ref<Object_22> field_D0;
    u32 field_D4;
};
static_assert(sizeof(Object_21) == 0xD8);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct LogicalTextureBase {
    s32 vtable00;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(LogicalTextureBase) == 0x10);
struct DestroyNativeInstanceGeneratorBinding_2 {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_25> field_C;
};
static_assert(sizeof(DestroyNativeInstanceGeneratorBinding_2) == 0x10);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct InstanceGeneratorBinding {
    u8 unknown_0[0xC];
    Ref<Object_27> field_C;
};
static_assert(sizeof(InstanceGeneratorBinding) == 0x10);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct PixelShader {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PixelShader) == 0x8);
struct Object_29 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    Ref<Object_33> field_0;
    String field_4;
    Ref<Object_36> field_C;
    s32 field_10;
    String field_14;
    String field_1C;
    String field_24;
    String field_2C;
    String field_34;
    String field_3C;
    String field_44;
    String field_4C;
    String field_54;
};
static_assert(sizeof(Object_31) == 0x5C);
struct Object_32 {
    Ref<Object_30> field_0;
    Ref<s32> field_4;
    Ref<u32> field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct TypeInfo {
    Ref<TypeId> id;
    Ref<TypeId> rootId;
    Ref<TypeId> name;
    s32 vptrAfter;
};
static_assert(sizeof(TypeInfo) == 0x10);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<TypeId> typeId_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct TypeId {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TypeId) == 0x4);
struct ResourceInstance {
    s32 table;
    s32 users;
    Ref<Object_44> resource;
    s32 unused;
};
static_assert(sizeof(ResourceInstance) == 0x10);
struct ResourceInstanceTypeTree {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ResourceInstanceTypeTree) == 0x4);
struct Object_42 {
    s32 field_0;
    Ref<Object_44> field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    Ref<Object_44> field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_45 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_45) == 0xC);
struct Object_44 {
    u8 unknown_0[0x10];
    Object_45 field_10;
};
static_assert(sizeof(Object_44) == 0x1C);
struct CameraParser {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraParser) == 0x4);
#pragma pack(pop)
}
