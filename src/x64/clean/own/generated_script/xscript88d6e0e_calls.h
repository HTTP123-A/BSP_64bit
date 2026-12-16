// xscript88d6e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88d6e0e_types.h"

namespace game::xscript88d6e0e {
constexpr u32 kText_luaMW_FreeCameraGetPos_failed = 0xD11A28;   // "luaMW_FreeCameraGetPos failed:"
constexpr u32 kText_luaMW_GameCameraLookAtTarget_failed = 0xD119B0;   // "luaMW_GameCameraLookAtTarget failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_pos_d_d_d_horiz_angle_d_vert_angle_d = 0xD119F8;   // "pos:(%d %d %d), horiz_angle:%d, vert_angle:%d"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(0xE198C4);
inline s32& g_F87AD0 = global<s32>(0xF87AD0);
inline u8& g_F87AD4 = global<u8>(0xF87AD4);
inline s32& g_F87AE0 = global<s32>(0xF87AE0);
inline u8& g_F87AE4 = global<u8>(0xF87AE4);
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline Vec3* LuaObject_ResultCount(Word self) { return call<Vec3*>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaValue* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaValue*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x42D2E0, self, edx_, {a1, a2}); }
inline Vec3* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00888760, 0x888760, self, edx_); }
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, 0x8889C0, self); }
inline Vec3* ObjectHandle_FromLuaTable(Word self) { return callVia<Vec3*>(k3_00888AA0, 0x888AA0, self); }
inline bool LuaObject_IsVector3Table(Word self) { return callVia<bool>(k3_0088B840, 0x88B840, self); }
}
}
