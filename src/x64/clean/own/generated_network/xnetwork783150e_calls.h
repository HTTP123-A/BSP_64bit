// xnetwork783150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork783150e_types.h"

namespace game::xnetwork783150e {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kText_Cx = 0xD0426C;   // " Cx"
constexpr u32 kText_P1x = 0xD04264;   // "P1x"
constexpr u32 kText_p9x = 0xD04268;   // "p9x"
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline Ref<Object_24>& g_E188A8 = global<Ref<Object_24>>(0xE188A8);
inline u16& g_F871B0 = global<u16>(0xF871B0);
inline float& g_F876A8 = global<float>(0xF876A8);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline Ref<Object_28>& g_1090AB0 = global<Ref<Object_28>>(0x1090AB0);
namespace exe {
inline Object_14* CriticalSection_Create() { return callVia<Object_14*>(k3_00BD1860, 0xBD1860, 0); }
inline Vec3* operator_new(Word a1) { return call<Vec3*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BitCursor_Rewind(Word self, Word a1) { return callVia<s32>(k3_00428B80, 0x428B80, self, {a1}); }
inline s32 BitCursor_CopyAbsoluteMsbSlice(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00428EC0, 0x428EC0, self, {a1, a2, a3}); }
inline s32 BitCursor_WriteSignedWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429030, self, {a1, a2}); }
inline s32 BitCursor_AppendMsbPackedBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429540, 0x429540, self, {a1, a2}); }
inline s32 SessionTargetHistory_Initialize(Word self, Word a1, Word a2) { return call<s32>(0x782F40, self, {a1, a2}); }
inline s32 SessionTransportBuffers_Construct(Word self) { return callVia<s32>(k3_00783080, 0x783080, self); }
inline s32 SessionTargetHistory_AppendSigned(Word self, Word a1) { return call<s32>(0x7831E0, self, {a1}); }
inline s32 SessionTargetHistory_Reset(Word self, Word a1) { return call<s32>(0x783230, self, {a1}); }
inline s32 SessionTransport_SerializeMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783C80, 0x783C80, self, {a1, a2}); }
inline s32 function_786CA0(Word a1, Word a2, Word a3) { return call<s32>(0x786CA0, 0, {a1, a2, a3}); }
}
}
