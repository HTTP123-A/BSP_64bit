// xrender860be0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender860be0e {
#pragma pack(push, 1)
struct DebugDraw;
struct Object_2;
struct Landscape;
struct Material;
struct Object_6;
struct MeshObject;
struct IntPairVector;
struct Object_9;
struct RendererResolutionPairs;
struct Simple3dScene;
struct RenderCommandQueue;
struct Flag;
struct Object_15;
struct SurrenderSubscription;
struct ArchiveWriter;
struct Object_17;
struct ArchiveReader;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;

struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(DebugDraw) == 0x24);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Landscape {
    s32 vptr00;
    u8 unknown_4[0x30];
    Ref<Landscape> landscape_34;
    u8 unknown_38[0x4];
    Ref<Landscape> landscape_3C;
};
static_assert(sizeof(Landscape) == 0x40);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_6 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_6) == 0x24);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct IntPairVector {
    Ref<Object_9> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(IntPairVector) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct RendererResolutionPairs {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(RendererResolutionPairs) == 0xC);
struct Simple3dScene {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Simple3dScene) == 0xC);
struct RenderCommandQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCommandQueue) == 0x4);
struct Flag {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(Flag) == 0x5C);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct SurrenderSubscription {
    s32 vtable;
    String values;
    s32 party;
    Object_15 field_10;
};
static_assert(sizeof(SurrenderSubscription) == 0x1C);
struct ArchiveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriter) == 0x4);
struct Object_17 {
    s32 field_0;
    Ref<char> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_19) == 0x14);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
#pragma pack(pop)
}
