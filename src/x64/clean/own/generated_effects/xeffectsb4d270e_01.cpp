// xeffectsb4d270e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb4d270e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsb4d270e {
namespace {
// B4D270
void PostEffectCapture_SetSurfaceIndex(PostEffectCapture* self, s32 arg1) {
    if (self->field_14 == 0 || callVirtual<s32>(self->d3D9Surface_C.get(), 9 /* GetSampleCount */) == arg1) return;
    exe::D3D9Surface_SetSampleCount(self->d3D9Surface_C, arg1);
    auto* child_8 = self->field_8.get();
    Object_2 local{};
    local.field_0 = 0.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    callVirtual(child_8, 21, {&local});
}

// B4D500
void PostEffect_SampleOffsetsBloom15(s32 arg1, s32 arg2, Object_4* object, Object_6* object2, float x5, float x6) {
    float x = float(arg1);
    if (arg1 < 0) x += 4.2949673e+09f;
    const float x2 = 1.0f / x;
    float x3 = float(arg2);
    if (arg2 < 0) x3 += 4.2949673e+09f;
    const float x4 = 1.0f / x3;
    const float gaussianDistribution = exe::GaussianDistribution(0, 0, x5);
    object2->field_C = 1.0f;
    const float x7 = gaussianDistribution * x6;
    object2->field_0 = x7;
    object2->field_4 = x7;
    object2->field_8 = x7;
    object->field_0 = 0.0f;
    object->field_4 = 0.0f;
    const float x8 = 0.0f * 0.0f;
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    const float x9 = (x5 + x5) * x5;
    auto* object3 = &object2->field_1C;
    const s32 value = s32(addressOf(object2) - addressOf(object));
    auto* object4 = &object->field_18;
    const float x10 = 1.0f / std::sqrt(x5 * 6.2831855f * x5);
    s32 value2 = 1;
    do {
        const float x11 = float(value2);
        const float x12 = x11;
        object4->field_0 = 0.0f;
        object4->field_4 = 0.0f;
        object3 = advance(object3, 16);
        object4 = advance(object4, 16);
        const float x13 = x11;
        const float x14 = std::exp(-((x12 * x12 + x8) / x9)) * x10 * x6;
        at<float>(object4, -24) = x13 * x2;
        at<float>(object4, -20) = x13 * x4;
        at<float>(object4, value + -16) = x14;
        at<float>(object3, -28) = x14;
        at<float>(object3, -24) = x14;
        ++value2;
        at<float>(object3, -16) = 1.0f;
    } while (value2 < 8);
    object2->field_80 = object2->field_10;
    object2->field_84 = object2->field_14;
    object2->field_88 = object2->field_18;
    object2->field_8C = object2->field_1C.field_0;
    object->field_80 = -0.0f - object->field_10;
    object->field_84 = -0.0f - object->field_14;
    object->field_88 = -0.0f - object->field_18.field_0;
    object->field_8C = -0.0f - object->field_18.field_4;
    object2->field_90 = object2->field_1C.field_4;
    object2->field_94 = object2->field_1C.field_8;
    object2->field_98 = object2->field_1C.field_C;
    object2->field_9C = object2->field_1C.field_10;
    object->field_90 = -0.0f - object->field_18.field_8;
    object->field_94 = -0.0f - object->field_18.field_C;
    object->field_98 = -0.0f - object->field_18.field_10;
    object->field_9C = -0.0f - object->field_2C;
    object2->field_A0 = object2->field_30;
    object2->field_A4 = object2->field_34;
    object2->field_A8 = object2->field_38;
    object2->field_AC = object2->field_3C;
    object->field_A0 = -0.0f - object->field_30;
    object->field_A4 = -0.0f - object->field_34;
    object->field_A8 = -0.0f - object->field_38;
    object->field_AC = -0.0f - object->field_3C;
    object2->field_B0 = object2->field_40;
    object2->field_B4 = object2->field_44;
    object2->field_B8 = object2->field_48;
    object2->field_BC = object2->field_4C;
    object->field_B0 = -0.0f - object->field_40;
    object->field_B4 = -0.0f - object->field_44;
    object->field_B8 = -0.0f - object->field_48;
    object->field_BC = -0.0f - object->field_4C;
    object2->field_C0 = object2->field_50;
    object2->field_C4 = object2->field_54;
    object2->field_C8 = object2->field_58;
    object2->field_CC = object2->field_5C;
    object->field_C0 = -0.0f - object->field_50;
    object->field_C4 = -0.0f - object->field_54;
    object->field_C8 = -0.0f - object->field_58;
    object->field_CC = -0.0f - object->field_5C;
    object2->field_D0 = object2->field_60;
    object2->field_D4 = object2->field_64;
    object2->field_D8 = object2->field_68;
    object2->field_DC = object2->field_6C;
    object->field_D0 = -0.0f - object->field_60;
    object->field_D4 = -0.0f - object->field_64;
    object->field_D8 = -0.0f - object->field_68;
    object->field_DC = -0.0f - object->field_6C;
    object2->field_E0 = object2->field_70;
    object2->field_E4 = object2->field_74;
    object2->field_E8 = object2->field_78;
    object2->field_EC = object2->field_7C;
    object->field_E0 = -0.0f - object->field_70;
    object->field_E4 = -0.0f - object->field_74;
    object->field_E8 = -0.0f - object->field_78;
    object->field_EC = -0.0f - object->field_7C;
}

// B4D980
// to polish: 58 places without a name
void PostEffect_SampleOffsetsGaussBlur5x5(s32 arg1, s32 arg2, s32 arg3, s32 arg4, float x5) {
    float x = float(arg1);
    if (arg1 < 0) x += 4.2949673e+09f;
    const float x2 = 1.0f / x;
    float x3 = float(arg2);
    if (arg2 < 0) x3 += 4.2949673e+09f;
    const s32 value = arg4 - arg3;
    const float x4 = 1.0f / x3;
    s32 value2 = -2;
    s32 value3 = 0;
    s32 value4 = 0;
    float x6 = 0.0f;
    float x7{};
    float x8{};
    float x9{};
    u32 value5{};
    do {
        const u32 value6 = value2 >> 31;
        const s32 value7 = (value2 ^ value6) - value6;
        const s32 value8 = value3 * 16;
        Object_8* object = pointer<Object_8>(value8 + arg4);
        Object_9* object2 = pointer<Object_9>(value8 + arg3 + 8);
        s32 value9 = -2;
        do {
            value5 = value9 >> 31;
            if (s32((value9 ^ value5) - value5) + value7 <= 2) {
                x9 = float(value9);
                object2->field_0 = 0.0f;
                x7 = float(value2);
                object2->field_4 = 0.0f;
                at<float>(object2, -8) = x7 * x2;
                at<float>(object2, -4) = x9 * x4;
                value3 = value4 + 1;
                object2 = advance(object2, 16);
                object += 4;
                x8 = 1.0f / std::sqrt(6.2831855f) * std::exp((x7 * x7 + x9 * x9) * -0.5f);
                at<float>(object, -4) = x8;
                at<float>(object, -16) = x8;
                at<float>(object, -12) = x8;
                at<float>(object2, value + -16) = x8;
                x6 = x6 + at<float>(object, -16);
                value4 = value3;
            }
            ++value9;
        } while (value9 <= 2);
        ++value2;
    } while (value2 <= 2);
    s32 value10{};
    if (value3 < 4) {
        value10 = 0;
    }
    else {
        Object_10* object3 = pointer<Object_10>(arg4 + 24);
        s32 value11 = (u32(value3 - 4) >> 2) + 1;
        value10 = value11 * 4;
        for (;;) {
            at<float>(object3, -24) /= x6;
            at<float>(object3, -20) /= x6;
            at<float>(object3, -16) /= x6;
            at<float>(object3, -12) /= x6;
            at<float>(object3, -24) *= x5;
            at<float>(object3, -20) *= x5;
            at<float>(object3, -16) *= x5;
            at<float>(object3, -12) *= x5;
            at<float>(object3, -8) /= x6;
            at<float>(object3, -4) /= x6;
            object3->field_0 /= x6;
            object3->field_4 /= x6;
            at<float>(object3, -8) *= x5;
            at<float>(object3, -4) *= x5;
            object3->field_0 *= x5;
            object3->field_4 *= x5;
            object3->field_8 /= x6;
            object3->field_C /= x6;
            object3->field_10 /= x6;
            object3->field_14 /= x6;
            object3->field_8 = x5 * object3->field_8;
            object3->field_C *= x5;
            object3->field_10 *= x5;
            object3->field_14 *= x5;
            object3->field_18 /= x6;
            object3->field_1C /= x6;
            object3->field_20 /= x6;
            auto* object4 = advance(object3, 64);
            const s32 value12 = value11 - 1;
            at<float>(object4, -28) = object3->field_24 / x6;
            at<float>(object4, -40) *= x5;
            at<float>(object4, -36) *= x5;
            at<float>(object4, -32) *= x5;
            at<float>(object4, -28) *= x5;
            if (value11 == 1) break;
            object3 = object4;
            value11 = value12;
        }
    }
    if (value10 < value3) {
        Object_11* object5 = pointer<Object_11>(value10 * 16 + arg4 + 8);
        s32 value13 = value3 - value10;
        for (;;) {
            auto* object6 = advance(object5, 16);
            const s32 value14 = value13 - 1;
            at<float>(object6, -24) = at<float>(object5, -8) / x6;
            at<float>(object6, -20) /= x6;
            at<float>(object6, -16) /= x6;
            at<float>(object6, -12) /= x6;
            at<float>(object6, -24) *= x5;
            at<float>(object6, -20) *= x5;
            at<float>(object6, -16) *= x5;
            at<float>(object6, -12) *= x5;
            if (value13 == 1) break;
            object5 = object6;
            value13 = value14;
        }
    }
}

// B4DCC0
void PostEffect_DrawFullscreenPrimitive(PostEffect* self, u32) {
    auto* colorSurface = exe::FrameTargets_GetColorSurface(self->frameTargets_8, 0);
    auto* colorSurface2 = exe::FrameTargets_GetColorSurface(self->frameTargets_8, 0);
    auto* result = callVirtual<char*>(colorSurface, 8);
    auto* result2 = callVirtual<MeshObject*>(colorSurface2, 7);
    auto* camera_C = self->camera_C.get();
    String string{};
    string.length = addressOf(result2);
    string.characters.address = addressOf(result);
    exe::Viewport_SetDimensions(exe::Camera_GetViewport(camera_C), &string);
    callVirtual(g_F8D394.get(), 40, {self->camera_C});
    auto* object_18 = g_F8D394.get();
    callVirtual(object_18, 41, {exe::Camera_GetViewport(self->camera_C)});
    callVirtual(g_F8D394.get(), 38, {self->frameTargets_8});
    auto* vertexStream = exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(self->generatedModel_10, 0), 0);
    auto* result3 = callVirtual<Object_21*>(vertexStream, 4, {self->field_1C, 0, 0});
    const s32 value_1C = self->field_1C;
    result3->field_4 = -1.0f;
    result3->field_8 = 0.5f;
    result3->field_C = 1.0f;
    if (value_1C == 3) {
        result3->field_0 = -3.0f;
        result3->field_1C = -3.0f;
        result3->field_20 = 5.0f;
        result3->field_24 = 0.5f;
        result3->field_28 = 1.0f;
        result3->field_3C = -1.0f;
        result3->field_40 = 0.5f;
        result3->field_38 = 3.0f;
        result3->field_44 = 1.0f;
        result3->field_10 = -1.0f;
        result3->field_14 = 1.0f;
        result3->field_2C = -1.0f;
        result3->field_30 = -2.0f;
        result3->field_48 = 2.0f;
        result3->field_4C = 1.0f;
        result3->field_18 = 0.0f;
        result3->field_34 = 1.0f;
        result3->field_50 = 2.0f;
    }
    else {
        result3->field_0 = -1.0f;
        result3->field_20 = 1.0f;
        result3->field_28 = 1.0f;
        result3->field_1C = -1.0f;
        result3->field_24 = 0.5f;
        result3->field_38 = 1.0f;
        result3->field_44 = 1.0f;
        result3->field_3C = -1.0f;
        result3->field_40 = 0.5f;
        result3->field_54 = 1.0f;
        result3->field_58 = 1.0f;
        result3->field_60 = 1.0f;
        result3->field_5C = 0.5f;
        result3->field_14 = 1.0f;
        result3->field_10 = 0.0f;
        result3->field_2C = 0.0f;
        result3->field_30 = 0.0f;
        result3->field_48 = 1.0f;
        result3->field_4C = 1.0f;
        result3->field_64 = 1.0f;
        result3->field_68 = 0.0f;
        result3->field_34 = 1.0f;
        result3->field_50 = 2.0f;
        result3->field_18 = 0.0f;
        result3->field_6C = 3.0f;
    }
    callVirtual(vertexStream, 5);
    callVirtual(self->field_14->field_7C->field_9C.get(), 2, {self->field_18});
}

