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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_BAD6F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::effects::BSP_NativeTracer_Construct_FH3Dispatcher;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    word24 = esi;
    esi = ecx;
    word28 = 1;
    ebx = 0;
    word2C = 0x11u;
    ecx = entry - 0x14;
    word18 = esi;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x38);  // NativeString_Resize
    eax = word10;
    if (eax == ebx) goto atBAD746;
    ecx = word14;
    ecx += 1;
    word28 = ecx;
    word2C = game::exe::var::text::SkinedWaterTracer;  // "SkinedWaterTracer"
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x53);  // _memcpy
atBAD746:
    edx = entry - 0x14;
    word28 = edx;
    ecx = esi;
    word4 = ebx;
    enter(c, entry - 0x28, game::exe::fn::effects::generatedModel, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x66);  // GeneratedModel_Construct
    ecx = word10;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atBAD77A;
    eax = word14;
    word28 = 1;
    eax += 1;
    word2C = eax;
    word30 = ecx;
    enter(c, entry - 0x30, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x83);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x8A);  // SizedStoragePool_ReturnBlock
atBAD77A:
    ebp = esi + 0x194;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D63FA0;
    memory<u32>(esi + 0x190) = ebx;
    word28 = edi;
    memory<u32>(ebp) = ebx;
    memory<u32>(ebp + 4) = ebx;
    memory<u32>(ebp + 8) = ebx;
    memory<u32>(esi + 0x1A0) = ebx;
    memory<u32>(esi + 0x1A4) = ebx;
    memory<u32>(esi + 0x1A8) = ebx;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE74F8); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D34); x2 = {}; x2.u[0] = bits; }
    x0 = {};
    eax = arg1;
    memory<u32>(esi + 0x1F4) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D6404C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x1E0) = x2.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE380C); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x1EC) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D0D918); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x1E4) = x2.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE81A4); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x244) = eax;
    eax = arg5;
    memory<u32>(esi + 0x1F0) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x1E8) = x2.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x2 = {}; x2.u[0] = bits; }
    memory<u8>(esi + 0x200) = u8(1);
    memory<u8>(esi + 0x201) = u8(u8(ebx));
    memory<u8>(esi + 0x202) = u8(u8(ebx));
    memory<u32>(esi + 0x254) = ebx;
    memory<u32>(esi + 0x790) = ebx;
    memory<u32>(esi + 0x794) = ebx;
    memory<u32>(esi + 0x788) = ebx;
    memory<u32>(esi + 0x78C) = ebx;
    memory<u32>(esi + 0x204) = x0.u[0];
    memory<u32>(esi + 0x1F8) = ebx;
    memory<u32>(esi + 0x1DC) = x1.u[0];
    memory<u32>(esi + 0x214) = x0.u[0];
    memory<u32>(esi + 0x1D8) = x2.u[0];
    memory<u32>(esi + 0x1AC) = ebx;
    memory<u32>(esi + 0x1B8) = ebx;
    memory<u32>(esi + 0x1B4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x18C) = x2.u[0];
    memory<u32>(esi + 0x1FC) = x1.u[0];
    memory<u32>(esi + 0x224) = x0.u[0];
    memory<u32>(esi + 0x228) = x0.u[0];
    memory<u32>(esi + 0x22C) = x0.u[0];
    memory<u8>(esi + 0x1C0) = u8(1);
    memory<u32>(esi + 0x248) = ebx;
    edi = memory<u32>(esi + 0x190);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atBAD907;
    memory<u32>(esi + 0x190) = eax;
    eax += 4;
    word2C = eax;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::effects::BSP_NativeTracer_Construct + 0x1FD);
    if (edi == ebx) goto atBAD907;
    ecx = edi + 4;
    word2C = ecx;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::BSP_NativeTracer_Construct + 0x20B);
    if (eax != 0) goto atBAD907;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x28, eax, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x217);
atBAD907:
    ecx = memory<u32>(esi + 0x190);
    eax = memory<u32>(ecx + 0x10);
    word2C = eax;
    ecx = ebp;
    enter(c, entry - 0x2C, game::exe::fn::effects::BSP_NativeTracerPoints_Resize, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x228);  // NativeTracerPoints_Resize
    ecx = 0x110u;
    enter(c, entry - 0x28, game::exe::fn::material::take, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x232);  // Material_AllocateRawSlot
    word14 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = arg5;
    part<u8>(word4, 0) = u8(5);
    if (zero) goto atBAD940;
    ecx = memory<u32>(edi + 0x14);
    word2C = ecx;
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::render::BSP_Material_ConstructWithEffect, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x24E);  // Material_ConstructWithEffect
    goto atBAD942;
atBAD940:
    eax = 0;
