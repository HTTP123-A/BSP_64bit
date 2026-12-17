// xrendera8dde0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendera8dde0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrendera8dde0e {
namespace {
// A8DDE0
ShadowJob* ShadowJob_DeletingDestructor(ShadowJob* self, u32 arg1) {
    auto* p = !self ? nullptr : &self->field_4;
    g_E18AD4 = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A8DEC0
// to polish: 9 places without a name
void DirectionalShadowOwner_Destroy(DirectionalShadowOwner* self) {
    self->field_0 = kTable_DirectionalShadowOwner;
    auto* viewport_504 = self->viewport_504.get();
    const s32 global_CE2220 = g_CE2220;
    if (viewport_504) {
        if (call<s32>(u32(global_CE2220), 0, {advance(viewport_504, 4)}) == 0) {
            callVirtual(viewport_504, 0 /* InvokeDeletingDestructor */);
        }
        self->viewport_504.address = 0;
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
    auto* child_18 = self->field_18.get();
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    exe::Camera_SetViewport(self->field_20.camera_0, 0);
    auto* camera_0 = self->field_20.camera_0.get();
    if (camera_0) {
        exe::Node_UnlinkAndRelease(camera_0);
        self->field_20.camera_0.address = 0;
    }
    exe::Camera_SetViewport(self->field_20.field_4, 0);
    auto* child_4 = self->field_20.field_4.get();
    if (child_4) {
        exe::Node_UnlinkAndRelease(child_4);
        self->field_20.field_4.address = 0;
    }
    exe::Camera_SetViewport(self->field_20.camera_8, 0);
    auto* camera_8 = self->field_20.camera_8.get();
    if (camera_8) {
        exe::Node_UnlinkAndRelease(camera_8);
        self->field_20.camera_8.address = 0;
    }
    exe::Camera_SetViewport(self->field_20.camera_C, 0);
    auto* camera_C = self->field_20.camera_C.get();
    if (camera_C) {
        exe::Node_UnlinkAndRelease(camera_C);
        self->field_20.camera_C.address = 0;
    }
    Object_10* object = pointer<Object_10>(at<s32>(&self->field_20, 868));
    if (object) {
        if (call<s32>(u32(global_CE2220), 0, {advance(object, 4)}) == 0) callVirtual(object, 0);
        at<s32>(&self->field_20, 868) = 0;
    }
    auto* object2 = as<Object_11>(&self->field_20.field_4D0);
    s32 value = 4;
    for (;;) {
        auto* child_0 = object2->field_0.get();
        if (child_0) {
            letGo(child_0);
            object2->field_0.address = 0;
        }
        object2 = advance(object2, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_500 = self->field_500.get();
    if (child_500) {
        letGo(child_500);
        self->field_500.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// A8E180
// to polish: 10 places without a name
void DirectionalShadowOwner_RenderSingleView(DirectionalShadowOwner* self, s32 arg1, Transform* transform, s32 arg3, s32 arg4) {
    auto* systemShadowTarget = g_F8BBF0.get();
    if (systemShadowTarget->field_C != 0 && systemShadowTarget->field_D != 0) {
        const s32 global_CE2220 = g_CE2220;
        auto* transform_10 = self->field_20.transform_10.get();
        if (transform_10 != transform) {
            self->field_20.transform_10.address = addressOf(transform);
            hold(transform);
            if (transform_10 && call<s32>(u32(global_CE2220), 0, {&transform_10->field_4}) == 0) callVirtual(transform_10, 0);
        }
        u32 local2[16]{};
        exe::ShadowOwner_BuildViewportMatrix(self, local2, self->viewport_504);
        exe::Camera_SetViewport(self->field_20.camera_0, self->viewport_504);
        exe::DirectionalShadow_FitSingleView_Provisional(self, transform, arg3, arg4);
        u32 local3[16]{};
        exe::Matrix_Copy4x4X87(advance(&self->field_20, 292), exe::Matrix_Multiply4x4(advance(&self->field_20, 36), local3, local2));
        at<float>(&self->field_20, 300) = at<float>(&self->field_20, 1164);
        at<float>(&self->field_20, 316) = at<float>(&self->field_20, 1168);
        at<float>(&self->field_20, 332) = at<float>(&self->field_20, 1172);
        at<float>(&self->field_20, 348) = at<float>(&self->field_20, 1176);
        auto* singleton = exe::RenderCommandQueue_GetSingleton(0);
        exe::RenderCommandQueue_SubmitDrawable(singleton, self->field_20.field_14, self->field_20.camera_0, self->field_500, arg1);
        Object_15 local{};
        local.field_0 = 0;
        local.field_4 = 98;
        local.field_8 = 30;
        exe::RenderCommandQueue_SetLastCommandMetadata(exe::RenderCommandQueue_GetSingleton(0), &local);
        auto* transform_102 = self->field_20.transform_10.get();
        if (transform_102) {
            if (call<s32>(u32(global_CE2220), 0, {&transform_102->field_4}) == 0) callVirtual(transform_102, 0);
            self->field_20.transform_10.address = 0;
        }
    }
}

// A8E2E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_A8E2E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_DirectionalShadowBase_Construct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word48 = ebx;
    word4C = esi;
    esi = ecx;
    ebx = 0;
    word44 = ebx;
    memory<u32>(esi) = game::exe::vtable::EffectsCounted;
    word50 = edi;
    word40 = esi;
    memory<u32>(esi + 4) = 1;
    memory<u32>(esi + 0x34) = ebx;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D5B574;
    memory<u32>(esi + 0x30) = ebx;
    memory<u32>(esi + 0x4F0) = ebx;
    memory<u32>(esi + 0x4F4) = ebx;
    memory<u32>(esi + 0x4F8) = ebx;
    memory<u32>(esi + 0x4FC) = ebx;
    memory<u32>(esi + 0x500) = ebx;
    memory<u32>(esi + 0x10) = ebx;
    memory<u32>(esi + 0x14) = ebx;
    memory<u32>(esi + 0x18) = ebx;
    memory<u32>(esi + 0x1C) = ebx;
    memory<u32>(esi + 0x20) = ebx;
    memory<u32>(esi + 0x24) = ebx;
    memory<u32>(esi + 0x28) = ebx;
    memory<u32>(esi + 0x2C) = ebx;
    memory<u32>(esi + 0x504) = ebx;
    eax = memory<u32>(game::exe::var::data::waterRenderer);
    eax = memory<u32>(eax + 4);
    memory<u32>(esi + 0x388) = eax;
    ecx = memory<u32>(game::exe::var::data::waterRenderer);
    eax = memory<u32>(ecx + 8);
    memory<u32>(esi + 0x38C) = eax;
    eax = arg1;
    memory<u32>(esi + 0xC) = eax;
    edx = memory<u32>(eax + 0xA4);
    word54 = 1;
    memory<u32>(esi + 0x34) = edx;
    edi = memory<u32>(game::exe::var::mission::renderer);
    word58 = 9;
    ecx = entry - 0x3C;
    word4 = ebx;
    word3C = ebx;
    word38 = ebx;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0xC8);  // NativeString_Resize
    eax = word38;
    if (eax == ebx) goto atA8E3C6;
    ecx = word3C;
    ecx += 1;
    word54 = ecx;
    word58 = game::exe::var::text::white_tga;  // "white.tga"
    word5C = eax;
    enter(c, entry - 0x5C, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0xE3);  // _memcpy
atA8E3C6:
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x64);
    word54 = ebx;
    eax = entry - 0x3C;
    word58 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x58, edx, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0xFA);
    memory<u32>(esi + 0x384) = eax;
    eax = word38;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto atA8E403;
    ecx = word3C;
    word54 = 1;
    ecx += 1;
    word58 = ecx;
    word5C = eax;
    enter(c, entry - 0x5C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x11C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x123);  // SizedStoragePool_ReturnBlock
atA8E403:
    word54 = 0x34u;
    enter(c, entry - 0x54, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x12A);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atA8E423;
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::render::startViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x141);  // Viewport_Construct
    goto atA8E425;
atA8E423:
    eax = 0;
atA8E425:
    ecx = 0x458u;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x504) = eax;
    enter(c, entry - 0x50, game::exe::fn::render::takeCamera, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x159);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    arg1 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atA8E471;
    word54 = game::exe::var::text::ShadowBufferCamera0;  // "ShadowBufferCamera0"
    ecx = entry - 0x34;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x176);  // NativeString_Assign
    eax = entry - 0x34;
    word54 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    word44 = 1;
    enter(c, entry - 0x54, game::exe::fn::render::startCamera, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x18F);  // Camera_Construct
    goto atA8E473;
atA8E471:
    eax = 0;
atA8E473:
    { const u8 result = u8(part<u8>(word44, 0) & 1); zero = result == 0; }
    memory<u32>(esi + 0x20) = eax;
    word4 = ebx;
    if (zero) goto atA8E4A5;
    ecx = word30;
    word44 &= 0xFFFFFFFEu;
    if (ecx == ebx) goto atA8E4A5;
    eax = word34;
    word54 = 1;
    eax += 1;
    word58 = eax;
    word5C = ecx;
    enter(c, entry - 0x5C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x1BE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x1C5);  // SizedStoragePool_ReturnBlock
atA8E4A5:
    ecx = 0x458u;
    enter(c, entry - 0x50, game::exe::fn::render::takeCamera, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x1CF);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    arg1 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto atA8E4E4;
    word54 = game::exe::var::text::ShadowBufferCamera1;  // "ShadowBufferCamera1"
    ecx = entry - 0x2C;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x1EC);  // NativeString_Assign
    word44 |= 2;
    ecx = entry - 0x2C;
    word54 = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x54, game::exe::fn::render::startCamera, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x202);  // Camera_Construct
    goto atA8E4E6;
