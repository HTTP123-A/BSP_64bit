#pragma once
#include "../lanec_shared_layouts/xlayout8dd0a0_calls.h"

namespace game::xlayout8dd0a0::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_8DA1A0(Word self) { return callVia<s32>(k3_008DA1A0, game::exe::fn::network::fn_8DA1A0, self); }
inline s32 function_8DA7B0(Word self) { return callVia<s32>(k3_008DA7B0, game::exe::fn::network::fn_8DA7B0, self); }
inline s32 function_8DE5F0() { return callVia<s32>(k3_008DE5F0, game::exe::fn::network::fn_8DE5F0, 0); }
inline s32 STL_Receive28Range_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_008DE660, game::exe::fn::other::STL_Receive28Range_Destroy_008de660, self, edx_, {a1, a2}); }
inline s32 SessionMessage55Receive_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008E0950, game::exe::fn::network::BSP_SessionMessage55Receive_CopyConstruct, self, {a1}); }
inline s32 function_8E0A20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E0A20, game::exe::fn::network::fn_8E0A20, 0, {a1, a2, a3}); }
inline s32 function_8E0C00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_008E0C00, game::exe::fn::other::fn_8E0C00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_8E0CA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E0CA0, game::exe::fn::other::fn_8E0CA0, 0, {a1, a2, a3}); }
inline s32 function_8E0DA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008E0DA0, game::exe::fn::network::fn_8E0DA0, self, {a1, a2, a3, a4}); }
inline s32 function_8E0F40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E0F40, game::exe::fn::network::fn_8E0F40, self, {a1, a2, a3}); }
inline s32 function_8E0FC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008E0FC0, game::exe::fn::network::fn_8E0FC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_8E1030(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E1030, game::exe::fn::other::fn_8E1030, self, {a1, a2, a3}); }
inline s32 STL_Receive28Vector_InsertCopies(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008E1060, game::exe::fn::other::STL_Receive28Vector_InsertCopies_008e1060, self, {a1, a2, a3, a4}); }
inline s32 PowerupModifier_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008E72B0, game::exe::fn::other::BSP_PowerupModifier_CopyConstruct, self, {a1}); }
inline s32 function_8E7F10(Word self, Word a1) { return callVia<s32>(k3_008E7F10, game::exe::fn::other::fn_8E7F10, self, {a1}); }
inline Object_33* STL_List_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_33*>(k3_008E8480, game::exe::fn::other::STL_List_BuyNode_008E8480, 0, {a1, a2, a3}); }
inline s32 function_8E99F0(Word self, Word a1) { return callVia<s32>(k3_008E99F0, game::exe::fn::mission::fn_8E99F0, self, {a1}); }
}
