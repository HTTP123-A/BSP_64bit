// xrenderb14360_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb14360_types.h"

namespace game::xrenderb14360 {

namespace exe {
inline s32 MaterialRecordVector_Size(Word self) { return callVia<s32>(k3_00B0D230, game::exe::fn::render::BSP_MaterialRecordVector_Size, self); }
inline MaterialRecords* MaterialRecords_Allocate(Word self) { return callVia<MaterialRecords*>(k3_00B0D3B0, game::exe::fn::render::BSP_MaterialRecords_Allocate, self); }
inline s32 RendererRecord_Destroy(Word self) { return callVia<s32>(k3_00B10740, game::exe::fn::render::BSP_RendererRecord_Destroy, self); }
inline s32 MaterialRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B13070, game::exe::fn::render::BSP_MaterialRecord_CopyConstruct, self, {a1}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00B135C0, game::exe::fn::other::STL_xlen_throw_00b135c0, 0); }
inline MaterialRecords* MaterialRecords_CopyConstruct(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<MaterialRecords*>(k3_00B13920, game::exe::fn::render::BSP_MaterialRecords_CopyConstruct, self, edx_, {a1, a2, a3, a4}); }
inline s32 MaterialRecords_FillAssign(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B13AD0, game::exe::fn::render::BSP_MaterialRecords_FillAssign, 0, {a1, a2, a3}); }
inline s32 MaterialRecords_FillConstruct(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B13B00, game::exe::fn::render::BSP_MaterialRecords_FillConstruct, self, edx_, {a1, a2, a3, a4}); }
inline s32 MaterialRecords_AssignBackwardHeadWrapper(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B13F50, game::exe::fn::render::BSP_MaterialRecords_AssignBackwardHeadWrapper, 0, {a1, a2, a3}); }
inline MaterialRecords* MaterialRecords_FillConstructEnd(Word self, Word a1, Word a2, Word a3) { return callVia<MaterialRecords*>(k3_00B14360, game::exe::fn::render::BSP_MaterialRecords_FillConstructEnd, self, {a1, a2, a3}); }
inline s32 MaterialRecords_DestroyRange(Word a1, Word a2) { return callVia<s32>(k3_00B143A0, game::exe::fn::render::BSP_MaterialRecords_DestroyRange, 0, {a1, a2}); }
inline MaterialRecords* MaterialRecords_CopyConstructEnd(Word self, Word a1, Word a2, Word a3) { return callVia<MaterialRecords*>(k3_00B14550, game::exe::fn::render::BSP_MaterialRecords_CopyConstructEnd, self, {a1, a2, a3}); }
inline s32 MaterialRecordVector_InsertCopies(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B145E0, game::exe::fn::render::BSP_MaterialRecordVector_InsertCopies, self, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
