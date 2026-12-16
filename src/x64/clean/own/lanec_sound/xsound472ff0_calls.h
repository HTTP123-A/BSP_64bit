// xsound472ff0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound472ff0_types.h"

namespace game::xsound472ff0 {
constexpr u32 kImport_xlive_5215 = 0xCE265C;   // import
constexpr u32 kImport_xlive_5365 = 0xCE2660;   // import
constexpr u32 kTable_BulletVisualClass = 0xCE5CB4;   // table of functions
constexpr u32 kTable_Shipyard = 0xD0B6A0;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, 0x489E60, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 function_4D1CE0(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D1CE0, 0x4D1CE0, self, {a1, a2}); }
inline s32 function_541250(Word self) { return call<s32>(0x541250, self); }
inline s32 function_6534C0(Word self) { return call<s32>(0x6534C0, self); }
inline s32 UnitSlotEntry_Destroy(Word self) { return callVia<s32>(k3_0065BB00, 0x65BB00, self); }
inline s32 STL_Copy_LegacySboString(Word a1, Word a2, Word a3) { return call<s32>(0x664030, 0, {a1, a2, a3}); }
inline bool STL_Vector_Buy(Word self, Word a1) { return call<bool>(0x664120, self, {a1}); }
inline s32 STL_TagDispatch(Word a1, Word a2, Word a3) { return call<s32>(0x664940, 0, {a1, a2, a3}); }
inline s32 function_665CC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00665CC0, 0x665CC0, 0, {a1, a2, a3}); }
inline s32 function_665CF0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x665CF0, self, {a1, a2, a3}); }
inline s32 function_669490(Word self) { return callVia<s32>(k3_00669490, 0x669490, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 function_749830(Word self) { return call<s32>(0x749830, self); }
inline s32 function_7499B0(Word self) { return call<s32>(0x7499B0, self); }
inline s32 function_74A160(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0074A160, 0x74A160, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Fill4C(Word a1, Word a2, Word a3) { return call<s32>(0x74A760, 0, {a1, a2, a3}); }
inline s32 function_74ACF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0074ACF0, 0x74ACF0, self, {a1, a2, a3}); }
inline s32 function_74AD30(Word a1, Word a2, Word a3) { return call<s32>(0x74AD30, 0, {a1, a2, a3}); }
inline s32 function_74AF20(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x74AF20, self, {a1, a2, a3}); }
inline s32 function_74B6C0() { return callVia<s32>(k3_0074B6C0, 0x74B6C0, 0); }
inline s32 function_843080(Word self) { return call<s32>(0x843080, self); }
inline s32 function_8430E0(Word self) { return call<s32>(0x8430E0, self); }
inline s32 STL_UninitializedCopyShipyardHangars(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x844040, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_FillShipyardHangars(Word a1, Word a2, Word a3) { return call<s32>(0x8444A0, 0, {a1, a2, a3}); }
inline s32 function_844980(Word a1, Word a2, Word a3) { return call<s32>(0x844980, 0, {a1, a2, a3}); }
inline s32 function_8459C0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008459C0, 0x8459C0, self, {a1, a2, a3}); }
inline s32 STL_DestroyRangeShipyardHangars(Word a1, Word a2) { return call<s32>(0x845A30, 0, {a1, a2}); }
inline s32 STL_DestroyRangeShipyardSlots(Word a1, Word a2) { return call<s32>(0x845A60, 0, {a1, a2}); }
inline s32 function_846940(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x846940, self, {a1, a2, a3}); }
inline s32 ShipyardSlot_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00846970, 0x846970, self, {a1}); }
inline s32 function_847130() { return callVia<s32>(k3_00847130, 0x847130, 0); }
inline s32 function_8471A0() { return callVia<s32>(k3_008471A0, 0x8471A0, 0); }
inline s32 STL_UninitializedCopyShipyardSlots(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x847570, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_FillShipyardSlots(Word a1, Word a2, Word a3) { return call<s32>(0x847B50, 0, {a1, a2, a3}); }
inline s32 function_8481E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008481E0, 0x8481E0, self, {a1, a2, a3}); }
inline s32 function_848290(Word a1, Word a2, Word a3) { return call<s32>(0x848290, 0, {a1, a2, a3}); }
inline s32 function_8485C0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x8485C0, self, {a1, a2, a3}); }
}
}