// B4DEF0
void PostEffect_SubmitCurrentEntry(PostEffect* self) {
    auto* colorSurface = exe::FrameTargets_GetColorSurface(self->frameTargets_8, 0);
    auto* colorSurface2 = exe::FrameTargets_GetColorSurface(self->frameTargets_8, 0);
    auto* result = callVirtual<char*>(colorSurface, 8);
    auto* result2 = callVirtual<MeshObject*>(colorSurface2, 7);
    auto* camera_C = self->camera_C.get();
    String string{};
    string.length = addressOf(result2);
    string.characters.address = addressOf(result);
    exe::Viewport_SetDimensions(exe::Camera_GetViewport(camera_C), &string);
    callVirtual(g_F8D394.get(), 40, {self->camera_C});
    auto* object_18 = g_F8D394.get();
    callVirtual(object_18, 41, {exe::Camera_GetViewport(self->camera_C)});
    callVirtual(g_F8D394.get(), 38, {self->frameTargets_8});
    callVirtual(self->field_14->field_7C->field_9C.get(), 2, {self->field_1C});
}

// B4E1F0
// to polish: 2 places without a name
void PostEffect20Owner_Destroy(PostEffect20Owner* self) {
    self->field_0 = kTable_PostEffect20Owner;
    auto* child_14 = self->field_14.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* node_C = self->node_C.get();
    if (node_C) {
        exe::Node_UnlinkAndRelease(node_C);
        self->node_C.address = 0;
    }
    auto* node_10 = self->node_10.get();
    if (node_10) {
        exe::Node_UnlinkAndRelease(node_10);
        self->node_10.address = 0;
    }
    const s32 value_18 = self->field_18;
    if (value_18 != 0) {
        exe::free(value_18);
        self->field_18 = 0;
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_8, 4)}) == 0) callVirtual(child_8, 0);
        self->field_8.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// B4E2F0
