// xshared410c00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared410c00e_types.h"

namespace game::xshared410c00e {
constexpr u32 kFunction_A31920 = 0xA31920;
constexpr u32 kFunction_PooledString_ReleaseStorage = 0xA4B470;
constexpr u32 kText_freq = 0xCE37B0;   // "freq"
constexpr u32 kText_time = 0xCE37A8;   // "time"
inline s32& g_F8AB5C = global<s32>(0xF8AB5C);
inline s32& g_10904E8 = global<s32>(0x10904E8);
namespace exe {
inline s32 GuiWidgetD5BBF8Pool_Destroy(Word self) { return call<s32>(0xA9AFD0, self); }
inline s32 GuiWidgetPool_Destroy(Word self) { return call<s32>(0xAA7470, self); }
inline s32 GuiButtonPool_Destroy(Word self) { return call<s32>(0xAAB9F0, self); }
inline s32 GuiMoviePool_Destroy(Word self) { return call<s32>(0xAAD040, self); }
inline s32 GuiIconPool_Destroy(Word self) { return call<s32>(0xAB1FD0, self); }
inline s32 ParticleSystem_DestroyLock() { return callVia<s32>(k3_00AF2650, 0xAF2650, 0); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, 0x410630, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
}
}
