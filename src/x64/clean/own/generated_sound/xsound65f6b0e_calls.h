// xsound65f6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound65f6b0e_types.h"

namespace game::xsound65f6b0e {
constexpr u32 kText_InGameGUI = 0xCE7854;   // "InGameGUI"
constexpr u32 kText_Normal = 0xCECD20;   // "Normal"
inline s32& g_E19858 = global<s32>(0xE19858);
inline u8& g_E1985C = global<u8>(0xE1985C);
inline s32& g_E19860 = global<s32>(0xE19860);
inline u8& g_E19864 = global<u8>(0xE19864);
inline s32& g_E19868 = global<s32>(0xE19868);
inline u8& g_E1986C = global<u8>(0xE1986C);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
namespace exe {
inline s32 SoundManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_00A7ACF0, 0xA7ACF0, self, {a1}); }
inline s32 SoundManager_FindTypeByName(Word self, Word a1) { return callVia<s32>(k3_00A7B0A0, 0xA7B0A0, self, {a1}); }
inline s32 SoundManager_CreateTrackedSound(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA7E490, self, {a1, a2, a3, a4, a5}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
