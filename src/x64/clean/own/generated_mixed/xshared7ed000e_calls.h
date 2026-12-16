// xshared7ed000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared7ed000e_types.h"

namespace game::xshared7ed000e {
constexpr u32 kTable_Recon = 0xD08E78;   // table of functions
constexpr u32 kTable_ReconDetectionRecord = 0xD08E74;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD08740;   // table of functions
inline u8& g_F87455 = global<u8>(0xF87455);
inline s32& g_F87458 = global<s32>(0xF87458);
inline float& g_F874CC = global<float>(0xF874CC);
inline float& g_F874D0 = global<float>(0xF874D0);
inline float& g_F874D4 = global<float>(0xF874D4);
inline float& g_F874D8 = global<float>(0xF874D8);
inline u8& g_F874DC = global<u8>(0xF874DC);
inline Ref<Object_8>& g_109CECC = global<Ref<Object_8>>(0x109CECC);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 ProfileManager_GetSingleton(Word self) { return call<s32>(0x425C20, self); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 ProfileManager_ClearCheckpointAndRewrite() { return callVia<s32>(k3_00437C70, 0x437C70, 0); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline Object_10* function_7F8980(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_007F8980, 0x7F8980, self, {a1, a2}); }
inline s32 ReconList_Clear(Word self) { return call<s32>(0x8042B0, self); }
inline s32 EntityPath_Destruct(Word self, Word ebx_) { return callWith<s32>(0x80D700, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
