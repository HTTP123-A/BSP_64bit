// xweapons80acf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons80acf0e_types.h"

namespace game::xweapons80acf0e {

namespace exe {
inline s32 ObserverLink_DestroyBase(Word self) { return call<s32>(0x4B7EF0, self); }
inline s32 BombProjectile_Destruct(Word self) { return call<s32>(0x6E2A20, self); }
}
}
