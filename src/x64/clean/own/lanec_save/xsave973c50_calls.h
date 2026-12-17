// xsave973c50_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave973c50_types.h"

namespace game::xsave973c50 {
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::subscriptionVtable;   // table of functions
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<WarningMessageTable>& g_F8A0C4 = global<Ref<WarningMessageTable>>(game::exe::var::missionEvents);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, game::exe::fn::side::relation, self, edx_); }
inline s32 PowerupRandomNameMap_LookupOrInsert(Word self, Word a1) { return callVia<s32>(k3_008EC460, game::exe::fn::mission::variantsOf, self, {a1}); }
inline s32 HitRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00925050, game::exe::fn::other::BSP_HitRecord_Assign, self, {a1}); }
inline Object_2* STL_WarningTree24_AllocateBlankNode() { return callVia<Object_2*>(k3_0096BAF0, game::exe::fn::other::STL_WarningTree24_AllocateBlankNode_0096baf0, 0); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971840, game::exe::fn::other::fn_971840, self, {a1, a2, a3, a4, a5}); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971910, game::exe::fn::other::fn_971910, self, {a1, a2, a3, a4, a5}); }
inline s32 Warning_AddMessage(Word self, Word a1) { return callVia<s32>(k3_00976B00, game::exe::fn::mission::addClip, self, {a1}); }
inline String* WarningMessageTable_PickVariant(Word self, Word a1) { return callVia<String*>(k3_00979B50, game::exe::fn::mission::pickVariant, self, {a1}); }
inline s32 Warning_ResolveEntitySoundKeys(Word self, Word a1, Word a2) { return callVia<s32>(k3_0097D650, game::exe::fn::mission::nameOfUnitVoice, self, {a1, a2}); }
}
}
