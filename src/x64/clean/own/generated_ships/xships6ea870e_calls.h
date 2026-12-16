// xships6ea870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships6ea870e_types.h"

namespace game::xships6ea870e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_DummySubmarineClass = game::exe::var::rdata::rdata_CFA678;   // table of functions
constexpr u32 kText_MDummySubmarine = game::exe::var::text::MDummySubmarine;   // "MDummySubmarine"
namespace exe {
inline s32 BulletClass_Construct(Word self) { return call<s32>(game::exe::fn::shotClass::makeBullet, self); }
}
}
