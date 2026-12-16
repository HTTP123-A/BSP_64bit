// xrender480690_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender480690_types.h"

namespace game::xrender480690 {

namespace exe {
inline s32 RenderStats_PushHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0xB133D0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 RenderStats_AdjustHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0xB137E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 RenderStats_PopHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0xB139C0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline bool RenderRecord_NameLess(Word self, Word a1) { return call<bool>(0xB0DAA0, self, {a1}); }
inline Object_20* SceneRenderer_FindStatsFilterName(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_00B105B0, 0xB105B0, self, {a1, a2}); }
inline s32 RendererRecord_Destroy(Word self) { return call<s32>(0xB10740, self); }
inline s32 MaterialRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B13070, 0xB13070, self, {a1}); }
inline s32 RendererRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00B13180, 0xB13180, self, {a1}); }
inline RendererRecord* MaterialRecords_AssignBackward(Word a1, Word a2, Word a3) { return call<RendererRecord*>(0xB13310, 0, {a1, a2, a3}); }
inline s32 MaterialRecord_Swap(Word self, Word edx_) { return callRegisters<s32>(0xB13350, self, edx_); }
inline s32 RenderStats_Med3(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB13790, self, edx_, {a1}); }
inline s32 RenderStats_Median(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB13BF0, self, edx_, {a1}); }
inline s32 RenderStats_MakeHeap(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xB13C90, self, edx_, {a1, a2}); }
inline s32 RenderStats_InsertionSort(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB13D00, self, edx_, {a1}); }
inline s32 RenderStats_UnguardedPartition(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB13F80, self, edx_, {a1}); }
inline s32 RenderStats_SortHeap(Word self, Word edx_) { return callRegisters<s32>(0xB14400, self, edx_); }
inline s32 RenderStats_SortRecords(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB148E0, self, edx_, {a1}); }
inline String* Effect_GetName(Word self) { return callVia<String*>(k3_00B172D0, 0xB172D0, self); }
inline s32 STL_PairVector_CopyConstruct(Word self, Word a1) { return call<s32>(0xB887D0, self, {a1}); }
inline Vec3* Plane_IntersectSegment(Word self, Word a1, Word a2, Word a3) { return call<Vec3*>(0xB999F0, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline Object_30* GameTuning_GetSingleton(Word self) { return call<Object_30*>(0x42E740, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 function_4B47E0() { return call<s32>(0x4B47E0, 0); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, 0x4C14C0, self); }
}
}
