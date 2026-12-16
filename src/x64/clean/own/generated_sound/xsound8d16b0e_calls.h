// xsound8d16b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound8d16b0e_types.h"

namespace game::xsound8d16b0e {
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_DL_Content_0000062 = 0xCE7E34;   // "DL_Content_0000062"
constexpr u32 kText_InGameGUI = 0xCE7854;   // "InGameGUI"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
constexpr u32 kText_authentic = 0xD15B1C;   // "authentic"
constexpr u32 kText_english = 0xD15B14;   // "english"
constexpr u32 kText_luaMW_SoundFade_failed = 0xD15848;   // "luaMW_SoundFade failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
inline s32& g_F88904 = global<s32>(0xF88904);
inline u8& g_F88908 = global<u8>(0xF88908);
inline Ref<Object_10>& g_F88974 = global<Ref<Object_10>>(0xF88974);
inline s32& g_F88978 = global<s32>(0xF88978);
inline s32& g_F88C18 = global<s32>(0xF88C18);
inline u8& g_F88C1C = global<u8>(0xF88C1C);
inline s32& g_F89B24 = global<s32>(0xF89B24);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, 0xA7ACF0, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, 0xA7B0A0, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA7E490, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_13>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<Ref<Object_13>*>(0xA83FD0, self, {a1, a2}); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline char* LuaObject_ResultCount(Word self) { return call<char*>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_7* GlobalConfig_GetSingleton(Word self) { return call<Object_7*>(0x432650, self); }
inline s32 VoiceManager_BeginSoundFade(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B9760, 0x5B9760, self, {a1, a2, a3}); }
inline u8 Profile_OwnsContentId(Word self, Word a1) { return callVia<u8>(k3_007F8890, 0x7F8890, self, {a1}); }
}
}
