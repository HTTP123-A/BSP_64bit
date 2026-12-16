// xrenderb5b650_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb5b650_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb5b650 {
namespace {
// B5B650
void MshdLayer_Destruct(MshdLayer* self, s32 extra) {
    self->field_0 = kTable_MshdLayer;
    exe::ShaderStateList_DestroyAndReturn(&self->hasRenderStates);
    for (u32 i = 0u; i < self->field_28; ++i) {
        auto* child_0 = self->samplerCount.field_0.get();
        auto* child_02 = child_0[i].get();
        auto* p = as<s32>(child_0 + i);
        if (child_02) {
            callVirtual(child_02, 0, {1});
            *p = 0;
        }
    }
    auto* vsConstants = self->vsConstants.get();
    if (vsConstants) {
        exe::ShaderConstantRows_Resize(vsConstants, extra, 0);
        exe::free(vsConstants->field_0);
        exe::free_BF65AC(vsConstants);
        self->vsConstants.address = 0;
    }
    auto* psConstants = self->psConstants.get();
    if (psConstants) {
        exe::ShaderConstantRows_Resize(psConstants, extra, 0);
        exe::free(psConstants->field_0);
        exe::free_BF65AC(psConstants);
        self->psConstants.address = 0;
    }
    self->vertexFormat.destroy();
    self->psBody.destroy();
    self->psTarget.destroy();
    self->vsBody.destroy();
    self->vsTarget.destroy();
    auto* pointerArrayMinSix = &self->samplerCount;
    exe::PointerArrayMinSix_Resize(pointerArrayMinSix, 0);
    exe::free(pointerArrayMinSix->field_0);
    self->name.destroy();
}

// B5B840
s32 ShaderConstant_GetSecondDimension(ShaderConstant* self) {
    return self->field_8;
}

// ---- functions whose arguments come in registers
void enter_B5B650(Cpu& c) { enterPrivate(c, 0, [&] { return MshdLayer_Destruct(incoming<MshdLayer*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_MshdLayer_Destruct), "lanec_render", "MshdLayer_Destruct", enter_B5B650},
    {EXE_ROW(fn::render::BSP_ShaderConstant_GetSecondDimension), "lanec_render", "ShaderConstant_GetSecondDimension", GAME_MEMBER(ShaderConstant_GetSecondDimension)},
};
extern "C" const x32::Fn k3a_00B5B840 = GAME_MEMBER(ShaderConstant_GetSecondDimension); extern "C" void k3_00B5B840(x32::Cpu& c) { k3a_00B5B840(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
