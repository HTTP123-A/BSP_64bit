// xrenderb21b40_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb21b40_types.h"

namespace game::xrenderb21b40 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline s32 Viewport_GetSize(Word self) { return callVia<s32>(k3_00B1F740, game::exe::fn::render::BSP_Viewport_GetSize, self); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline Ref<Object_2>* Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<Ref<Object_2>*>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
}
}