// to polish: 3 places without a name
void PostEffectOwner_Destroy(PostEffectOwner* self) {
    self->field_0 = kTable_PostEffectOwner;
    auto* child_18 = self->field_18.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* node_C = self->node_C.get();
    if (node_C) {
        exe::Node_UnlinkAndRelease(node_C);
        self->node_C.address = 0;
    }
    auto* node_10 = self->node_10.get();
    if (node_10) {
        exe::Node_UnlinkAndRelease(node_10);
        self->node_10.address = 0;
    }
    const s32 value_1C = self->field_1C;
    if (value_1C != 0) {
        exe::free(value_1C);
        self->field_1C = 0;
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_8, 4)}) == 0) callVirtual(child_8, 0);
        self->field_8.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// B4E470
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_B4E470(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::other::EHHandler_00cbfbab;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = ebp;
    word44 = esi;
    esi = ecx;
    ebx = 0;
    word38 = ebx;
    memory<u32>(esi) = game::exe::vtable::EffectsCounted;
    word48 = edi;
    word30 = esi;
    memory<u32>(esi + 4) = 1;
    eax = arg2;
    word4C = 0x40u;
    word4 = ebx;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D61EC0;
    memory<u32>(esi + 0xC) = ebx;
    memory<u32>(esi + 0x10) = ebx;
    memory<u32>(esi + 0x14) = ebx;
    memory<u32>(esi + 0x1C) = eax;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x56);  // operator_new_00bf681b
    word34 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto atB4E4DF;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::render::startTargets, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x6D);  // FrameTargets_Construct
    goto atB4E4E1;
