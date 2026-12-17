// xscene5c93c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5c93c0e_types.h"

namespace game::xscene5c93c0e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4B4E40(Word self) { return callVia<s32>(k3_004B4E40, game::exe::fn::other::fn_4B4E40, self); }
inline s32 function_57D4E0(Word self) { return callVia<s32>(k3_0057D4E0, game::exe::fn::other::fn_57D4E0, self); }
inline u32 function_5C2DB0(Word self) { return callVia<u32>(k3_005C2DB0, game::exe::fn::scene::fn_5C2DB0, self); }
inline MissionGroup* function_5C2E10(Word self) { return callVia<MissionGroup*>(k3_005C2E10, game::exe::fn::scene::fn_5C2E10, self); }
inline s32 function_5C4390() { return callVia<s32>(k3_005C4390, game::exe::fn::scene::fn_5C4390, 0); }
inline s32 function_5C4400() { return callVia<s32>(k3_005C4400, game::exe::fn::scene::fn_5C4400, 0); }
inline bool function_5C4660(Word self, Word a1) { return callVia<bool>(k3_005C4660, game::exe::fn::scene::fn_5C4660, self, {a1}); }
inline s32 MissionRecord_CopyConstruct_Provisional(Word self, Word a1) { return callVia<s32>(k3_005C81F0, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional, self, {a1}); }
inline u32 function_5C8880(Word a1, Word a2, Word a3) { return callVia<u32>(k3_005C8880, game::exe::fn::script::fn_5C8880, 0, {a1, a2, a3}); }
inline s32 MissionRecord_Destroy_Provisional(Word self) { return callVia<s32>(k3_005C8AE0, game::exe::fn::script::BSP_MissionRecord_Destroy_Provisional, self); }
inline s32 function_5C8DB0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C8DB0, game::exe::fn::scene::fn_5C8DB0, 0, {a1, a2, a3}); }
inline s32 function_5C8DE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C8DE0, game::exe::fn::scene::fn_5C8DE0, 0, {a1, a2, a3}); }
inline s32 function_5C8EA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C8EA0, game::exe::fn::other::fn_5C8EA0, 0, {a1, a2, a3}); }
inline u32 function_5C8EF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_005C8EF0, game::exe::fn::other::fn_5C8EF0, self, edx_, {a1, a2, a3, a4}); }
inline u32 function_5C8F90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_005C8F90, game::exe::fn::other::fn_5C8F90, self, edx_, {a1, a2, a3, a4}); }
inline u32 function_5C9220(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_005C9220, game::exe::fn::other::fn_5C9220, self, {a1, a2, a3}); }
inline u32 function_5C9250(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_005C9250, game::exe::fn::scene::fn_5C9250, self, {a1, a2, a3}); }
inline s32 function_5C9290(Word a1, Word a2) { return callVia<s32>(k3_005C9290, game::exe::fn::scene::fn_5C9290, 0, {a1, a2}); }
inline s32 function_5C92F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005C92F0, game::exe::fn::script::fn_5C92F0, self, {a1, a2, a3, a4, a5}); }
inline Object_1* function_5C93C0(Word self, Word a1) { return callVia<Object_1*>(k3_005C93C0, game::exe::fn::scene::fn_5C93C0, self, {a1}); }
inline u32 function_5C94B0(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_005C94B0, game::exe::fn::other::fn_5C94B0, self, {a1, a2, a3}); }
inline s32 function_5C94F0(Word self) { return callVia<s32>(k3_005C94F0, game::exe::fn::scene::fn_5C94F0, self); }
inline s32 function_5C9530(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005C9530, game::exe::fn::scene::fn_5C9530, self, {a1, a2, a3, a4}); }
inline MissionGroup* MissionGroup_CopyConstruct(Word self, Word a1) { return callVia<MissionGroup*>(k3_005C9830, game::exe::fn::script::BSP_MissionGroup_CopyConstruct, self, {a1}); }
inline Object_1* function_5C9940(Word self, Word a1) { return callVia<Object_1*>(k3_005C9940, game::exe::fn::scene::fn_5C9940, self, {a1}); }
inline s32 MissionTree_DestroyGroup(Word self) { return callVia<s32>(k3_005C9B60, game::exe::fn::script::BSP_MissionTree_DestroyGroup, self); }
inline MissionGroup* MissionGroup_Assign(Word self, Word a1) { return callVia<MissionGroup*>(k3_005C9CC0, game::exe::fn::script::BSP_MissionGroup_Assign, self, {a1}); }
inline s32 function_5CA1E0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005CA1E0, game::exe::fn::scene::fn_5CA1E0, 0, {a1, a2, a3}); }
inline MissionTree* function_5CA240(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<MissionTree*>(k3_005CA240, game::exe::fn::other::fn_5CA240, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_5CA2D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005CA2D0, game::exe::fn::other::fn_5CA2D0, 0, {a1, a2, a3}); }
inline s32 MissionTree_CopyGroupRange(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005CA300, game::exe::fn::script::BSP_MissionTree_CopyGroupRange, self, edx_, {a1, a2, a3, a4}); }
inline MissionGroup* function_5CA480(Word self, Word a1, Word a2, Word a3) { return callVia<MissionGroup*>(k3_005CA480, game::exe::fn::scene::fn_5CA480, self, {a1, a2, a3}); }
inline s32 function_5CA4C0(Word a1, Word a2) { return callVia<s32>(k3_005CA4C0, game::exe::fn::scene::fn_5CA4C0, 0, {a1, a2}); }
inline MissionGroup* function_5CA570(Word self, Word a1, Word a2, Word a3) { return callVia<MissionGroup*>(k3_005CA570, game::exe::fn::other::fn_5CA570, self, {a1, a2, a3}); }
}
}
