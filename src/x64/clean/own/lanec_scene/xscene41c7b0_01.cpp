// xscene41c7b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene41c7b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene41c7b0 {
namespace {
// 41C7B0
void STL_Vector12_UninitializedFillLoop(Object_18* self, s32 i, Vec3* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = to->x;
            self->field_4 = to->y;
            self->field_8 = to->z;
        }
        self = advance(self, 12);
    }
}

// 427E30
float Vector3f_LengthSquared(Vector3f* self) {
    const float x_4 = self->field_4;
    const float x_0 = self->field_0;
    const float x_8 = self->field_8;
    return x_4 * x_4 + x_0 * x_0 + x_8 * x_8;
}

// 484620
EffectReference* EffectReference_AdoptWithoutRetain(EffectReference* self, Object_27* value) {
    auto* child_0 = self->field_0.get();
    if (!child_0) {
        self->field_0.address = addressOf(value);
        return self;
    }
    letGo(child_0);
    self->field_0.address = 0;
    self->field_0.address = addressOf(value);
    return self;
}

// 4B52F0
s32 function_4B52F0(Object_28* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 4F3730
bool Math_SegmentCrossing2D(Math* self, Object_31* object, s32 arg1, s32 arg2, Object_32* object2) {
    float local3{};
    local3 = floatOf(arg1);
    Object_35& local4 = argumentObject<Object_35>(2);
    const s32 local32 = bitsOf(local3);
    const float x_0 = self->field_0;
    Object_33 local{};
    local.field_0 = object->field_0 - x_0;
    const float x_4 = self->field_4;
    const s32 value_0 = bitsOf(local4.field_0);
    local.field_4 = object->field_4 - x_4;
    Object_34 local2{};
    local2.field_0 = pointer<Object_36>(value_0)->field_0 - pointer<Object_37>(local32)->field_0;
    local2.field_4 = pointer<Object_36>(value_0)->field_4 - pointer<Object_37>(local32)->field_4;
    if (exe::Math_SegmentParameters2D(self, &local, local32, &local2, &local4, &local3)) {
        const float x_02 = local4.field_0;
        if (x_02 >= 0.0f && 1.0f >= local4.field_0 && local3 >= 0.0f && 1.0f >= local3) {
            auto* child_4 = local4.field_4.get();
            local2.field_0 = local.field_0 * x_02;
            local2.field_4 = x_02 * local.field_4;
            local.field_0 = x_0 + local2.field_0;
            local.field_4 = x_4 + local2.field_4;
            child_4->field_0 = local.field_0;
            child_4->field_4 = local.field_4;
            return true;
        }
    }
    return false;
}

// 4FB850
Color* Color_ConvertFloatRgbaToArgb(Color* self, Object_4* object) {
    s32 value = s32(object->field_0 * 255.0f);
    if (value >= 0) {
        if (value > 255) value = 255;
    }
    else {
        value = 0;
    }
    self->field_2 = u8(value);
    s32 value2 = s32(object->field_4 * 255.0f);
    if (value2 >= 0) {
        if (value2 > 255) value2 = 255;
    }
    else {
        value2 = 0;
    }
    self->field_1 = u8(value2);
    s32 value3 = s32(object->field_8 * 255.0f);
    if (value3 >= 0) {
        if (value3 > 255) value3 = 255;
    }
    else {
        value3 = 0;
    }
    self->field_0 = u8(value3);
    s32 value4 = s32(255.0f * object->field_C);
    if (value4 < 0) {
        self->field_3 = 0;
        return self;
    }
    if (value4 > 255) value4 = 255;
    self->field_3 = u8(value4);
    return self;
}

// 521370
float* Direction_ToPitchYaw(Direction* self, float* to, float* to2) {
    float y = self->y;
    if (-1.0f > y) {
        y = -1.0f;
    }
    else if (y > 1.0f) y = 1.0f;
    *to = exe::Geometry_AsinClamped(y);
    *to2 = float(std::atan2(double(self->x), double(self->field_8)));
    return to2;
}

// 6BC0C0
Geometry* Geometry_HeadingToDirection(Geometry* self, float x1) {
    float x = 1.5707964f - x1;
    if (0.0f > x) x += 6.2831855f;
    self->field_0 = float(std::cos(double(x)));
    self->field_4 = float(std::sin(double(x)));
    return self;
}

// 6F2C30
EntityPose* CommandBuilding_FindNearestLandingSite(CommandBuilding* self, s32 extra, s32 arg1, s32* to) {
    *to = 3;
    auto* child_16C = g_E188A8->field_19CC->field_16C.get();
    if (!child_16C) return nullptr;
    EntityPose* entityPose = nullptr;
    for (;;) {
        s32 to2 = *to;
        auto* entityPose_8 = child_16C->entityPose_8.get();
        if (to2 >= 2) to2 = 2;
        *to = to2;
        if (entityPose_8->field_54 != extra) {
            if (to2 >= 1) to2 = 1;
            *to = to2;
            if (entityPose_8->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_8, to2);
            const float x = entityPose_8->field_FC - self->word18;
            const float x2 = entityPose_8->field_100 - self->field_4;
            const float x3 = entityPose_8->field_104 - self->byte1a;
            const float x4 = x * x + x2 * x2 + x3 * x3;
            float x5{};
            if (arg1 == 0) {
                x5 = float(entityPose_8->field_7C8);
            }
            else {
                x5 = arg1 == 1 ? float(entityPose_8->field_7A0) : float(entityPose_8->field_7C4);
            }
            if (!(x4 > x5 * x5)) {
                *to = 0;
                if (!entityPose || x4 > x4) entityPose = entityPose_8;
            }
        }
        child_16C = child_16C->field_4.get();
        if (!child_16C) return entityPose;
    }
}

// 722B20
void Vector3f_MinMax(Vector3f* self, Vec3* b, Vec3* outMin, Vec3* outMax) {
    const float x_0 = self->field_0;
    const float x = b->x;
    float x2{};
    if (x > x_0) {
        outMin->x = x_0;
        x2 = b->x;
    }
    else {
        outMin->x = x;
        x2 = self->field_0;
    }
    outMax->x = x2;
    const float x_4 = self->field_4;
    const float y = b->y;
    float y2{};
    if (y > x_4) {
        outMin->y = x_4;
        y2 = b->y;
    }
    else {
        outMin->y = y;
        y2 = self->field_4;
    }
    outMax->y = y2;
    const float x_8 = self->field_8;
    const float z = b->z;
    if (!(z > x_8)) {
        outMin->z = z;
        outMax->z = self->field_8;
        return;
    }
    outMin->z = x_8;
    outMax->z = b->z;
}

// 744020
s32 function_744020(Object_29* self, s32 arg1) {
    const u32 first = at<u32>(self, 4);
    if (!first || u32(arg1) >= u32(s32(at<u32>(self, 8) - first) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
    return s32(u32(self->field_4) + u32(arg1) * 4u);
}

// 852820
bool Entity_IsAboveDepthChargeDepth(Entity* self, s32 extra) {
    if (self->worldIsFresh == 0) exe::EntityPose_RefreshWorld(self, extra);
    if (!(self->field_100 > (self->field_1204 + self->field_1200) / 3.0f)) return false;
    return true;
}

// A4D42E
s32 function_A4D42E(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_1083), 0, {arg1, arg2, arg3});
}

// AB1230
s32 function_AB1230(Object_11* self, s32 arg1) {
    const u32 first = at<u32>(self, 4);
    if (!first || u32(arg1) >= u32(s32(at<u32>(self, 8) - first) >> 6)) call(::game::exe::fn::crt::invalidParameter, 0);
    return s32(u32(self->field_4) + u32(arg1) * 64u);
}

// B1F730
void* Viewport_GetOrigin(Viewport* self) {
    return &self->field_8;
}

// B1F740
void* Viewport_GetSize(Viewport* self) {
    return &self->width;
}

// B1F7B0
void* Viewport_GetScissorRect(Viewport* self) {
    return &self->field_24;
}

// B250B0
// to polish: 47 places without a name
PlaneSet* PlaneSet_CopyInlineRecords(PlaneSet* self, s32 arg1) {
    Object_9* object = pointer<Object_9>(arg1 + 32);
    auto* object2 = &self->field_18;
    const s32 value = arg1 - s32(addressOf(self));
    s32 value2 = 2;
    for (;;) {
        auto* object3 = advance(object, 160);
        at<float>(object2, -24) = at<float>(object, -32);
        at<float>(object2, -20) = at<float>(object3, -188);
        at<float>(object2, -16) = at<float>(object3, -184);
        at<float>(object2, -12) = at<float>(object3, -180);
        at<s32>(object2, -8) = at<s32>(object3, -176);
        at<float>(object2, -4) = at<float>(object3, -172);
        object2->field_0 = at<float>(object2, value);
        object2->field_4 = at<float>(object3, -164);
        object2->field_8 = at<float>(object3, -160);
        object2->field_C = at<s32>(object3, -156);
        object2->field_10 = at<float>(object3, -152);
        object2->field_14 = at<float>(object3, -148);
        object2->field_18 = at<float>(object3, -144);
        object2->field_1C = at<float>(object3, -140);
        object2->field_20 = at<s32>(object3, -136);
        object2->field_24 = at<float>(object3, -132);
        object2->field_28 = at<float>(object3, -128);
        object2->field_2C = at<float>(object3, -124);
        object2->field_30 = at<float>(object3, -120);
        object2->field_34 = at<s32>(object3, -116);
        object2->field_38 = at<float>(object3, -112);
        object2->field_3C = at<float>(object3, -108);
        object2->field_40 = at<float>(object3, -104);
        object2->field_44 = at<float>(object3, -100);
        object2->field_48 = at<s32>(object3, -96);
        object2->field_4C = at<float>(object3, -92);
        object2->field_50 = at<float>(object3, -88);
        object2->field_54 = at<float>(object3, -84);
        object2->field_58 = at<float>(object3, -80);
        object2->field_5C = at<s32>(object3, -76);
        object2->field_60 = at<float>(object3, -72);
        object2->field_64 = at<float>(object3, -68);
        object2->field_68 = at<float>(object3, -64);
        object2->field_6C = at<float>(object3, -60);
        object2->field_70 = at<s32>(object3, -56);
        object2->field_74 = at<float>(object3, -52);
        object2->field_78 = at<float>(object3, -48);
        object2->field_7C = at<float>(object3, -44);
        object2->field_80 = at<float>(object3, -40);
        object2->field_84 = at<s32>(object3, -36);
        object2 = advance(object2, 160);
        const s32 value3 = value2 - 1;
        if (value2 == 1) return self;
        object = object3;
        value2 = value3;
    }
}

// B25300
// to polish: 3 places without a name
bool RendererVertexPointerArray_RemoveSwapLast(RendererVertexPointerArray* self, s32* actualValueWord) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 actualValueWord2 = *actualValueWord;
        auto* object = child_0;
        while (object->items_0[0] != actualValueWord2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

// B4B2E0
// to polish: 3 places without a name
bool PointerArray_RemoveSwapLast(PointerArray* self, s32* actualValueWord) {
    auto* block = self->block.get();
    const s32 count = self->count;
    const u32 value = addressOf(advance(block, count * 4));
    s32 value2{};
    if (addressOf(block) >= value) {
        value2 = -1;
    }
    else {
        const s32 actualValueWord2 = *actualValueWord;
        auto* object = block;
        while (object->items_0[0] != actualValueWord2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(block)) >> 2;
        if (value2 != -1) {
            if (value2 != count - 1) at<s32>(block, value2 * 4) = at<s32>(block, count * 4 + -4);
            --self->count;
        }
    }
    return value2 != -1;
}

// B4B3F0
void PhysicalVertexBuffer_UnregisterLogicalStream(PhysicalVertexBuffer* self, s32 arg1) {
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

// B556B0
s32 InstanceGenerator_GetInstanceDeclaration(InstanceGenerator* self) {
    return self->field_10;
}

// B556C0
s32 InstanceGenerator_GetCombinedLayout(InstanceGenerator* self) {
    return self->field_14;
}

// B5B870
s32 ShaderConstant_GetRegisterIndex(ShaderConstant* self) {
    return self->field_0;
}

// B65700
u8 PlaneSet_GetFlags(PlaneSet* self, s32 arg1) {
    return u8(at<s32>(self, arg1 * 20 + 16));
}

// ---- functions whose arguments come in registers
void enter_852820(Cpu& c) { enterPrivate(c, 0, [&] { return Entity_IsAboveDepthChargeDepth(incoming<Entity*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::app::STL_Vector12_UninitializedFillLoop_0041C7B0), "lanec_scene", "STL_Vector12_UninitializedFillLoop", GAME_REGISTERS(STL_Vector12_UninitializedFillLoop)},
    {EXE_ROW(fn::other::BSP_Vector3f_LengthSquared_00427e30), "lanec_scene", "Vector3f_LengthSquared", GAME_MEMBER(Vector3f_LengthSquared)},
    {EXE_ROW(fn::other::BSP_EffectReference_AdoptWithoutRetain), "lanec_scene", "EffectReference_AdoptWithoutRetain", GAME_MEMBER(EffectReference_AdoptWithoutRetain)},
    {EXE_ROW(fn::scene::function_4B52F0), "lanec_scene", "function_4B52F0", GAME_MEMBER(function_4B52F0)},
    {EXE_ROW(fn::other::BSP_Math_SegmentCrossing2D), "lanec_scene", "Math_SegmentCrossing2D", GAME_REGISTERS(Math_SegmentCrossing2D)},
    {EXE_ROW(fn::ocean::packColour), "lanec_scene", "Color_ConvertFloatRgbaToArgb", GAME_MEMBER(Color_ConvertFloatRgbaToArgb)},
    {EXE_ROW(fn::other::BSP_Direction_ToPitchYaw), "lanec_scene", "Direction_ToPitchYaw", GAME_REGISTERS(Direction_ToPitchYaw)},
    {EXE_ROW(fn::math::directionOf), "lanec_scene", "Geometry_HeadingToDirection", GAME_MEMBER(Geometry_HeadingToDirection)},
    {EXE_ROW(fn::base::nearestLandingPlace), "lanec_scene", "CommandBuilding_FindNearestLandingSite", GAME_REGISTERS(CommandBuilding_FindNearestLandingSite)},
    {EXE_ROW(fn::other::BSP_Vector3f_MinMax), "lanec_scene", "Vector3f_MinMax", GAME_REGISTERS(Vector3f_MinMax)},
    {EXE_ROW(fn::scene::function_744020), "lanec_scene", "function_744020", GAME_MEMBER(function_744020)},
    {s32(game::exe::fn::entity::isAtTorpedoDepth), "lanec_scene", "Entity_IsAboveDepthChargeDepth", enter_852820},
    {EXE_ROW(fn::network::fn_A4D42E), "lanec_scene", "function_A4D42E", GAME_STDCALL(function_A4D42E)},
    {EXE_ROW(fn::scene::function_AB1230), "lanec_scene", "function_AB1230", GAME_MEMBER(function_AB1230)},
    {EXE_ROW(fn::render::BSP_Viewport_GetOrigin), "lanec_scene", "Viewport_GetOrigin", GAME_MEMBER(Viewport_GetOrigin)},
    {EXE_ROW(fn::render::BSP_Viewport_GetSize), "lanec_scene", "Viewport_GetSize", GAME_MEMBER(Viewport_GetSize)},
    {EXE_ROW(fn::render::cutOf), "lanec_scene", "Viewport_GetScissorRect", GAME_MEMBER(Viewport_GetScissorRect)},
    {EXE_ROW(fn::planes::BSP_PlaneSet_CopyInlineRecords), "lanec_scene", "PlaneSet_CopyInlineRecords", GAME_MEMBER(PlaneSet_CopyInlineRecords)},
    {EXE_ROW(fn::scene::RendererVertexPointerArray_RemoveSwapLast), "lanec_scene", "RendererVertexPointerArray_RemoveSwapLast", GAME_MEMBER(RendererVertexPointerArray_RemoveSwapLast)},
    {EXE_ROW(fn::other::BSP_PointerArray_RemoveSwapLast), "lanec_scene", "PointerArray_RemoveSwapLast", GAME_MEMBER(PointerArray_RemoveSwapLast)},
    {EXE_ROW(fn::render::removeUser), "lanec_scene", "PhysicalVertexBuffer_UnregisterLogicalStream", GAME_MEMBER(PhysicalVertexBuffer_UnregisterLogicalStream)},
    {EXE_ROW(fn::other::BSP_InstanceGenerator_GetInstanceDeclaration), "lanec_scene", "InstanceGenerator_GetInstanceDeclaration", GAME_MEMBER(InstanceGenerator_GetInstanceDeclaration)},
    {EXE_ROW(fn::other::BSP_InstanceGenerator_GetCombinedLayout), "lanec_scene", "InstanceGenerator_GetCombinedLayout", GAME_MEMBER(InstanceGenerator_GetCombinedLayout)},
    {EXE_ROW(fn::render::BSP_ShaderConstant_GetRegisterIndex), "lanec_scene", "ShaderConstant_GetRegisterIndex", GAME_MEMBER(ShaderConstant_GetRegisterIndex)},
    {EXE_ROW(fn::planes::BSP_PlaneSet_GetFlags), "lanec_scene", "PlaneSet_GetFlags", GAME_MEMBER(PlaneSet_GetFlags)},
};
extern "C" const x32::Fn k3a_00B1F730 = GAME_MEMBER(Viewport_GetOrigin); extern "C" void k3_00B1F730(x32::Cpu& c) { k3a_00B1F730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F740 = GAME_MEMBER(Viewport_GetSize); extern "C" void k3_00B1F740(x32::Cpu& c) { k3a_00B1F740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B556B0 = GAME_MEMBER(InstanceGenerator_GetInstanceDeclaration); extern "C" void k3_00B556B0(x32::Cpu& c) { k3a_00B556B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B5B870 = GAME_MEMBER(ShaderConstant_GetRegisterIndex); extern "C" void k3_00B5B870(x32::Cpu& c) { k3a_00B5B870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C7B0 = GAME_REGISTERS(STL_Vector12_UninitializedFillLoop); extern "C" void k3_0041C7B0(x32::Cpu& c) { k3a_0041C7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00484620 = GAME_MEMBER(EffectReference_AdoptWithoutRetain); extern "C" void k3_00484620(x32::Cpu& c) { k3a_00484620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4B2E0 = GAME_MEMBER(PointerArray_RemoveSwapLast); extern "C" void k3_00B4B2E0(x32::Cpu& c) { k3a_00B4B2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B556C0 = GAME_MEMBER(InstanceGenerator_GetCombinedLayout); extern "C" void k3_00B556C0(x32::Cpu& c) { k3a_00B556C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
