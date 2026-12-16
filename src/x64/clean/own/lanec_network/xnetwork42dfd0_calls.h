// xnetwork42dfd0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork42dfd0_types.h"

namespace game::xnetwork42dfd0 {
constexpr u32 kImport_xlive_71 = 0xCE2654;   // import
constexpr u32 kImport_xlive_78 = 0xCE2658;   // import
constexpr u32 kTable_BomberViewCamera = 0xCEC5F0;   // table of functions
constexpr u32 kTable_BomberViewCamera_ = 0xCEC5D8;   // table of functions
constexpr u32 kTable_BomberViewCamera__ = 0xCEC5D0;   // table of functions
constexpr u32 kTable_BomberViewCamera___ = 0xCEC5B8;   // table of functions
constexpr u32 kTable_ShipyardStockRecord = 0xCF69A8;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_40>& g_E198C4 = global<Ref<Object_40>>(0xE198C4);
namespace exe {
inline ShipCamera* operator_new(Word a1) { return call<ShipCamera*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 ShipCamera_CopyState(Word self, Word a1) { return callVia<s32>(k3_0042DC20, 0x42DC20, self, {a1}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, 0x42F650, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline s32 ShipCamera_ConstructBase(Word self) { return callVia<s32>(k3_00519290, 0x519290, self); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return call<s32>(0x51E730, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return call<s32>(0x51E8E0, self); }
inline s32 function_57F5F0(Word self) { return call<s32>(0x57F5F0, self); }
inline Object_53* function_659B40() { return call<Object_53*>(0x659B40, 0); }
inline Object_12* function_659BE0(Word a1, Word a2, Word a3) { return call<Object_12*>(0x659BE0, 0, {a1, a2, a3}); }
inline Object_28* STL_Tree_Find(Word self, Word a1, Word a2) { return call<Object_28*>(0x65CD40, self, {a1, a2}); }
inline s32 function_662FB0(Word self, Word a1) { return call<s32>(0x662FB0, self, {a1}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_665040(Word self, Word a1) { return call<s32>(0x665040, self, {a1}); }
inline Object_58* function_66E770(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_58*>(k3_0066E770, 0x66E770, self, {a1, a2, a3, a4}); }
inline Object_1* function_6876D0(Word self) { return call<Object_1*>(0x6876D0, self); }
inline Object_1* function_687BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_1*>(0x687BD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_687D80(Word a1, Word a2, Word a3) { return call<s32>(0x687D80, 0, {a1, a2, a3}); }
inline s32 function_687FA0(Word a1, Word a2, Word a3) { return call<s32>(0x687FA0, 0, {a1, a2, a3}); }
inline Object_1* function_6880A0(Word self, Word a1, Word a2, Word a3) { return call<Object_1*>(0x6880A0, self, {a1, a2, a3}); }
inline Object_1* function_688190(Word self, Word a1, Word a2, Word a3) { return call<Object_1*>(0x688190, self, {a1, a2, a3}); }
inline s32 function_688310() { return callVia<s32>(k3_00688310, 0x688310, 0); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 function_8484A0(Word self, Word a1) { return callVia<s32>(k3_008484A0, 0x8484A0, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
}
}
