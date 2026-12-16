// xsharedcdfad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcdfad0e_types.h"

namespace game::xsharedcdfad0e {

namespace exe {
inline s32 BotTaskFactory_Unregister(Word self) { return callVia<s32>(k3_0099EBE0, game::exe::fn::ai::BSP_BotTaskFactory_Unregister, self); }
inline s32 AwardIndexList_DestroyActualStorage(Word self) { return callVia<s32>(k3_00487110, game::exe::fn::other::BSP_AwardIndexList_DestroyActualStorage, self); }
}
}