atB4E4DF:
    eax = 0;
atB4E4E1:
    word4C = 1;
    word50 = 0x11u;
    ecx = entry - 0x2C;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 8) = eax;
    word2C = ebx;
    word28 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x8D);  // NativeString_Resize
    eax = word28;
    if (eax == ebx) goto atB4E51B;
    ecx = word2C;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::pf44uf42uf41_mvfm;  // "pf44uf42uf41.mvfm"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_PostEffect20h_Construct + 0xA8);  // _memcpy
atB4E51B:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = entry - 0x2C;
    word4C = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x4C, edx, game::exe::fn::other::BSP_PostEffect20h_Construct + 0xC2);
    ebp = eax;
    eax = word28;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto atB4E557;
    ecx = word2C;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_PostEffect20h_Construct + 0xE0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_PostEffect20h_Construct + 0xE7);  // SizedStoragePool_ReturnBlock
atB4E557:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    word4C = ebp;
    word50 = 0x1000u;
    word54 = 4;
    enter(c, entry - 0x54, edx, game::exe::fn::other::BSP_PostEffect20h_Construct + 0xFC);
    edi = eax;
    eax = ebp + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_PostEffect20h_Construct + 0x108);
    if (eax != 0) goto atB4E585;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x48, eax, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x115);
atB4E585:
    ecx = 0xBCu;
    enter(c, entry - 0x48, game::exe::fn::menu::allocateMesh, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x11F);  // MeshObject_AllocationContextEntry
    word34 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atB4E5AB;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::menu::constructMesh, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x133);  // MeshObject_Construct
    ebp = eax;
    word34 = ebp;
    goto atB4E5B1;
atB4E5AB:
    word34 = ebx;
    ebp = ebx;
atB4E5B1:
    word4C = edi;
    word50 = ebx;
    ecx = ebp;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x50, game::exe::fn::menu::setCorners, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x14E);  // Geometry_SetVertexStream
    ecx = edi + 4;
    word4C = ecx;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_PostEffect20h_Construct + 0x158);
    if (eax != 0) goto atB4E5D4;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x164);