atBAD942:
    word2C = ebx;
    word30 = esi;
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    memory<u32>(esi + 0x1BC) = eax;
    enter(c, entry - 0x30, game::exe::fn::menu::setOwner, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x266);  // Material_SetParameterOwner
    edx = arg3;
    ecx = memory<u32>(esi + 0x1BC);
    word2C = edx;
    word30 = ebx;
    enter(c, entry - 0x30, game::exe::fn::material::setTextureSlot, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x277);  // Material_SetTextureSlot
    eax = arg4;
    ecx = memory<u32>(esi + 0x1BC);
    word2C = eax;
    word30 = 1;
    enter(c, entry - 0x30, game::exe::fn::material::setTextureSlot, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x289);  // Material_SetTextureSlot
    ecx = memory<u32>(esi + 0x1BC);
    ecx = memory<u32>(ecx + 0x7C);
    enter(c, entry - 0x28, game::exe::fn::render::effectName, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x297);  // Effect_GetName
    ebp = eax;
    eax = memory<u32>(ebp + 4);
    if (eax == ebx) goto atBAD9D0;
    word2C = game::exe::var::text::static_;  // "static"
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::other::strstr, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x2AB);  // _strstr
    if (eax == ebx) goto atBAD9D0;
    eax -= memory<u32>(ebp + 4);
    if (eax == 0xFFFFFFFFu) goto atBAD9D0;
    word2C = game::exe::var::text::cParams0;  // "cParams0"
    ecx = entry - 0x14;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x2C8);  // NativeString_Assign
    word2C = 1;
    edx = esi + 0x258;
    word30 = edx;
    eax = entry - 0x14;
    part<u8>(word4, 0) = u8(6);
    word34 = eax;
    goto atBADAED;
atBAD9D0:
    word2C = game::exe::var::text::BoneData0;  // "BoneData0"
    ecx = entry - 0x14;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x2EE);  // NativeString_Assign
    word2C = 0x28u;
    ecx = esi + 0x288;
    word30 = ecx;
    ecx = memory<u32>(esi + 0x1BC);
    edx = entry - 0x14;
    word34 = edx;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x34, game::exe::fn::render::floats4, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x30C);  // Material_RegisterFloat4ArrayParameter
    memory<u32>(esi + 0x788) = eax;
    eax = word10;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atBADA26;
    ecx = word14;
    word2C = 1;
    ecx += 1;
    word30 = ecx;
    word34 = eax;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x32F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x336);  // SizedStoragePool_ReturnBlock
atBADA26:
    word2C = game::exe::var::text::BoneData1;  // "BoneData1"
    ecx = entry - 0x14;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x344);  // NativeString_Assign
    word2C = 0x28u;
    eax = esi + 0x508;
    word30 = eax;
    ecx = entry - 0x14;
    word34 = ecx;
    ecx = memory<u32>(esi + 0x1BC);
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x34, game::exe::fn::render::floats4, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x362);  // Material_RegisterFloat4ArrayParameter
    memory<u32>(esi + 0x78C) = eax;
    eax = word10;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atBADA7C;
    ecx = word14;
    word2C = 1;
    ecx += 1;
    word30 = ecx;
    word34 = eax;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x385);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x38C);  // SizedStoragePool_ReturnBlock
atBADA7C:
    word2C = game::exe::var::text::cZScale0;  // "cZScale0"
    ecx = entry - 0x14;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x39A);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1BC);
    word2C = 1;
    edx = esi + 0x268;
    word30 = edx;
    eax = entry - 0x14;
    word34 = eax;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x34, game::exe::fn::render::floats4, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x3B8);  // Material_RegisterFloat4ArrayParameter
    eax = word10;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atBADACC;
    ecx = word14;
    word2C = 1;
    ecx += 1;
    word30 = ecx;
    word34 = eax;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x3D5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x3DC);  // SizedStoragePool_ReturnBlock
atBADACC:
    word2C = game::exe::var::text::cZScale1;  // "cZScale1"
    ecx = entry - 0x14;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x3EA);  // NativeString_Assign
    word2C = 1;
    ecx = esi + 0x278;
    word30 = ecx;
    edx = entry - 0x14;
    part<u8>(word4, 0) = u8(0xAu);
    word34 = edx;
atBADAED:
    ecx = memory<u32>(esi + 0x1BC);
    enter(c, entry - 0x34, game::exe::fn::render::floats4, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x408);  // Material_RegisterFloat4ArrayParameter
    eax = word10;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atBADB1C;
    ecx = word14;
    word2C = 1;
    ecx += 1;
    word30 = ecx;
    word34 = eax;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x425);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x42C);  // SizedStoragePool_ReturnBlock
atBADB1C:
    ecx = 0xBCu;
    enter(c, entry - 0x28, game::exe::fn::menu::allocateMesh, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x436);  // MeshObject_AllocationContextEntry
    arg3 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto atBADB3E;
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::menu::constructMesh, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x44A);  // MeshObject_Construct
    ebp = eax;
    goto atBADB40;
atBADB3E:
    ebp = 0;
