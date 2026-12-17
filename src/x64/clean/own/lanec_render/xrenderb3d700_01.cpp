// xrenderb3d700_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb3d700_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderb3d700 {
namespace {
// B3D700
s32 CubeTexture_UnlockFace_Unreferenced(CubeTexture* self, s32 arg1, s32 arg2) {
    return callInterface<s32>(self->device.get(), 20, {arg1, arg2});
}

// B3DC80
void NativeTaggedB3_noop() {

}

// B3DC90
void NativeTaggedB3_noop_pop04(u32) {

}

// B3F4C0
void NativeBufferDiagnosticRecord_Destroy(s32 value) {
    as<String>(pointer<void>(value + 4))->destroy();
}

// B3F5D0
TextureReloadDiagnostic* TextureReloadDiagnostic_Construct(TextureReloadDiagnostic* self, s32* to, String* string) {
    auto* string2 = &self->field_4;
    self->field_0 = *to;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// B42000
MaterialRenderStates* MaterialRenderStates_Assign_Unreferenced(MaterialRenderStates* self, Object_6* object) {
    self->field_4 = object->field_4;
    exe::MaterialRenderRows_Copy(&self->field_8, &object->field_8);
    return self;
}

// B44BF0
void NativeTaggedB4_NoOpPop04(u32) {

}

// B489D0
s32 function_B489D0() {
    return 0;
}

// B48CC0
s32 D3D9LogicalVertexStream_GetFlags(D3D9LogicalVertexStream* self) {
    return self->field_60;
}

// B48CF0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_B48CF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx + 0x58);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x1C);
    { leaveTo(c, entry, edx); return; }
}

// B48D00
s32 LogicalVertex_GetPhysical(LogicalVertex* self) {
    return self->field_58;
}

// B48D30
void function_B48D30(u32, u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::CubeTexture_UnlockFace_Unreferenced), "lanec_render", "CubeTexture_UnlockFace_Unreferenced", GAME_MEMBER(CubeTexture_UnlockFace_Unreferenced)},
    {EXE_ROW(fn::render::NativeTaggedB3_noop), "lanec_render", "NativeTaggedB3_noop", GAME_STDCALL(NativeTaggedB3_noop)},
    {EXE_ROW(fn::render::NativeTaggedB3_noop_pop04), "lanec_render", "NativeTaggedB3_noop_pop04", GAME_STDCALL(NativeTaggedB3_noop_pop04)},
    {EXE_ROW(fn::render::NativeBufferDiagnosticRecord_Destroy), "lanec_render", "NativeBufferDiagnosticRecord_Destroy", GAME_MEMBER(NativeBufferDiagnosticRecord_Destroy)},
    {EXE_ROW(fn::render::BSP_TextureReloadDiagnostic_Construct), "lanec_render", "TextureReloadDiagnostic_Construct", GAME_MEMBER(TextureReloadDiagnostic_Construct)},
    {EXE_ROW(fn::render::MaterialRenderStates_Assign_Unreferenced), "lanec_render", "MaterialRenderStates_Assign_Unreferenced", GAME_MEMBER(MaterialRenderStates_Assign_Unreferenced)},
    {EXE_ROW(fn::render::NativeTaggedB4_NoOpPop04), "lanec_render", "NativeTaggedB4_NoOpPop04", GAME_STDCALL(NativeTaggedB4_NoOpPop04)},
    {EXE_ROW(fn::render::function_B489D0), "lanec_render", "function_B489D0", GAME_STDCALL(function_B489D0)},
    {EXE_ROW(fn::render::D3D9LogicalVertexStream_GetFlags), "lanec_render", "D3D9LogicalVertexStream_GetFlags", GAME_MEMBER(D3D9LogicalVertexStream_GetFlags)},
    {s32(game::exe::fn::render::BSP_D3D9LogicalVertexStream_GetBuffer), "lanec_render", "D3D9LogicalVertexStream_GetBuffer", enter_B48CF0},
    {EXE_ROW(fn::render::BSP_LogicalVertex_GetPhysical), "lanec_render", "LogicalVertex_GetPhysical", GAME_MEMBER(LogicalVertex_GetPhysical)},
    {EXE_ROW(fn::render::function_B48D30), "lanec_render", "function_B48D30", GAME_STDCALL(function_B48D30)},
};
extern "C" const x32::Fn k3a_00B3F5D0 = GAME_MEMBER(TextureReloadDiagnostic_Construct); extern "C" void k3_00B3F5D0(x32::Cpu& c) { k3a_00B3F5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B48D00 = GAME_MEMBER(LogicalVertex_GetPhysical); extern "C" void k3_00B48D00(x32::Cpu& c) { k3a_00B48D00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
