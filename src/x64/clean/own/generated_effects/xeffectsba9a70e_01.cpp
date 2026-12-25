// xeffectsba9a70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsba9a70e_calls.h"
#include "../auto/plain_support.h"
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
    {EXE_ROW(fn::effects::BSP_NativeTracer_Destroy), "auto_effects", "NativeTracer_Destroy", GAME_MEMBER(NativeTracer_Destroy)},
    {EXE_ROW(fn::effects::BSP_TracerParameterCurve_Construct), "auto_effects", "TracerParameterCurve_Construct", GAME_MEMBER(TracerParameterCurve_Construct)},
    {EXE_ROW(fn::effects::TracerParameterCurve_Destroy), "auto_effects", "TracerParameterCurve_Destroy", GAME_MEMBER(TracerParameterCurve_Destroy)},
    {EXE_ROW(fn::effects::NativeTracer_ScalarDelete), "auto_effects", "NativeTracer_ScalarDelete", GAME_MEMBER(NativeTracer_ScalarDelete)},
    {EXE_ROW(fn::effects::CloudManager_GetColour60), "auto_effects", "CloudManager_GetColour60", GAME_MEMBER(CloudManager_GetColour60)},
};
extern "C" const x32::Fn k3a_00BAC070 = GAME_MEMBER(NativeTracerPoints_Reserve); extern "C" void k3_00BAC070(x32::Cpu& c) { k3a_00BAC070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC310 = GAME_MEMBER(NativeTracerPoints_Resize); extern "C" void k3_00BAC310(x32::Cpu& c) { k3a_00BAC310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC660 = GAME_STDCALL(NativeTracerPool_AllocateStaticRawSlot); extern "C" void k3_00BAC660(x32::Cpu& c) { k3a_00BAC660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC970 = GAME_MEMBER(NativeTracer_Destroy); extern "C" void k3_00BAC970(x32::Cpu& c) { k3a_00BAC970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BACAA0 = GAME_MEMBER(TracerParameterCurve_Construct); extern "C" void k3_00BACAA0(x32::Cpu& c) { k3a_00BACAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9A70 = GAME_MEMBER(RegisteredType4Tracer_SetFadeIn); extern "C" void k3_00BA9A70(x32::Cpu& c) { k3a_00BA9A70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
