// xcamera_and_input872330e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input872330e_types.h"

namespace game::xcamera_and_input872330e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_GamepadForce = game::exe::var::rdata::rdata_D0DB64;   // table of functions
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_inputID = game::exe::var::text::inputID;   // "inputID"
inline Ref<Object_13>& g_E198E8 = global<Ref<Object_13>>(game::exe::var::data::data_E198E8);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline Object_2* named_pair_assign(Word self, Word a1) { return callVia<Object_2*>(k3_0088B410, game::exe::fn::other::named_pair_assign_0088b410, self, {a1}); }
inline s32 named_pair_copy(Word self, Word a1) { return callVia<s32>(k3_0088B5A0, game::exe::fn::other::named_pair_copy_0088b5a0, self, {a1}); }
inline HackInputPress* HackInputPress_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<HackInputPress*>(k3_008C89D0, game::exe::fn::camera::BSP_HackInputPress_Construct, self, {a1, a2, a3}); }
inline Object_9* function_8CCCF0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_9*>(k3_008CCCF0, game::exe::fn::other::fn_8CCCF0, self, {a1, a2, a3, a4}); }
inline Object_2* function_8CFC10(Word self, Word a1) { return callVia<Object_2*>(k3_008CFC10, game::exe::fn::camera_and_input::fn_8CFC10, self, {a1}); }
inline s32 ArchiveWriter_SaveIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E460, game::exe::fn::files::BSP_ArchiveWriter_SaveIntSet, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009722D0, game::exe::fn::saved::loadNumbers, self, edx_, {a1, a2}); }
}
}
