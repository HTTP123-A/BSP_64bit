// xsound8d16b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound8d16b0e_types.h"

namespace game::xsound8d16b0e {
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_DL_Content_0000062 = game::exe::var::text::DL_Content_0000062;   // "DL_Content_0000062"
constexpr u32 kText_InGameGUI = game::exe::var::text::InGameGUI;   // "InGameGUI"
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
constexpr u32 kText_authentic = game::exe::var::text::authentic;   // "authentic"
constexpr u32 kText_english = game::exe::var::text::english;   // "english"
constexpr u32 kText_luaMW_SoundFade_failed = game::exe::var::text::luaMW_SoundFade_failed;   // "luaMW_SoundFade failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline s32& g_F88904 = global<s32>(game::exe::var::data::data_F88904);
inline u8& g_F88908 = global<u8>(game::exe::var::data::data_F88908);
inline Ref<Object_10>& g_F88974 = global<Ref<Object_10>>(game::exe::var::mission::languages);
inline s32& g_F88978 = global<s32>(game::exe::var::data::data_F88978);
inline s32& g_F88C18 = global<s32>(game::exe::var::data::data_F88C18);
inline u8& g_F88C1C = global<u8>(game::exe::var::data::data_F88C1C);
inline s32& g_F89B24 = global<s32>(game::exe::var::data::data_F89B24);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, game::exe::fn::mission::findSoundClass, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, game::exe::fn::sound::BSP_SoundManager_FindTypeByName, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A7E490, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_13>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<Ref<Object_13>*>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline char* LuaObject_ResultCount(Word self) { return callVia<char*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_7* GlobalConfig_GetSingleton(Word self) { return callVia<Object_7*>(k3_00432650, game::exe::fn::score::settings, self); }
inline s32 VoiceManager_BeginSoundFade(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B9760, game::exe::fn::sound::BSP_VoiceManager_BeginSoundFade, self, {a1, a2, a3}); }
inline u8 Profile_OwnsContentId(Word self, Word a1) { return callVia<u8>(k3_007F8890, game::exe::fn::files::BSP_Profile_OwnsContentId, self, {a1}); }
}
}
