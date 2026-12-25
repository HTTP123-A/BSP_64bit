// xsceneb1b890e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb1b890e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneb1b890e {
namespace {
// B1B890
void WorldParameterTable_SetRecord(WorldParameterTable* self, s32 arg1, Object_3* object) {
    auto* luaStateOwner = &self->field_4;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_SetNewTable(exe::LuaStateOwner_GetGlobals(luaStateOwner, &luaObject2), arg1));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_GetByNativeString(exe::LuaStateOwner_GetGlobals(luaStateOwner, &luaObject2), &luaObject, arg1));
    exe::LuaObject_SetNumericElement(&luaObject, 1, object->field_0);
    exe::LuaObject_SetNumericElement(&luaObject, 2, object->field_4);
    exe::LuaObject_SetNumericElement(&luaObject, 3, object->field_8);
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetNumericElement(&luaObject, 4, object->field_C));
}

// B23180
void PhysicalIndexBuffer_ReleaseForReset(PhysicalIndexBuffer* self) {
    auto* child_28 = self->field_28.get();
    if (child_28) {
        callInterface(child_28, 1, {});
        callInterface(child_28, 2, {});
    }
    auto* child_282 = self->field_28.get();
    if (child_282) {
        callInterface(child_282, 2, {});
        self->field_28.address = 0;
    }
}

// B28370
// to polish: 2 places without a name
HardwareLayoutTree* HardwareLayoutTree_InitializeNode(HardwareLayoutTree* self, HardwareLayoutTree* hardwareLayoutTree, Object_10* object, s32 arg3, Object_12* object2, s32 arg5) {
    self->hardwareLayoutTree_0.address = addressOf(hardwareLayoutTree);
    self->field_8 = arg3;
    self->field_4.address = addressOf(object);
    auto* object3 = &self->field_C;
    const s32 value = s32(addressOf(object2) - addressOf(object3));
    auto* object4 = object3;
    for (s32 i = 0; i < object2->field_10; ++i) at<s32>(object4, i * 4) = at<s32>(object4, i * 4 + value);
    object3->field_10 = object2->field_10;
    object3->field_14 = object2->field_14;
    self->field_24 = u8(arg5);
    self->field_25 = 0;
    return self;
}

// B29CD0
HardwareLayoutTree* HardwareLayoutTree_AllocateNode(HardwareLayoutTree* hardwareLayoutTree, Object_10* object, s32 arg3, Object_12* object2, s32 arg5) {
    auto* allocate2 = as<HardwareLayoutTree>(allocate(40u));
    if (allocate2) exe::HardwareLayoutTree_InitializeNode(allocate2, hardwareLayoutTree, object, arg3, object2, arg5);
    return allocate2;
}

// B2F540
Object_13* HardwareLayoutTree_InsertPair(HardwareLayoutTree* self, Object_13* object, HardwareLayoutKey* hardwareLayoutKey) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    s32 less{};
    u32 value{};
    if (child_42->field_25 == 0) {
        value = 1u;
        for (;;) {
            less = exe::HardwareLayoutKey_Less(hardwareLayoutKey, &child_42->field_C);
            value = (value & 0xFFFFFF00u) | u8(less);
            auto* object2 = u8(less) == 0 ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_25 != 0) break;
            child_42 = object2;
        }
    }
    else {
        less = 1;
        child_42 = child_4;
        value = 1u;
    }
    HardwareLayoutTree hardwareLayoutTree{};
    hardwareLayoutTree.field_4.address = addressOf(child_42);
    hardwareLayoutTree.hardwareLayoutTree_0.address = addressOf(self);
    Object_10* child_43{};
    if (u8(less) == 0) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            auto* linkNode = exe::HardwareLayoutTree_LinkNode(self, &hardwareLayoutTree, 1, child_42, hardwareLayoutKey);
            auto* hardwareLayoutTree_0 = linkNode->hardwareLayoutTree_0.get();
            object->field_4.address = linkNode->field_4.address;
            object->field_8 = 1;
            object->hardwareLayoutTree_0.address = addressOf(hardwareLayoutTree_0);
            return object;
        }
        exe::HardwareLayoutTree_DecrementIterator(&hardwareLayoutTree);
        child_43 = hardwareLayoutTree.field_4.get();
    }
    if (exe::HardwareLayoutKey_Less(&child_43->field_C, hardwareLayoutKey) == 0) {
        auto* hardwareLayoutTree_02 = hardwareLayoutTree.hardwareLayoutTree_0.get();
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        object->hardwareLayoutTree_0.address = addressOf(hardwareLayoutTree_02);
        return object;
    }
    auto* linkNode2 = exe::HardwareLayoutTree_LinkNode(self, &hardwareLayoutTree, value, child_42, hardwareLayoutKey);
    auto* hardwareLayoutTree_03 = linkNode2->hardwareLayoutTree_0.get();
    object->field_4.address = linkNode2->field_4.address;
    object->field_8 = 1;
    object->hardwareLayoutTree_0.address = addressOf(hardwareLayoutTree_03);
    return object;
}

