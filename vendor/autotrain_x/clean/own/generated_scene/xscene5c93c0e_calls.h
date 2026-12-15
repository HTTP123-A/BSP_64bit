// xscene5c93c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene5c93c0e_types.h"

namespace game::xscene5c93c0e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_4B4E40(Word self) { return call<s32>(0x4B4E40, self); }
inline s32 function_57D4E0(Word self) { return call<s32>(0x57D4E0, self); }
inline u32 function_5C2DB0(Word self) { return call<u32>(0x5C2DB0, self); }
inline MissionGroup* function_5C2E10(Word self) { return call<MissionGroup*>(0x5C2E10, self); }
inline s32 function_5C4390() { return call<s32>(0x5C4390, 0); }
inline s32 function_5C4400() { return call<s32>(0x5C4400, 0); }
inline bool function_5C4660(Word self, Word a1) { return call<bool>(0x5C4660, self, {a1}); }
inline s32 MissionRecord_CopyConstruct_Provisional(Word self, Word a1) { return call<s32>(0x5C81F0, self, {a1}); }
inline u32 function_5C8880(Word a1, Word a2, Word a3) { return call<u32>(0x5C8880, 0, {a1, a2, a3}); }
inline s32 MissionRecord_Destroy_Provisional(Word self) { return call<s32>(0x5C8AE0, self); }
inline s32 function_5C8DB0(Word a1, Word a2, Word a3) { return call<s32>(0x5C8DB0, 0, {a1, a2, a3}); }
inline s32 function_5C8DE0(Word a1, Word a2, Word a3) { return call<s32>(0x5C8DE0, 0, {a1, a2, a3}); }
inline s32 function_5C8EA0(Word a1, Word a2, Word a3) { return call<s32>(0x5C8EA0, 0, {a1, a2, a3}); }
inline u32 function_5C8EF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<u32>(0x5C8EF0, self, edx_, {a1, a2, a3, a4}); }
inline u32 function_5C8F90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<u32>(0x5C8F90, self, edx_, {a1, a2, a3, a4}); }
inline u32 function_5C9220(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x5C9220, self, {a1, a2, a3}); }
inline u32 function_5C9250(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x5C9250, self, {a1, a2, a3}); }
inline s32 function_5C9290(Word a1, Word a2) { return call<s32>(0x5C9290, 0, {a1, a2}); }
inline s32 function_5C92F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5C92F0, self, {a1, a2, a3, a4, a5}); }
inline Object_1* function_5C93C0(Word self, Word a1) { return call<Object_1*>(0x5C93C0, self, {a1}); }
inline u32 function_5C94B0(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x5C94B0, self, {a1, a2, a3}); }
inline s32 function_5C94F0(Word self) { return call<s32>(0x5C94F0, self); }
inline s32 function_5C9530(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5C9530, self, {a1, a2, a3, a4}); }
inline MissionGroup* MissionGroup_CopyConstruct(Word self, Word a1) { return call<MissionGroup*>(0x5C9830, self, {a1}); }
inline Object_1* function_5C9940(Word self, Word a1) { return call<Object_1*>(0x5C9940, self, {a1}); }
inline s32 MissionTree_DestroyGroup(Word self) { return call<s32>(0x5C9B60, self); }
inline MissionGroup* MissionGroup_Assign(Word self, Word a1) { return call<MissionGroup*>(0x5C9CC0, self, {a1}); }
inline s32 function_5CA1E0(Word a1, Word a2, Word a3) { return call<s32>(0x5CA1E0, 0, {a1, a2, a3}); }
inline MissionTree* function_5CA240(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<MissionTree*>(0x5CA240, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_5CA2D0(Word a1, Word a2, Word a3) { return call<s32>(0x5CA2D0, 0, {a1, a2, a3}); }
inline s32 MissionTree_CopyGroupRange(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x5CA300, self, edx_, {a1, a2, a3, a4}); }
inline MissionGroup* function_5CA480(Word self, Word a1, Word a2, Word a3) { return call<MissionGroup*>(0x5CA480, self, {a1, a2, a3}); }
inline s32 function_5CA4C0(Word a1, Word a2) { return call<s32>(0x5CA4C0, 0, {a1, a2}); }
inline MissionGroup* function_5CA570(Word self, Word a1, Word a2, Word a3) { return call<MissionGroup*>(0x5CA570, self, {a1, a2, a3}); }
}
}
