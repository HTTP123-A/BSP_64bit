// xeffectsba9a70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsba9a70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsba9a70e {
namespace {
// BA9A70
void RegisteredType4Tracer_SetFadeIn(RegisteredType4Tracer* self, float x1) {
    self->field_210 = x1;
}

// BAC070
// to polish: 14 places without a name
void NativeTracerPoints_Reserve(Object_2* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 48);
    Object_3* object = pointer<Object_3>(new_ + 4);
    const s32 value = -4 - new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 48) != pointer<Object_3>(0x4)) {
            auto* object2 = as<Object_4>(advance(object, i * 48 + value + self->field_0));
            at<float>(object, i * 48 + -4) = object2->field_0;
            at<float>(object, i * 48) = object2->field_4;
            at<float>(object, i * 48 + 4) = object2->field_8;
            at<float>(object, i * 48 + 8) = object2->field_C;
            at<float>(object, i * 48 + 12) = object2->field_10;
            at<float>(object, i * 48 + 16) = object2->field_14;
            at<float>(object, i * 48 + 20) = object2->field_18;
            at<float>(object, i * 48 + 24) = object2->field_1C;
            at<float>(object, i * 48 + 28) = object2->field_20;
            at<float>(object, i * 48 + 32) = object2->field_24;
            at<s32>(object, i * 48 + 36) = object2->field_28;
            at<s32>(object, i * 48 + 40) = object2->field_2C;
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// BAC2B0
void NativeTracerPool_ReturnStaticRawSlot(Node* self) {
    exe::NativeTracerPool_ReturnRawSlot(game::exe::var::data::data_109049C, self);
}

// BAC310
void NativeTracerPoints_Resize(Object_2* self, s32 arg1) {
    if (arg1 > self->field_8) exe::NativeTracerPoints_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 48;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_6* object = pointer<Object_6>(self->field_0 + value);
            if (object) {
                object->field_28 = 0;
                object->field_2C = 0;
            }
            value += 48;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// BAC660
s32 NativeTracerPool_AllocateStaticRawSlot() {
    return exe::NativeTracerPool_AllocateRawSlot(game::exe::var::data::data_109049C);
}

// BAC670
// to polish: 4 places without a name
void TracerParameterCurve_AppendPoint(TracerParameterCurve* self, float x1, float x2) {
    const s32 count = self->count;
    if (count != 0) {
        auto* slope = self->slope.get();
        const s32 value = count * 3;
        auto* object = as<Object_9>(slope + value);
        const float x = x1 - at<float>(slope, value * 4 + -12);
        if (0.001f > x) {
            at<float>(object, -4) = 0.0f;
        }
        else {
            at<float>(object, -4) = (x2 - at<float>(object, -8)) / x;
        }
    }
    const s32 value_10 = self->field_10;
    auto* tracerParameterCurve = as<TracerParameterCurve>(&self->slope);
    if (self->field_C == value_10) {
        s32 value2 = value_10 * 2;
        if (value2 <= 1) value2 = 1;
        exe::TracerParameterCurve_ReserveRecords(tracerParameterCurve, value2);
    }
    Object_10* object2 = pointer<Object_10>(tracerParameterCurve->vtable + tracerParameterCurve->value * 12);
    if (object2) {
        object2->field_0 = x1;
        object2->field_4 = x2;
        object2->field_8 = 0;
    }
    ++tracerParameterCurve->value;
    ++self->count;
}

// BAC970
// to polish: 2 places without a name
void NativeTracer_Destroy(Node* self) {
    self->vtable = kTable_Node;
    auto* child_248 = self->field_248.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_248) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_248, 4)}) == 0) callVirtual(child_248, 0);
        self->field_248.address = 0;
    }
    auto* material_1BC = self->material_1BC.get();
    if (material_1BC) {
        if (call<s32>(u32(global_CE2220), 0, {advance(material_1BC, 4)}) == 0) {
            callVirtual(material_1BC, 0 /* InvokeDeletingDestructor */);
        }
        self->material_1BC.address = 0;
    }
    auto* child_190 = self->field_190.get();
    if (child_190) {
        if (call<s32>(u32(global_CE2220), 0, {&child_190->field_4}) == 0) callVirtual(child_190, 0);
        self->field_190.address = 0;
    }
    auto* node_254 = self->node_254.get();
    if (node_254) {
        exe::Node_UnlinkAndRelease(node_254);
        self->node_254.address = 0;
    }
    auto* p = &self->field_1A0;
    exe::NativeTracerPointers_Resize(p, 0);
    exe::free(*p);
    auto* object = &self->field_194;
    exe::NativeTracerPoints_Resize(object, 0);
    exe::free(object->field_0);
    exe::Model_Destroy(self);
}

