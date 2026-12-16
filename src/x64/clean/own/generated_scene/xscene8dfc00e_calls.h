// xscene8dfc00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8dfc00e_types.h"

namespace game::xscene8dfc00e {
constexpr u32 kTable_CommandBuildingPowerupBinding = 0xD16194;   // table of functions
constexpr u32 kTable_MapPingList = 0xD16168;   // table of functions
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_13>& g_F89A54 = global<Ref<Object_13>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_13>& g_F89AA8 = global<Ref<Object_13>>(0xF89AA8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_22* SoundRequestQueue_GetSingleton(Word self) { return call<Object_22*>(0x4C1B90, self); }
inline s32 MarkerGroupVector_Clear(Word self, Word a1) { return callVia<s32>(k3_006D6010, 0x6D6010, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline s32 Shipyard_CollectLiveHangarObjects(Word self, Word a1) { return callVia<s32>(k3_00848410, 0x848410, self, {a1}); }
inline s32 SessionMessage58_Destroy(Word self) { return callVia<s32>(k3_008DCB40, 0x8DCB40, self); }
inline s32 SessionMessage58_ConstructObjRemoveEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DD820, 0x8DD820, self, {a1, a2}); }
inline s32 ObjectiveSet_RemoveUnitFromNamedObjective(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DF400, 0x8DF400, self, {a1, a2}); }
inline s32 ObjectiveSet_RemoveUnitExpandingGroups(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DFC00, 0x8DFC00, self, {a1, a2}); }
inline s32 function_8E28F0() { return call<s32>(0x8E28F0, 0); }
inline s32 function_8E2910(Word self) { return call<s32>(0x8E2910, self); }
inline Object_14* function_8E2B40(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_008E2B40, 0x8E2B40, 0, {a1, a2, a3}); }
inline s32 function_8E2C80(Word self, Word a1) { return call<s32>(0x8E2C80, self, {a1}); }
inline s32 function_8E2D60(Word self, Word a1) { return callVia<s32>(k3_008E2D60, 0x8E2D60, self, {a1}); }
}
}
