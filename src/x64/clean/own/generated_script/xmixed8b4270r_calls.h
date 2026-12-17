// xmixed8b4270r_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmixed8b4270r_types.h"

namespace game::xmixed8b4270r {
constexpr u32 kText_luaMW_MovCam_RefPos_Radius_failed = game::exe::var::text::luaMW_MovCam_RefPos_Radius_failed;   // "luaMW_MovCam_RefPos_Radius failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(game::exe::var::view);
inline s32& g_F88388 = global<s32>(game::exe::var::data::data_F88388);
inline u8& g_F8838C = global<u8>(game::exe::var::data::data_F8838C);
namespace exe {
inline u8 LuaObject_IsBoolean(Word self) { return callVia<u8>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_IsNumber(Word self) { return callVia<u8>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline char* NativeTaggedB6_ReadDword0C(Word self) { return callVia<char*>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline char* LuaObject_ResultCount(Word self) { return callVia<char*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaValue* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaValue*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, game::exe::fn::movCam::ensureTarget, self); }
inline s32 LuaStateHolder_Construct(Word self, Word a1) { return callVia<s32>(k3_006B7E30, game::exe::fn::luaStateHolder::construct, self, {a1}); }
inline s32 LuaStateHolder_Destruct(Word self) { return callVia<s32>(k3_006B7E50, game::exe::fn::luaStateHolder::destruct, self); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 Session_BroadcastMovCamRefPosModeRadius(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0076D510, game::exe::fn::network::BSP_Session_BroadcastMovCamRefPosModeRadius, self, {a1, a2, a3, a4}); }
inline s32 MovCam_SetRefPosRadius(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007A7070, game::exe::fn::movCam::setRefPosRadius, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 result_sink_collect_range(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00887370, game::exe::fn::result::sinkCollectRange, self, {a1, a2, a3}); }
inline s32 LuaScriptOverrideList_Construct(Word self, Word a1) { return callVia<s32>(k3_008875F0, game::exe::fn::luaScriptOverrideList::construct, self, {a1}); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, game::exe::fn::luaVariantVector::tidy, self); }
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, game::exe::fn::script::BSP_LuaValue_IsEntityHandle, self); }
inline char* ObjectHandle_FromLuaTable(Word self) { return callVia<char*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
}
}