atB4E5D4:
    ecx = arg1;
    enter(c, entry - 0x48, game::exe::fn::menu::createMaterial, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x16D);  // Material_CreateForEffectName
    word4C = ebx;
    word50 = esi;
    ecx = eax;
    memory<u32>(esi + 0x14) = eax;
    enter(c, entry - 0x50, game::exe::fn::menu::setOwner, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x179);  // Material_SetParameterOwner
    enter(c, entry - 0x48, game::exe::fn::menu::createSection, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x17E);  // DrawSection_Create
    edi = eax;
    eax = arg2;
    ecx = 0;
    setLow(ecx, (eax != 3) ? 1 : 0);
    edx = 0;
    memory<u32>(edi + 0xC) = ebx;
    memory<u32>(edi + 0x10) = eax;
    memory<u32>(edi + 0x14) = ebx;
    ecx += 4;
    setLow(edx, (eax != 3) ? 1 : 0);
    memory<u32>(edi + 8) = ecx;
    ecx = edi;
    edx += 1;
    memory<u32>(edi + 0x18) = edx;
    eax = memory<u32>(esi + 0x14);
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::section::setMaterial, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x1B4);  // DrawSection_SetMaterial
    word4C = ebp;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::menu::rebuildLayout, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x1BC);  // DrawSection_RebuildVertexLayout
    word4C = edi;
    ecx = ebp;
    enter(c, entry - 0x4C, game::exe::fn::menu::appendSection, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x1C4);  // Geometry_AppendDrawSection
    ecx = 0x184u;
    enter(c, entry - 0x48, game::exe::fn::menu::allocateNode, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x1CE);  // NativeModelPool_AllocateCanonicalSlot
    ebp = eax;
    arg2 = ebp;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atB4E676;
    word4C = game::exe::var::text::PostEffectSysObj;  // "PostEffectSysObj"
    ecx = entry - 0x24;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x1EB);  // NativeString_Assign
    ecx = entry - 0x24;
    word4C = ecx;
    ecx = ebp;
    part<u8>(word4, 0) = u8(5);
    word38 = 1;
    enter(c, entry - 0x4C, game::exe::fn::effects::generatedModel, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x204);  // GeneratedModel_Construct
    goto atB4E678;
atB4E676:
    eax = 0;
atB4E678:
    { const u8 result = u8(part<u8>(word38, 0) & 1); zero = result == 0; }
    memory<u32>(esi + 0x10) = eax;
    word4 = ebx;
    if (zero) goto atB4E6AA;
    ecx = word20;
    word38 &= 0xFFFFFFFEu;
    if (ecx == ebx) goto atB4E6AA;
    eax = word24;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x233);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x23A);  // SizedStoragePool_ReturnBlock
atB4E6AA:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    edx = word34;
    ecx = memory<u32>(esi + 0x10);
    part<float>(word4C, 0) = float(fpu[0]);
    part<float>(word50, 0) = float(fpu.pop());
    word54 = edx;
    word58 = ebx;
    enter(c, entry - 0x58, game::exe::fn::menu::setMesh, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x258);  // GeneratedModel_SetGeometry
    ecx = 0x458u;
    enter(c, entry - 0x48, game::exe::fn::render::takeCamera, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x262);  // CameraPool_AllocateStaticRawSlot
    ebp = eax;
    arg2 = ebp;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto atB4E708;
    eax = arg1;
    word4C = eax;
    edx = game::exe::var::text::PostEffectSysCam;  // "PostEffectSysCam - "
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x284);  // NativeString_ConstructPrefixedHeader
    word38 |= 2;
    word4C = eax;
    ecx = ebp;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x4C, game::exe::fn::render::startCamera, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x296);  // Camera_Construct
    goto atB4E70A;
atB4E708:
    eax = 0;
atB4E70A:
    { const u8 result = u8(part<u8>(word38, 0) & 2); zero = result == 0; }
    memory<u32>(esi + 0xC) = eax;
    word4 = ebx;
    if (zero) goto atB4E737;
    ecx = word18;
    if (ecx == ebx) goto atB4E737;
    eax = word1C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x2C0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x2C7);  // SizedStoragePool_ReturnBlock
atB4E737:
    word4C = 0x34u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x2CE);  // operator_new_00bf681b
    arg2 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto atB4E759;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::render::startViewport, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x2E5);  // Viewport_Construct
    ebp = eax;
    goto atB4E75B;
atB4E759:
    ebp = 0;
atB4E75B:
    ecx = arg3;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto atB4E795;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x20);
    enter(c, entry - 0x48, eax, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x2FE);
    ecx = arg3;
    edx = memory<u32>(ecx);
    arg2 = eax;
    eax = memory<u32>(edx + 0x1C);
    enter(c, entry - 0x48, eax, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x30D);
    ecx = arg2;
    edx = entry - 0x14;
    word10 = ecx;
    word4C = edx;
    ecx = ebp;
    word14 = eax;
    enter(c, entry - 0x4C, game::exe::fn::render::viewportSize, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x325);  // Viewport_SetDimensions