// BACAA0
TracerParameterCurve* TracerParameterCurve_Construct(TracerParameterCurve* self) {
    self->vtable = kTable_LogicalTextureBase;
    self->value = 1;
    auto* tracerParameterCurve = as<TracerParameterCurve>(&self->slope);
    self->vtable = kTable_TracerParameterCurve;
    tracerParameterCurve->vtable = 0;
    tracerParameterCurve->value = 0;
    tracerParameterCurve->slope.address = 0;
    exe::TracerParameterCurve_ResizeRecords(tracerParameterCurve, 0);
    self->count = 0;
    self->current = 0;
    return self;
}

// BACB10
void TracerParameterCurve_Destroy(TracerParameterCurve* self) {
    auto* tracerParameterCurve = as<TracerParameterCurve>(&self->slope);
    exe::TracerParameterCurve_ResizeRecords(tracerParameterCurve, 0);
    exe::free(tracerParameterCurve->vtable);
    exe::RefCounted_DestroyBase(self);
}

// BACB90
Node* NativeTracer_ScalarDelete(Node* self, u32 arg1) {
    exe::NativeTracer_Destroy(self);
    if (arg1 & 1) exe::NativeTracerPool_ReturnRawSlot(game::exe::var::data::data_109049C, self);
    return self;
}

