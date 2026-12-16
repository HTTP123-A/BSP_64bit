// xshared685300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared685300e_types.h"

namespace game::xshared685300e {
constexpr u32 kTable_ObserverLockOwner = 0xCF7E70;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_PC = 0xCF770C;   // "PC"
constexpr u32 kText_Scripts_datatables_Logos_lua = 0xCF772C;   // "Scripts/datatables/Logos.lua"
constexpr u32 kText_Szplessek = 0xCF7720;   // "Szplessek"
constexpr u32 kText_delay = 0xCF76F8;   // "delay"
constexpr u32 kText_fmv = 0xCF771C;   // "fmv"
constexpr u32 kText_i = 0xCF7E74;   // "@_i"
constexpr u32 kText_platform = 0xCF7700;   // "(platform)"
constexpr u32 kText_region = 0xCF7710;   // "(region)"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_E198DC = global<s32>(0xE198DC);
inline s32& g_E198E0 = global<s32>(0xE198E0);
inline s32& g_E198E8 = global<s32>(0xE198E8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_18>& g_F89A54 = global<Ref<Object_18>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_17>& g_F89AA8 = global<Ref<Object_17>>(0xF89AA8);
namespace exe {
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<char*>(0xB67720, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<char*>(0xB67800, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<char*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 Win32_GetUserGeographyRegion() { return call<s32>(0x439100, 0); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline char* STL_CheckedFloatVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<char*>(0x45A120, self, {a1, a2, a3, a4}); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4CAD40, self, {a1, a2, a3}); }
inline s32 Game_OnInitOnce(Word self, Word ebx_, Word a1) { return callWith<s32>(0x4DD5B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline char* LogoSequence_AdvanceOrFinish(Word self) { return call<char*>(0x685070, self); }
inline s32 ObserverDispatch_Slot0C(Word self, Word a1, Word a2) { return callVia<s32>(k3_00696120, 0x696120, self, {a1, a2}); }
inline s32 GuiElement_ApplyHighlightPulse(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x6DBAC0, self, edx_, {a1, a2, a3}); }
}
}