atB4E795:
    ecx = memory<u32>(esi + 0xC);
    word4C = ebp;
    enter(c, entry - 0x4C, game::exe::fn::render::setViewport, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x32E);  // Camera_SetViewport
    if (ebp == ebx) goto atB4E7B9;
    eax = ebp + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_PostEffect20h_Construct + 0x33C);
    if (eax != 0) goto atB4E7B9;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x48, eax, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x349);
atB4E7B9:
    word4C = 0x28u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x350);  // operator_new_00bf681b
    arg2 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word34;
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto atB4E7F3;
    fpu.push(1.0);
    edx = memory<u32>(esi + 0x10);
    word4C = ecx;
    part<float>(word4C, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xC);
    fpu.push(0.0);
    word50 = ecx;
    word54 = edx;
    word58 = ebp;
    word5C = edi;
    word60 = ecx;
    ecx = eax;
    part<float>(word60, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::render::BSP_PostEffectDrawRecord_Construct, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x381);  // PostEffectDrawRecord_Construct
    goto atB4E7F5;
atB4E7F3:
    eax = 0;
atB4E7F5:
    memory<u32>(esi + 0x18) = eax;
    eax = edi + 4;
    part<u8>(word4, 0) = u8(u8(ebx));
    ebx = memory<u32>(game::exe::var::imports::interlockedDecrement);
    word4C = eax;
    enter(c, entry - 0x4C, ebx, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x398);
    if (eax != 0) goto atB4E814;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x3A4);
atB4E814:
    ecx = ebp + 4;
    word4C = ecx;
    enter(c, entry - 0x4C, ebx, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x3AA);
    if (eax != 0) goto atB4E827;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x48, eax, game::exe::fn::other::BSP_PostEffect20h_Construct + 0x3B7);
atB4E827:
    ecx = wordC;
    edi = word48;
    eax = esi;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

// B4E840
// to polish: 17 places without a name
PostEffect24h* PostEffect24h_Construct(PostEffect24h* self, Material* material, s32 arg2, Object_43* object) {
    self->field_0 = kTable_LogicalTextureBase;
    struct { String part; u8 rest[32]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 12) = addressOf(self);
    self->field_4 = 1;
    self->field_0 = kTable_PostEffectOwner;
    self->camera_C.address = 0;
    self->generatedModel_10.address = 0;
    self->material_14.address = 0;
    self->field_20 = arg2;
    auto* allocate2 = as<FrameTargets>(allocate(64u));
    at<s32>(&string, 8) = addressOf(allocate2);
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        construct = exe::FrameTargets_Construct(allocate2);
    }
    self->field_8 = construct;
    string.construct(pointer<char>(kText_pf44uf42cc_mvfm));
    auto* result = callVirtual<Object_44*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    FrameTargets* frameTargets = pointer<FrameTargets>(arg2 * 3);
    at<s32>(&string, 8) = addressOf(frameTargets);
    self->field_18.address = addressOf(callVirtual<Object_37*>(g_F8D394.get(), 23, {frameTargets, 4096, result}));
    letGo(result);
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    string.length = addressOf(allocationContextEntry);
    Geometry* construct2{};
    if (!allocationContextEntry) {
        string.length = 0;
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry);
        string.length = addressOf(construct2);
    }
    exe::Geometry_SetVertexStream(construct2, 0, self->field_18);
    auto* forEffectName = exe::Material_CreateForEffectName(material);
    self->material_14.address = addressOf(forEffectName);
    exe::Material_SetParameterOwner(forEffectName, self, 0);
    auto* create = exe::DrawSection_Create();
    FrameTargets* frameTargets2 = pointer<FrameTargets>(at<s32>(&string, 8));
    create->primitiveType = 4;
    create->threshold = 0;
    create->adoptedSubstreams.address = addressOf(frameTargets2);
    create->actualFileTypeIds0109db58 = 0;
    create->depth = arg2;
    exe::DrawSection_SetMaterial(create, self->material_14);
    exe::DrawSection_RebuildVertexLayout(create, construct2);
    exe::Geometry_AppendDrawSection(construct2, create);
    auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    u32 value{};
    GeneratedModel* construct3{};
    if (!allocateCanonicalSlot) {
        value = 0u;
        construct3 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 16), kText_PostEffectSysObj);
        construct3 = exe::GeneratedModel_Construct(allocateCanonicalSlot, advance(&string, 16));
        value = 1u;
    }
    self->generatedModel_10.address = addressOf(construct3);
    if (value & 1) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 20));
        value &= 0xFEu;
        if (sizedStoragePool) {
            const s32 value2 = at<s32>(&string, 16) + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value2, 1);
        }
    }
    exe::GeneratedModel_SetGeometry(self->generatedModel_10, 0, string.length, -1.0f, -1.0f);
    auto* allocateStaticRawSlot = exe::CameraPool_AllocateStaticRawSlot();
    Camera* construct4{};
    if (!allocateStaticRawSlot) {
        construct4 = nullptr;
    }
    else {
        const s32 constructPrefixedHeader = exe::NativeString_ConstructPrefixedHeader(advance(&string, 24), kText_PostEffectSysCam, 0, material);
        value = u8(value | 2);
        construct4 = exe::Camera_Construct(allocateStaticRawSlot, constructPrefixedHeader);
    }
    self->camera_C.address = addressOf(construct4);
    if (value & 2) advance(&string, 24)->destroy();
    auto* allocate3 = as<Viewport>(allocate(52u));
    Viewport* construct5{};
    if (!allocate3) {
        construct5 = nullptr;
    }
    else {
        construct5 = exe::Viewport_Construct(allocate3);
    }
    if (object) {
        const s32 result2 = callVirtual<s32>(object, 8);
        const s32 result3 = callVirtual<s32>(object, 7);
        at<s32>(&string, 36) = result2;
        at<s32>(&string, 32) = result3;
        exe::Viewport_SetDimensions(construct5, advance(&string, 32));
    }
    exe::Camera_SetViewport(self->camera_C, construct5);
    if (construct5 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&construct5->users}) == 0) {
        callVirtual(construct5, 0 /* InvokeDeletingDestructor */);
    }
    auto* allocate4 = as<PostEffectDrawRecord>(allocate(40u));
    MeshObject* length2 = pointer<MeshObject>(string.length);
    PostEffectDrawRecord* construct6{};
    if (!allocate4) {
        construct6 = nullptr;
    }
    else {
        construct6 = exe::PostEffectDrawRecord_Construct(allocate4, 0, create, length2, self->generatedModel_10, self->camera_C, 1.0f);
    }
    self->postEffectDrawRecord_1C.address = addressOf(construct6);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    if (call<s32>(u32(global_CE2220), 0, {&length2->references}) == 0) callVirtual(length2, 0 /* InvokeDeletingDestructor */);
    return self;
}

