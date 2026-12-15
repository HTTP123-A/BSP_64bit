// xrenderbbcba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderbbcba0e {
#pragma pack(push, 1)
struct Object_2;
struct CausticsTextureSource;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Atmosphere;
struct Object_10;
struct SkyBox;
struct Matrix;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Node;
struct Object_18;
struct SizedStoragePool;
struct Object_20;
struct GeneratedModel;
struct RenderableBounds;
struct Object_23;
struct Material;
struct LogicalTextureBase;
struct RandomThreads;
struct RandomState;
struct Profiler;
struct ProfilerBase;
struct MemoryStream;
struct RenderEntry;
struct Object_32;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_4> field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct CausticsTextureSource {
    u8 unknown_0[0x20];
    Object_2 field_20;
    float field_30;
};
static_assert(sizeof(CausticsTextureSource) == 0x34);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_4> field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x1E];
    u8 field_1E;
    u8 field_1F;
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_4> field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Atmosphere {
    u8 unknown_0[0xC];
    Ref<Object_15> skyBox18;
    u8 unknown_10[0x8];
    Ref<SkyBox> skyBox_18;
};
static_assert(sizeof(Atmosphere) == 0x1C);
struct Object_10 {
    u8 unknown_0[0x50];
    s32 field_50;
    u32 field_54;
};
static_assert(sizeof(Object_10) == 0x58);
struct SkyBox {
    u32 table;
    s32 field_4;
    Ref<Object_15> field_8;
    Ref<Atmosphere> atmosphere_C;
    Ref<Object_12> field_10;
    Ref<Node> node_14;
    Ref<s32> field_18;
    s32 field_1C;
    s32 field_20;
    Ref<s32> field_24;
    s32 field_28;
    s32 field_2C;
    float field_30;
    Object_10 field_34;
    u8 unknown_8C[0xA0];
    s32 field_12C;
};
static_assert(sizeof(SkyBox) == 0x130);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    Ref<Object_14> field_0;
    u8 unknown_4[0x50];
    s32 field_54;
};
static_assert(sizeof(Object_13) == 0x58);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Node {
    u8 unknown_0[0x34];
    Ref<GeneratedModel> firstChild;
    u8 unknown_38[0x100];
    u32 boundsState;
};
static_assert(sizeof(Node) == 0x13C);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_20 {
    u8 unknown_0[0x34];
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    u8 unknown_7C[0x8];
    Ref<Object_32> field_84;
};
static_assert(sizeof(Object_20) == 0x88);
struct GeneratedModel {
    u8 unknown_0[0x3C];
    Ref<GeneratedModel> nextSibling;
    u8 unknown_40[0xF8];
    u32 boundsFlags;
};
static_assert(sizeof(GeneratedModel) == 0x13C);
struct RenderableBounds {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderableBounds) == 0x4);
struct Object_23 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_23) == 0x24);
struct Material {
    u8 unknown_0[0x10];
    Ref<LogicalTextureBase> firstTexture;
    u8 unknown_14[0x20];
    u16 textureCount;
    u8 unknown_36[0x2];
};
static_assert(sizeof(Material) == 0x38);
struct LogicalTextureBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalTextureBase) == 0x4);
struct RandomThreads {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RandomThreads) == 0x4);
struct RandomState {
    u8 unknown_0[0x9C4];
    u8 guardAllowed;
    u8 guardEnabled;
    u8 unknown_9C6[0x2];
};
static_assert(sizeof(RandomState) == 0x9C8);
struct Profiler {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Profiler) == 0x2C);
struct ProfilerBase {
    s32 field_0;
};
static_assert(sizeof(ProfilerBase) == 0x4);
struct MemoryStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MemoryStream) == 0x4);
struct RenderEntry {
    float field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(RenderEntry) == 0x1C);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
#pragma pack(pop)
}
