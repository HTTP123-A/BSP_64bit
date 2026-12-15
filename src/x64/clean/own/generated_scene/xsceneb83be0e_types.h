// xsceneb83be0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb83be0e {
#pragma pack(push, 1)
struct Object_2;
struct SceneRegistry;
struct Object_3;
struct Object_4;
struct SceneResource;
struct Object_7;
struct AmbientLight;
struct Object_9;
struct Object_10;
struct InitializeSceneResource_2;
struct Object_12;
struct FallbackResourceType;
struct TypeId;
struct ResourceInterface;
struct CharacterString;
struct Logic_error_std;
struct ResourceInstanceTypeTree;
struct Out_of_range_std;
struct Object_20;
struct Object_21;
struct Object_22;
struct SkinItem;
struct Group;
struct BoneModel;
struct SkinModel;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct SceneRegistry {
    u8 unknown_0[0x4];
    Object_2 field_4;
    u8 unknown_10[0x10];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(SceneRegistry) == 0x28);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SceneResource {
    s32 onZero;
    s32 field_4;
    String field_8;
    s32 field_10;
    SceneRegistry field_14;
};
static_assert(sizeof(SceneResource) == 0x3C);
struct Object_7 {
    u8 unknown_0[0x2];
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_7) == 0x8);
struct AmbientLight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AmbientLight) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct InitializeSceneResource_2 {
    s32 field_0;
    Ref<TypeId> typeId_4;
    s32 field_8;
};
static_assert(sizeof(InitializeSceneResource_2) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct FallbackResourceType {
    s32 field_0;
    s32 field_4;
    Ref<TypeId> typeId_8;
    s32 field_C;
};
static_assert(sizeof(FallbackResourceType) == 0x10);
struct TypeId {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TypeId) == 0x4);
struct ResourceInterface {
    s32 field_0;
};
static_assert(sizeof(ResourceInterface) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct ResourceInstanceTypeTree {
    Ref<ResourceInstanceTypeTree> resourceInstanceTypeTree_0;
    Ref<ResourceInstanceTypeTree> resourceInstanceTypeTree_4;
    Ref<ResourceInstanceTypeTree> resourceInstanceTypeTree_8;
    u8 unknown_C[0x8];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(ResourceInstanceTypeTree) == 0x24);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_20 {
    s32 field_0;
    Ref<ResourceInstanceTypeTree> resourceInstanceTypeTree_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    Ref<ResourceInstanceTypeTree> resourceInstanceTypeTree_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<ResourceInstanceTypeTree> resourceInstanceTypeTree_0;
    Ref<ResourceInstanceTypeTree> resourceInstanceTypeTree_4;
    Ref<ResourceInstanceTypeTree> resourceInstanceTypeTree_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct SkinItem {
    u8 unknown_0[0x28];
    float field_28;
};
static_assert(sizeof(SkinItem) == 0x2C);
struct Group {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Group) == 0x4);
struct BoneModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BoneModel) == 0x4);
struct SkinModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SkinModel) == 0x4);
#pragma pack(pop)
}
