// xships82ec10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships82ec10e_types.h"

namespace game::xships82ec10e {

namespace exe {
inline s32 TrafficRecord_Destruct(Word self) { return call<s32>(0x49F910, self); }
inline s32 TrafficRecord_Copy(Word self, Word a1) { return call<s32>(0x49FA70, self, {a1}); }
inline s32 ShipIdleRecord_Destruct(Word self) { return call<s32>(0x82E280, self); }
inline ShipIdleRecord* STL_UncheckedCopyIdleRecords(Word a1, Word a2, Word a3) { return call<ShipIdleRecord*>(0x82E600, 0, {a1, a2, a3}); }
inline TrafficRecord* STL_UncheckedCopyTrafficRecords(Word a1, Word a2, Word a3) { return call<TrafficRecord*>(0x82EAB0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillNTrafficRecords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x82F160, self, edx_, {a1, a2, a3, a4}); }
}
}
