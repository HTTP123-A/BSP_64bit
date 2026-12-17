// xsounda77d00_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda77d00_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsounda77d00 {
namespace {
// A77D00
StreamedDialogPhysicalPair* StreamedDialogPhysicalPair_Construct(StreamedDialogPhysicalPair* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    return self;
}

// A79A30
s32 SoundChannel_GetHandle(SoundChannel* self) {
    return self->handle;
}

// A7BE50
s32 SoundInstance_DefaultGetHandle() {
    return 0;
}

// A7BE60
float SoundInstance_DefaultGetAudibility() {
    return 1.0f;
}

// A7BE70
void SoundInstance_DefaultSetParameter(u32, u32) {

}

// A7BE90
void SoundInstance_NoOpConfigure() {

}

// A818B0
s32 SoundResource_GetAccountedSize(SoundResource* self) {
    return self->field_28;
}

// A82250
s32 MaterialEffect_ZeroAccountedSize() {
    return 0;
}

// A854C0
Object_4* SoundResource_Retain(Object_4* object) {
    hold(object);
    return object;
}

// A854E0
void SoundResource_Release(Object_5* object) {
    letGo(object);
}

// A869B0
// to be polished: plain form, because: argument nobody takes at A86A3E
void enter_A869B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    const u32 aligned = (entry - 4) & 0xFFFFFFC0u;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &low4 = memory<u32>(aligned - 4);
    u32 &low8 = memory<u32>(aligned - 8), &lowC = memory<u32>(aligned - 0xC), &low10 = memory<u32>(aligned - 0x10), &low14 = memory<u32>(aligned - 0x14);
    u32 &low18 = memory<u32>(aligned - 0x18), &low38 = memory<u32>(aligned - 0x38), &low3C = memory<u32>(aligned - 0x3C), &low40 = memory<u32>(aligned - 0x40);
    u32 &low44 = memory<u32>(aligned - 0x44), &low48 = memory<u32>(aligned - 0x48), &low4C = memory<u32>(aligned - 0x4C), &low50 = memory<u32>(aligned - 0x50);
    u32 &low54 = memory<u32>(aligned - 0x54), &low58 = memory<u32>(aligned - 0x58), &low5C = memory<u32>(aligned - 0x5C), &low60 = memory<u32>(aligned - 0x60);
    word4 = ebp;
    ebp = (entry - 4);
    low38 = ebx;
    low3C = esi;
    esi = ecx;
    { const u32 left = memory<u32>(esi + 0x20), right = 2, result = u32(left - right); zero = result == 0; }
    low40 = edi;
    if (!zero) goto atA86B25;
    ecx = memory<u32>(esi + 0x44);
    low44 = 1;
    eax = aligned - 8;
    low48 = eax;
    low4C = ecx;
    enter(c, aligned - 0x4C, game::exe::fn::other::fn_C2DE18, game::exe::fn::render::BSP_SoundStream_DrawDebug + 0x28);
    if (eax != 0x2Bu) goto atA869ED;
    ecx = memory<u32>(game::exe::var::mission::sounds);
    low44 = game::exe::var::text::Out_of_sounjd_memory;  // "Out of sounjd memory:"
    enter(c, aligned - 0x44, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, game::exe::fn::render::BSP_SoundStream_DrawDebug + 0x3D);  // SoundSystem_SampleFmodMemoryStats
atA869ED:
    eax = memory<u32>(esi + 0x18);
    ecx = low8;
    if (eax > ecx) goto atA869FA;
    eax = ecx;
atA869FA:
    { const u32 result = u32(eax); less = s32(result) < 0; }
    low4 = eax;
    fpu.push(part<s32>(low4, 0));
    if (!less) goto atA86A0C;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atA86A0C:
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    edi = memory<u32>(esi + 0x30);
    { const u32 result = u32(edi); zero = result == 0; }
    part<float>(lowC, 0) = float(fpu.pop());
    if (!zero) goto atA86A22;
    edi = game::exe::var::data::data_F8BBEE;
atA86A22:
    enter(c, aligned - 0x40, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, game::exe::fn::render::BSP_SoundStream_DrawDebug + 0x77);  // DiagnosticSink_GetOrCreate
    fpu.push(part<float>(lowC, 0));
    edx = memory<u32>(esi + 0x20);
    ecx = memory<u32>(edx * 4 + game::exe::var::data::data_E12F00);
    ebx = arg1;
    memory<double>(aligned - 0x48) = fpu.pop();
    low4C = ecx;
    low50 = edi;
    edi = arg2;
    low54 = game::exe::var::text::s_st_s_pos_2f;  // "%s st:%s pos:%.2f"
    x0.f[0] = float(s32(edi));
    low58 = x0.u[0];
    x0.f[0] = float(s32(ebx));
    low5C = x0.u[0];
    low60 = eax;
    enter(c, aligned - 0x60, game::exe::fn::render::fn_4B47E0, game::exe::fn::render::BSP_SoundStream_DrawDebug + 0xB4);
    ecx = 0;
    edi += 0xCu;
    { const u32 left = memory<u32>(esi + 0x4C), right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    arg2 = edi;
    lowC = ecx;
    if (less || zero) goto atA86B31;
    ebx += 0x20u;
    x0.f[0] = float(s32(ebx));
    low4 = x0.u[0];
    low14 = ecx;
    low18 = ecx;
    goto atA86A97;
atA86A93:
    ecx = low14;
atA86A97:
    eax = memory<u32>(esi + 0x3C);
    ebx = memory<u32>(eax + 8);
    eax = memory<u32>(eax + 8);
    edi = memory<u32>(esi + 0x48);
    edi += low18;
    eax += ecx;
    eax = memory<u32>(eax + 4);
    ebx += ecx;
    { const u32 result = u32(eax); zero = result == 0; }
    low10 = eax;
    if (!zero) goto atA86ABE;
    low10 = game::exe::var::data::data_F8BBEE;
atA86ABE:
    enter(c, aligned - 0x40, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, game::exe::fn::render::BSP_SoundStream_DrawDebug + 0x113);  // DiagnosticSink_GetOrCreate
    fpu.push(memory<float>(edi + 4));
    edx = memory<u32>(ebx + 0x10);
    ecx = memory<u32>(edx * 4 + game::exe::var::data::data_E12F10);
    edx = low10;
    edi = arg2;
    memory<double>(aligned - 0x48) = fpu.pop();
    low4C = ecx;
    fpu.push(part<float>(low4, 0));
    low50 = edx;
    low54 = game::exe::var::text::s_s_vol_2f;  // "%s(%s) vol:%.2f"
    x0.f[0] = float(s32(edi));
    low58 = x0.u[0];
    part<float>(low5C, 0) = float(fpu.pop());
    low60 = eax;
    enter(c, aligned - 0x60, game::exe::fn::render::fn_4B47E0, game::exe::fn::render::BSP_SoundStream_DrawDebug + 0x14E);
    eax = lowC;
    low18 += 0xCu;
    low14 += 0x14u;
    eax += 1;
    edi += 0xCu;
    { const u32 left = eax, right = memory<u32>(esi + 0x4C), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    arg2 = edi;
    lowC = eax;
    if (less) goto atA86A93;
atA86B25:
    eax = arg2;
    edi = low40;
    esi = low3C;
    ebx = low38;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA86B31:
    eax = edi;
    edi = low40;
    esi = low3C;
    ebx = low38;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A88B90
s32 SoundEvent_GetHandle(SoundEvent* self) {
    return self->handle;
}

// A89C40
bool SoundEvent_IsNonvirtual() {
    return false;
}

// A89C50
void SoundEvent_RefreshEndedNoOp() {

}

// A89C70
bool SoundEvent_DidVirtualStateChange() {
    return false;
}

// A8A9B0
void ShadowTargetExtents_VSlot1NoOp(u32) {

}

// A8A9C0
void ShadowTargetExtents_VSlot2NoOp(u32) {

}

// A8AC90
void ShadowMath_ProjectPoint(ShadowMath* self, ShadowMath* actualMatrixFloat16) {
    Vector4f vector4f{};
    vector4f.field_0 = self->field_0;
    vector4f.field_4 = self->field_4;
    vector4f.field_8 = self->field_8;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, actualMatrixFloat16);
    vector4f.field_0 = transform->field_0;
    vector4f.field_4 = transform->field_4;
    vector4f.field_8 = transform->field_8;
    vector4f.field_C = transform->field_C;
    const float x = 1.0f / vector4f.field_C;
    self->field_0 = vector4f.field_0 * x;
    self->field_4 = vector4f.field_4 * x;
    self->field_8 = x * vector4f.field_8;
}

// A8ECB0
// to polish: long
void DirectionalShadow_FitAndSubmitView_Unreferenced(DirectionalShadow* self, float x1, float x2, s32 arg3) {
    const float fovAspectProduct = exe::Camera_GetFovAspectProduct(part<s32>(self->items_0, 48));
    const float x = at<float>(pointer<u8>(part<s32>(self->items_0, 48)), 452);
    const float tangentX87Float = exe::Math_TangentX87Float(fovAspectProduct * 0.5f);
    const float tangentX87Float2 = exe::Math_TangentX87Float(x * 0.5f);
    ShadowMath shadowMath{};
    shadowMath.field_8 = x1;
    shadowMath.field_14 = x1;
    shadowMath.field_20 = x1;
    shadowMath.field_2C = x1;
    const float x3 = tangentX87Float * x1;
    const float x4 = -0.0f - x3;
    shadowMath.field_0 = x4;
    shadowMath.field_24 = x4;
    shadowMath.field_C = x3;
    shadowMath.field_18 = x3;
    const float x5 = tangentX87Float * x2;
    const float x6 = -0.0f - x5;
    shadowMath.field_30 = x6;
    shadowMath.field_3C = x5;
    shadowMath.field_48 = x5;
    const float x7 = tangentX87Float2 * x1;
    const float x8 = -0.0f - x7;
    shadowMath.field_4 = x8;
    shadowMath.field_10 = x8;
    const float x9 = tangentX87Float2 * x2;
    const float x10 = -0.0f - x9;
    shadowMath.field_1C = x7;
    shadowMath.field_28 = x7;
    shadowMath.field_34 = x10;
    shadowMath.field_38 = x2;
    shadowMath.field_40 = x10;
    shadowMath.field_44 = x2;
    shadowMath.field_4C = x9;
    shadowMath.field_50 = x2;
    shadowMath.field_54 = x6;
    Camera* camera = pointer<Camera>(part<s32>(self->items_0, 48));
    shadowMath.field_5C = x2;
    shadowMath.field_58 = x9;
    Matrix matrix{};
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.w2 = 1.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.one = 0.0f;
    const float x11 = x2 / (x2 - x1);
    matrix.field_28 = x11;
    matrix.field_38 = -x1 * x11;
    Matrix matrix3{};
    exe::Matrix_Multiply4x4(exe::Camera_GetViewMatrix(camera), &matrix3.field_80, &matrix);
    Camera* camera2 = pointer<Camera>(part<s32>(self->items_0, 48));
    if (!(camera2->flags & 2)) exe::Transform_RefreshWorldMatrix(camera2);
    Camera* camera3 = pointer<Camera>(part<s32>(self->items_0, 48));
    if (!(camera3->flags & 2)) exe::Transform_RefreshWorldMatrix(camera3);
    const float direction = camera3->direction;
    const float priority = camera2->priority;
    Vector3f vector3f{};
    vector3f.field_0 = direction;
    vector3f.field_4 = 0.0f;
    vector3f.field_8 = priority;
    const float length2 = exe::Vector3f_Length(&vector3f);
    const float x12 = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    Camera* camera4 = pointer<Camera>(part<s32>(self->items_0, 48));
    const float x13 = direction * x12;
    const float x14 = 0.0f * x12;
    const float x15 = x12 * priority;
    if (!(camera4->flags & 2)) exe::Transform_RefreshWorldMatrix(camera4);
    Vec3 place{};
    place.x = camera4->position;
    place.y = camera4->field_124;
    const float x_128 = camera4->field_128;
    place.y = 0.0f;
    place.z = x_128;
    vector3f.field_0 = x13 + place.x;
    vector3f.field_4 = x14 + place.y;
    vector3f.field_8 = place.z + x15;
    exe::Matrix_BuildLookAt(&matrix3, &place, &vector3f, 0, 1.0f, 0);
    auto* shadowMath2 = &shadowMath;
    auto* p = pointer<char>(0x8);
    char* p2{};
    for (;;) {
        exe::ShadowMath_ProjectPoint(shadowMath2, &matrix3.field_80);
        shadowMath2 = advance(shadowMath2, 12);
        p2 = p - 1;
        if (p == pointer<char>(0x1)) break;
        p = p2;
    }
    exe::Matrix_OrthoOffCenterLH(advance(&matrix3, 64), -1.0f, 1.0f, 0, 1.0f, -1e+02f, 1e+02f);
    vector3f.field_0 = 0.0f;
    vector3f.field_4 = -1.0f;
    vector3f.field_8 = 0.0f;
    Vec3 place2{};
    place2.x = 0.0f;
    place2.y = 0.0f;
    place2.z = 0.0f;
    Matrix matrix2{};
    exe::Matrix_BuildLookAt(&matrix2, &place2, &vector3f, 0, 0, 1.0f);
    auto* multiply4x4 = exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&matrix3, &shadowMath, &matrix), &matrix3.field_80.field_40, &matrix2), &matrix3.field_100, advance(&matrix3, 64));
    auto* object = as<Object_11>(advance(self, arg3 * 64));
    object->field_44.row = multiply4x4->row;
    auto* matrix4 = &object->field_44;
    matrix4->field_4 = multiply4x4->field_4;
    matrix4->field_8 = multiply4x4->field_8;
    matrix4->w0 = multiply4x4->w0;
    matrix4->up = multiply4x4->up;
    matrix4->field_14 = multiply4x4->field_14;
    matrix4->field_18 = multiply4x4->field_18;
    matrix4->w1 = multiply4x4->w1;
    matrix4->forward = multiply4x4->forward;
    matrix4->field_24 = multiply4x4->field_24;
    matrix4->field_28 = multiply4x4->field_28;
    matrix4->w2 = multiply4x4->w2;
    matrix4->place = multiply4x4->place;
    matrix4->field_34 = multiply4x4->field_34;
    matrix4->field_38 = multiply4x4->field_38;
    matrix4->one = multiply4x4->one;
    auto* multiply4x42 = exe::Matrix_Multiply4x4(matrix4, &shadowMath, &object->field_244);
    object->field_44.field_100.field_0 = multiply4x42->row;
    object->field_44.field_100.field_4 = multiply4x42->field_4;
    object->field_44.field_100.field_8 = multiply4x42->field_8;
    object->field_44.field_100.field_C = multiply4x42->w0;
    object->field_44.field_100.field_10 = multiply4x42->up;
    object->field_44.field_100.field_14 = multiply4x42->field_14;
    object->field_44.field_100.field_18 = multiply4x42->field_18;
    object->field_44.field_100.field_1C = multiply4x42->w1;
    object->field_44.field_100.field_20 = multiply4x42->forward;
    object->field_44.field_100.field_24 = multiply4x42->field_24;
    object->field_44.field_100.field_28 = multiply4x42->field_28;
    object->field_44.field_100.field_2C = multiply4x42->w2;
    object->field_44.field_100.field_30 = multiply4x42->place;
    object->field_44.field_100.field_34 = multiply4x42->field_34;
    object->field_44.field_100.field_38 = multiply4x42->field_38;
    object->field_44.field_100.field_3C = multiply4x42->one;
    exe::Camera_SetViewMatrix(at<s32>(self, arg3 * 4 + 32), &matrix3);
    auto* multiply4x43 = exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&matrix, &matrix3.field_80.field_40, &matrix2), &shadowMath, advance(&matrix3, 64));
    exe::Camera_SetProjectionMatrix(at<s32>(self, arg3 * 4 + 32), multiply4x43);
    at<u8>(self, arg3 + 928) = addressOf(p2);
    String string{};
    string.length = addressOf(p2);
    string.characters.address = addressOf(p2);
    exe::NativeString_Resize(&string, 4, 1);
    auto* characters = string.characters.get();
    if (characters != p2) std::memcpy(characters, pointer<void>(kText_SHBU), u32(string.length + 1));
    auto* singleton = exe::RenderCommandQueue_GetSingleton(0);
    Camera* camera5 = pointer<Camera>(at<s32>(self, arg3 * 4 + 32));
    char* length3 = pointer<char>(string.length);
    auto* characters2 = string.characters.get();
    exe::RenderCommandQueue_SubmitScene(singleton, part<s32>(self->items_0, 52), camera5, self->items_4F0[arg3], length3, characters2);
    Object_15 local{};
    local.field_0.address = addressOf(p2);
    local.field_4 = 98;
    local.field_8 = 30;
    exe::RenderCommandQueue_SetLastCommandMetadata(exe::RenderCommandQueue_GetSingleton(0), &local);
}