atA8E4E4:
    eax = 0;
atA8E4E6:
    { const u8 result = u8(part<u8>(word44, 0) & 2); zero = result == 0; }
    memory<u32>(esi + 0x24) = eax;
    word4 = ebx;
    if (zero) goto atA8E518;
    ecx = word28;
    word44 &= 0xFFFFFFFDu;
    if (ecx == ebx) goto atA8E518;
    eax = word2C;
    word54 = 1;
    eax += 1;
    word58 = eax;
    word5C = ecx;
    enter(c, entry - 0x5C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x231);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x238);  // SizedStoragePool_ReturnBlock
atA8E518:
    ecx = 0x458u;
    enter(c, entry - 0x50, game::exe::fn::render::takeCamera, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x242);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    arg1 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    if (zero) goto atA8E557;
    word54 = game::exe::var::text::ShadowBufferCamera2;  // "ShadowBufferCamera2"
    ecx = entry - 0x24;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x25F);  // NativeString_Assign
    word44 |= 4;
    edx = entry - 0x24;
    word54 = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x54, game::exe::fn::render::startCamera, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x275);  // Camera_Construct
    goto atA8E559;
atA8E557:
    eax = 0;
atA8E559:
    { const u8 result = u8(part<u8>(word44, 0) & 4); zero = result == 0; }
    memory<u32>(esi + 0x28) = eax;
    word4 = ebx;
    if (zero) goto atA8E58B;
    ecx = word20;
    word44 &= 0xFFFFFFFBu;
    if (ecx == ebx) goto atA8E58B;
    eax = word24;
    word54 = 1;
    eax += 1;
    word58 = eax;
    word5C = ecx;
    enter(c, entry - 0x5C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x2A4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x2AB);  // SizedStoragePool_ReturnBlock
