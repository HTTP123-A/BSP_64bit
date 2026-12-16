// xnetwork468cd0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork468cd0_types.h"

namespace game::xnetwork468cd0 {
constexpr u32 kFunction_CDD6E0 = 0xCDD6E0;
constexpr u32 kImport_xlive_1 = 0xCE2708;   // import
constexpr u32 kImport_xlive_2 = 0xCE2704;   // import
constexpr u32 kImport_xlive_38 = 0xCE262C;   // import
constexpr u32 kImport_xlive_5297 = 0xCE2710;   // import
constexpr u32 kImport_xlive_5310 = 0xCE270C;   // import
constexpr u32 kImport_xlive_84 = 0xCE2700;   // import
constexpr u32 kTable_BotApproachLevelBomb = 0xD20204;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb_ = 0xD20200;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb__ = 0xD2015C;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb___ = 0xD201A0;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb____ = 0xD20140;   // table of functions
constexpr u32 kTable_BotApproachLevelBomb_____ = 0xD2011C;   // table of functions
constexpr u32 kTable_MetricsStaticPool = 0xD0127C;   // table of functions
constexpr u32 kTable_Shipyard = 0xD0B6A0;   // table of functions
constexpr u32 kTable_ShipyardStockRecord = 0xCF69A8;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_Alloc_at_startup_8dK = 0xD68824;   // "Alloc at startup:%8dK "
constexpr u32 kText_Phy_allocated_8dK = 0xD68810;   // "Phy allocated:%8dK"
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_s = 0xCEB484;   // "%s"
constexpr u32 kText_x = 0xD68840;   // "=========================================================================\n"
inline s32& g_E1AEE0 = global<s32>(0xE1AEE0);
inline u8& g_F1AF20 = global<u8>(0xF1AF20);
inline Ref<Object_1>& g_109CEFC = global<Ref<Object_1>>(0x109CEFC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 BotTaskLevelBomb_RegisterStateNames(Word self) { return callVia<s32>(k3_009B42D0, 0x9B42D0, self); }
inline s32 BotApproachLevelBomb_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B44F0, 0x9B44F0, self, {a1, a2}); }
inline s32 BotStateLevelBombAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009B49B0, 0x9B49B0, self, {a1}); }
inline s32 BotStateLevelBombMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009B6C10, 0x9B6C10, self, {a1, a2, a3, a4, a5}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline bool function_A51D40() { return call<bool>(0xA51D40, 0); }
inline s32 function_A51EE0(Word a1) { return call<s32>(0xA51EE0, 0, {a1}); }
inline s32 function_A53330(Word self, Word a1) { return call<s32>(0xA53330, self, {a1}); }
inline s32 function_A54010(Word self, Word a1, Word a2) { return call<s32>(0xA54010, self, {a1, a2}); }
inline s32 markroot(Word ebx_, Word edi_) { return callWith<s32>(0xA6CC30, {{&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 singlestep(Word eax_) { return callWith<s32>(0xA6CDE0, {{&Cpu::eax, eax_}}, {}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_17* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_17*>(k3_00411700, 0x411700, self, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_MapNativeStringPtr_LowerBound(Word self, Word a1) { return call<s32>(0x468140, self, {a1}); }
inline s32 function_47BE60(Word self) { return call<s32>(0x47BE60, self); }
inline Object_17* function_47C680(Word self) { return call<Object_17*>(0x47C680, self); }
inline Object_17* function_47C6A0(Word self) { return call<Object_17*>(0x47C6A0, self); }
inline s32 function_47C6E0(Word self, Word a1) { return call<s32>(0x47C6E0, self, {a1}); }
inline s32 Record54_Copy(Word self, Word a1) { return callVia<s32>(k3_0047D250, 0x47D250, self, {a1}); }
inline s32 function_47D750(Word self) { return call<s32>(0x47D750, self); }
inline s32 function_47EB20(Word self) { return callVia<s32>(k3_0047EB20, 0x47EB20, self); }
inline s32 function_481ED0(Word self, Word a1) { return call<s32>(0x481ED0, self, {a1}); }
inline s32 function_4841F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004841F0, 0x4841F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_486950(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486950, 0x486950, 0, {a1, a2, a3}); }
inline s32 function_489490(Word a1, Word a2, Word a3) { return call<s32>(0x489490, 0, {a1, a2, a3}); }
inline s32 function_48D330(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048D330, 0x48D330, self, {a1, a2, a3}); }
inline s32 function_48E6A0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x48E6A0, self, {a1, a2, a3}); }
inline s32 function_490400() { return callVia<s32>(k3_00490400, 0x490400, 0); }
inline s32 STL_inst(Word a1, Word a2, Word a3) { return call<s32>(0x751150, 0, {a1, a2, a3}); }
inline s32 function_8484A0(Word self, Word a1) { return callVia<s32>(k3_008484A0, 0x8484A0, self, {a1}); }
}
}
