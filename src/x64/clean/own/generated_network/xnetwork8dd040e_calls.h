#pragma once
#include "../generated_shared_layouts/xlayout8dd040e_calls.h"

namespace game::xlayout8dd040e::exe {
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline Object_20* STL_PointerList_AllocateSentinel() { return callVia<Object_20*>(k3_008DB4F0, game::exe::fn::other::STL_PointerList_AllocateSentinel_008db4f0, 0); }
inline ObjectiveEntry* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return callVia<ObjectiveEntry*>(k3_008DB650, game::exe::fn::other::STL_List_BuyNode4_008DB650, 0, {a1, a2, a3}); }
inline ObjectiveEntry* ObjectiveEntry_SelectEntityOrPosKey_Provisional(Word self, Word a1) { return callVia<ObjectiveEntry*>(k3_008DB990, game::exe::fn::script::BSP_ObjectiveEntry_SelectEntityOrPosKey_Provisio, self, {a1}); }
inline s32 function_8DE200(Word self, Word a1) { return callVia<s32>(k3_008DE200, game::exe::fn::other::fn_8DE200, self, {a1}); }
}