atA8E58B:
    ecx = 0x458u;
    enter(c, entry - 0x50, game::exe::fn::render::takeCamera, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x2B5);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    arg1 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (zero) goto atA8E5CA;
    word54 = game::exe::var::text::ShadowBufferCamera3;  // "ShadowBufferCamera3"
    ecx = entry - 0x1C;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x2D2);  // NativeString_Assign
    word44 |= 8;
    eax = entry - 0x1C;
    word54 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x54, game::exe::fn::render::startCamera, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x2E8);  // Camera_Construct
    goto atA8E5CC;
atA8E5CA:
    eax = 0;
atA8E5CC:
    { const u8 result = u8(part<u8>(word44, 0) & 8); zero = result == 0; }
    memory<u32>(esi + 0x2C) = eax;
    word4 = ebx;
    if (zero) goto atA8E5F9;
    ecx = word18;
    if (ecx == ebx) goto atA8E5F9;
    eax = word1C;
    word54 = 1;
    eax += 1;
    word58 = eax;
    word5C = ecx;
    enter(c, entry - 0x5C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x312);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x319);  // SizedStoragePool_ReturnBlock
atA8E5F9:
    ecx = memory<u32>(esi + 0x20);
    word54 = 2;
    enter(c, entry - 0x54, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x323);  // Camera_SetRenderModeAndMask
    ecx = memory<u32>(esi + 0x24);
    word54 = 2;
    enter(c, entry - 0x54, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x32D);  // Camera_SetRenderModeAndMask
    ecx = memory<u32>(esi + 0x28);
    word54 = 2;
    enter(c, entry - 0x54, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x337);  // Camera_SetRenderModeAndMask
    ecx = memory<u32>(esi + 0x2C);
    word54 = 2;
    enter(c, entry - 0x54, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x341);  // Camera_SetRenderModeAndMask
    ecx = memory<u32>(esi + 0x20);
    word54 = 2;
    enter(c, entry - 0x54, game::exe::fn::render::clearFlags, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x34B);  // Camera_SetClearFlags
    ecx = memory<u32>(esi + 0x24);
    word54 = 2;
    enter(c, entry - 0x54, game::exe::fn::render::clearFlags, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x355);  // Camera_SetClearFlags
    ecx = memory<u32>(esi + 0x28);
    word54 = 2;
    enter(c, entry - 0x54, game::exe::fn::render::clearFlags, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x35F);  // Camera_SetClearFlags
    ecx = memory<u32>(esi + 0x2C);
    word54 = 2;
    enter(c, entry - 0x54, game::exe::fn::render::clearFlags, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x369);  // Camera_SetClearFlags
    ecx = memory<u32>(esi + 0x20);
    eax |= 0xFFFFFFFFu;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::render::clearColour, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x375);  // Camera_SetClearColorWord
    ecx = memory<u32>(esi + 0x24);
    eax |= 0xFFFFFFFFu;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::render::clearColour, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x381);  // Camera_SetClearColorWord
    ecx = memory<u32>(esi + 0x28);
    eax |= 0xFFFFFFFFu;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::render::clearColour, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x38D);  // Camera_SetClearColorWord
    ecx = memory<u32>(esi + 0x2C);
    eax |= 0xFFFFFFFFu;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::render::clearColour, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x399);  // Camera_SetClearColorWord
    word54 = 0x34u;
    enter(c, entry - 0x54, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x3A0);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto atA8E699;
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::render::startViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x3B7);  // Viewport_Construct
    goto atA8E69B;
