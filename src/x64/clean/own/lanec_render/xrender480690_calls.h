// xrender480690_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender480690_types.h"

namespace game::xrender480690 {

namespace exe {
inline s32 RenderStats_PushHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::render::BSP_RenderStats_PushHeap, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 RenderStats_AdjustHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::render::BSP_RenderStats_AdjustHeap, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 RenderStats_PopHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::render::BSP_RenderStats_PopHeap, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline bool RenderRecord_NameLess(Word self, Word a1) { return callVia<bool>(k3_00B0DAA0, game::exe::fn::render::BSP_RenderRecord_NameLess, self, {a1}); }
inline Object_20* SceneRenderer_FindStatsFilterName(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_00B105B0, game::exe::fn::render::BSP_SceneRenderer_FindStatsFilterName, self, {a1, a2}); }
inline s32 RendererRecord_Destroy(Word self) { return callVia<s32>(k3_00B10740, game::exe::fn::render::BSP_RendererRecord_Destroy, self); }
inline s32 MaterialRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B13070, game::exe::fn::render::BSP_MaterialRecord_CopyConstruct, self, {a1}); }
inline s32 RendererRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00B13180, game::exe::fn::render::BSP_RendererRecord_Assign, self, {a1}); }
inline RendererRecord* MaterialRecords_AssignBackward(Word a1, Word a2, Word a3) { return callVia<RendererRecord*>(k3_00B13310, game::exe::fn::render::BSP_MaterialRecords_AssignBackward, 0, {a1, a2, a3}); }
inline s32 MaterialRecord_Swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B13350, game::exe::fn::render::BSP_MaterialRecord_Swap, self, edx_); }
inline s32 RenderStats_Med3(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B13790, game::exe::fn::render::BSP_RenderStats_Med3, self, edx_, {a1}); }
inline s32 RenderStats_Median(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B13BF0, game::exe::fn::render::BSP_RenderStats_Median, self, edx_, {a1}); }
inline s32 RenderStats_MakeHeap(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00B13C90, game::exe::fn::render::BSP_RenderStats_MakeHeap, self, edx_, {a1, a2}); }
inline s32 RenderStats_InsertionSort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B13D00, game::exe::fn::render::BSP_RenderStats_InsertionSort, self, edx_, {a1}); }
inline s32 RenderStats_UnguardedPartition(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B13F80, game::exe::fn::render::BSP_RenderStats_UnguardedPartition, self, edx_, {a1}); }
inline s32 RenderStats_SortHeap(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B14400, game::exe::fn::render::BSP_RenderStats_SortHeap, self, edx_); }
inline s32 RenderStats_SortRecords(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B148E0, game::exe::fn::render::BSP_RenderStats_SortRecords, self, edx_, {a1}); }
inline String* Effect_GetName(Word self) { return callVia<String*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline s32 STL_PairVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B887D0, game::exe::fn::other::STL_PairVector_CopyConstruct, self, {a1}); }
inline Vec3* Plane_IntersectSegment(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_00B999F0, game::exe::fn::planes::BSP_Plane_IntersectSegment, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline Object_30* GameTuning_GetSingleton(Word self) { return callVia<Object_30*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 function_4B47E0() { return callVia<s32>(k3_004B47E0, game::exe::fn::render::fn_4B47E0, 0); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, self); }
}
}