// B4ED30
Object_46* PostEffectPass_GetExtent(PostEffectPass* self, Object_46* object) {
    object->field_0 = self->field_24;
    object->field_4 = self->field_28;
    return object;
}

// B51BD0
PostEffectDrawRecord* PostEffectDrawRecord_Construct(PostEffectDrawRecord* self, float x1, DrawSection* drawSection, Geometry* geometry, GeneratedModel* generatedModel, Camera* camera, float x6) {
    exe::RenderEntry_Initialize(self, x1, drawSection, geometry, generatedModel, camera, x6, 0, 1365);
    return self;
}

// B52860
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B52860(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::other::EHHandler_00cc0014;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word20 = ebx;
    word24 = esi;
    esi = ecx;
    ebx = 0;
    word1C = ebx;
    x0 = {};
    word28 = edi;
    word2C = 0x24u;
    memory<u32>(esi + 0x20) = x0.u[0];
    memory<u8>(esi + 0x34) = u8(u8(ebx));
    memory<u32>(esi + 0x38) = x0.u[0];
    enter(c, entry - 0x2C, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_PostEffectState_InitializeDust + 0x3A);  // operator_new_00bf681b
    edi = eax;
    word18 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB528D9;
    word2C = game::exe::var::text::oldfilm_dust_mshd;  // "oldfilm_dust.mshd"
    ecx = entry - 0x14;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_PostEffectState_InitializeDust + 0x59);  // NativeString_Assign
    word2C = 0;
    word30 = 2;
    eax = entry - 0x14;
    ebx = 1;
    word34 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(1);
    word1C = ebx;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_PostEffect24h_Construct, game::exe::fn::app::BSP_PostEffectState_InitializeDust + 0x77);  // PostEffect24h_Construct
    goto atB528DB;
atB528D9:
    eax = 0;
atB528DB:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esi + 0x68) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB5290A;
    ecx = word10;
    if (ecx == 0) goto atB5290A;
    eax = word14;
    word2C = 1;
    eax += 1;
    word30 = eax;
    word34 = ecx;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_PostEffectState_InitializeDust + 0xA3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_PostEffectState_InitializeDust + 0xAA);  // SizedStoragePool_ReturnBlock
