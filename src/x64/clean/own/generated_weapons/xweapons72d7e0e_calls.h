// xweapons72d7e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons72d7e0e_types.h"

namespace game::xweapons72d7e0e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_D = 0xCE4530;   // " (D"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline s32 function_441E50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x441E50, self, {a1, a2, a3, a4, a5}); }
inline s32 DeviceEntity_PlaceInWorldLua(Word self) { return callVia<s32>(k3_004426C0, 0x4426C0, self); }
inline s32 NativeVector14_Resize(Word self, Word a1) { return callVia<s32>(k3_0072B6D0, 0x72B6D0, self, {a1}); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, 0x72D5B0, self, {a1, a2}); }
inline s32 function_72D730(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x72D730, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x72E0A0, self, {a1, a2, a3, a4}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
}
}