// B3C650
void CockpitHelper_SetAttachedNode(CockpitHelper* self, SceneNode* sceneNode) {
    auto* sceneNode_8 = self->sceneNode_8.get();
    if (sceneNode_8) exe::SceneNode_SetVisibilityFactor(sceneNode_8, 0, 0);
    auto* sceneNode_82 = self->sceneNode_8.get();
    if (sceneNode_82 != sceneNode) {
        self->sceneNode_8.address = addressOf(sceneNode);
        hold(sceneNode);
        if (sceneNode_82 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&sceneNode_82->field_4}) == 0) {
            callVirtual(sceneNode_82, 0);
        }
    }
    auto* sceneNode_83 = self->sceneNode_8.get();
    if (sceneNode_83) exe::SceneNode_SetVisibilityFactor(sceneNode_83, 0, 0);
}

// B450D0
BuildingInstanceGenerator* BuildingInstanceGenerator_Construct(BuildingInstanceGenerator* self, Object_18* object, s32 arg2) {
    String string{};
    string.construct(pointer<char>(kText_uf44uf44uf44uf44uf44uf44uf44uf44uf44_mvf));
    exe::InstanceGenerator_ConstructDeclarations(self, object, arg2, &string);
    string.destroy();
    self->field_0 = kTable_BuildingInstanceGenerator;
    return self;
}

// B4B390
void PhysicalIndexBuffer_UnregisterLogicalStream(PhysicalIndexBuffer* self, s32 arg1) {
    s32 local{};
    local = arg1;
    s32 value{};
    Renderer* renderer{};
    if (g_108D6DC != 0) {
        renderer = g_F8D394.get();
        value = exe::Renderer_EnterOptionalGuard(renderer);
    }
    exe::PointerArray_RemoveSwapLast(&self->field_8, &local);
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(renderer, value);
}

// B4EE70
// to polish: 6 places without a name
void DistortionOwner_ClearResources_D61F1C(DistortionOwner* self) {
    auto* object = &self->field_10;
    s32 value = 2;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            letGo(child_0);
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_18 = self->field_18.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_20, 4)}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    auto* child_38 = self->field_38.get();
    if (child_38) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_38, 4)}) == 0) callVirtual(child_38, 0);
        self->field_38.address = 0;
    }
    auto* node_34 = self->node_34.get();
    if (node_34) {
        exe::Node_UnlinkAndRelease(node_34);
        self->node_34.address = 0;
    }
    auto* child_3C = self->field_3C.get();
    if (child_3C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3C, 4)}) == 0) callVirtual(child_3C, 0);
        self->field_3C.address = 0;
    }
    auto* child_240 = self->field_240.get();
    if (child_240) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_240, 4)}) == 0) callVirtual(child_240, 0);
        self->field_240.address = 0;
    }
}

// B556F0
Object_34* WriteNativeGenericInstance(ConstructNativeGenericInstanceGenerator* self, Object_33* object, Object_34* object2) {
    auto* result = exe::function_CE1C00(self, object2, 48);
    if (!result) return result;
    auto* transform_C = object->transform_C.get();
    if (!(transform_C->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_C);
    object2->field_0 = transform_C->world;
    object2->field_4 = transform_C->field_100;
    object2->field_8 = transform_C->field_110;
    object2->field_C = transform_C->field_120;
    object2->field_10 = transform_C->field_F4;
    object2->field_14 = transform_C->field_104;
    object2->field_18 = transform_C->field_114;
    object2->field_1C = transform_C->field_124;
    object2->field_20 = transform_C->field_F8;
    object2->field_24 = transform_C->field_108;
    object2->field_28 = transform_C->field_118;
    object2->field_2C = transform_C->field_128;
    return object2;
}

// B55B20
InstanceGenerator* InstanceGenerator_ConstructDeclarations(InstanceGenerator* self, Object_18* object, u32, String* string) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_InstanceGenerator;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_10 = callVirtual<s32>(g_F8D394.get(), 14, {string});
    auto* child_3C = object->field_3C.get();
    Object_36 local{};
    local.field_10 = 0;
    const s32 result = callVirtual<s32>(child_3C, 9);
    const s32 value_10 = self->field_10;
    at<s32>(&local, local.field_10 * 4) = result;
    auto* renderer = g_F8D394.get();
    const s32 value = local.field_10 + 1;
    local.field_10 = value;
    at<s32>(&local, value * 4) = value_10;
    ++local.field_10;
    self->field_14 = callVirtual<s32>(renderer, 16, {&local});
    return self;
}

