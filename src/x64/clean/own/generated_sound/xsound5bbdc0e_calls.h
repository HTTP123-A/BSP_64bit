// xsound5bbdc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5bbdc0e_types.h"

namespace game::xsound5bbdc0e {
constexpr u32 kText_InGameGUI = game::exe::var::text::InGameGUI;   // "InGameGUI"
constexpr u32 kText_Normal = game::exe::var::text::Normal;   // "Normal"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline s32& g_E19838 = global<s32>(game::exe::var::data::data_E19838);
inline u8& g_E1983C = global<u8>(game::exe::var::data::data_E1983C);
inline s32& g_E19840 = global<s32>(game::exe::var::data::data_E19840);
inline u8& g_E19844 = global<u8>(game::exe::var::data::data_E19844);
inline s32& g_E19848 = global<s32>(game::exe::var::data::data_E19848);
inline u8& g_E1984C = global<u8>(game::exe::var::data::data_E1984C);
inline s32& g_E19850 = global<s32>(game::exe::var::data::data_E19850);
inline u8& g_E19854 = global<u8>(game::exe::var::data::data_E19854);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, game::exe::fn::mission::findSoundClass, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, game::exe::fn::sound::BSP_SoundManager_FindTypeByName, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A7E490, game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, self, {a1, a2, a3, a4, a5}); }
inline Object_2* Transform_RefreshWorldMatrix(Word self) { return callVia<Object_2*>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 function_5BB020(Word self, Word a1) { return callVia<s32>(k3_005BB020, game::exe::fn::other::fn_5BB020, self, {a1}); }
inline s32 VoiceManager_PlayLine(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005BBC10, game::exe::fn::mission::playVoice, self, {a1, a2, a3}); }
}
}