// BAD6F0
// to polish: block left with break
Node* NativeTracer_Construct(Node* self, TaggedLeaf* taggedLeaf, u32, s32 arg3, s32 arg4, Object_13* object) {
    String string{};
    string.construct(pointer<char>(kText_SkinedWaterTracer));
    exe::GeneratedModel_Construct(self, &string);
    string.destroy();
    auto* object2 = &self->field_194;
    self->vtable = kTable_Node;
    self->field_190.address = 0;
    object2->field_0 = 0;
    object2->field_4 = 0;
    object2->field_8 = 0;
    self->field_1A0 = 0;
    self->field_1A4 = 0;
    self->field_1A8 = 0;
    self->field_1F4 = 0.8f;
    self->field_1E0 = 4.0f;
    self->field_1EC = 0.16666667f;
    self->field_1E4 = 1.5f;
    self->taggedLeaf_244.address = addressOf(taggedLeaf);
    self->field_1F0 = 0.066f;
    self->field_1E8 = 0.14f;
    self->field_200 = 1;
    self->field_201 = 0;
    self->field_202 = 0;
    self->node_254.address = 0;
    self->field_790 = 0;
    self->field_794 = 0;
    self->field_788 = 0;
    self->field_78C = 0;
    self->field_204 = 0.0f;
    self->field_1F8 = 0;
    self->field_1DC = 1.0f;
    self->field_214 = 0.0f;
    self->field_1D8 = 1e+01f;
    self->field_1AC = 0;
    self->field_1B8 = 0;
    self->field_1B4 = 0.0f;
    self->field_18C = object->field_8;
    self->field_1FC = 1.0f;
    self->field_224 = 0.0f;
    self->field_228 = 0.0f;
    self->field_22C = 0.0f;
    self->field_1C0 = 1;
    self->field_248.address = 0;
    auto* child_190 = self->field_190.get();
    if (child_190 != object) {
        self->field_190.address = addressOf(object);
        hold(object);
        if (child_190 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_190->field_4}) == 0) callVirtual(child_190, 0);
    }
    exe::NativeTracerPoints_Resize(object2, self->field_190->field_10);
    auto* allocateRawSlot = exe::Material_AllocateRawSlot();
    string.length = addressOf(allocateRawSlot);
    Material* constructWithEffect{};
    if (!allocateRawSlot) {
        constructWithEffect = nullptr;
    }
    else {
        constructWithEffect = exe::Material_ConstructWithEffect(allocateRawSlot, object->field_14);
    }
    void* p{};
    do {
        self->material_1BC.address = addressOf(constructWithEffect);
        exe::Material_SetParameterOwner(constructWithEffect, self, 0);
        exe::Material_SetTextureSlot(self->material_1BC, 0, arg3);
        exe::Material_SetTextureSlot(self->material_1BC, 1, arg4);
        auto* name = exe::Effect_GetName(self->material_1BC->shader);
        const s32 value_4 = name->field_4;
        if (value_4 != 0) {
            const s32 strstr = exe::strstr(value_4, kText_static);
            if (strstr != 0 && strstr - name->field_4 != -1) {
                exe::NativeString_Assign(&string, kText_cParams0);
                p = &self->field_258;
                break;
            }
        }
        exe::NativeString_Assign(&string, kText_BoneData0);
        self->field_788 = exe::Material_RegisterFloat4ArrayParameter(self->material_1BC, &string, &self->field_288, 40);
        string.destroy();
        exe::NativeString_Assign(&string, kText_BoneData1);
        self->field_78C = exe::Material_RegisterFloat4ArrayParameter(self->material_1BC, &string, &self->field_508, 40);
        string.destroy();
        exe::NativeString_Assign(&string, kText_cZScale0);
        exe::Material_RegisterFloat4ArrayParameter(self->material_1BC, &string, &self->field_268, 1);
        string.destroy();
        exe::NativeString_Assign(&string, kText_cZScale1);
        p = &self->field_278;
    } while (false);
    exe::Material_RegisterFloat4ArrayParameter(self->material_1BC, &string, p, 1);
    string.destroy();
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    auto* vertexStream = exe::Geometry_GetVertexStream(object->geometry_C, 0);
    const s32 value_30 = object->field_30;
    auto* global_F8D394 = g_F8D394.get();
    s32* p2 = pointer<s32>(*global_F8D394 + 92);
    const s32 result = callVirtual<s32>(vertexStream, 9);
    auto* result2 = call<Object_11*>(u32(*p2), global_F8D394, {value_30, 1, result});
    self->field_248.address = addressOf(result2);
    exe::Geometry_SetVertexStream(construct, 0, result2);
    exe::Geometry_SetIndexStream(construct, object->geometry_C->field_60);
    auto* create = exe::DrawSection_Create();
    create->primitiveType = 4;
    create->threshold = 0;
    create->adoptedSubstreams = object->field_30;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = object->field_34;
    exe::DrawSection_RebuildVertexLayout(create, construct);
    exe::DrawSection_SetMaterial(create, self->material_1BC);
    exe::Geometry_AppendDrawSection(construct, create);
    letGo(create);
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    const s32 dword0014 = exe::TaggedLeaf_ReadDword0014(taggedLeaf);
    exe::Node_PropagateRootRegistration(self, dword0014, dword0014);
    exe::GeneratedModel_SetLocalBounds(self, &object->field_38);
    if (construct && call<s32>(imported(kImport_InterlockedDecrement), 0, {&construct->field_4}) == 0) callVirtual(construct, 0);
    self->field_250 = 0;
    self->field_24C = 1;
    return self;
}

