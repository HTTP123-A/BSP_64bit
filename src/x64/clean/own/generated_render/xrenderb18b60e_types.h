// xrenderb18b60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb18b60e {
#pragma pack(push, 1)
struct LightingRecord;
struct Material;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct MaterialEffect;
struct TextureResourceBase;
struct TextureSourceRegistry;
struct Object_11;
struct TypeInfo;
struct Object_13;
struct SizedStoragePool;
struct RenderEntries;
struct RenderBatchLock;
struct RenderCommandQueueBase;
struct RenderLabelLock;
struct Object_19;

struct LightingRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LightingRecord) == 0x4);
struct Material {
    s32 vtable;
    s32 references;
    s32 field_8;
    Ref<Object_4> actualPhysicalTypeIds0109dc30;
    Ref<Object_5> firstTexture[10];
    LightingRecord colour;
    u8 unknown_3C[0x40];
    Ref<Object_6> shader;
    Ref<String> parameters;
    u8 unknown_84[0x7C];
    s32 parameterCount;
    s32 field_104;
    s32 field_108;
    u8 field_10C;
    u8 field_10D;
    u8 unknown_10E[0x2];
};
static_assert(sizeof(Material) == 0x110);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
    Ref<Object_4> field_C;
    Ref<Object_5> field_10;
    u8 unknown_14[0x20];
    u16 field_34;
    u8 unknown_36[0x2];
    u32 field_38;
    u8 unknown_3C[0x40];
    Ref<Object_6> field_7C;
    u8 unknown_80[0x84];
    s32 field_104;
    s32 field_108;
    u8 unknown_10C[0x1];
    u8 field_10D;
    u8 unknown_10E[0x2];
};
static_assert(sizeof(Object_3) == 0x110);
struct Object_4 {
    u8 unknown_0[0x4];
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
    s32 field_4;
    u8 unknown_8[0xAC];
    u8 field_B4;
    u8 unknown_B5[0x3];
};
static_assert(sizeof(Object_6) == 0xB8);
struct MaterialEffect {
    u8 unknown_0[0x3C];
    String items_3C[1];
    u8 unknown_44[0x50];
    u16 field_94;
    u8 unknown_96[0x2];
};
static_assert(sizeof(MaterialEffect) == 0x98);
struct TextureResourceBase {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(TextureResourceBase) == 0x8);
struct TextureSourceRegistry {
    u8 unknown_0[0x8];
    Ref<Object_11> field_8;
    s32 field_C;
};
static_assert(sizeof(TextureSourceRegistry) == 0x10);
struct Object_11 {
    u8 unknown_0[0x28];
    Ref<Object_19> field_28;
    u32 field_2C;
};
static_assert(sizeof(Object_11) == 0x30);
struct TypeInfo {
    s32 id;
    s32 rootId;
    s32 name;
};
static_assert(sizeof(TypeInfo) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct RenderEntries {
    s32 items_0[1];
};
static_assert(sizeof(RenderEntries) == 0x4);
struct RenderBatchLock {
    s32 field_0;
};
static_assert(sizeof(RenderBatchLock) == 0x4);
struct RenderCommandQueueBase {
    s32 field_0;
};
static_assert(sizeof(RenderCommandQueueBase) == 0x4);
struct RenderLabelLock {
    s32 field_0;
};
static_assert(sizeof(RenderLabelLock) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
#pragma pack(pop)
}
