// xscene4a6830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene4a6830e_types.h"

namespace game::xscene4a6830e {
constexpr u32 kTable_MissionEntityLock = 0xCE7548;   // table of functions
namespace exe {
inline s32 CriticalSection_Create() { return call<s32>(0xBD1860, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_496110(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x496110, self, {a1, a2, a3, a4}); }
inline s32 function_499410(Word self, Word a1) { return call<s32>(0x499410, self, {a1}); }
inline s32 TrafficRecord_Destruct(Word self) { return call<s32>(0x49F910, self); }
inline s32 TrafficRecord_Copy(Word self, Word a1) { return call<s32>(0x49FA70, self, {a1}); }
inline UnitPathRuntime* ShipIdleActors_Construct(Word self, Word a1, Word a2) { return call<UnitPathRuntime*>(0x4A3610, self, {a1, a2}); }
inline UnitPathRuntime* UnitPathRuntime_Construct(Word self, Word a1, Word a2, Word a3) { return call<UnitPathRuntime*>(0x4A5470, self, {a1, a2, a3}); }
inline Object_9* function_4A5750(Word self, Word a1) { return call<Object_9*>(0x4A5750, self, {a1}); }
inline UnitPathRuntime* LandingLane_Construct(Word self, Word a1, Word a2, Word a3) { return call<UnitPathRuntime*>(0x4A66B0, self, {a1, a2, a3}); }
inline SoldierRegistryNode* SoldierRegistryNode_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<SoldierRegistryNode*>(0x4B01E0, self, {a1, a2, a3, a4, a5}); }
inline bool Math_SegmentCrossing2D_Float3(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<bool>(0x4B6720, self, edx_, {a1, a2, a3}); }
inline s32 STL_Tree_Inc_IntKey_N14(Word self) { return call<s32>(0x4B9F40, self); }
inline s32 STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return call<s32>(0x4BF370, self, {a1}); }
inline bool Math_SegmentCrossing2D(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<bool>(0x4F3730, self, edx_, {a1, a2, a3}); }
}
}