atA8E699:
    eax = 0;
atA8E69B:
    word54 = 0x34u;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x10) = eax;
    enter(c, entry - 0x54, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x3C9);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x10u);
    if (zero) goto atA8E6C2;
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::render::startViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x3E0);  // Viewport_Construct
    goto atA8E6C4;
atA8E6C2:
    eax = 0;
atA8E6C4:
    word54 = 0x34u;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x14) = eax;
    enter(c, entry - 0x54, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x3F2);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x11u);
    if (zero) goto atA8E6EB;
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::render::startViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x409);  // Viewport_Construct
    goto atA8E6ED;
atA8E6EB:
    eax = 0;
atA8E6ED:
    word54 = 0x34u;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x18) = eax;
    enter(c, entry - 0x54, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x41B);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x12u);
    if (zero) goto atA8E714;
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::render::startViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x432);  // Viewport_Construct
    goto atA8E716;
atA8E714:
    eax = 0;
atA8E716:
    ecx = memory<u32>(esi + 0x10);
    word54 = ecx;
    ecx = memory<u32>(esi + 0x20);
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x1C) = eax;
    enter(c, entry - 0x54, game::exe::fn::render::setViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x449);  // Camera_SetViewport
    edx = memory<u32>(esi + 0x14);
    ecx = memory<u32>(esi + 0x24);
    word54 = edx;
    enter(c, entry - 0x54, game::exe::fn::render::setViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x455);  // Camera_SetViewport
    eax = memory<u32>(esi + 0x18);
    ecx = memory<u32>(esi + 0x28);
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::render::setViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x461);  // Camera_SetViewport
    ecx = memory<u32>(esi + 0x1C);
    word54 = ecx;
    ecx = memory<u32>(esi + 0x2C);
    enter(c, entry - 0x54, game::exe::fn::render::setViewport, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x46D);  // Camera_SetViewport
    fpu.push(0.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x10);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetNearest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x47B);  // Viewport_SetMinimumDepth
    fpu.push(0.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x14);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetNearest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x489);  // Viewport_SetMinimumDepth
    fpu.push(0.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x18);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetNearest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x497);  // Viewport_SetMinimumDepth
    fpu.push(0.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x1C);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetNearest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x4A5);  // Viewport_SetMinimumDepth
    fpu.push(1.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x10);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetFarthest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x4B3);  // Viewport_SetMaximumDepth
    fpu.push(1.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x14);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetFarthest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x4C1);  // Viewport_SetMaximumDepth
    fpu.push(1.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x18);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetFarthest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x4CF);  // Viewport_SetMaximumDepth
    fpu.push(1.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x1C);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetFarthest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x4DD);  // Viewport_SetMaximumDepth
    fpu.push(0.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x504);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetNearest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x4EE);  // Viewport_SetMinimumDepth
    fpu.push(1.0);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x504);
    enter(c, entry - 0x54, game::exe::fn::scene::viewportSetFarthest, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x4FF);  // Viewport_SetMaximumDepth
    edx = memory<u32>(esi + 0x388);
    eax = memory<u32>(esi + 0x38C);
    ecx = entry - 0x14;
    word54 = ecx;
    ecx = memory<u32>(esi + 0x504);
    word14 = edx;
    word10 = eax;
    enter(c, entry - 0x54, game::exe::fn::render::viewportSize, game::exe::fn::render::BSP_DirectionalShadowBase_Construct + 0x523);  // Viewport_SetDimensions
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x38) = x0.u[0];
    memory<u32>(esi + 0x3C) = x1.u[0];
    memory<u32>(esi + 0x40) = x0.u[0];
    ecx = wordC;
    memory<u32>(esi + 0x390) = x0.u[0];
    memory<u32>(esi + 0x394) = x0.u[0];
    memory<u32>(esi + 0x398) = x0.u[0];
    memory<u32>(esi + 0x39C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE77FC); x0 = {}; x0.u[0] = bits; }
    edi = word50;
    memory<u32>(esi + 8) = x0.u[0];
    eax = esi;
    esi = word4C;
    ebx = word48;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// A8EA20
