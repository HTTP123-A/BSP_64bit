// xscript88c3e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88c3e0e_types.h"

namespace game::xscript88c3e0e {
constexpr u32 kText_luaMW_AddWatch_failed = game::exe::var::text::luaMW_AddWatch_failed;   // "luaMW_AddWatch failed:"
constexpr u32 kText_luaMW_Assert_failed = game::exe::var::text::luaMW_Assert_failed;   // "luaMW_Assert failed:"
constexpr u32 kText_luaMW_LogToConsole_failed = game::exe::var::text::luaMW_LogToConsole_failed;   // "luaMW_LogToConsole failed:"
constexpr u32 kText_luaMW_RemoveWatch_failed = game::exe::var::text::luaMW_RemoveWatch_failed;   // "luaMW_RemoveWatch failed:"
constexpr u32 kText_luaMW_SETLOG_failed = game::exe::var::text::luaMW_SETLOG_failed;   // "luaMW_SETLOG failed:"
constexpr u32 kText_luaMW_SupportManagerEnable_failed = game::exe::var::text::luaMW_SupportManagerEnable_failed;   // "luaMW_SupportManagerEnable failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(game::exe::var::view);
inline s32& g_F87930 = global<s32>(game::exe::var::data::data_F87930);
inline u8& g_F87934 = global<u8>(game::exe::var::data::data_F87934);
inline s32& g_F87938 = global<s32>(game::exe::var::data::data_F87938);
inline u8& g_F8793C = global<u8>(game::exe::var::data::data_F8793C);
inline s32& g_F87958 = global<s32>(game::exe::var::data::data_F87958);
inline u8& g_F8795C = global<u8>(game::exe::var::data::data_F8795C);
inline s32& g_F87978 = global<s32>(game::exe::var::data::data_F87978);
inline u8& g_F8797C = global<u8>(game::exe::var::data::data_F8797C);
inline s32& g_F87988 = global<s32>(game::exe::var::data::data_F87988);
inline u8& g_F8798C = global<u8>(game::exe::var::data::data_F8798C);
inline s32& g_F87990 = global<s32>(game::exe::var::data::data_F87990);
inline u8& g_F87994 = global<u8>(game::exe::var::data::data_F87994);
namespace exe {
inline u8 LuaObject_IsBoolean(Word self) { return callVia<u8>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 HudSupportManagerScreen_ListRemove(Word self, Word a1) { return callVia<s32>(k3_0065BBA0, game::exe::fn::hudSupportManagerScreen::listRemove, self, {a1}); }
inline s32 STL_List_PushBack(Word self, Word a1) { return callVia<s32>(k3_00665EF0, game::exe::fn::stl::listPushBack, self, {a1}); }
inline s32 ObjectHandle_FromLuaTable(Word self) { return callVia<s32>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline s32 WatchList_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00922240, game::exe::fn::other::BSP_WatchList_Add, self, {a1, a2}); }
inline s32 WatchRegistryRemove(Word self, Word a1, Word a2) { return callVia<s32>(k3_009222E0, game::exe::fn::other::BSP_WatchRegistryRemove, self, {a1, a2}); }
}
}
