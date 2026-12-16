#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h66dd00_types.h"

namespace game::h66dd00 {
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_9* function_59FD60() { return call<Object_9*>(0x59FD60, 0); }
inline Object_14* function_5A0650(Word a1, Word a2, Word a3) { return call<Object_14*>(0x5A0650, 0, {a1, a2, a3}); }
inline s32 function_5A0B80(Word self) { return call<s32>(0x5A0B80, self); }
inline s32 function_5A5880(Word self, Word a1) { return call<s32>(0x5A5880, self, {a1}); }
inline s32 function_663CC0(Word self, Word a1) { return call<s32>(0x663CC0, self, {a1}); }
inline s32 STL_List_ClearNested(Word self) { return call<s32>(0x6654C0, self); }
inline s32 function_665D20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00665D20, 0x665D20, self, {a1, a2, a3, a4, a5}); }
inline Object_11* STL_List_BuyNode(Word self, Word a1, Word a2, Word a3) { return call<Object_11*>(0x66B260, self, {a1, a2, a3}); }
}
}
