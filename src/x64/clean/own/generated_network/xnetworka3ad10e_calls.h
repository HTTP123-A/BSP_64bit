// xnetworka3ad10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3ad10e_types.h"

namespace game::xnetworka3ad10e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline s32& g_CE2230 = global<s32>(0xCE2230);
inline s32& g_CE225C = global<s32>(0xCE225C);
inline s32* const table_E0E370 = &global<s32>(0xE0E370);
inline Ref<Object_11>& g_F8ABDC = global<Ref<Object_11>>(0xF8ABDC);
inline u8& g_F8ABE0 = global<u8>(0xF8ABE0);
inline u8& g_F8ABE1 = global<u8>(0xF8ABE1);
inline u8& g_F8ABE2 = global<u8>(0xF8ABE2);
inline Ref<Object_28>& g_1090AB0 = global<Ref<Object_28>>(0x1090AB0);
namespace exe {
inline u32 NetworkConsoleHeader_ExtendSequence(Word a1, Word a2) { return callVia<u32>(k3_00A3A6B0, 0xA3A6B0, 0, {a1, a2}); }
inline s32 NetworkConsoleChannel_Reset(Word self) { return callVia<s32>(k3_00A3AD10, 0xA3AD10, self); }
inline float NetworkConsoleChannel_EstimateLatency(Word self, Word a1) { return callFloat(0xA3AEF0, self, {a1}); }
inline s32 NetworkConsoleChannel_ProcessAcks(Word self, Word a1) { return call<s32>(0xA3B420, self, {a1}); }
}
}
