// xcamera_and_inputb1bf40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputb1bf40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputb1bf40e {
namespace {
// B1BF40
s32 RenderCommand_GetCamera(RenderCommand* self) {
    return self->field_28->field_8;
}

// B285A0
void Renderer_PrepareCamera(D3D9Renderer* self, Camera* camera) {
    exe::D3D9Renderer_SetRenderStateCached(self, 152, 0);
    exe::Camera_GetInverseViewProjection(camera);
    auto* frustum = exe::Camera_GetFrustum(camera);
    auto* planeSet = &self->field_17C0;
    exe::PlaneSet_CopyInlineRecords(planeSet, frustum);
    planeSet->count = frustum->field_140;
    self->field_19EC = 0u;
    self->field_19F0 = 0u;
    Color color{};
    if (self->field_1B51 != 0) {
        color.field_0 = 0u;
        u32 value_0 = 0u;
        struct { Object_7 part; u8 rest[4]; } local_{};
        Object_7& local = local_.part;
        struct { Object_8 part; u8 rest[60]; } local2_{};
        Object_8& local2 = local2_.part;
        u32 local3[16]{};
        struct { Matrix4f part; u8 rest[60]; } matrix4f_{};
        Matrix4f& matrix4f = matrix4f_.part;
        while (value_0 < exe::PlaneSet_GetCount(planeSet)) {
            if (!(exe::PlaneSet_GetFlags(planeSet, value_0) & 4) && exe::PlaneSet_GetFlags(planeSet, value_0) & 2) {
                const s32 result = exe::Matrix_InvertOrthogonalScaledAffine(&local2.field_10, exe::Camera_GetViewMatrix(camera));
                const s32 multiply4x4 = exe::Matrix_Multiply4x4(exe::Matrix4f_InvertGeneral(&matrix4f, exe::Camera_GetProjectionMatrix(camera)), local3, result);
                std::memcpy(&local, pointer<void>(multiply4x4), 64u);
                const float x_4 = local.field_4;
                local.field_4 = local.field_10;
                local.field_10 = x_4;
                const float x_8 = local.field_8;
                local.field_8 = local.field_20;
                local.field_20 = x_8;
                const float x_C = local.field_C;
                local.field_C = local.field_30;
                local.field_30 = x_C;
                const float x_18 = local.field_18;
                local.field_18 = local.field_24;
                local.field_24 = x_18;
                const float x_1C = local.field_1C;
                local.field_1C = local.field_34;
                local.field_34 = x_1C;
                const float x_2C = local.field_2C;
                local.field_2C = local.field_38;
                local.field_38 = x_2C;
                exe::Plane_Transform(exe::PlaneSet_GetPlane(planeSet, color.field_0), &local2, &local);
                exe::Renderer_SetClipPlane(self, self->field_19F0, &local2);
                ++self->field_19F0;
                value_0 = color.field_0;
            }
            ++value_0;
            color.field_0 = value_0;
        }
        exe::D3D9Renderer_SetRenderStateCached(self, 152, (1u << s32(self->field_19F0 & 0x1Fu)) - 1);
        self->field_19EC = self->field_19F0;
    }
    auto* ambientLight_184 = camera->ambientLight_184.get();
    if (ambientLight_184) {
        auto* convertFloatRgbaToArgb = exe::Color_ConvertFloatRgbaToArgb(&color, exe::AmbientLight_GetColor(ambientLight_184));
        exe::D3D9Renderer_SetRenderStateCached(self, 34, *convertFloatRgbaToArgb);
    }
}

// B35820
// to polish: 5 places without a name
void ShaderBuilder_AppendVertexInputDecode(ShaderBuilder* self) {
    auto* child_70 = self->field_70.get();
    if (child_70->field_1F != 0) {
        const u32 value_20 = child_70->field_20;
        u32 count = self->field_4.count;
        if (value_20 < count) count = value_20;
        String string{};
        for (u32 i = 0u; i < count; ++i) {
            const s32 value = i * 4;
            exe::ShaderField_ConstructComponentSwizzle(at<s32>(self->field_4.block, value), &string);
            auto* characters = string.characters.get();
            if (!characters) characters = pointer<char>(game::exe::var::data::data_108D6F2);
            auto* block = self->field_4.block.get();
            s32 value2 = at<s32>(pointer<u8>(at<s32>(block, value)), 4);
            auto* p = as<Ref<Object_19>>(&block->items_0[value]);
            if (value2 == 0) value2 = game::exe::var::data::data_108D6F2;
            s32 value_4 = (*p)->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::data_108D6F2;
            exe::ShaderSource_AppendFormattedLine(&self->field_4C, kText_IN_s_IN_s_cVtxElemScale_i_s_cVtxElemOffs, value_4, value2, i, characters, i, characters);
            string.destroy();
        }
    }
}

// B35930
// to polish: 48 places without a name
void ShaderBuilder_AppendVertexInputs(ShaderBuilder* self) {
    for (u32 i = 0u; i < self->field_70->field_D4; ++i) {
        auto* allocate2 = as<String>(allocate(28u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            auto* child_70 = self->field_70.get();
            const s32 value = i * 4;
            const s32 value2 = at<s32>(pointer<u8>(at<s32>(child_70->field_D0, value)), 24);
            const s32 value3 = at<s32>(pointer<u8>(at<s32>(child_70->field_D0, value)), 20);
            const s32 value4 = at<s32>(pointer<u8>(at<s32>(child_70->field_D0, value)), 12);
            String* string = pointer<String>(at<s32>(child_70->field_D0, value));
            const s32 value5 = at<s32>(pointer<u8>(at<s32>(child_70->field_D0, value)), 8);
            allocate2->length = 0;
            allocate2->characters.address = 0;
            allocate2->assign(*string);
            at<s32>(allocate2, 8) = value5;
            at<s32>(allocate2, 20) = value3;
            at<s32>(allocate2, 12) = value4;
            at<s32>(allocate2, 16) = 0;
            at<s32>(allocate2, 24) = value2;
        }
        const u32 value_C = self->field_C;
        auto* pointerArray = &self->field_4;
        if (self->field_4.count == value_C) {
            s32 value6 = value_C + 5;
            if (value6 <= 10) value6 = 10;
            exe::PointerArray_ReserveMinimumTen(pointerArray, value6);
        }
        auto* p = as<Ref<String>>(advance(pointerArray->block.get(), s32(pointerArray->count) * 4));
        if (p) (*p).address = addressOf(allocate2);
        ++pointerArray->count;
    }
    for (u32 j = 0u; j < self->field_74->field_D4; ++j) {
        auto* allocate3 = as<String>(allocate(28u));
        if (!allocate3) {
            allocate3 = nullptr;
        }
        else {
            auto* child_74 = self->field_74.get();
            const s32 value7 = j * 4;
            const s32 value8 = at<s32>(pointer<u8>(at<s32>(child_74->field_D0, value7)), 24);
            const s32 value9 = at<s32>(pointer<u8>(at<s32>(child_74->field_D0, value7)), 20);
            const s32 value10 = at<s32>(pointer<u8>(at<s32>(child_74->field_D0, value7)), 12);
            String* string2 = pointer<String>(at<s32>(child_74->field_D0, value7));
            const s32 value11 = at<s32>(pointer<u8>(at<s32>(child_74->field_D0, value7)), 8);
            allocate3->length = 0;
            allocate3->characters.address = 0;
            allocate3->assign(*string2);
            at<s32>(allocate3, 8) = value11;
            at<s32>(allocate3, 20) = value9;
            at<s32>(allocate3, 12) = value10;
            at<s32>(allocate3, 16) = 0;
            at<s32>(allocate3, 24) = value8;
        }
        const u32 value_C2 = self->field_C;
        auto* pointerArray2 = &self->field_4;
        if (self->field_4.count == value_C2) {
            s32 value12 = value_C2 + 5;
            if (value12 <= 10) value12 = 10;
            exe::PointerArray_ReserveMinimumTen(pointerArray2, value12);
        }
        auto* p2 = as<Ref<String>>(advance(pointerArray2->block.get(), s32(pointerArray2->count) * 4));
        if (p2) (*p2).address = addressOf(allocate3);
        ++pointerArray2->count;
    }
}

// B40520
LogicalTextureBase* NativeInstanceGeneratorBinding_Construct_Unreferenced(LogicalTextureBase* self) {
    self->vtable00 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->vtable00 = kTable_DestroyNativeInstanceGeneratorBinding;
    self->field_C = 0;
    self->field_8 = g_108FD30;
    ++g_108FD30;
    return self;
}

// B41710
void DestroyNativeInstanceGeneratorBinding(DestroyNativeInstanceGeneratorBinding_2* self) {
    self->field_0 = kTable_DestroyNativeInstanceGeneratorBinding;
    auto* child_C = self->field_C.get();
    if (child_C) {
        letGo(child_C);
        self->field_C.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// B41780
void InstanceGeneratorBinding_SetGenerator(InstanceGeneratorBinding* self, Object_27* object) {
    auto* child_C = self->field_C.get();
    if (child_C != object) {
        self->field_C.address = addressOf(object);
        hold(object);
        if (child_C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C->field_4}) == 0) callVirtual(child_C, 0);
    }
}

// B6FDF0
Camera* Camera_SetRenderModeAndMask(Camera* self, u32 arg1) {
    self->drawKind = arg1;
    self->shows = 1u << s32(arg1 & 0x1Fu);
    return self;
}

// B78170
// to polish: 2 places without a name
void TypeInfo_InitializeCameraAnimator(TypeInfo* self) {
    if (g_10900C6 != 0) return;
    g_10900C6 = 1;
    self->vptrAfter = kText_cCameraAnimator;
    if (g_10900C5 == 0) {
        g_10900C5 = 1;
        g_10900E8 = kText_c3dNodeAnimator;
        exe::TypeInfo_InitializeRoot(&g_109DB84);
        g_10900E4.address = g_109DB84.id.address;
        auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
        auto* typeId_4 = counterSingleton->typeId_4.get();
        counterSingleton->typeId_4.address = addressOf(advance(typeId_4, 1));
        g_10900E0.address = addressOf(typeId_4);
    }
    self->rootId.address = g_10900E0.address;
    auto* typeId = g_10900E4.get();
    self->name.address = addressOf(typeId);
    auto* counterSingleton2 = exe::TypeId_GetCounterSingleton(typeId);
    auto* typeId_42 = counterSingleton2->typeId_4.get();
    counterSingleton2->typeId_4.address = addressOf(advance(typeId_42, 1));
    self->id.address = addressOf(typeId_42);
}

// B78990
ResourceInstance* ResourceInstance_GetCameraBindingRange(ResourceInstance* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    self->table = local2;
    self->users = 0;
    self->resource.address = 0;
    const s32 typeDescriptor = exe::CameraBindingItem_GetTypeDescriptor();
    ResourceInstanceTypeTree* resourceInstanceTypeTree = pointer<ResourceInstanceTypeTree>(self->table + 48);
    local2 = typeDescriptor;
    u32 local[2]{};
    auto* provisional = exe::ResourceInstanceTypeTree_Find_Provisional(resourceInstanceTypeTree, local, &local2);
    const s32 value_0 = provisional->field_0;
    self->users = value_0;
    Object_43* object = pointer<Object_43>(self->table + 48);
    self->resource.address = provisional->field_4.address;
    auto* child_4 = object->field_4.get();
    if (self->resource.get() != child_4) {
        auto* resource = self->resource.get();
        const s32 value_4 = resource->field_10.field_4;
        auto* object2 = &resource->field_10;
        if (value_4 != 0) {
            self->unused = object2->field_8 - value_4 >> 3;
            return self;
        }
    }
    self->unused = 0;
    return self;
}

// B7DC60
s32 CameraParser_DeleteSecondary(CameraParser* self, s32 arg1) {
    return exe::CG_scalar_deleting_dtor(advance(self, -4), arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderCommand_GetCamera), "auto_camera_and_input", "RenderCommand_GetCamera", GAME_MEMBER(RenderCommand_GetCamera)},
    {EXE_ROW(fn::camera_and_input::Renderer_PrepareCamera), "auto_camera_and_input", "Renderer_PrepareCamera", GAME_MEMBER(Renderer_PrepareCamera)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendVertexInputDecode), "auto_camera_and_input", "ShaderBuilder_AppendVertexInputDecode", GAME_MEMBER(ShaderBuilder_AppendVertexInputDecode)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendVertexInputs), "auto_camera_and_input", "ShaderBuilder_AppendVertexInputs", GAME_MEMBER(ShaderBuilder_AppendVertexInputs)},
    {EXE_ROW(fn::camera_and_input::NativeInstanceGeneratorBinding_Construct_Unrefer), "auto_camera_and_input", "NativeInstanceGeneratorBinding_Construct_Unreferenced", GAME_MEMBER(NativeInstanceGeneratorBinding_Construct_Unreferenced)},
    {EXE_ROW(fn::camera_and_input::DestroyNativeInstanceGeneratorBinding), "auto_camera_and_input", "DestroyNativeInstanceGeneratorBinding", GAME_MEMBER(DestroyNativeInstanceGeneratorBinding)},
    {EXE_ROW(fn::camera::BSP_InstanceGeneratorBinding_SetGenerator), "auto_camera_and_input", "InstanceGeneratorBinding_SetGenerator", GAME_MEMBER(InstanceGeneratorBinding_SetGenerator)},
    {EXE_ROW(fn::render::BSP_Camera_SetRenderModeAndMask), "auto_camera_and_input", "Camera_SetRenderModeAndMask", GAME_MEMBER(Camera_SetRenderModeAndMask)},
    {EXE_ROW(fn::models::BSP_TypeInfo_InitializeCameraAnimator), "auto_camera_and_input", "TypeInfo_InitializeCameraAnimator", GAME_MEMBER(TypeInfo_InitializeCameraAnimator)},
    {EXE_ROW(fn::camera::BSP_ResourceInstance_GetCameraBindingRange), "auto_camera_and_input", "ResourceInstance_GetCameraBindingRange", GAME_MEMBER(ResourceInstance_GetCameraBindingRange)},
    {EXE_ROW(fn::camera_and_input::CameraParser_DeleteSecondary), "auto_camera_and_input", "CameraParser_DeleteSecondary", GAME_MEMBER(CameraParser_DeleteSecondary)},
};
extern "C" const x32::Fn k3a_00B1BF40 = GAME_MEMBER(RenderCommand_GetCamera); extern "C" void k3_00B1BF40(x32::Cpu& c) { k3a_00B1BF40(c); }   // K3 direct target
// k3_00B6FDF0 moved to scene/camera.cpp (17/12 lane A: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
extern "C" const x32::Fn k3a_00B35820 = GAME_MEMBER(ShaderBuilder_AppendVertexInputDecode); extern "C" void k3_00B35820(x32::Cpu& c) { k3a_00B35820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B35930 = GAME_MEMBER(ShaderBuilder_AppendVertexInputs); extern "C" void k3_00B35930(x32::Cpu& c) { k3a_00B35930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B41780 = GAME_MEMBER(InstanceGeneratorBinding_SetGenerator); extern "C" void k3_00B41780(x32::Cpu& c) { k3a_00B41780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B78170 = GAME_MEMBER(TypeInfo_InitializeCameraAnimator); extern "C" void k3_00B78170(x32::Cpu& c) { k3a_00B78170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B78990 = GAME_MEMBER(ResourceInstance_GetCameraBindingRange); extern "C" void k3_00B78990(x32::Cpu& c) { k3a_00B78990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