atBADB40:
    ecx = memory<u32>(edi + 0xC);
    word2C = ebx;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x2C, game::exe::fn::effects::vertexStream, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x45E);  // Geometry_GetVertexStream
    edx = memory<u32>(edi + 0x30);
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edi = memory<u32>(ecx);
    arg3 = edx;
    edx = memory<u32>(eax);
    arg4 = ecx;
    ecx = eax;
    eax = memory<u32>(edx + 0x24);
    edi += 0x5Cu;
    enter(c, entry - 0x28, eax, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x47D);
    ecx = arg3;
    edx = memory<u32>(edi);
    word2C = eax;
    word30 = 1;
    word34 = ecx;
    ecx = arg4;
    enter(c, entry - 0x34, edx, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x48D);
    word2C = eax;
    word30 = ebx;
    ecx = ebp;
    memory<u32>(esi + 0x248) = eax;
    enter(c, entry - 0x30, game::exe::fn::menu::setCorners, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x49C);  // Geometry_SetVertexStream
    eax = arg5;
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx + 0x60);
    word2C = edx;
    ecx = ebp;
    enter(c, entry - 0x2C, game::exe::fn::menu::setNumbers, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x4AE);  // Geometry_SetIndexStream
    enter(c, entry - 0x28, game::exe::fn::menu::createSection, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x4B3);  // DrawSection_Create
    edi = eax;
    eax = arg5;
    memory<u32>(edi + 8) = 4;
    memory<u32>(edi + 0xC) = ebx;
    ecx = memory<u32>(eax + 0x30);
    memory<u32>(edi + 0x10) = ecx;
    memory<u32>(edi + 0x14) = ebx;
    edx = memory<u32>(eax + 0x34);
    word2C = ebp;
    ecx = edi;
    memory<u32>(edi + 0x18) = edx;
    enter(c, entry - 0x2C, game::exe::fn::menu::rebuildLayout, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x4DA);  // DrawSection_RebuildVertexLayout
    eax = memory<u32>(esi + 0x1BC);
    word2C = eax;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::section::setMaterial, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x4E8);  // DrawSection_SetMaterial
    word2C = edi;
    ecx = ebp;
    enter(c, entry - 0x2C, game::exe::fn::menu::appendSection, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x4F0);  // Geometry_AppendDrawSection
    ecx = edi + 4;
    word2C = ecx;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::BSP_NativeTracer_Construct + 0x4FA);
    if (eax != 0) goto atBADBF6;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x28, eax, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x506);
atBADBF6:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    part<float>(word2C, 0) = float(fpu[0]);
    ecx = esi;
    part<float>(word30, 0) = float(fpu.pop());
    word34 = ebp;
    word38 = ebx;
    enter(c, entry - 0x38, game::exe::fn::menu::setMesh, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x51F);  // GeneratedModel_SetGeometry
    ecx = arg1;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_TaggedLeaf_ReadDword0014_00b9a4b0, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x528);  // TaggedLeaf_ReadDword0014_00b9a4b0
    word2C = eax;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::ship::initModel, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x530);  // Node_PropagateRootRegistration
    ecx = arg5;
    ecx += 0x38u;
    word2C = ecx;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::render::modelBounds, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x53F);  // GeneratedModel_SetLocalBounds
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = word28;
    if (zero) goto atBADC4B;
    edx = ebp + 4;
    word28 = edx;
    enter(c, entry - 0x28, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::BSP_NativeTracer_Construct + 0x54E);
    if (eax != 0) goto atBADC4B;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, entry - 0x24, edx, game::exe::fn::effects::BSP_NativeTracer_Construct + 0x55B);
atBADC4B:
    ecx = wordC;
    memory<u32>(esi + 0x250) = ebx;
    memory<u8>(esi + 0x24C) = u8(1);
    eax = esi;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x18; return;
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
    {EXE_ROW(fn::effects::BSP_NativeTracer_Construct), "auto_effects", "NativeTracer_Construct", enter_BAD6F0},
    {EXE_ROW(fn::effects::CloudManager_GetColour60), "auto_effects", "CloudManager_GetColour60", GAME_MEMBER(CloudManager_GetColour60)},
};
extern "C" const x32::Fn k3a_00BAC070 = GAME_MEMBER(NativeTracerPoints_Reserve); extern "C" void k3_00BAC070(x32::Cpu& c) { k3a_00BAC070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC310 = GAME_MEMBER(NativeTracerPoints_Resize); extern "C" void k3_00BAC310(x32::Cpu& c) { k3a_00BAC310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC660 = GAME_STDCALL(NativeTracerPool_AllocateStaticRawSlot); extern "C" void k3_00BAC660(x32::Cpu& c) { k3a_00BAC660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC670 = GAME_MEMBER(TracerParameterCurve_AppendPoint); extern "C" void k3_00BAC670(x32::Cpu& c) { k3a_00BAC670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAC970 = GAME_MEMBER(NativeTracer_Destroy); extern "C" void k3_00BAC970(x32::Cpu& c) { k3a_00BAC970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BACAA0 = GAME_MEMBER(TracerParameterCurve_Construct); extern "C" void k3_00BACAA0(x32::Cpu& c) { k3a_00BACAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAD6F0 = enter_BAD6F0; extern "C" void k3_00BAD6F0(x32::Cpu& c) { k3a_00BAD6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9A70 = GAME_MEMBER(RegisteredType4Tracer_SetFadeIn); extern "C" void k3_00BA9A70(x32::Cpu& c) { k3a_00BA9A70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
