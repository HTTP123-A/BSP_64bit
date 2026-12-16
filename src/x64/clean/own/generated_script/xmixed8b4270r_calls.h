// xmixed8b4270r_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmixed8b4270r_types.h"

namespace game::xmixed8b4270r {
constexpr u32 kText_luaMW_MovCam_RefPos_Radius_failed = 0xD13E60;   // "luaMW_MovCam_RefPos_Radius failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(0xE198C4);
inline s32& g_F88388 = global<s32>(0xF88388);
inline u8& g_F8838C = global<u8>(0xF8838C);
namespace exe {
inline u8 LuaObject_IsBoolean(Word self) { return call<u8>(0xB66000, self); }
inline u8 LuaObject_IsNumber(Word self) { return call<u8>(0xB66050, self); }
inline u8 LuaObject_IsString(Word self) { return call<u8>(0xB660A0, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline char* NativeTaggedB6_ReadDword0C(Word self) { return call<char*>(0xB663F0, self); }
inline char* LuaObject_ResultCount(Word self) { return call<char*>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaValue* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaValue*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, 0x5CD160, self); }
inline s32 LuaStateHolder_Construct(Word self, Word a1) { return callVia<s32>(k3_006B7E30, 0x6B7E30, self, {a1}); }
inline s32 LuaStateHolder_Destruct(Word self) { return callVia<s32>(k3_006B7E50, 0x6B7E50, self); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline s32 Session_BroadcastMovCamRefPosModeRadius(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0076D510, 0x76D510, self, {a1, a2, a3, a4}); }
inline s32 MovCam_SetRefPosRadius(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007A7070, 0x7A7070, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 result_sink_collect_range(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00887370, 0x887370, self, {a1, a2, a3}); }
inline s32 LuaScriptOverrideList_Construct(Word self, Word a1) { return callVia<s32>(k3_008875F0, 0x8875F0, self, {a1}); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, 0x887670, self); }
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, 0x8889C0, self); }
inline char* ObjectHandle_FromLuaTable(Word self) { return callVia<char*>(k3_00888AA0, 0x888AA0, self); }
}
}
