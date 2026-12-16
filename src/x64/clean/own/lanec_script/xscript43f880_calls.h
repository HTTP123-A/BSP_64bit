// xscript43f880_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript43f880_types.h"

namespace game::xscript43f880 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_AirFieldLockSingleton = 0xCF8E48;   // table of functions
inline s32& g_CE221C = global<s32>(0xCE221C);
namespace exe {
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xABE6E0, self, {a1, a2, a3, a4}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 STL_MapNativeStringDword_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x44CD80, self, {a1, a2, a3, a4, a5}); }
inline s32 function_45AFD0(Word self, Word a1) { return callVia<s32>(k3_0045AFD0, 0x45AFD0, self, {a1}); }
inline s32 STL_Tree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x469F50, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline Object_30* function_48F930(Word self, Word a1, Word a2) { return callVia<Object_30*>(k3_0048F930, 0x48F930, self, {a1, a2}); }
inline s32 function_496580(Word self, Word a1) { return callVia<s32>(k3_00496580, 0x496580, self, {a1}); }
inline s32 STL_BitVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x499700, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_49F2D0(Word self, Word a1) { return callVia<s32>(k3_0049F2D0, 0x49F2D0, self, {a1}); }
inline s32 STL_IntScalarTree_EraseRange_N18(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5572F0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x55A3A0, self, edx_, {a1, a2}); }
inline s32 STL_IntIntTreeTree_DestroySubtree_N20(Word self, Word a1) { return call<s32>(0x55AF60, self, {a1}); }
inline s32 STL_CheckedStringVectorVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x55B150, self, {a1}); }
inline s32 STL_BitVector_Clear(Word self) { return call<s32>(0x5F6190, self); }
inline s32 HudPlaneScreen_GetPayloadFrame(Word self) { return callVia<s32>(k3_00604C80, 0x604C80, self); }
inline s32 function_6E3520(Word self) { return callVia<s32>(k3_006E3520, 0x6E3520, self); }
inline u8 Plane_LevelBombAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007C7750, 0x7C7750, self, {a1}); }
inline u8 Plane_DropAttitudeGate(Word self, Word a1) { return callVia<u8>(k3_007CC8E0, 0x7CC8E0, self, {a1}); }
inline u32 function_828930(Word self) { return call<u32>(0x828930, self); }
inline s32 STL_CopyRefPtr(Word a1, Word a2, Word a3) { return call<s32>(0x829B40, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardRefPtr(Word a1, Word a2, Word a3) { return call<s32>(0x829BC0, 0, {a1, a2, a3}); }
inline s32 STL_FillRefPtr(Word a1, Word a2, Word a3) { return call<s32>(0x82A3F0, 0, {a1, a2, a3}); }
inline s32 function_82AF70(Word a1, Word a2, Word a3) { return call<s32>(0x82AF70, 0, {a1, a2, a3}); }
inline u32 function_82B4D0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_0082B4D0, 0x82B4D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_DestroyRangeRefPtr(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x82B5A0, self, edx_, {a1, a2}); }
inline s32 function_82BA50() { return callVia<s32>(k3_0082BA50, 0x82BA50, 0); }
inline u32 function_82C250(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x82C250, self, {a1, a2, a3}); }
inline u32 function_82C7C0(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x82C7C0, self, {a1, a2, a3}); }
inline s32 PowerupClass_Destroy(Word self) { return callVia<s32>(k3_008E67B0, 0x8E67B0, self); }
inline s32 PowerupClass_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008E79D0, 0x8E79D0, self, {a1}); }
}
}