// to polish: 12 places without a name
void DirectionalShadowOwner_SubmitCascades(DirectionalShadowOwner* self) {
    at<float>(&self->field_20, 880) = 35.0f;
    at<float>(&self->field_20, 884) = 1e+02f;
    at<float>(&self->field_20, 888) = 3e+02f;
    at<float>(&self->field_20, 892) = 1e+03f;
    at<float>(&self->field_20, 1228) = 1.5f;
    exe::DirectionalShadow_FitCascade(self, 5.0f, at<s32>(&self->field_20, 880), 0);
    exe::DirectionalShadow_FitCascade(self, at<s32>(&self->field_20, 880), at<s32>(&self->field_20, 884), 1);
    exe::DirectionalShadow_FitCascade(self, at<s32>(&self->field_20, 884), at<s32>(&self->field_20, 888), 2);
    exe::DirectionalShadow_FitCascade(self, at<s32>(&self->field_20, 888), at<s32>(&self->field_20, 892), 3);
    auto* object = &self->field_20;
    s32 value = 4;
    String string{};
    Object_23 local{};
    Object_24 local2{};
    for (;;) {
        auto* transform_10 = self->field_20.transform_10.get();
        if (!(transform_10->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_10);
        auto* camera_0 = object->camera_0.get();
        if (-5.0f > transform_10->field_124) {
            local2.field_0 = 0.0f;
            local2.field_8 = 0.0f;
            local2.field_4 = -1.0f;
            local2.field_C = 2.0f;
            exe::Camera_SetExtraClipPlane(camera_0, &local2);
        }
        else {
            exe::Camera_ClearExtraClipPlane(camera_0);
        }
        auto* allocate2 = as<RenderCommand>(allocate(68u));
        RenderCommand* result{};
        if (!allocate2) {
            result = nullptr;
        }
        else {
            result = exe::RenderCommand_ConstructWithSeparateOwner(allocate2, self->field_20.field_14, object->camera_0, self->field_20.transform_10, object->field_4D0);
        }
        local.field_0 = 0;
        local.field_4 = 98;
        local.field_8 = 30;
        exe::RenderCommand_SetMetadata(result, &local);
        string.construct(pointer<char>(kText_SHBU));
        exe::RenderCommand_SetDiagnosticName(result, &string);
        string.destroy();
        exe::ShadowQueue_AppendCommand(exe::RenderCommandQueue_GetSingleton(0), result, 0);
        auto* singleton = exe::FrameJobPool_GetSingleton(0);
        callVirtual(&singleton->field_4, 1, {exe::ShadowJob_Get(0), result});
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) {
            auto* singleton2 = exe::FrameJobPool_GetSingleton(0);
            call(u32(singleton2->field_4->field_8), &singleton2->field_4, {0});
            return;
        }
        value = value2;
    }
}

