// xscene41c7b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene41c7b0_types.h"

namespace game::xscene41c7b0 {
constexpr u32 kImport_xlive_1083 = 0xCE2670;   // import
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(0xF8D394);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline bool PointerArray_RemoveSwapLast(Word self, Word a1) { return call<bool>(0xB4B2E0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(0x42CF10, 0, {a1}); }
inline bool Math_SegmentParameters2D(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<bool>(k3_004F3630, 0x4F3630, self, edx_, {a1, a2, a3, a4}); }
}
}
