// xsounda88770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda88770e_types.h"

namespace game::xsounda88770e {
constexpr u32 kFunction_SoundFile_FmodClose = game::exe::fn::files::BSP_SoundFile_FmodClose;
constexpr u32 kFunction_SoundFile_FmodOpen = game::exe::fn::files::BSP_SoundFile_FmodOpen;
constexpr u32 kFunction_SoundFile_FmodRead = game::exe::fn::files::BSP_SoundFile_FmodRead;
constexpr u32 kFunction_SoundFile_FmodSeek = game::exe::fn::files::BSP_SoundFile_FmodSeek;
constexpr u32 kTable_SoundSystem = game::exe::var::rdata::rdata_D5B44C;   // table of functions
constexpr u32 kText_Out_of_sounjd_memory = game::exe::var::text::Out_of_sounjd_memory;   // "Out of sounjd memory:"
inline s32& g_F8BBE8 = global<s32>(game::exe::var::data::soundSamples);
inline Ref<Object_8>& g_1090AB0 = global<Ref<Object_8>>(game::exe::var::timer);
namespace exe {
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 SoundSystem_InitializeLuaConfiguration(Word self) { return callVia<s32>(k3_00A7FF80, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration, self); }
inline s32 SoundSystem_Construct_Provisional(Word self) { return callVia<s32>(k3_00A81480, game::exe::fn::sound::BSP_SoundSystem_Construct_Provisional, self); }
inline s32 SoundResourceOwner_Construct_Provisional(Word self) { return callVia<s32>(k3_00A858F0, game::exe::fn::files::BSP_SoundResourceOwner_Construct_Provisional, self); }
inline s32 SoundAuxiliaryTree_Construct_Provisional(Word self) { return callVia<s32>(k3_00A88650, game::exe::fn::sound::BSP_SoundAuxiliaryTree_Construct_Provisional, self); }
inline s32 SingletonLifetime_MoveObjectAfter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD0D70, game::exe::fn::app::BSP_SingletonLifetime_MoveObjectAfter, self, {a1, a2}); }
inline s32 function_C2DEF0(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DEF0, 0, {a1, a2}); }
inline s32 function_C2DEF6(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DEF6, 0, {a1, a2}); }
inline s32 function_C2DEFC(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DEFC, 0, {a1, a2}); }
inline s32 function_C2DF02(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_C2DF02, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DF08(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(game::exe::fn::other::fn_C2DF08, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_C2DF0E(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DF0E, 0, {a1, a2}); }
inline s32 function_C2DF14(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DF14, 0, {a1, a2}); }
inline s32 function_C2DF1A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(game::exe::fn::other::fn_C2DF1A, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_C2DF20(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DF20, 0, {a1, a2}); }
inline s32 function_C2DF80(Word a1) { return call<s32>(game::exe::fn::other::fn_C2DF80, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
}
}
