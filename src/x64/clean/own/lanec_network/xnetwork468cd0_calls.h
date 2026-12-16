// xnetwork468cd0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork468cd0_types.h"

namespace game::xnetwork468cd0 {
constexpr u32 kFunction_CDD6E0 = game::exe::fn::other::fn_CDD6E0;
constexpr u32 kImport_xlive_1 = game::exe::var::import::xlive_ordinal_1;   // import
constexpr u32 kImport_xlive_2 = game::exe::var::import::xlive_ordinal_2;   // import
constexpr u32 kImport_xlive_38 = game::exe::var::import::xlive_ordinal_38;   // import
constexpr u32 kImport_xlive_5297 = game::exe::var::import::xlive_ordinal_5297;   // import
constexpr u32 kImport_xlive_5310 = game::exe::var::import::xlive_ordinal_5310;   // import
constexpr u32 kImport_xlive_84 = game::exe::var::import::xlive_ordinal_84;   // import
constexpr u32 kTable_BotApproachLevelBomb = game::exe::var::rdata::rdata_D20204;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb_ = game::exe::var::rdata::rdata_D20200;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb__ = game::exe::var::rdata::rdata_D2015C;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb___ = game::exe::var::rdata::rdata_D201A0;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb____ = game::exe::var::rdata::rdata_D20140;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb_____ = game::exe::var::rdata::rdata_D2011C;   // table of functions
constexpr u32 kTable_MetricsStaticPool = game::exe::var::rdata::rdata_D0127C;   // table of functions
constexpr u32 kTable_Shipyard = game::exe::var::rdata::rdata_D0B6A0;   // table of functions
constexpr u32 kTable_ShipyardStockRecord = game::exe::var::rdata::rdata_CF69A8;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_Alloc_at_startup_8dK = game::exe::var::text::Alloc_at_startup_8dK;   // "Alloc at startup:%8dK "
constexpr u32 kText_Phy_allocated_8dK = game::exe::var::text::Phy_allocated_8dK;   // "Phy allocated:%8dK"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_s = game::exe::var::rdata::rdata_CEB484;   // "%s"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D68840;   // "=========================================================================\n"
inline s32& g_E1AEE0 = global<s32>(game::exe::var::data::data_E1AEE0);
inline u8& g_F1AF20 = global<u8>(game::exe::var::data::data_F1AF20);
inline Ref<Object_1>& g_109CEFC = global<Ref<Object_1>>(game::exe::var::data::data_109CEFC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 BotTaskLevelBomb_RegisterStateNames(Word self) { return callVia<s32>(k3_009B42D0, game::exe::fn::weapons::BSP_BotTaskLevelBomb_RegisterStateNames, self); }
inline s32 BotApproachLevelBomb_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B44F0, game::exe::fn::weapons::BSP_BotApproachLevelBomb_ConstructBase, self, {a1, a2}); }
inline s32 BotStateLevelBombAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009B49B0, game::exe::fn::weapons::BSP_BotStateLevelBombAttackRun_Construct, self, {a1}); }
inline s32 BotStateLevelBombMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009B6C10, game::exe::fn::weapons::BSP_BotStateLevelBombMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline bool function_A51D40() { return call<bool>(game::exe::fn::other::fn_A51D40, 0); }
inline s32 function_A51EE0(Word a1) { return call<s32>(game::exe::fn::other::fn_A51EE0, 0, {a1}); }
inline s32 function_A53330(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_A53330, self, {a1}); }
inline s32 function_A54010(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_A54010, self, {a1, a2}); }
inline s32 markroot(Word ebx_, Word edi_) { return callWith<s32>(game::exe::fn::other::markroot, {{&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 singlestep(Word eax_) { return callWith<s32>(game::exe::fn::other::singlestep, {{&Cpu::eax, eax_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_17* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_17*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_MapNativeStringPtr_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00468140, game::exe::fn::other::STL_MapNativeStringPtr_LowerBound, self, {a1}); }
inline s32 function_47BE60(Word self) { return callVia<s32>(k3_0047BE60, game::exe::fn::other::fn_47BE60, self); }
inline Object_17* function_47C680(Word self) { return callVia<Object_17*>(k3_0047C680, game::exe::fn::other::fn_47C680, self); }
inline Object_17* function_47C6A0(Word self) { return callVia<Object_17*>(k3_0047C6A0, game::exe::fn::other::fn_47C6A0, self); }
inline s32 function_47C6E0(Word self, Word a1) { return callVia<s32>(k3_0047C6E0, game::exe::fn::other::fn_47C6E0, self, {a1}); }
inline s32 Record54_Copy(Word self, Word a1) { return callVia<s32>(k3_0047D250, game::exe::fn::other::BSP_Record54_Copy, self, {a1}); }
inline s32 function_47D750(Word self) { return callVia<s32>(k3_0047D750, game::exe::fn::other::fn_47D750, self); }
inline s32 function_47EB20(Word self) { return callVia<s32>(k3_0047EB20, game::exe::fn::effects::fn_47EB20, self); }
inline s32 function_481ED0(Word self, Word a1) { return callVia<s32>(k3_00481ED0, game::exe::fn::other::fn_481ED0, self, {a1}); }
inline s32 function_4841F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004841F0, game::exe::fn::effects::fn_4841F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_486950(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486950, game::exe::fn::effects::fn_486950, 0, {a1, a2, a3}); }
inline s32 function_489490(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00489490, game::exe::fn::other::fn_489490, 0, {a1, a2, a3}); }
inline s32 function_48D330(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048D330, game::exe::fn::effects::fn_48D330, self, {a1, a2, a3}); }
inline s32 function_48E6A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048E6A0, game::exe::fn::other::fn_48E6A0, self, {a1, a2, a3}); }
inline s32 function_490400() { return callVia<s32>(k3_00490400, game::exe::fn::effects::fn_490400, 0); }
inline s32 STL_inst(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00751150, game::exe::fn::other::STL_inst_00751150, 0, {a1, a2, a3}); }
inline s32 function_8484A0(Word self, Word a1) { return callVia<s32>(k3_008484A0, game::exe::fn::ships::fn_8484A0, self, {a1}); }
}
}
