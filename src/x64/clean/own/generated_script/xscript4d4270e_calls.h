// xscript4d4270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript4d4270e_types.h"

namespace game::xscript4d4270e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_FE_unitlib_nounlock = 0xCEB184;   // "FE.unitlib_nounlock"
constexpr u32 kText_HeavyCruiser = 0xCEB14C;   // "HeavyCruiser"
constexpr u32 kText_LVLAA = 0xCEDF70;   // "LVLAA"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_UnlockDLCMinimum = 0xCEB170;   // "UnlockDLCMinimum"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<Object_9>& g_E188D8 = global<Ref<Object_9>>(0xE188D8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline u8 LuaObject_IsBoolean(Word self) { return call<u8>(0xB66000, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline char* LuaObject_Assign(Word self, Word a1) { return call<char*>(0xB67690, self, {a1}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<char*>(0xB67720, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<char*>(0xB67800, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<char*>(0xB67980, self, {a1}); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<String*>(0xB685C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return call<String*>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline ReferencePointerRange* function_4B8960(Word self) { return call<ReferencePointerRange*>(0x4B8960, self); }
inline s32 TMPL_RefPtrRange_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C32E0, 0x4C32E0, 0, {a1, a2, a3}); }
inline ReferencePointerRange* function_4C94E0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<ReferencePointerRange*>(k3_004C94E0, 0x4C94E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4CC5A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC5A0, 0x4CC5A0, 0, {a1, a2, a3}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, 0x4CC760, self, edx_, {a1, a2}); }
inline ReferencePointerRange* function_4CED80(Word self, Word a1, Word a2, Word a3) { return call<ReferencePointerRange*>(0x4CED80, self, {a1, a2, a3}); }
inline s32 function_4CF5B0() { return callVia<s32>(k3_004CF5B0, 0x4CF5B0, 0); }
inline ReferencePointerRange* function_4D2810(Word self, Word a1, Word a2, Word a3) { return call<ReferencePointerRange*>(0x4D2810, self, {a1, a2, a3}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
}
}
