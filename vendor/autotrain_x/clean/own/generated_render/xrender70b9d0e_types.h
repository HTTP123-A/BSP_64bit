// xrender70b9d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender70b9d0e {
#pragma pack(push, 1)
struct FlagModel;
struct Geometry;
struct Object_4;
struct Material;
struct Object_6;
struct DrawSection;
struct RefPtr;
struct LogicalTextureBase;
struct Object_10;
struct LogicalVertexStream;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct SizedStoragePool;
struct Application;
struct Profiler;
struct Object_21;
struct Object_22;
struct Object_23;
struct LoadingQueue;
struct GeneratedModel;
struct Object_26;
struct Object_27;
struct MeshObject;
struct NoseArt;
struct Vector3;
struct Object_32;
struct UnitWake;
struct Vector2f;
struct Unit;
struct DebugDraw;
struct Object_36;
struct Vector3f;
struct Object_38;
struct BSP;
struct Object_40;
struct Game;
struct TextureAtlas;
struct Object_43;
struct Object_44;
struct VFS;

struct FlagModel {
    u8 unknown_0[0x4];
    s32 references;
    u8 unknown_8[0x70];
    Ref<Object_12> field_78;
    s32 field_7C;
    s32 field_80;
};
static_assert(sizeof(FlagModel) == 0x84);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Geometry) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Material {
    u8 unknown_0[0x4];
    u32 references;
    u8 unknown_8[0x8];
    Ref<LogicalTextureBase> firstTexture;
    u8 unknown_14[0x20];
    u16 textureCount;
    u8 unknown_36[0x2];
};
static_assert(sizeof(Material) == 0x38);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    s32 threshold;
    u32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
    u8 unknown_1C[0x4];
    Ref<Material> material;
    u8 unknown_24[0x18];
    Ref<LogicalVertexStream> firstStream;
};
static_assert(sizeof(DrawSection) == 0x40);
struct RefPtr {
    u32 field_0;
    Ref<DrawSection> drawSection_4;
    float field_8;
    Ref<Object_12> field_C;
    Ref<DrawSection> drawSection_10;
};
static_assert(sizeof(RefPtr) == 0x14);
struct LogicalTextureBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalTextureBase) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct LogicalVertexStream {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0x8];
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
};
static_assert(sizeof(LogicalVertexStream) == 0x38);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    float field_0;
    u8 unknown_4[0x28];
    u32 field_2C;
};
static_assert(sizeof(Object_13) == 0x30);
struct Object_14 {
    u8 unknown_0[0x8];
    Ref<Object_6> field_8;
    u8 unknown_C[0x8];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_14) == 0x24);
struct Object_15 {
    float field_0;
    u8 unknown_4[0x28];
    u32 field_2C;
};
static_assert(sizeof(Object_15) == 0x30);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    s32 field_14;
    u8 unknown_18[0x14];
    u32 field_2C;
};
static_assert(sizeof(Object_16) == 0x30);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Application {
    u8 unknown_0[0x14];
    Ref<Game> game_14;
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Application) == 0x1C);
struct Profiler {
    u8 unknown_0[0x24];
    Ref<Ref<Profiler>> field_24;
};
static_assert(sizeof(Profiler) == 0x28);
struct Object_21 {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
};
static_assert(sizeof(Object_21) == 0x5D8);
struct Object_22 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x181];
    u8 field_181;
    u8 unknown_182[0x2];
};
static_assert(sizeof(Object_23) == 0x184);
struct LoadingQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LoadingQueue) == 0x4);
struct GeneratedModel {
    s32 vtable;
    u8 unknown_4[0x30];
    Ref<GeneratedModel> firstChild;
    u8 unknown_38[0x4];
    Ref<GeneratedModel> nextSibling;
};
static_assert(sizeof(GeneratedModel) == 0x40);
struct Object_26 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_26) == 0x24);
struct Object_27 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct NoseArt {
    u8 unknown_0[0xE0];
    s32 items_E0[1];
};
static_assert(sizeof(NoseArt) == 0xE4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
};
static_assert(sizeof(Vector3) == 0x24);
struct Object_32 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_32) == 0x20);
struct UnitWake {
    u8 items_0[976];
    Vector3 field_3D0;
};
static_assert(sizeof(UnitWake) == 0x3F4);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector2f) == 0x18);
struct Unit {
    u8 unknown_0[0xBD0];
    UnitWake field_BD0;
};
static_assert(sizeof(Unit) == 0xFC4);
struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(DebugDraw) == 0xC);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_36) == 0x10);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_38 {
    float field_0;
    float field_4;
    float field_8;
    DebugDraw field_C;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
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
};
static_assert(sizeof(Object_38) == 0x7C);
struct BSP {
    float model;
    float order;
    float field_8;
};
static_assert(sizeof(BSP) == 0xC);
struct Object_40 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_40) == 0x10);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
