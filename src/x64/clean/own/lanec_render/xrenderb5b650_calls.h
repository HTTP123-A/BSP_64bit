// xrenderb5b650_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb5b650_types.h"

namespace game::xrenderb5b650 {
constexpr u32 kTable_MshdLayer = game::exe::var::rdata::rdata_D621F8;   // table of functions
namespace exe {
inline s32 PointerArrayMinSix_Resize(Word self, Word a1) { return callVia<s32>(k3_00B34760, game::exe::fn::other::BSP_PointerArrayMinSix_Resize, self, {a1}); }
inline s32 ShaderStateList_DestroyAndReturn(Word self) { return callVia<s32>(k3_00B56DE0, game::exe::fn::render::BSP_ShaderStateList_DestroyAndReturn, self); }
inline s32 ShaderConstantRows_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::render::BSP_ShaderConstantRows_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
