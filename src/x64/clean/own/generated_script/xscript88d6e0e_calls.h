// xscript88d6e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88d6e0e_types.h"

namespace game::xscript88d6e0e {
constexpr u32 kText_luaMW_FreeCameraGetPos_failed = game::exe::var::text::luaMW_FreeCameraGetPos_failed;   // "luaMW_FreeCameraGetPos failed:"
constexpr u32 kText_luaMW_GameCameraLookAtTarget_failed = game::exe::var::text::luaMW_GameCameraLookAtTarget_failed;   // "luaMW_GameCameraLookAtTarget failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_pos_d_d_d_horiz_angle_d_vert_angle_d = game::exe::var::text::pos_d_d_d_horiz_angle_d_vert_angle_d;   // "pos:(%d %d %d), horiz_angle:%d, vert_angle:%d"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(game::exe::var::view);
inline s32& g_F87AD0 = global<s32>(game::exe::var::data::data_F87AD0);
inline u8& g_F87AD4 = global<u8>(game::exe::var::data::data_F87AD4);
inline s32& g_F87AE0 = global<s32>(game::exe::var::data::data_F87AE0);
inline u8& g_F87AE4 = global<u8>(game::exe::var::data::data_F87AE4);
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline Vec3* LuaObject_ResultCount(Word self) { return callVia<Vec3*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaValue* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaValue*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D2E0, game::exe::fn::matrix::extractNormalizedBasisAngles, self, edx_, {a1, a2}); }
inline Vec3* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, game::exe::fn::script::BSP_LuaValue_IsEntityHandle, self); }
inline Vec3* ObjectHandle_FromLuaTable(Word self) { return callVia<Vec3*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline bool LuaObject_IsVector3Table(Word self) { return callVia<bool>(k3_0088B840, game::exe::fn::luaObject::isVector3Table, self); }
}
}