// A8FD90
s32 SystemShadowTarget_GetColorTexture(SystemShadowTarget* self) {
    return self->field_10;
}

// A90ED0
void InputBackend_EnumerateNoop() {

}

// A931A0
InputBinding* InputBinding_Assign(InputBinding* self, Object_20* src) {
    self->field_0 = src->field_0;
    self->field_1 = src->field_1;
    self->field_4 = src->field_4;
    self->field_8 = src->field_8;
    self->field_C = src->field_C;
    self->field_10 = src->field_10;
    self->field_14 = src->field_14;
    exe::NativeInputModifierVector_Assign(&self->field_18, &src->field_18);
    exe::NativeInputModifierVector_Assign(&self->field_24, &src->field_24);
    self->field_30 = src->field_30;
    return self;
}

// A93E80
void InputDevice_OnSlotResetNoop() {

}

// A93E90
void set_native_input_relative_noop(u32, u32) {

}

// A93EB0
s32 InputDevice_IdentifierZero_Provisional() {
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamedDialogPhysicalPair_Construct), "lanec_sound", "StreamedDialogPhysicalPair_Construct", GAME_MEMBER(StreamedDialogPhysicalPair_Construct)},
    {EXE_ROW(fn::sound::SoundChannel_GetHandle), "lanec_sound", "SoundChannel_GetHandle", GAME_MEMBER(SoundChannel_GetHandle)},
    {EXE_ROW(fn::sound::SoundInstance_DefaultGetHandle), "lanec_sound", "SoundInstance_DefaultGetHandle", GAME_STDCALL(SoundInstance_DefaultGetHandle)},
    {EXE_ROW(fn::sound::SoundInstance_DefaultGetAudibility), "lanec_sound", "SoundInstance_DefaultGetAudibility", GAME_STDCALL(SoundInstance_DefaultGetAudibility)},
    {EXE_ROW(fn::sound::SoundInstance_DefaultSetParameter), "lanec_sound", "SoundInstance_DefaultSetParameter", GAME_STDCALL(SoundInstance_DefaultSetParameter)},
    {EXE_ROW(fn::sound::SoundInstance_NoOpConfigure), "lanec_sound", "SoundInstance_NoOpConfigure", GAME_STDCALL(SoundInstance_NoOpConfigure)},
    {EXE_ROW(fn::sound::SoundResource_GetAccountedSize), "lanec_sound", "SoundResource_GetAccountedSize", GAME_MEMBER(SoundResource_GetAccountedSize)},
    {EXE_ROW(fn::sound::MaterialEffect_ZeroAccountedSize), "lanec_sound", "MaterialEffect_ZeroAccountedSize", GAME_STDCALL(MaterialEffect_ZeroAccountedSize)},
    {EXE_ROW(fn::sound::SoundResource_Retain), "lanec_sound", "SoundResource_Retain", GAME_STDCALL(SoundResource_Retain)},
    {EXE_ROW(fn::sound::SoundResource_Release), "lanec_sound", "SoundResource_Release", GAME_STDCALL(SoundResource_Release)},
    {s32(game::exe::fn::render::BSP_SoundStream_DrawDebug), "lanec_sound", "SoundStream_DrawDebug", enter_A869B0},
    {EXE_ROW(fn::sound::SoundEvent_GetHandle), "lanec_sound", "SoundEvent_GetHandle", GAME_MEMBER(SoundEvent_GetHandle)},
    {EXE_ROW(fn::sound::SoundEvent_IsNonvirtual), "lanec_sound", "SoundEvent_IsNonvirtual", GAME_STDCALL(SoundEvent_IsNonvirtual)},
    {EXE_ROW(fn::sound::SoundEvent_RefreshEndedNoOp), "lanec_sound", "SoundEvent_RefreshEndedNoOp", GAME_STDCALL(SoundEvent_RefreshEndedNoOp)},
    {EXE_ROW(fn::sound::SoundEvent_DidVirtualStateChange), "lanec_sound", "SoundEvent_DidVirtualStateChange", GAME_STDCALL(SoundEvent_DidVirtualStateChange)},
    {EXE_ROW(fn::sound::ShadowTargetExtents_VSlot1NoOp), "lanec_sound", "ShadowTargetExtents_VSlot1NoOp", GAME_STDCALL(ShadowTargetExtents_VSlot1NoOp)},
    {EXE_ROW(fn::sound::ShadowTargetExtents_VSlot2NoOp), "lanec_sound", "ShadowTargetExtents_VSlot2NoOp", GAME_STDCALL(ShadowTargetExtents_VSlot2NoOp)},
    {EXE_ROW(fn::render::BSP_ShadowMath_ProjectPoint), "lanec_sound", "ShadowMath_ProjectPoint", GAME_REGISTERS(ShadowMath_ProjectPoint)},
    {EXE_ROW(fn::sound::DirectionalShadow_FitAndSubmitView_Unreferenced), "lanec_sound", "DirectionalShadow_FitAndSubmitView_Unreferenced", GAME_MEMBER(DirectionalShadow_FitAndSubmitView_Unreferenced)},
    {EXE_ROW(fn::render::SystemShadowTarget_GetColorTexture), "lanec_sound", "SystemShadowTarget_GetColorTexture", GAME_MEMBER(SystemShadowTarget_GetColorTexture)},
    {EXE_ROW(fn::sound::InputBackend_EnumerateNoop), "lanec_sound", "InputBackend_EnumerateNoop", GAME_STDCALL(InputBackend_EnumerateNoop)},
    {EXE_ROW(fn::binding::assign), "lanec_sound", "InputBinding_Assign", GAME_MEMBER(InputBinding_Assign)},
    {EXE_ROW(fn::sound::InputDevice_OnSlotResetNoop), "lanec_sound", "InputDevice_OnSlotResetNoop", GAME_STDCALL(InputDevice_OnSlotResetNoop)},
    {EXE_ROW(fn::sound::set_native_input_relative_noop), "lanec_sound", "set_native_input_relative_noop", GAME_STDCALL(set_native_input_relative_noop)},
    {EXE_ROW(fn::sound::InputDevice_IdentifierZero_Provisional), "lanec_sound", "InputDevice_IdentifierZero_Provisional", GAME_STDCALL(InputDevice_IdentifierZero_Provisional)},
};
extern "C" const x32::Fn k3a_00A8AC90 = GAME_REGISTERS(ShadowMath_ProjectPoint); extern "C" void k3_00A8AC90(x32::Cpu& c) { k3a_00A8AC90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8FD90 = GAME_MEMBER(SystemShadowTarget_GetColorTexture); extern "C" void k3_00A8FD90(x32::Cpu& c) { k3a_00A8FD90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A869B0 = &::game::xsounda77d00::enter_A869B0; extern "C" void k3_00A869B0(x32::Cpu& c) { k3a_00A869B0(c); }   // K3 direct target (batch 6: adapter of this module)
