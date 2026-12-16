// xweapons803480e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons803480e_types.h"

namespace game::xweapons803480e {

namespace exe {
inline bool Gun_HandleNetworkMessage(Word self, Word a1) { return call<bool>(game::exe::fn::gun::handleMessage, self, {a1}); }
}
}
