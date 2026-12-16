// xeffects495d40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects495d40e_types.h"

namespace game::xeffects495d40e {
constexpr u32 kTable_PlaneDebrisSpawner = 0xCE6830;   // table of functions
constexpr u32 kTable_PlaneDebrisSpawner_ = 0xCE65E8;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_DeviceExplosionChanceDistMul = 0xCE6FA4;   // "DeviceExplosionChanceDistMul"
constexpr u32 kText_DeviceExplosionChanceDistRange = 0xCE6FC4;   // "DeviceExplosionChanceDistRange"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E186E8 = global<s32>(0xE186E8);
inline float& g_E186F4 = global<float>(0xE186F4);
inline float& g_E186F8 = global<float>(0xE186F8);
inline s32& g_E1874C = global<s32>(0xE1874C);
inline s32& g_E18750 = global<s32>(0xE18750);
inline s32& g_E18754 = global<s32>(0xE18754);
inline s32& g_E18758 = global<s32>(0xE18758);
inline Ref<Ref<Object_15>>& g_E18760 = global<Ref<Ref<Object_15>>>(0xE18760);
inline s32& g_E18764 = global<s32>(0xE18764);
inline float& g_E187C8 = global<float>(0xE187C8);
inline float& g_E187CC = global<float>(0xE187CC);
inline float& g_E187D0 = global<float>(0xE187D0);
inline float& g_E187D4 = global<float>(0xE187D4);
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return call<bool>(0x47B880, self); }
inline s32 Record54_CopyAssign(Word self, Word a1) { return call<s32>(0x47F930, self, {a1}); }
inline s32 function_48E100(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0048E100, 0x48E100, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x492210, self, {a1, a2}); }
inline s32 STL_Vector_InsertN_Record54(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x493770, self, {a1, a2, a3, a4}); }
inline s32 ListChildNode_Construct(Word self, Word a1) { return callVia<s32>(k3_00496920, 0x496920, self, {a1}); }
inline PlaneDebrisSpawner* PlaneDebrisSpawner_Construct(Word self, Word a1, Word a2) { return callVia<PlaneDebrisSpawner*>(k3_00498E60, 0x498E60, self, {a1, a2}); }
inline s32 ShipExplosion_ReadPartsTable(Word self, Word edx_) { return callRegisters<s32>(0x4AED50, self, edx_); }
inline s32 Wreck_Destruct(Word self) { return callVia<s32>(k3_004B2590, 0x4B2590, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