// BBCD30
Object_22* CloudManager_GetColour60(CloudManager* self, Object_22* object) {
    object->field_0 = self->field_60;
    object->field_4 = self->field_64;
    const s32 value_6C = self->field_6C;
    object->field_8 = self->field_68;
    object->field_C = value_6C;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_RegisteredType4Tracer_SetFadeIn), "auto_effects", "RegisteredType4Tracer_SetFadeIn", GAME_MEMBER(RegisteredType4Tracer_SetFadeIn)},
    {EXE_ROW(fn::effects::BSP_NativeTracerPoints_Reserve), "auto_effects", "NativeTracerPoints_Reserve", GAME_MEMBER(NativeTracerPoints_Reserve)},
    {EXE_ROW(fn::effects::NativeTracerPool_ReturnStaticRawSlot), "auto_effects", "NativeTracerPool_ReturnStaticRawSlot", GAME_MEMBER(NativeTracerPool_ReturnStaticRawSlot)},
    {EXE_ROW(fn::effects::BSP_NativeTracerPoints_Resize), "auto_effects", "NativeTracerPoints_Resize", GAME_MEMBER(NativeTracerPoints_Resize)},
    {EXE_ROW(fn::effects::BSP_NativeTracerPool_AllocateStaticRawSlot), "auto_effects", "NativeTracerPool_AllocateStaticRawSlot", GAME_STDCALL(NativeTracerPool_AllocateStaticRawSlot)},
    {EXE_ROW(fn::effects::BSP_TracerParameterCurve_AppendPoint), "auto_effects", "TracerParameterCurve_AppendPoint", GAME_MEMBER(TracerParameterCurve_AppendPoint)},
    {EXE_ROW(fn::effects::BSP_NativeTracer_Destroy), "auto_effects", "NativeTracer_Destroy", GAME_MEMBER(NativeTracer_Destroy)},
    {EXE_ROW(fn::effects::BSP_TracerParameterCurve_Construct), "auto_effects", "TracerParameterCurve_Construct", GAME_MEMBER(TracerParameterCurve_Construct)},
    {EXE_ROW(fn::effects::TracerParameterCurve_Destroy), "auto_effects", "TracerParameterCurve_Destroy", GAME_MEMBER(TracerParameterCurve_Destroy)},
    {EXE_ROW(fn::effects::NativeTracer_ScalarDelete), "auto_effects", "NativeTracer_ScalarDelete", GAME_MEMBER(NativeTracer_ScalarDelete)},
    {EXE_ROW(fn::effects::BSP_NativeTracer_Construct), "auto_effects", "NativeTracer_Construct", GAME_MEMBER(NativeTracer_Construct)},
    {EXE_ROW(fn::effects::CloudManager_GetColour60), "auto_effects", "CloudManager_GetColour60", GAME_MEMBER(CloudManager_GetColour60)},
};
extern "C" const x32::Fn k3a_00BAC070 = GAME_MEMBER(NativeTracerPoints_Reserve); extern "C" void k3_00BAC070(x32::Cpu& c) { k3a_00BAC070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC310 = GAME_MEMBER(NativeTracerPoints_Resize); extern "C" void k3_00BAC310(x32::Cpu& c) { k3a_00BAC310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC660 = GAME_STDCALL(NativeTracerPool_AllocateStaticRawSlot); extern "C" void k3_00BAC660(x32::Cpu& c) { k3a_00BAC660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC670 = GAME_MEMBER(TracerParameterCurve_AppendPoint); extern "C" void k3_00BAC670(x32::Cpu& c) { k3a_00BAC670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC970 = GAME_MEMBER(NativeTracer_Destroy); extern "C" void k3_00BAC970(x32::Cpu& c) { k3a_00BAC970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BACAA0 = GAME_MEMBER(TracerParameterCurve_Construct); extern "C" void k3_00BACAA0(x32::Cpu& c) { k3a_00BACAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAD6F0 = GAME_MEMBER(NativeTracer_Construct); extern "C" void k3_00BAD6F0(x32::Cpu& c) { k3a_00BAD6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9A70 = GAME_MEMBER(RegisteredType4Tracer_SetFadeIn); extern "C" void k3_00BA9A70(x32::Cpu& c) { k3a_00BA9A70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