// B55BE0
// to polish: 3 places without a name
void DestroyNativeInstanceGenerator(DestroyNativeInstanceGenerator_2* self) {
    self->field_0 = kTable_InstanceGenerator;
    auto* child_18 = self->field_18.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    self->field_8.destroy();
    exe::RefCounted_DestroyBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::WorldParameterTable_SetRecord), "auto_scene", "WorldParameterTable_SetRecord", GAME_MEMBER(WorldParameterTable_SetRecord)},
    {EXE_ROW(fn::other::BSP_PhysicalIndexBuffer_ReleaseForReset), "auto_scene", "PhysicalIndexBuffer_ReleaseForReset", GAME_MEMBER(PhysicalIndexBuffer_ReleaseForReset)},
    {EXE_ROW(fn::app::BSP_HardwareLayoutTree_InitializeNode), "auto_scene", "HardwareLayoutTree_InitializeNode", GAME_MEMBER(HardwareLayoutTree_InitializeNode)},
    {EXE_ROW(fn::scene::HardwareLayoutTree_AllocateNode), "auto_scene", "HardwareLayoutTree_AllocateNode", GAME_STDCALL(HardwareLayoutTree_AllocateNode)},
    {EXE_ROW(fn::other::BSP_HardwareLayoutTree_InsertPair), "auto_scene", "HardwareLayoutTree_InsertPair", GAME_MEMBER(HardwareLayoutTree_InsertPair)},
    {EXE_ROW(fn::planes::attachCockpit), "auto_scene", "CockpitHelper_SetAttachedNode", GAME_MEMBER(CockpitHelper_SetAttachedNode)},
    {EXE_ROW(fn::other::BSP_BuildingInstanceGenerator_Construct), "auto_scene", "BuildingInstanceGenerator_Construct", GAME_MEMBER(BuildingInstanceGenerator_Construct)},
    {EXE_ROW(fn::scene::PhysicalIndexBuffer_UnregisterLogicalStream), "auto_scene", "PhysicalIndexBuffer_UnregisterLogicalStream", GAME_MEMBER(PhysicalIndexBuffer_UnregisterLogicalStream)},
    {EXE_ROW(fn::files::BSP_DistortionOwner_ClearResources_D61F1C), "auto_scene", "DistortionOwner_ClearResources_D61F1C", GAME_MEMBER(DistortionOwner_ClearResources_D61F1C)},
    {EXE_ROW(fn::scene::WriteNativeGenericInstance), "auto_scene", "WriteNativeGenericInstance", GAME_MEMBER(WriteNativeGenericInstance)},
    {EXE_ROW(fn::other::BSP_InstanceGenerator_ConstructDeclarations), "auto_scene", "InstanceGenerator_ConstructDeclarations", GAME_MEMBER(InstanceGenerator_ConstructDeclarations)},
    {EXE_ROW(fn::scene::DestroyNativeInstanceGenerator), "auto_scene", "DestroyNativeInstanceGenerator", GAME_MEMBER(DestroyNativeInstanceGenerator)},
};
extern "C" const x32::Fn k3a_00B23180 = GAME_MEMBER(PhysicalIndexBuffer_ReleaseForReset); extern "C" void k3_00B23180(x32::Cpu& c) { k3a_00B23180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2F540 = GAME_MEMBER(HardwareLayoutTree_InsertPair); extern "C" void k3_00B2F540(x32::Cpu& c) { k3a_00B2F540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B450D0 = GAME_MEMBER(BuildingInstanceGenerator_Construct); extern "C" void k3_00B450D0(x32::Cpu& c) { k3a_00B450D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4EE70 = GAME_MEMBER(DistortionOwner_ClearResources_D61F1C); extern "C" void k3_00B4EE70(x32::Cpu& c) { k3a_00B4EE70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B55B20 = GAME_MEMBER(InstanceGenerator_ConstructDeclarations); extern "C" void k3_00B55B20(x32::Cpu& c) { k3a_00B55B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B28370 = GAME_MEMBER(HardwareLayoutTree_InitializeNode); extern "C" void k3_00B28370(x32::Cpu& c) { k3a_00B28370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
