#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h66dd00_types.h"

namespace game::h66dd00 {
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_9* function_59FD60() { return callVia<Object_9*>(k3_0059FD60, game::exe::fn::other::fn_59FD60, 0); }
inline Object_14* function_5A0650(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_005A0650, game::exe::fn::scene::fn_5A0650, 0, {a1, a2, a3}); }
inline s32 function_5A0B80(Word self) { return callVia<s32>(k3_005A0B80, game::exe::fn::other::fn_5A0B80, self); }
inline s32 function_5A5880(Word self, Word a1) { return callVia<s32>(k3_005A5880, game::exe::fn::other::fn_5A5880, self, {a1}); }
inline s32 function_663CC0(Word self, Word a1) { return callVia<s32>(k3_00663CC0, game::exe::fn::other::fn_663CC0, self, {a1}); }
inline s32 STL_List_ClearNested(Word self) { return callVia<s32>(k3_006654C0, game::exe::fn::other::STL_List_ClearNested_006654C0, self); }
inline s32 function_665D20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00665D20, game::exe::fn::menu::fn_665D20, self, {a1, a2, a3, a4, a5}); }
inline Object_11* STL_List_BuyNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_0066B260, game::exe::fn::other::STL_List_BuyNode_0066B260, self, {a1, a2, a3}); }
}
}
