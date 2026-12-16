// xnetwork784f90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork784f90e_types.h"

namespace game::xnetwork784f90e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_MNetwork = 0xD04274;   // table of functions
constexpr u32 kTable_MNetworkClient = 0xD042A0;   // table of functions
constexpr u32 kTable_Session = 0xD0385C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
namespace exe {
inline float NetworkConsoleSend_SecondsSinceChannelTimeByIpv4(Word self, Word a1) { return callFloat(0xA3BF50, self, {a1}); }
inline Object_5* CriticalSection_Create() { return callVia<Object_5*>(k3_00BD1860, 0xBD1860, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 BitCursor_ReadUnsignedWord(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428CB0, 0x428CB0, self, {a1, a2}); }
inline s32 Game_ShowHighLatencyWarning(Word self) { return callVia<s32>(k3_004CA120, 0x4CA120, self); }
inline Object_22* SessionMessage_CreateFromBitStream(Word self) { return call<Object_22*>(0x768530, self); }
inline Object_17* function_76EA10(Word a1, Word a2, Word a3) { return call<Object_17*>(0x76EA10, 0, {a1, a2, a3}); }
inline s32 function_773600(Word self, Word a1) { return call<s32>(0x773600, self, {a1}); }
inline s32 SessionTarget_UpdateTickHistory(Word self, Word a1) { return callVia<s32>(k3_007833E0, 0x7833E0, self, {a1}); }
inline Object_4* function_784040() { return call<Object_4*>(0x784040, 0); }
inline Object_4* function_7840B0() { return call<Object_4*>(0x7840B0, 0); }
inline Object_17* function_7841A0(Word a1, Word a2, Word a3) { return call<Object_17*>(0x7841A0, 0, {a1, a2, a3}); }
inline MNetwork* MNetwork_Construct(Word self, Word a1) { return call<MNetwork*>(0x784F90, self, {a1}); }
inline s32 MNetworkClient_ClearHostLists(Word self) { return callVia<s32>(k3_00785170, 0x785170, self); }
inline s32 function_785350(Word self, Word a1) { return call<s32>(0x785350, self, {a1}); }
inline s32 function_785700(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x785700, self, {a1, a2, a3, a4}); }
inline s32 PointerVector_PushBack(Word self, Word a1) { return call<s32>(0x785C50, self, {a1}); }
inline s32 function_786C90(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x786C90, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
}
}
