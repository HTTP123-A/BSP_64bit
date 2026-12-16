// xweapons6ea240_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6ea240_types.h"

namespace game::xweapons6ea240 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FOGALPHA_2f = 0xCFAD70;   // "FOGALPHA:%.2f"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(0xE188A8);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline Object_14* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_14*>(0xB73260, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline GameSettings* GameSettings_GetSingleton(Word self) { return call<GameSettings*>(0x424C40, self); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return call<s32>(0x4C7070, 0, {Word(a)...}); }
inline FogCloudRecord* FogCloudRecord_Assign(Word self, Word a1) { return call<FogCloudRecord*>(0x6F13E0, self, {a1}); }
inline s32 FogCloudModel_Create(Word a1, Word a2) { return callVia<s32>(k3_006F1440, 0x6F1440, 0, {a1, a2}); }
inline s32 function_6F1B90(Word self, Word a1, Word a2) { return call<s32>(0x6F1B90, self, {a1, a2}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 UnitVehicleBase_Destruct(Word self) { return call<s32>(0x81F3A0, self); }
inline float GameSettings_WeaponHitAccuracy(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_008386F0, 0x8386F0, self, {a1, a2, a3}); }
}
}
