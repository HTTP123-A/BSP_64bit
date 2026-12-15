// xscene70bee0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene70bee0e {
#pragma pack(push, 1)
struct FlagParams;
struct FlagModel;
struct Object_3;
struct Object_4;
struct MeshObject;
struct MeshElement;
struct SceneNode;
struct Object_8;
struct Object_9;
struct LogicalTextureBase;
struct Object_11;
struct ModelInstance;
struct Object_13;
struct CG;
struct GameResourceParsers;
struct ResourceManager;
struct Object_18;
struct GameResource;
struct Object_20;
struct Object_19;
struct Object_21;
struct Object_23;
struct Object_22;
struct ResourceItemNote;
struct ResourceItemZoneDesc;
struct Resource;
struct Effect;

struct FlagParams {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FlagParams) == 0x4);
struct FlagModel {
    u8 unknown_0[0x184];
    FlagParams field_184;
    u8 unknown_188[0xC];
    Ref<Object_4> field_194;
};
static_assert(sizeof(FlagModel) == 0x198);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x44];
    float field_44;
    float field_48;
};
static_assert(sizeof(Object_4) == 0x4C);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct MeshElement {
    u8 unknown_0[0x20];
    Ref<Object_8> material;
};
static_assert(sizeof(MeshElement) == 0x24);
struct SceneNode {
    s32 vtable;
    u8 unknown_4[0x30];
    Ref<SceneNode> sceneNode_34;
    u8 unknown_38[0x4];
    Ref<SceneNode> next;
};
static_assert(sizeof(SceneNode) == 0x40);
struct Object_8 {
    u8 unknown_0[0x10];
    Ref<LogicalTextureBase> logicalTextureBase_10;
    u8 unknown_14[0x20];
    u16 field_34;
    u8 unknown_36[0x46];
    Ref<Effect> effect_7C;
};
static_assert(sizeof(Object_8) == 0x80);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct LogicalTextureBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalTextureBase) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct ModelInstance {
    u8 unknown_0[0x160];
    Ref<Object_13> field_160;
};
static_assert(sizeof(ModelInstance) == 0x164);
struct Object_13 {
    u8 unknown_0[0xC];
    Ref<SceneNode> sceneNode_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct GameResourceParsers {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResourceParsers) == 0x4);
struct ResourceManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ResourceManager) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct GameResource {
    s32 other;
    u8 unknown_4[0x44];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    Object_18 field_64;
    s32 field_70;
};
static_assert(sizeof(GameResource) == 0x74);
struct Object_20 {
    Ref<Object_20> field_0;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    Object_20 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_19) == 0x1C);
struct Object_21 {
    Ref<Object_22> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_22 {
    u8 unknown_0[0xC];
    Object_23 field_C;
    u8 unknown_10[0xC];
    u32 field_1C;
    u32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_22) == 0x28);
struct ResourceItemNote {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(ResourceItemNote) == 0x24);
struct ResourceItemZoneDesc {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0xC];
    s32 field_2C;
    u32 field_30;
};
static_assert(sizeof(ResourceItemZoneDesc) == 0x34);
struct Resource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Resource) == 0x4);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
#pragma pack(pop)
}
