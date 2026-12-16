// xscript4af930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript4af930e_types.h"

namespace game::xscript4af930e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_Chance = 0xCE7308;   // "Chance"
constexpr u32 kText_EmitterEfx = 0xCE72FC;   // "EmitterEfx"
constexpr u32 kText_Fire = 0xCE7310;   // "Fire"
constexpr u32 kText_LoopLengths = 0xCE7144;   // "LoopLengths"
constexpr u32 kText_Remain = 0xCE72DC;   // "Remain"
constexpr u32 kText_Smoke = 0xCE72E4;   // "Smoke"
constexpr u32 kText_SoldierClass_nil = 0xCE712C;   // "SoldierClass=nil\n"
constexpr u32 kText_TimeMax = 0xCE72EC;   // "TimeMax"
constexpr u32 kText_TimeMin = 0xCE72F4;   // "TimeMin"
constexpr u32 kText_WreckClass_nil = 0xCE7174;   // "WreckClass=nil\n"
constexpr u32 kText_nil = 0xCE78F4;   // " = nil"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline bool LuaObject_IsFunction(Word self) { return call<bool>(0xB66200, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_ExecuteString(Word self, Word ebx_, Word a1) { return callWith<s32>(0xB66C60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, 0x444BE0, self, {a1}); }
inline s32 NamedClassBase_ReadLua(Word self, Word a1) { return callVia<s32>(k3_0048F670, 0x48F670, self, {a1}); }
inline Object_15* TMPL_RefPtrRange_CopyBackward(Word a1, Word a2, Word a3) { return callVia<Object_15*>(k3_004C35C0, 0x4C35C0, 0, {a1, a2, a3}); }
inline Object_19* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_004C7F10, 0x4C7F10, self, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 NativeStringSet_EraseSubtree(Word self, Word a1) { return call<s32>(0x4CEC60, self, {a1}); }
inline s32 STL_NativeStringSetCI_Insert(Word self, Word a1, Word a2) { return call<s32>(0x4D0640, self, {a1, a2}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline Ref<Object_12>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_12>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
}
}
