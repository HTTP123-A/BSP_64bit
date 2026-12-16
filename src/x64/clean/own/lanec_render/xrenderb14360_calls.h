// xrenderb14360_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb14360_types.h"

namespace game::xrenderb14360 {

namespace exe {
inline s32 MaterialRecordVector_Size(Word self) { return call<s32>(0xB0D230, self); }
inline MaterialRecords* MaterialRecords_Allocate(Word self) { return callVia<MaterialRecords*>(k3_00B0D3B0, 0xB0D3B0, self); }
inline s32 RendererRecord_Destroy(Word self) { return call<s32>(0xB10740, self); }
inline s32 MaterialRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B13070, 0xB13070, self, {a1}); }
inline s32 STL_xlen_throw() { return call<s32>(0xB135C0, 0); }
inline MaterialRecords* MaterialRecords_CopyConstruct(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<MaterialRecords*>(0xB13920, self, edx_, {a1, a2, a3, a4}); }
inline s32 MaterialRecords_FillAssign(Word a1, Word a2, Word a3) { return call<s32>(0xB13AD0, 0, {a1, a2, a3}); }
inline s32 MaterialRecords_FillConstruct(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB13B00, self, edx_, {a1, a2, a3, a4}); }
inline s32 MaterialRecords_AssignBackwardHeadWrapper(Word a1, Word a2, Word a3) { return call<s32>(0xB13F50, 0, {a1, a2, a3}); }
inline MaterialRecords* MaterialRecords_FillConstructEnd(Word self, Word a1, Word a2, Word a3) { return call<MaterialRecords*>(0xB14360, self, {a1, a2, a3}); }
inline s32 MaterialRecords_DestroyRange(Word a1, Word a2) { return call<s32>(0xB143A0, 0, {a1, a2}); }
inline MaterialRecords* MaterialRecords_CopyConstructEnd(Word self, Word a1, Word a2, Word a3) { return call<MaterialRecords*>(0xB14550, self, {a1, a2, a3}); }
inline s32 MaterialRecordVector_InsertCopies(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB145E0, self, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
