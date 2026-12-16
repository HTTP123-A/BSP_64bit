// xrenderb21b40_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb21b40_types.h"

namespace game::xrenderb21b40 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline s32 Viewport_GetSize(Word self) { return call<s32>(0xB1F740, self); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline Ref<Object_2>* Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<Ref<Object_2>*>(0xB33B00, self, {a1}); }
}
}