// A8FCF0
Object_10* SystemShadowMap_GetDepthTexture(DirectionalShadowOwner* self) {
    auto* systemShadowTarget = g_F8BBF0.get();
    if (systemShadowTarget->field_C != 0 && systemShadowTarget->field_D != 0) {
        return exe::SystemShadowTarget_GetDepthTexture(systemShadowTarget);
    }
    return pointer<Object_10>(at<s32>(&self->field_20, 868));
}

// A8FD10
Object_10* SystemShadowMap_GetColorTexture(DirectionalShadowOwner* self) {
    auto* systemShadowTarget = g_F8BBF0.get();
    if (systemShadowTarget->field_C != 0 && systemShadowTarget->field_D != 0) {
        return exe::SystemShadowTarget_GetColorTexture(systemShadowTarget);
    }
    return pointer<Object_10>(at<s32>(&self->field_20, 868));
}

// A8FD30
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_A8FD30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_DirectionalLight_CreateShadowOwner;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    word18 = 0x508u;
    esi = ecx;
    enter(c, entry - 0x18, game::exe::fn::crt::newMemory, game::exe::fn::render::BSP_DirectionalLight_CreateShadowOwner + 0x23);  // operator_new_00bf681b
    word10 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0;
    if (zero) goto atA8FD7E;
    word18 = esi;
    ecx = eax;
    enter(c, entry - 0x18, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct, game::exe::fn::render::BSP_DirectionalLight_CreateShadowOwner + 0x3E);  // DirectionalShadowOwner_Construct
    esi = word14;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atA8FD7E:
    ecx = wordC;
    eax = 0;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// A8FDD0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_A8FDD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    setLow(eax, part<u8>(arg1, 0));
    word4 = esi;
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0xD), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0xC) = u8(u8(eax));
    if (zero) goto atA8FE20;
    if (u8(eax) == 0) goto atA8FE08;
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(esi + 4);
    word8 = eax;
    wordC = ecx;
    ecx = memory<u32>(esi + 0x10);
    enter(c, entry - 0xC, game::exe::fn::render::setTextureSize, game::exe::fn::render::SystemShadowTarget_ToggleReportedDimensions + 0x24);  // D3D9Texture_SetReportedDimensions
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi + 0x18);
    word8 = edx;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::render::setTextureSize, game::exe::fn::render::SystemShadowTarget_ToggleReportedDimensions + 0x34);  // D3D9Texture_SetReportedDimensions
    esi = word4;
    c.esp = entry + 8; return;
