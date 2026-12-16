// xsounda88770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda88770e_types.h"

namespace game::xsounda88770e {
constexpr u32 kFunction_SoundFile_FmodClose = 0xA7B750;
constexpr u32 kFunction_SoundFile_FmodOpen = 0xA7D410;
constexpr u32 kFunction_SoundFile_FmodRead = 0xA79930;
constexpr u32 kFunction_SoundFile_FmodSeek = 0xA79970;
constexpr u32 kTable_SoundSystem = 0xD5B44C;   // table of functions
constexpr u32 kText_Out_of_sounjd_memory = 0xD5AB94;   // "Out of sounjd memory:"
inline s32& g_F8BBE8 = global<s32>(0xF8BBE8);
inline Ref<Object_8>& g_1090AB0 = global<Ref<Object_8>>(0x1090AB0);
namespace exe {
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, 0xA7A460, 0, {a1}); }
inline s32 SoundSystem_InitializeLuaConfiguration(Word self) { return call<s32>(0xA7FF80, self); }
inline s32 SoundSystem_Construct_Provisional(Word self) { return callVia<s32>(k3_00A81480, 0xA81480, self); }
inline s32 SoundResourceOwner_Construct_Provisional(Word self) { return callVia<s32>(k3_00A858F0, 0xA858F0, self); }
inline s32 SoundAuxiliaryTree_Construct_Provisional(Word self) { return callVia<s32>(k3_00A88650, 0xA88650, self); }
inline s32 SingletonLifetime_MoveObjectAfter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD0D70, 0xBD0D70, self, {a1, a2}); }
inline s32 function_C2DEF0(Word a1, Word a2) { return call<s32>(0xC2DEF0, 0, {a1, a2}); }
inline s32 function_C2DEF6(Word a1, Word a2) { return call<s32>(0xC2DEF6, 0, {a1, a2}); }
inline s32 function_C2DEFC(Word a1, Word a2) { return call<s32>(0xC2DEFC, 0, {a1, a2}); }
inline s32 function_C2DF02(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xC2DF02, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DF08(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xC2DF08, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_C2DF0E(Word a1, Word a2) { return call<s32>(0xC2DF0E, 0, {a1, a2}); }
inline s32 function_C2DF14(Word a1, Word a2) { return call<s32>(0xC2DF14, 0, {a1, a2}); }
inline s32 function_C2DF1A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xC2DF1A, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_C2DF20(Word a1, Word a2) { return call<s32>(0xC2DF20, 0, {a1, a2}); }
inline s32 function_C2DF80(Word a1) { return call<s32>(0xC2DF80, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
}
}
