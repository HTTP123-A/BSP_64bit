// xsound5bbdc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5bbdc0e_types.h"

namespace game::xsound5bbdc0e {
constexpr u32 kText_InGameGUI = 0xCE7854;   // "InGameGUI"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline s32& g_E19838 = global<s32>(0xE19838);
inline u8& g_E1983C = global<u8>(0xE1983C);
inline s32& g_E19840 = global<s32>(0xE19840);
inline u8& g_E19844 = global<u8>(0xE19844);
inline s32& g_E19848 = global<s32>(0xE19848);
inline u8& g_E1984C = global<u8>(0xE1984C);
inline s32& g_E19850 = global<s32>(0xE19850);
inline u8& g_E19854 = global<u8>(0xE19854);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, 0xA7ACF0, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, 0xA7B0A0, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA7E490, self, {a1, a2, a3, a4, a5}); }
inline Object_2* Transform_RefreshWorldMatrix(Word self) { return call<Object_2*>(0xB6DB70, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 function_5BB020(Word self, Word a1) { return call<s32>(0x5BB020, self, {a1}); }
inline s32 VoiceManager_PlayLine(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5BBC10, self, {a1, a2, a3}); }
}
}
