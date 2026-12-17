// xscript43f880_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript43f880_types.h"

namespace game::xscript43f880 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_AirFieldLockSingleton = game::exe::var::rdata::rdata_CF8E48;   // table of functions
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00ABE6E0, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, self, {a1, a2, a3, a4}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 STL_MapNativeStringDword_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0044CD80, game::exe::fn::other::STL_MapNativeStringDword_ConstructNode, self, {a1, a2, a3, a4, a5}); }
inline s32 function_45AFD0(Word self, Word a1) { return callVia<s32>(k3_0045AFD0, game::exe::fn::shared::fn_45AFD0, self, {a1}); }
inline s32 STL_Tree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00469F50, game::exe::fn::other::STL_Tree_ConstructNode_00469F50, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline Object_30* function_48F930(Word self, Word a1, Word a2) { return callVia<Object_30*>(k3_0048F930, game::exe::fn::shared::fn_48F930, self, {a1, a2}); }
inline s32 function_496580(Word self, Word a1) { return callVia<s32>(k3_00496580, game::exe::fn::scene::fn_496580, self, {a1}); }
inline s32 STL_BitVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00499700, game::exe::fn::other::STL_BitVector_Erase_00499700, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_49F2D0(Word self, Word a1) { return callVia<s32>(k3_0049F2D0, game::exe::fn::mission::appendBit, self, {a1}); }
inline s32 STL_IntScalarTree_EraseRange_N18(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005572F0, game::exe::fn::other::STL_IntScalarTree_EraseRange_N18_005572F0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0055A3A0, game::exe::fn::other::STL_StringVectorRange_Destroy_0055A3A0, self, edx_, {a1, a2}); }
inline s32 STL_IntIntTreeTree_DestroySubtree_N20(Word self, Word a1) { return callVia<s32>(k3_0055AF60, game::exe::fn::other::STL_IntIntTreeTree_DestroySubtree_N20_0055AF60, self, {a1}); }
inline s32 STL_CheckedStringVectorVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0055B150, game::exe::fn::other::STL_CheckedStringVectorVector_CopyConstruct_0055, self, {a1}); }
inline s32 STL_BitVector_Clear(Word self) { return callVia<s32>(k3_005F6190, game::exe::fn::mission::clearBits, self); }
inline s32 HudPlaneScreen_GetPayloadFrame(Word self) { return callVia<s32>(k3_00604C80, game::exe::fn::weapons::BSP_HudPlaneScreen_GetPayloadFrame, self); }
inline s32 function_6E3520(Word self) { return callVia<s32>(k3_006E3520, game::exe::fn::planes::fn_6E3520, self); }
inline u8 Plane_LevelBombAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007C7750, game::exe::fn::weapons::BSP_Plane_LevelBombAttitudeGate, self, {a1}); }
inline u8 Plane_DropAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007CC8E0, game::exe::fn::planes::BSP_Plane_DropAttitudeGate, self, {a1}); }
inline u32 function_828930(Word self) { return callVia<u32>(k3_00828930, game::exe::fn::other::fn_828930, self); }
inline s32 STL_CopyRefPtr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00829B40, game::exe::fn::other::STL_CopyRefPtr_00829B40, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardRefPtr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00829BC0, game::exe::fn::other::STL_CopyBackwardRefPtr_00829BC0, 0, {a1, a2, a3}); }
inline s32 STL_FillRefPtr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082A3F0, game::exe::fn::other::STL_FillRefPtr_0082A3F0, 0, {a1, a2, a3}); }
inline s32 function_82AF70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082AF70, game::exe::fn::script::fn_82AF70, 0, {a1, a2, a3}); }
inline u32 function_82B4D0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_0082B4D0, game::exe::fn::script::fn_82B4D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRangeRefPtr(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0082B5A0, game::exe::fn::other::STL_DestroyRangeRefPtr_0082B5A0, self, edx_, {a1, a2}); }
inline s32 function_82BA50() { return callVia<s32>(k3_0082BA50, game::exe::fn::script::fn_82BA50, 0); }
inline u32 function_82C250(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_0082C250, game::exe::fn::other::fn_82C250, self, {a1, a2, a3}); }
inline u32 function_82C7C0(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_0082C7C0, game::exe::fn::other::fn_82C7C0, self, {a1, a2, a3}); }
inline s32 PowerupClass_Destroy(Word self) { return callVia<s32>(k3_008E67B0, game::exe::fn::other::BSP_PowerupClass_Destroy, self); }
inline s32 PowerupClass_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008E79D0, game::exe::fn::other::BSP_PowerupClass_CopyConstruct, self, {a1}); }
}
}
