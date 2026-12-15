// xrenderb33b50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb33b50e_calls.h"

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
    {0xB33B50, "auto_render", "RendererControlWorker_Destroy", GAME_MEMBER(RendererControlWorker_Destroy)},
    {0xB33BC0, "auto_render", "RenderWorker_Start", GAME_MEMBER(RenderWorker_Start)},
    {0xB33BF0, "auto_render", "RenderWorker_RequestStop", GAME_MEMBER(RenderWorker_RequestStop)},
    {0xB33D90, "auto_render", "RendererPrimaryBase_Destroy", GAME_MEMBER(RendererPrimaryBase_Destroy)},
    {0xB33E10, "auto_render", "RendererPrimaryBase_ScalarDelete", GAME_MEMBER(RendererPrimaryBase_ScalarDelete)},
    {0xB33EB0, "auto_render", "texture_tail_slot40", GAME_MEMBER(texture_tail_slot40)},
    {0xB34010, "auto_render", "LogicalTextureBase_UnwindNamed", GAME_MEMBER(LogicalTextureBase_UnwindNamed)},
    {0xB347E0, "auto_render", "ShaderDescriptor_FindSamplerByName", GAME_MEMBER(ShaderDescriptor_FindSamplerByName)},
    {0xB34890, "auto_render", "ShaderBinaryCache_FindNextName", GAME_MEMBER(ShaderBinaryCache_FindNextName)},
};
const bool installed = install(rows);
}  // namespace
}
