// xshared952950_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared952950_types.h"

namespace game::xshared952950 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline s32& g_CE221C = global<s32>(0xCE221C);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_31* GameSettings_GetSingleton(Word self) { return call<Object_31*>(0x424C40, self); }
inline s32 function_440D90(Word self, Word a1) { return call<s32>(0x440D90, self, {a1}); }
inline s32 function_441E50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x441E50, self, {a1, a2, a3, a4, a5}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline s32 EffectReference_AdoptWithoutRetain(Word self, Word a1) { return call<s32>(0x484620, self, {a1}); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline float Weapon_HitProbabilityForRange(Word self, Word a1, Word a2) { return callFloat(0x6EB060, self, {a1, a2}); }
inline s32 Gun_CountReadyBarrels(Word self, Word a1) { return callVia<s32>(k3_00727D70, 0x727D70, self, {a1}); }
inline bool Gun_IsOperational(Word self) { return call<bool>(0x729F10, self); }
inline s32 PlaneUnitInstance_Destruct(Word self) { return callVia<s32>(k3_007D03A0, 0x7D03A0, self); }
inline bool Gun_CanBearAtRange(Word self, Word a1, Word a2, Word a3) { return call<bool>(0x85B7D0, self, {a1, a2, a3}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<s32>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 GunCategoryList_Clear(Word self) { return call<s32>(0x955EB0, self); }
inline Object_17* ammo_record_assign(Word self, Word a1) { return call<Object_17*>(0x95CF80, self, {a1}); }
}
}
