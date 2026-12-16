// xsave973c50_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave973c50_types.h"

namespace game::xsave973c50 {
constexpr u32 kTable_KillSubscription = 0xD1AF88;   // table of functions
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<WarningMessageTable>& g_F8A0C4 = global<Ref<WarningMessageTable>>(0xF8A0C4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, 0x803CE0, self, edx_); }
inline s32 PowerupRandomNameMap_LookupOrInsert(Word self, Word a1) { return callVia<s32>(k3_008EC460, 0x8EC460, self, {a1}); }
inline s32 HitRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00925050, 0x925050, self, {a1}); }
inline Object_2* STL_WarningTree24_AllocateBlankNode() { return call<Object_2*>(0x96BAF0, 0); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971840, self, {a1, a2, a3, a4, a5}); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971910, self, {a1, a2, a3, a4, a5}); }
inline s32 Warning_AddMessage(Word self, Word a1) { return call<s32>(0x976B00, self, {a1}); }
inline String* WarningMessageTable_PickVariant(Word self, Word a1) { return call<String*>(0x979B50, self, {a1}); }
inline s32 Warning_ResolveEntitySoundKeys(Word self, Word a1, Word a2) { return call<s32>(0x97D650, self, {a1, a2}); }
}
}
