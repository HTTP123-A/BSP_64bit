// xsound472ff0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound472ff0_types.h"

namespace game::xsound472ff0 {
constexpr u32 kImport_xlive_5215 = game::exe::var::import::xlive_ordinal_5215;   // import
constexpr u32 kImport_xlive_5365 = game::exe::var::import::xlive_ordinal_5365;   // import
constexpr u32 kTable_BulletVisualClass = game::exe::var::rdata::rdata_CE5CB4;   // table of functions
constexpr u32 kTable_Shipyard = game::exe::var::rdata::rdata_D0B6A0;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, game::exe::fn::other::NamedClassBase_Construct_00489E60, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 function_4D1CE0(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D1CE0, game::exe::fn::ships::fn_4D1CE0, self, {a1, a2}); }
inline s32 function_541250(Word self) { return callVia<s32>(k3_00541250, game::exe::fn::ships::fn_541250, self); }
inline s32 function_6534C0(Word self) { return callVia<s32>(k3_006534C0, game::exe::fn::other::fn_6534C0, self); }
inline s32 UnitSlotEntry_Destroy(Word self) { return callVia<s32>(k3_0065BB00, game::exe::fn::other::BSP_UnitSlotEntry_Destroy, self); }
inline s32 STL_Copy_LegacySboString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00664030, game::exe::fn::other::STL_Copy_LegacySboString_00664030, 0, {a1, a2, a3}); }
inline bool STL_Vector_Buy(Word self, Word a1) { return callVia<bool>(k3_00664120, game::exe::fn::other::STL_Vector_Buy_00664120, self, {a1}); }
inline s32 STL_TagDispatch(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00664940, game::exe::fn::other::STL_TagDispatch_00664940, 0, {a1, a2, a3}); }
inline s32 function_665CC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00665CC0, game::exe::fn::ships::fn_665CC0, 0, {a1, a2, a3}); }
inline s32 function_665CF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00665CF0, game::exe::fn::other::fn_665CF0, self, {a1, a2, a3}); }
inline s32 function_669490(Word self) { return callVia<s32>(k3_00669490, game::exe::fn::ships::fn_669490, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 function_749830(Word self) { return callVia<s32>(k3_00749830, game::exe::fn::other::fn_749830, self); }
inline s32 function_7499B0(Word self) { return callVia<s32>(k3_007499B0, game::exe::fn::ships::fn_7499B0, self); }
inline s32 function_74A160(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0074A160, game::exe::fn::ships::fn_74A160, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Fill4C(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0074A760, game::exe::fn::other::STL_Fill4C_0074a760, 0, {a1, a2, a3}); }
inline s32 function_74ACF0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0074ACF0, game::exe::fn::ships::fn_74ACF0, self, {a1, a2, a3}); }
inline s32 function_74AD30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0074AD30, game::exe::fn::other::fn_74AD30, 0, {a1, a2, a3}); }
inline s32 function_74AF20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0074AF20, game::exe::fn::other::fn_74AF20, self, {a1, a2, a3}); }
inline s32 function_74B6C0() { return callVia<s32>(k3_0074B6C0, game::exe::fn::ships::fn_74B6C0, 0); }
inline s32 function_843080(Word self) { return callVia<s32>(k3_00843080, game::exe::fn::ships::fn_843080, self); }
inline s32 function_8430E0(Word self) { return callVia<s32>(k3_008430E0, game::exe::fn::ships::fn_8430E0, self); }
inline s32 STL_UninitializedCopyShipyardHangars(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00844040, game::exe::fn::ships::STL_UninitializedCopyShipyardHangars_00844040, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_FillShipyardHangars(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008444A0, game::exe::fn::ships::STL_FillShipyardHangars_008444A0, 0, {a1, a2, a3}); }
inline s32 function_844980(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00844980, game::exe::fn::other::fn_844980, 0, {a1, a2, a3}); }
inline s32 function_8459C0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008459C0, game::exe::fn::ships::fn_8459C0, self, {a1, a2, a3}); }
inline s32 STL_DestroyRangeShipyardHangars(Word a1, Word a2) { return callVia<s32>(k3_00845A30, game::exe::fn::ships::STL_DestroyRangeShipyardHangars_00845A30, 0, {a1, a2}); }
inline s32 STL_DestroyRangeShipyardSlots(Word a1, Word a2) { return callVia<s32>(k3_00845A60, game::exe::fn::ships::STL_DestroyRangeShipyardSlots_00845A60, 0, {a1, a2}); }
inline s32 function_846940(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00846940, game::exe::fn::other::fn_846940, self, {a1, a2, a3}); }
inline s32 ShipyardSlot_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00846970, game::exe::fn::ships::BSP_ShipyardSlot_CopyConstruct, self, {a1}); }
inline s32 function_847130() { return callVia<s32>(k3_00847130, game::exe::fn::ships::fn_847130, 0); }
inline s32 function_8471A0() { return callVia<s32>(k3_008471A0, game::exe::fn::ships::fn_8471A0, 0); }
inline s32 STL_UninitializedCopyShipyardSlots(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(game::exe::fn::ships::STL_UninitializedCopyShipyardSlots_00847570, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_FillShipyardSlots(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00847B50, game::exe::fn::ships::STL_FillShipyardSlots_00847B50, 0, {a1, a2, a3}); }
inline s32 function_8481E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008481E0, game::exe::fn::ships::fn_8481E0, self, {a1, a2, a3}); }
inline s32 function_848290(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00848290, game::exe::fn::other::fn_848290, 0, {a1, a2, a3}); }
inline s32 function_8485C0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008485C0, game::exe::fn::other::fn_8485C0, self, {a1, a2, a3}); }
}
}