atA8FE08:
    ecx = memory<u32>(esi + 0x10);
    word8 = 8;
    wordC = 8;
    enter(c, entry - 0xC, game::exe::fn::render::setTextureSize, game::exe::fn::render::SystemShadowTarget_ToggleReportedDimensions + 0x44);  // D3D9Texture_SetReportedDimensions
    ecx = memory<u32>(esi + 0x18);
    word8 = 8;
    wordC = 8;
    enter(c, entry - 0xC, game::exe::fn::render::setTextureSize, game::exe::fn::render::SystemShadowTarget_ToggleReportedDimensions + 0x50);  // D3D9Texture_SetReportedDimensions
atA8FE20:
    esi = word4;
    c.esp = entry + 8; return;
}


// A8FE30
ShadowDepthTarget* ShadowDepthTarget_Construct(ShadowDepthTarget* self, s32 arg1, s32 arg2) {
    exe::ShadowTargetExtents_Construct(self, arg1, arg2);
    self->field_0 = kTable_ShadowDepthTarget;
    self->d3D9Texture_10.address = 0;
    self->field_14.address = 0;
    self->d3D9Texture_18.address = 0;
    self->field_1C.address = 0;
    self->field_20 = 0;
    self->field_C = 0;
    self->field_D = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    auto* result = callVirtual<Object_30*>(g_F8D394.get(), 65);
    if (result->field_28 >= 512u) {
        if (!callVirtual<bool>(g_F8D394.get(), 62, {22, 256, 3, 0x36314644})) {
            if (callVirtual<bool>(g_F8D394.get(), 62, {22, 256, 3, 80})) {
                self->field_24 = 23;
                self->field_28 = 80;
                self->field_E = 1;
            }
        }
        else {
            self->field_24 = 23;
            self->field_28 = 0x36314644;
            self->field_E = 0;
        }
    }
    return self;
}

// A8FF30
void ShadowDepthTarget_CreateResources(ShadowDepthTarget* self, s32 arg1) {
    if (self->field_20 != 0) return;
    const s32 value = u8(arg1);
    s32 value_8 = self->field_8;
    s32 value_4 = self->field_4;
    self->field_C = u8(value);
    if (u8(value) == 0) {
        value_8 = 8;
        value_4 = 8;
    }
    self->field_D = 0;
    auto* result = callVirtual<Object_31*>(g_F8D394.get(), 65);
    if (result->field_28 >= 512u) {
        const s32 value_24 = self->field_24;
        if (value_24 != 0) {
            auto* result2 = callVirtual<D3D9Texture*>(g_F8D394.get(), 34, {value_4, value_8, 1, value_24, 16});
            self->d3D9Texture_10.address = addressOf(result2);
            self->field_14.address = addressOf(callVirtual<Object_33*>(result2, 12 /* GetRetainedLevelSurface */, {0, 0}));
            auto* result3 = callVirtual<D3D9Texture*>(g_F8D394.get(), 34, {value_4, value_8, 1, self->field_28, 256});
            self->d3D9Texture_18.address = addressOf(result3);
            self->field_1C.address = addressOf(callVirtual<Object_34*>(result3, 12 /* GetRetainedLevelSurface */, {0, 0}));
            self->field_D = 1;
        }
    }
    self->field_20 = 1;
}

