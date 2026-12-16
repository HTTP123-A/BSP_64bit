// xcamera_and_input872330e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input872330e_types.h"

namespace game::xcamera_and_input872330e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_GamepadForce = 0xD0DB64;   // table of functions
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_inputID = 0xD1B0E0;   // "inputID"
inline Ref<Object_13>& g_E198E8 = global<Ref<Object_13>>(0xE198E8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline Object_2* named_pair_assign(Word self, Word a1) { return callVia<Object_2*>(k3_0088B410, 0x88B410, self, {a1}); }
inline s32 named_pair_copy(Word self, Word a1) { return callVia<s32>(k3_0088B5A0, 0x88B5A0, self, {a1}); }
inline HackInputPress* HackInputPress_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<HackInputPress*>(k3_008C89D0, 0x8C89D0, self, {a1, a2, a3}); }
inline Object_9* function_8CCCF0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_9*>(0x8CCCF0, self, {a1, a2, a3, a4}); }
inline Object_2* function_8CFC10(Word self, Word a1) { return callVia<Object_2*>(k3_008CFC10, 0x8CFC10, self, {a1}); }
inline s32 ArchiveWriter_SaveIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E460, 0x96E460, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9722D0, self, edx_, {a1, a2}); }
}
}
