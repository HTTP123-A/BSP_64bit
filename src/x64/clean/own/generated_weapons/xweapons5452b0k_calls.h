// xweapons5452b0k_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons5452b0k_types.h"

namespace game::xweapons5452b0k {

namespace exe {
inline s32 CameraMover_OrbitTargetFromYaw(Word self, Word a1) { return call<s32>(game::exe::fn::weaponGroups::turnCamera, self, {a1}); }
}
}
