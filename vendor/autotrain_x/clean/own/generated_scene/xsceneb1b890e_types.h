// xsceneb1b890e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb1b890e {
#pragma pack(push, 1)
struct LuaStateOwner;
struct WorldParameterTable;
struct Object_3;
struct LuaObject;
struct PointerArray;
struct PhysicalIndexBuffer;
struct Object_7;
struct Object_9;
struct HardwareLayoutTree;
struct HardwareLayoutKey;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_14;
struct CockpitHelper;
struct SceneNode;
struct BuildingInstanceGenerator;
struct Object_18;
struct InstanceGenerator;
struct Renderer;
struct Object_23;
struct DistortionOwner;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Node;
struct Object_30;
struct Object_31;
struct ConstructNativeGenericInstanceGenerator;
struct Object_33;
struct Object_34;
struct Transform;
struct Object_36;
struct Object_37;
struct DestroyNativeInstanceGenerator_2;
struct Object_39;
struct Object_40;
struct Object_41;

struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct WorldParameterTable {
    u8 unknown_0[0x4];
    LuaStateOwner field_4;
};
static_assert(sizeof(WorldParameterTable) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct PointerArray {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PointerArray) == 0x4);
struct PhysicalIndexBuffer {
    u8 unknown_0[0x8];
    PointerArray field_8;
    u8 unknown_C[0x1C];
    Ref<Object_7> field_28;
};
static_assert(sizeof(PhysicalIndexBuffer) == 0x2C);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_9 {
    s32 items_0[1];
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct HardwareLayoutTree {
    Ref<HardwareLayoutTree> hardwareLayoutTree_0;
    Ref<Object_10> field_4;
    s32 field_8;
    Object_9 field_C;
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(HardwareLayoutTree) == 0x28);
struct HardwareLayoutKey {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HardwareLayoutKey) == 0x4);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    HardwareLayoutKey field_C;
    u8 unknown_10[0x15];
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(Object_10) == 0x28);
struct Object_12 {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_13 {
    Ref<HardwareLayoutTree> hardwareLayoutTree_0;
    Ref<Object_10> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<HardwareLayoutTree> hardwareLayoutTree_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct CockpitHelper {
    u8 unknown_0[0x8];
    Ref<SceneNode> sceneNode_8;
};
static_assert(sizeof(CockpitHelper) == 0xC);
struct SceneNode {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(SceneNode) == 0x8);
struct BuildingInstanceGenerator {
    s32 field_0;
};
static_assert(sizeof(BuildingInstanceGenerator) == 0x4);
struct Object_18 {
    u8 unknown_0[0x3C];
    Ref<Object_37> field_3C;
};
static_assert(sizeof(Object_18) == 0x40);
struct InstanceGenerator {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(InstanceGenerator) == 0x1C);
struct Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Renderer) == 0x4);
struct Object_23 {
    Ref<Object_24> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct DistortionOwner {
    u8 unknown_0[0x10];
    Object_23 field_10;
    Ref<Object_25> field_18;
    Ref<Object_26> field_1C;
    Ref<Object_27> field_20;
    u8 unknown_24[0x10];
    Ref<Node> node_34;
    Ref<Object_28> field_38;
    Ref<Object_30> field_3C;
    u8 unknown_40[0x200];
    Ref<Object_31> field_240;
};
static_assert(sizeof(DistortionOwner) == 0x244);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct ConstructNativeGenericInstanceGenerator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ConstructNativeGenericInstanceGenerator) == 0x4);
struct Object_33 {
    u8 unknown_0[0xC];
    Ref<Transform> transform_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct Object_34 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_34) == 0x30);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    float world;
    float field_F4;
    float field_F8;
    u8 unknown_FC[0x4];
    float field_100;
    float field_104;
    float field_108;
    u8 unknown_10C[0x4];
    float field_110;
    float field_114;
    float field_118;
    u8 unknown_11C[0x4];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_36 {
    s32 items_0[1];
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_36) == 0x14);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct DestroyNativeInstanceGenerator_2 {
    s32 field_0;
    u8 unknown_4[0x4];
    String field_8;
    Ref<Object_40> field_10;
    Ref<Object_41> field_14;
    Ref<Object_39> field_18;
};
static_assert(sizeof(DestroyNativeInstanceGenerator_2) == 0x1C);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
#pragma pack(pop)
}
