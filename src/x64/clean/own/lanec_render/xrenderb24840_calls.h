// xrenderb24840_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb24840_types.h"

namespace game::xrenderb24840 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline BSP* AssignNativeRendererVertexOwner(Word self, Word edx_) { return callRegistersVia<BSP*>(k3_00B23710, game::exe::fn::render::BSP_AssignNativeRendererVertexOwner, self, edx_); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline BSP* Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<BSP*>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
}
}
