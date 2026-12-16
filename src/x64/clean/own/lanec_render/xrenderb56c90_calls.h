// xrenderb56c90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb56c90_types.h"

namespace game::xrenderb56c90 {
constexpr u32 kTable_MshdRenderMode = 0xD621FC;   // table of functions
constexpr u32 kTable_MshdShader = 0xD62200;   // table of functions
constexpr u32 kTable_MshdVersion = 0xD62264;   // table of functions
namespace exe {
inline s32 RendererCapabilities_Destroy(Word self, Word ebx_) { return callWith<s32>(0xB2F690, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MshdLayerPointers_Resize(Word self, Word a1) { return call<s32>(0xB56380, self, {a1}); }
inline s32 MshdRenderModePointers_Resize(Word self, Word a1) { return call<s32>(0xB563D0, self, {a1}); }
inline s32 MshdLodPhasePointers_Resize(Word self, Word a1) { return call<s32>(0xB56470, self, {a1}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
