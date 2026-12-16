// xrenderb33b50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb33b50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb33b50e {
namespace {
// B33B50
void RendererControlWorker_Destroy(RendererControlWorker* self) {
    self->field_0 = kTable_RendererControlWorker;
    self->field_5 = 1;
    callVirtual(self->field_C.get(), 1);
    call(imported(kImport_WaitForSingleObject), 0, {self->field_8, -1});
    call(imported(kImport_CloseHandle), 0, {self->field_8});
    self->field_8 = 0;
    auto* child_C = self->field_C.get();
    if (child_C) {
        callVirtual(child_C, 0, {1});
        self->field_C.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        callVirtual(child_10, 0, {1});
        self->field_10.address = 0;
    }
}

// B33BC0
void RenderWorker_Start(RenderWorker* self, s32 arg1, s32 arg2, s32 arg3) {
    self->field_1C = arg1;
    self->field_18 = arg3;
    self->field_20 = arg2;
    self->field_4 = 1;
    callVirtual(self->field_C.get(), 1);
}

// B33BF0
void RenderWorker_RequestStop(RenderWorker* self) {
    self->field_4 = 0;
    callVirtual(self->field_10.get(), 2);
}

// B33D90
void RendererPrimaryBase_Destroy(RendererPrimaryBase* self) {
    self->field_0 = kTable_RendererPrimaryBase;
    exe::CriticalSection_DestroyOwned(&self->field_4);
}

// B33E10
RendererPrimaryBase* RendererPrimaryBase_ScalarDelete(RendererPrimaryBase* self, u32 flags) {
    self->field_0 = kTable_RendererPrimaryBase;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    if (flags & 1) exe::free(self);
    return self;
}

// B33EB0
s32 texture_tail_slot40(LogicalTextureBase* self) {
    return callVirtual<s32>(self, 16);
}

// B34010
void LogicalTextureBase_UnwindNamed(LogicalTextureBase* self) {
    exe::LogicalTextureBase_DestroyNamed(self);
}

// B347E0
s32 ShaderDescriptor_FindSamplerByName(ShaderDescriptor* self, Object_10* name) {
    for (s32 i = 0; u32(i) < self->field_C8; ++i) {
        auto* object = self->field_C4.get()[i].get();
        const s32 value_0 = object->field_4.field_0;
        const s32 value_02 = name->field_0;
        auto* object2 = &object->field_4;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = value_02 + 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, name->field_4);
            }
            if (stricmp == 0) return i;
        }
    }
    return -1;
}

// B34890
s32 ShaderBinaryCache_FindNextName(ShaderBinaryCache* self, Object_14* object) {
    if (g_108D6F1 == 0) {
        for (u32 i = self->field_0; i < self->field_4; ++i) {
            const s32 value_0 = object->field_0;
            Object_15* object2 = pointer<Object_15>(s32(self->field_0 * 16) + self->field_C);
            const s32 value_02 = object2->field_0;
            if (value_0 == value_02) {
                s32 stricmp{};
                if (value_0 == 0) {
                    stricmp = value_02 != 0 ? -1 : 0;
                }
                else if (value_02 == 0) {
                    stricmp = value_02 + 1;
                }
                else {
                    stricmp = exe::stricmp(object->field_4, object2->field_4);
                }
                if (stricmp == 0) {
                    ++self->field_0;
                    return s32(self->field_0 * 16) + self->field_C - 16;
                }
            }
            ++self->field_0;
        }
    }
    return 0;
}

// ---- functions whose arguments come in registers

x32::Rep rows[] = {
    {EXE_ROW(fn::render::RendererControlWorker_Destroy), "auto_render", "RendererControlWorker_Destroy", GAME_MEMBER(RendererControlWorker_Destroy)},
    {EXE_ROW(fn::render::BSP_RenderWorker_Start), "auto_render", "RenderWorker_Start", GAME_MEMBER(RenderWorker_Start)},
    {EXE_ROW(fn::render::BSP_RenderWorker_RequestStop), "auto_render", "RenderWorker_RequestStop", GAME_MEMBER(RenderWorker_RequestStop)},
    {EXE_ROW(fn::render::BSP_RendererPrimaryBase_Destroy), "auto_render", "RendererPrimaryBase_Destroy", GAME_MEMBER(RendererPrimaryBase_Destroy)},
    {EXE_ROW(fn::render::RendererPrimaryBase_ScalarDelete), "auto_render", "RendererPrimaryBase_ScalarDelete", GAME_MEMBER(RendererPrimaryBase_ScalarDelete)},
    {EXE_ROW(fn::render::texture_tail_slot40), "auto_render", "texture_tail_slot40", GAME_MEMBER(texture_tail_slot40)},
    {EXE_ROW(fn::render::LogicalTextureBase_UnwindNamed), "auto_render", "LogicalTextureBase_UnwindNamed", GAME_MEMBER(LogicalTextureBase_UnwindNamed)},
    {EXE_ROW(fn::render::BSP_ShaderDescriptor_FindSamplerByName), "auto_render", "ShaderDescriptor_FindSamplerByName", GAME_MEMBER(ShaderDescriptor_FindSamplerByName)},
    {EXE_ROW(fn::render::BSP_ShaderBinaryCache_FindNextName), "auto_render", "ShaderBinaryCache_FindNextName", GAME_MEMBER(ShaderBinaryCache_FindNextName)},
};
extern "C" const x32::Fn k3a_00B33BC0 = GAME_MEMBER(RenderWorker_Start); extern "C" void k3_00B33BC0(x32::Cpu& c) { k3a_00B33BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33BF0 = GAME_MEMBER(RenderWorker_RequestStop); extern "C" void k3_00B33BF0(x32::Cpu& c) { k3a_00B33BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B33D90 = GAME_MEMBER(RendererPrimaryBase_Destroy); extern "C" void k3_00B33D90(x32::Cpu& c) { k3a_00B33D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B347E0 = GAME_MEMBER(ShaderDescriptor_FindSamplerByName); extern "C" void k3_00B347E0(x32::Cpu& c) { k3a_00B347E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B34890 = GAME_MEMBER(ShaderBinaryCache_FindNextName); extern "C" void k3_00B34890(x32::Cpu& c) { k3a_00B34890(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