atB5290A:
    ecx = memory<u32>(esi + 0x3C);
    word2C = ecx;
    ecx = memory<u32>(esi + 0x68);
    word30 = 0;
    enter(c, entry - 0x30, game::exe::fn::render::BSP_PostEffect_GetMaterial, game::exe::fn::app::BSP_PostEffectState_InitializeDust + 0xB8);  // PostEffect_GetMaterial
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::material::setTextureSlot, game::exe::fn::app::BSP_PostEffectState_InitializeDust + 0xBF);  // Material_SetTextureSlot
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    ecx = wordC;
    memory<u32>(esi + 0x6C) = x0.u[0];
    memory<u32>(esi + 0x78) = 0;
    memory<u32>(esi + 0xA0) = x0.u[0];
    memory<u8>(esi + 0xB4) = u8(0);
    memory<u32>(esi + 0xB8) = x0.u[0];
    memory<u32>(esi + 8) = x0.u[0];
    memory<u32>(esi + 0xC) = x0.u[0];
    edi = word28;
    memory<u32>(esi + 0x10) = x1.u[0];
    memory<u8>(esi + 0xBC) = u8(1);
    memory<u32>(esi + 0xC0) = x0.u[0];
    memory<u32>(esi + 0x14) = x0.u[0];
    memory<u32>(esi + 0xC4) = x0.u[0];
    memory<u32>(esi + 0xC8) = x0.u[0];
    esi = word24;
    ebx = word20;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_PostEffectCapture_SetSurfaceIndex), "auto_effects", "PostEffectCapture_SetSurfaceIndex", GAME_MEMBER(PostEffectCapture_SetSurfaceIndex)},
    {EXE_ROW(fn::other::BSP_PostEffect_SampleOffsetsBloom15), "auto_effects", "PostEffect_SampleOffsetsBloom15", GAME_STDCALL(PostEffect_SampleOffsetsBloom15)},
    {EXE_ROW(fn::other::BSP_PostEffect_SampleOffsetsGaussBlur5x5), "auto_effects", "PostEffect_SampleOffsetsGaussBlur5x5", GAME_STDCALL(PostEffect_SampleOffsetsGaussBlur5x5)},
    {EXE_ROW(fn::postEffect::drawFullscreenPrimitive), "auto_effects", "PostEffect_DrawFullscreenPrimitive", GAME_MEMBER(PostEffect_DrawFullscreenPrimitive)},
    {EXE_ROW(fn::other::BSP_PostEffect_SubmitCurrentEntry), "auto_effects", "PostEffect_SubmitCurrentEntry", GAME_MEMBER(PostEffect_SubmitCurrentEntry)},
    {EXE_ROW(fn::effects::PostEffect20Owner_Destroy), "auto_effects", "PostEffect20Owner_Destroy", GAME_MEMBER(PostEffect20Owner_Destroy)},
    {EXE_ROW(fn::effects::PostEffectOwner_Destroy), "auto_effects", "PostEffectOwner_Destroy", GAME_MEMBER(PostEffectOwner_Destroy)},
    {EXE_ROW(fn::other::BSP_PostEffect20h_Construct), "auto_effects", "PostEffect20h_Construct", enter_B4E470},
    {EXE_ROW(fn::other::BSP_PostEffect24h_Construct), "auto_effects", "PostEffect24h_Construct", GAME_MEMBER(PostEffect24h_Construct)},
    {EXE_ROW(fn::render::sizeOf), "auto_effects", "PostEffectPass_GetExtent", GAME_MEMBER(PostEffectPass_GetExtent)},
    {EXE_ROW(fn::render::BSP_PostEffectDrawRecord_Construct), "auto_effects", "PostEffectDrawRecord_Construct", GAME_MEMBER(PostEffectDrawRecord_Construct)},
    {EXE_ROW(fn::app::BSP_PostEffectState_InitializeDust), "auto_effects", "PostEffectState_InitializeDust", enter_B52860},
};
extern "C" const x32::Fn k3a_00B4D500 = GAME_STDCALL(PostEffect_SampleOffsetsBloom15); extern "C" void k3_00B4D500(x32::Cpu& c) { k3a_00B4D500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4D980 = GAME_STDCALL(PostEffect_SampleOffsetsGaussBlur5x5); extern "C" void k3_00B4D980(x32::Cpu& c) { k3a_00B4D980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4DCC0 = GAME_MEMBER(PostEffect_DrawFullscreenPrimitive); extern "C" void k3_00B4DCC0(x32::Cpu& c) { k3a_00B4DCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4E840 = GAME_MEMBER(PostEffect24h_Construct); extern "C" void k3_00B4E840(x32::Cpu& c) { k3a_00B4E840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4D270 = GAME_MEMBER(PostEffectCapture_SetSurfaceIndex); extern "C" void k3_00B4D270(x32::Cpu& c) { k3a_00B4D270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4DEF0 = GAME_MEMBER(PostEffect_SubmitCurrentEntry); extern "C" void k3_00B4DEF0(x32::Cpu& c) { k3a_00B4DEF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4E470 = enter_B4E470; extern "C" void k3_00B4E470(x32::Cpu& c) { k3a_00B4E470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B51BD0 = GAME_MEMBER(PostEffectDrawRecord_Construct); extern "C" void k3_00B51BD0(x32::Cpu& c) { k3a_00B51BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4ED30 = GAME_MEMBER(PostEffectPass_GetExtent); extern "C" void k3_00B4ED30(x32::Cpu& c) { k3a_00B4ED30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