// A8FFF0
// to polish: 2 places without a name
void ShadowDepthTarget_Destroy(ShadowDepthTarget* self) {
    self->field_0 = kTable_ShadowDepthTarget;
    auto* child_14 = self->field_14.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* d3D9Texture_10 = self->d3D9Texture_10.get();
    if (d3D9Texture_10) {
        if (call<s32>(u32(global_CE2220), 0, {&d3D9Texture_10->users}) == 0) {
            callVirtual(d3D9Texture_10, 0 /* InvokeDeletingDestructor */);
        }
        self->d3D9Texture_10.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    auto* d3D9Texture_18 = self->d3D9Texture_18.get();
    if (d3D9Texture_18) {
        if (call<s32>(u32(global_CE2220), 0, {&d3D9Texture_18->users}) == 0) {
            callVirtual(d3D9Texture_18, 0 /* InvokeDeletingDestructor */);
        }
        self->d3D9Texture_18.address = 0;
    }
    exe::ShadowTargetExtents_Destroy(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShadowJob_DeletingDestructor), "auto_render", "ShadowJob_DeletingDestructor", GAME_MEMBER(ShadowJob_DeletingDestructor)},
    {EXE_ROW(fn::render::DirectionalShadowOwner_Destroy), "auto_render", "DirectionalShadowOwner_Destroy", GAME_MEMBER(DirectionalShadowOwner_Destroy)},
    {EXE_ROW(fn::render::BSP_DirectionalShadowOwner_RenderSingleView), "auto_render", "DirectionalShadowOwner_RenderSingleView", GAME_MEMBER(DirectionalShadowOwner_RenderSingleView)},
    {EXE_ROW(fn::render::BSP_DirectionalShadowBase_Construct), "auto_render", "DirectionalShadowBase_Construct", enter_A8E2E0},
    {EXE_ROW(fn::render::BSP_DirectionalShadowOwner_SubmitCascades), "auto_render", "DirectionalShadowOwner_SubmitCascades", GAME_MEMBER(DirectionalShadowOwner_SubmitCascades)},
    {EXE_ROW(fn::render::SystemShadowMap_GetDepthTexture), "auto_render", "SystemShadowMap_GetDepthTexture", GAME_MEMBER(SystemShadowMap_GetDepthTexture)},
    {EXE_ROW(fn::render::SystemShadowMap_GetColorTexture), "auto_render", "SystemShadowMap_GetColorTexture", GAME_MEMBER(SystemShadowMap_GetColorTexture)},
    {EXE_ROW(fn::render::BSP_DirectionalLight_CreateShadowOwner), "auto_render", "DirectionalLight_CreateShadowOwner", enter_A8FD30},
    {EXE_ROW(fn::render::SystemShadowTarget_ToggleReportedDimensions), "auto_render", "SystemShadowTarget_ToggleReportedDimensions", enter_A8FDD0},
    {EXE_ROW(fn::render::BSP_ShadowDepthTarget_Construct), "auto_render", "ShadowDepthTarget_Construct", GAME_MEMBER(ShadowDepthTarget_Construct)},
    {EXE_ROW(fn::render::ShadowDepthTarget_CreateResources), "auto_render", "ShadowDepthTarget_CreateResources", GAME_MEMBER(ShadowDepthTarget_CreateResources)},
    {EXE_ROW(fn::render::ShadowDepthTarget_Destroy), "auto_render", "ShadowDepthTarget_Destroy", GAME_MEMBER(ShadowDepthTarget_Destroy)},
};
extern "C" const x32::Fn k3a_00A8E2E0 = enter_A8E2E0; extern "C" void k3_00A8E2E0(x32::Cpu& c) { k3a_00A8E2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8DDE0 = GAME_MEMBER(ShadowJob_DeletingDestructor); extern "C" void k3_00A8DDE0(x32::Cpu& c) { k3a_00A8DDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8E180 = GAME_MEMBER(DirectionalShadowOwner_RenderSingleView); extern "C" void k3_00A8E180(x32::Cpu& c) { k3a_00A8E180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8FD30 = enter_A8FD30; extern "C" void k3_00A8FD30(x32::Cpu& c) { k3a_00A8FD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8FE30 = GAME_MEMBER(ShadowDepthTarget_Construct); extern "C" void k3_00A8FE30(x32::Cpu& c) { k3a_00A8FE30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
