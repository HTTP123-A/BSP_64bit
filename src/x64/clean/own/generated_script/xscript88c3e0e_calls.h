// xscript88c3e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88c3e0e_types.h"

namespace game::xscript88c3e0e {
constexpr u32 kText_luaMW_AddWatch_failed = 0xD1144C;   // "luaMW_AddWatch failed:"
constexpr u32 kText_luaMW_Assert_failed = 0xD11334;   // "luaMW_Assert failed:"
constexpr u32 kText_luaMW_LogToConsole_failed = 0xD1148C;   // "luaMW_LogToConsole failed:"
constexpr u32 kText_luaMW_RemoveWatch_failed = 0xD114A8;   // "luaMW_RemoveWatch failed:"
constexpr u32 kText_luaMW_SETLOG_failed = 0xD1134C;   // "luaMW_SETLOG failed:"
constexpr u32 kText_luaMW_SupportManagerEnable_failed = 0xD113D4;   // "luaMW_SupportManagerEnable failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(0xE198C4);
inline s32& g_F87930 = global<s32>(0xF87930);
inline u8& g_F87934 = global<u8>(0xF87934);
inline s32& g_F87938 = global<s32>(0xF87938);
inline u8& g_F8793C = global<u8>(0xF8793C);
inline s32& g_F87958 = global<s32>(0xF87958);
inline u8& g_F8795C = global<u8>(0xF8795C);
inline s32& g_F87978 = global<s32>(0xF87978);
inline u8& g_F8797C = global<u8>(0xF8797C);
inline s32& g_F87988 = global<s32>(0xF87988);
inline u8& g_F8798C = global<u8>(0xF8798C);
inline s32& g_F87990 = global<s32>(0xF87990);
inline u8& g_F87994 = global<u8>(0xF87994);
namespace exe {
inline u8 LuaObject_IsBoolean(Word self) { return call<u8>(0xB66000, self); }
inline u8 LuaObject_IsString(Word self) { return call<u8>(0xB660A0, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 HudSupportManagerScreen_ListRemove(Word self, Word a1) { return callVia<s32>(k3_0065BBA0, 0x65BBA0, self, {a1}); }
inline s32 STL_List_PushBack(Word self, Word a1) { return call<s32>(0x665EF0, self, {a1}); }
inline s32 ObjectHandle_FromLuaTable(Word self) { return callVia<s32>(k3_00888AA0, 0x888AA0, self); }
inline s32 WatchList_Add(Word self, Word a1, Word a2) { return call<s32>(0x922240, self, {a1, a2}); }
inline s32 WatchRegistryRemove(Word self, Word a1, Word a2) { return callVia<s32>(k3_009222E0, 0x9222E0, self, {a1, a2}); }
}
}
