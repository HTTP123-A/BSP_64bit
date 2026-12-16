// xrenderb56c90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb56c90_calls.h"

namespace game::xrenderb56c90 {
namespace {
// B56C90
void MshdRenderMode_Destruct(MshdRenderMode* self) {
    self->field_0 = kTable_MshdRenderMode;
    for (u32 i = 0u; i < self->field_14; ++i) {
        auto* child_0 = self->layers.field_0.get();
        auto* child_02 = child_0[i].get();
        auto* p = as<s32>(child_0 + i);
        if (child_02) {
            callVirtual(child_02, 0, {1});
            *p = 0;
        }
    }
    auto* mshdLayerPointers = &self->layers;
    exe::MshdLayerPointers_Resize(mshdLayerPointers, 0);
    exe::free(mshdLayerPointers->field_0);
    self->name.destroy();
}

// B572C0
void MshdShader_Destruct(MshdShader* self) {
    self->field_0 = kTable_MshdShader;
    for (u32 i = 0u; i < self->field_14; ++i) {
        auto* child_0 = self->lodPhases.field_0.get();
        auto* child_02 = child_0[i].get();
        auto* p = as<s32>(child_0 + i);
        if (child_02) {
            callVirtual(child_02, 0, {1});
            *p = 0;
        }
    }
    auto* mshdLodPhasePointers = &self->lodPhases;
    exe::MshdLodPhasePointers_Resize(mshdLodPhasePointers, 0);
    exe::free(mshdLodPhasePointers->field_0);
    self->name.destroy();
    exe::RefCounted_DestroyBase(self);
}

// B584C0
void MshdVersion_Destruct(MshdVersion* self) {
    self->field_0 = kTable_MshdVersion;
    u32 value{};
    if (self->field_6C == 0u) {
        value = 0u;
    }
    else {
        value = 0u;
        do {
            auto* child_0 = self->renderModes.field_0.get();
            auto* child_02 = child_0[s32(value)].get();
            auto* p = as<s32>(child_0 + s32(value));
            if (child_02) {
                callVirtual(child_02, 0, {1});
                *p = 0;
            }
            ++value;
        } while (value < self->field_6C);
    }
    auto* mshdRenderModePointers = &self->renderModes;
    exe::MshdRenderModePointers_Resize(mshdRenderModePointers, 0);
    exe::free(mshdRenderModePointers->field_0);
    exe::RendererCapabilities_Destroy(&self->caps, value);
    self->name.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::MshdRenderMode_Destruct), "lanec_render", "MshdRenderMode_Destruct", GAME_MEMBER(MshdRenderMode_Destruct)},
    {EXE_ROW(fn::render::MshdShader_Destruct), "lanec_render", "MshdShader_Destruct", GAME_MEMBER(MshdShader_Destruct)},
    {EXE_ROW(fn::render::MshdVersion_Destruct), "lanec_render", "MshdVersion_Destruct", GAME_MEMBER(MshdVersion_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
