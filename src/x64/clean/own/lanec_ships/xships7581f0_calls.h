// xships7581f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships7581f0_types.h"

namespace game::xships7581f0 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_5* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_5*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitInstance_DetachFromMidWorldLists(Word self) { return callVia<s32>(k3_006DFFC0, game::exe::fn::ship::leaves, self); }
}
}
