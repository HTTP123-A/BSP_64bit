// xrenderb5b880_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb5b880_calls.h"
#include "../auto/plain_support.h"

namespace game::xrenderb5b880 {
namespace {
// B5B880
s32 ShaderConstant_GetRegisterCount(ShaderConstant* self) {
    return self->field_4;
}

// B5E5E0
void MaterialPassBase_IgnoreEntry(u32) {

}

// B5E810
void VertexShader_SaveBytecodeAndRelease(VertexShader* self) {
    auto* child_8 = self->field_8.get();
    if (child_8) {
        callInterface(child_8, 1, {});
        callInterface(child_8, 2, {});
        s32 local{};
        callInterface(self->field_8.get(), 4, {0, &local});
        const s32 new_ = exe::operator_new(local);
        auto* child_82 = self->field_8.get();
        self->field_C = new_;
        callVirtual(child_82, 4, {child_82, new_, &local});
        auto* child_83 = self->field_8.get();
        if (child_83) {
            callInterface(child_83, 2, {});
            self->field_8.address = 0;
        }
    }
}

// B5FCE0
s32 OcclusionQuery_GetCachedSamples(D3D9Query* self) {
    return self->field_C;
}

// B5FD50
void NativeTaggedB5_NoOp_B5FD50() {

}

// B5FD60
void NativeTaggedB5_NoOp_B5FD60() {

}

// B60020
void HardwareVertexLayoutPool_FreeTableUnwind(HardwareVertexLayoutPool* self) {
    const s32 value_0 = self->field_0;
    if (value_0 != 0) exe::free(value_0);
}

// B61F90
Object_9* VertexDeclarationCache_SetElement(VertexDeclarationCache* self, s32 arg1, Object_7* object) {
    if (self->field_50 == 0) {
        const s32 elementCount = exe::VertexDeclaration_GetElementCount(callVirtual<VertexDeclaration*>(self, 9));
        self->field_50 = exe::operator_new((highProductUnsigned(u32(elementCount), 32u) != 0u ? -1 : 0) | elementCount * 32);
    }
    Object_9* object2 = pointer<Object_9>(arg1 * 32 + self->field_50);
    object2->field_0 = object->field_0;
    object2->field_4 = object->field_4;
    object2->field_8 = object->field_8;
    object2->field_C = object->field_C;
    object2->field_10 = object->field_10;
    object2->field_14 = object->field_14;
    object2->field_18 = object->field_18;
    object2->field_1C = object->field_1C;
    return object2;
}

// B669C0
s32 LuaStateOwner_Panic(LuaStateOwner* self) {
    exe::function_A67810(self, exe::function_A673D0(self), 0);
    return 0;
}

// B6C3E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_B6C3E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8);
    ecx = arg2;
    word4 = esi;
    esi = arg1;
    edx = ecx;
    edx -= esi;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = arg3;
    eax = eax + eax * 2;
    eax += eax;
    eax += eax;
    word8 = edi;
    edi = eax;
    eax = edx;
    eax -= edi;
    if (esi == ecx) goto atB6C430;
    edx -= ecx;
atB6C415:
    edi = memory<u32>(ecx - 0xC);
    ecx -= 0xCu;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(edx + ecx) = edi;
    edi = memory<u32>(ecx + 4);
    memory<u32>(edx + ecx + 4) = edi;
    edi = memory<u32>(ecx + 8);
    memory<u32>(edx + ecx + 8) = edi;
    if (!zero) goto atB6C415;
atB6C430:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// B75E70
s32 Optimized3dNodeAnimator_GetRuntimeTypeId() {
    return g_10900FC;
}

// B76B50
void PostprocessPairs_Resize(PostprocessPairs* self, s32 arg1) {
    if (arg1 > self->field_8) exe::PostprocessPairs_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        Object_12* object = pointer<Object_12>(self->field_0 + i * 8);
        if (object) {
            object->field_0 = 0;
            object->field_4 = 0;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::ShaderConstant_GetRegisterCount), "lanec_render", "ShaderConstant_GetRegisterCount", GAME_MEMBER(ShaderConstant_GetRegisterCount)},
    {EXE_ROW(fn::render::MaterialPassBase_IgnoreEntry), "lanec_render", "MaterialPassBase_IgnoreEntry", GAME_STDCALL(MaterialPassBase_IgnoreEntry)},
    {EXE_ROW(fn::render::BSP_VertexShader_SaveBytecodeAndRelease), "lanec_render", "VertexShader_SaveBytecodeAndRelease", GAME_MEMBER(VertexShader_SaveBytecodeAndRelease)},
    {EXE_ROW(fn::render::OcclusionQuery_GetCachedSamples), "lanec_render", "OcclusionQuery_GetCachedSamples", GAME_MEMBER(OcclusionQuery_GetCachedSamples)},
    {EXE_ROW(fn::render::NativeTaggedB5_NoOp_B5FD50), "lanec_render", "NativeTaggedB5_NoOp_B5FD50", GAME_STDCALL(NativeTaggedB5_NoOp_B5FD50)},
    {EXE_ROW(fn::render::NativeTaggedB5_NoOp_B5FD60), "lanec_render", "NativeTaggedB5_NoOp_B5FD60", GAME_STDCALL(NativeTaggedB5_NoOp_B5FD60)},
    {EXE_ROW(fn::render::HardwareVertexLayoutPool_FreeTableUnwind), "lanec_render", "HardwareVertexLayoutPool_FreeTableUnwind", GAME_MEMBER(HardwareVertexLayoutPool_FreeTableUnwind)},
    {EXE_ROW(fn::render::VertexDeclarationCache_SetElement), "lanec_render", "VertexDeclarationCache_SetElement", GAME_MEMBER(VertexDeclarationCache_SetElement)},
    {EXE_ROW(fn::render::LuaStateOwner_Panic), "lanec_render", "LuaStateOwner_Panic", GAME_MEMBER(LuaStateOwner_Panic)},
    {s32(game::exe::fn::shared::fn_B6C3E0), "lanec_render", "sub_B6C3E0", enter_B6C3E0},
    {EXE_ROW(fn::render::Optimized3dNodeAnimator_GetRuntimeTypeId), "lanec_render", "Optimized3dNodeAnimator_GetRuntimeTypeId", GAME_STDCALL(Optimized3dNodeAnimator_GetRuntimeTypeId)},
    {EXE_ROW(fn::render::PostprocessPairs_Resize), "lanec_render", "PostprocessPairs_Resize", GAME_MEMBER(PostprocessPairs_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
