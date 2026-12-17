// xshared685300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared685300e_types.h"

namespace game::xshared685300e {
constexpr u32 kTable_ObserverLockOwner = game::exe::var::rdata::rdata_CF7E70;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_PC = game::exe::var::text::PC;   // "PC"
constexpr u32 kText_Scripts_datatables_Logos_lua = game::exe::var::text::Scripts_datatables_Logos_lua;   // "Scripts/datatables/Logos.lua"
constexpr u32 kText_Szplessek = game::exe::var::text::Szplessek;   // "Szplessek"
constexpr u32 kText_delay = game::exe::var::text::delay;   // "delay"
constexpr u32 kText_fmv = game::exe::var::text::fmv;   // "fmv"
constexpr u32 kText_i = game::exe::var::rdata::rdata_CF7E74;   // "@_i"
constexpr u32 kText_platform = game::exe::var::text::platform;   // "(platform)"
constexpr u32 kText_region = game::exe::var::text::region;   // "(region)"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_E198DC = global<s32>(game::exe::var::observerDispatchOwnerBase::at);
inline s32& g_E198E0 = global<s32>(game::exe::var::observerLockOwner::at);
inline s32& g_E198E8 = global<s32>(game::exe::var::data::data_E198E8);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_18>& g_F89A54 = global<Ref<Object_18>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_17>& g_F89AA8 = global<Ref<Object_17>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<char*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 Win32_GetUserGeographyRegion() { return callVia<s32>(k3_00439100, game::exe::fn::win32::getUserGeographyRegion, 0); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline char* STL_CheckedFloatVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<char*>(k3_0045A120, game::exe::fn::other::STL_CheckedFloatVector_InsertOne_0045A120, self, {a1, a2, a3, a4}); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CAD40, game::exe::fn::other::BSP_String_ReplaceSubstrings, self, {a1, a2, a3}); }
inline s32 Game_OnInitOnce(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::app::BSP_Game_OnInitOnce, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline char* LogoSequence_AdvanceOrFinish(Word self) { return callVia<char*>(k3_00685070, game::exe::fn::logoSequence::advanceOrFinish, self); }
inline s32 ObserverDispatch_Slot0C(Word self, Word a1, Word a2) { return callVia<s32>(k3_00696120, game::exe::fn::other::BSP_ObserverDispatch_Slot0C, self, {a1, a2}); }
inline s32 GuiElement_ApplyHighlightPulse(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_006DBAC0, game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse, self, edx_, {a1, a2, a3}); }
}
}
