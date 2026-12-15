// xships6ea870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships6ea870e_types.h"

namespace game::xships6ea870e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_DummySubmarineClass = 0xCFA678;   // table of functions
constexpr u32 kText_MDummySubmarine = 0xCFA6A4;   // "MDummySubmarine"
namespace exe {
inline s32 BulletClass_Construct(Word self) { return call<s32>(0x6E8320, self); }
}
}
