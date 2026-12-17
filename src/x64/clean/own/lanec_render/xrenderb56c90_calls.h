// xrenderb56c90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb56c90_types.h"

namespace game::xrenderb56c90 {
constexpr u32 kTable_MshdRenderMode = game::exe::var::rdata::rdata_D621FC;   // table of functions
constexpr u32 kTable_MshdShader = game::exe::var::rdata::rdata_D62200;   // table of functions
constexpr u32 kTable_MshdVersion = game::exe::var::rdata::rdata_D62264;   // table of functions
namespace exe {
inline s32 RendererCapabilities_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_RendererCapabilities_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MshdLayerPointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00B56380, game::exe::fn::other::BSP_MshdLayerPointers_Resize, self, {a1}); }
inline s32 MshdRenderModePointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00B563D0, game::exe::fn::render::BSP_MshdRenderModePointers_Resize, self, {a1}); }
inline s32 MshdLodPhasePointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00B56470, game::exe::fn::models::BSP_MshdLodPhasePointers_Resize, self, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
