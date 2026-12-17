// xsound5b81b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5b81b0e_types.h"

namespace game::xsound5b81b0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_ObserverHandle = game::exe::vtable::EntityWatcher;   // table of functions
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_5B6F00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B6F00, game::exe::fn::sound::fn_5B6F00, 0, {a1, a2, a3}); }
inline s32 OwnedObjectList_Clear(Word self) { return callVia<s32>(k3_005B7840, game::exe::fn::other::BSP_OwnedObjectList_Clear_005b7840, self); }
inline s32 VoiceSlot_Destroy(Word self) { return callVia<s32>(k3_005B7FC0, game::exe::fn::sound::BSP_VoiceSlot_Destroy, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 VoiceSlot_Stop(Word self) { return callVia<s32>(k3_007026F0, game::exe::fn::voice::stop, self); }
inline s32 VoiceSlot_PollState(Word self) { return callVia<s32>(k3_007027B0, game::exe::fn::voice::state, self); }
}
}
