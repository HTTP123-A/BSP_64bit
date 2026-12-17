// xaia2f6f0_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia2f6f0_lc1g_types.h"

namespace game::xaia2f6f0_lc1g {
constexpr u32 kText_NoEquip = game::exe::var::text::NoEquip;   // ", NoEquip"
constexpr u32 kText_autoGrouping = game::exe::var::text::autoGrouping_D23110;   // "autoGrouping: "
constexpr u32 kText_leader = game::exe::var::text::leader_D230E0;   // "leader: "
constexpr u32 kText_members = game::exe::var::text::members_D23104;   // "members: "
constexpr u32 kText_objectiveMembers = game::exe::var::text::objectiveMembers_D2314C;   // "objectiveMembers:"
constexpr u32 kText_off = game::exe::var::text::off;   // "off"
constexpr u32 kText_on = game::exe::var::text::on;   // "on"
constexpr u32 kText_party = game::exe::var::text::party_D230F8;   // " (party:"
constexpr u32 kText_player = game::exe::var::text::player_D230EC;   // "player: "
constexpr u32 kText_reconRatio = game::exe::var::text::reconRatio_D23128;   // "reconRatio: "
constexpr u32 kText_unitTypes = game::exe::var::text::unitTypes_D2313C;   // "unitTypes:"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D23148;   // " -"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D21D68;   // " : "
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D23138;   // "%%\n"
constexpr u32 kText_x___ = game::exe::var::rdata::rdata_D18C14;   // ")\n"
constexpr u32 kText_x____ = game::exe::var::rdata::rdata_CE42FC;   // ", "
inline s32* const table_E0B590 = &global<s32>(game::exe::var::ship::categoryNamed);
namespace exe {
inline String* AiCommand_DescribeString(Word self, Word a1) { return call<String*>(game::exe::fn::other::BSP_AiCommand_DescribeString, self, {a1}); }
inline float AiGroup_ReconRatio(Word self) { return callFloatVia(k3_00A2C3D0, game::exe::fn::other::BSP_AiGroup_ReconRatio, self); }
inline s32 AiGroup_CollectMembersInWorldSet(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2DEF0, game::exe::fn::other::BSP_AiGroup_CollectMembersInWorldSet, self, {a1, a2}); }
inline s32 AiGroup_CountUnitTypes(Word self, Word a1) { return callVia<s32>(k3_00A2E1E0, game::exe::fn::other::BSP_AiGroup_CountUnitTypes, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_3* NativeString_Assign(Word self, Word a1) { return callVia<Object_3*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline Object_4* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<Object_4*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline char* function_4C1630() { return callVia<char*>(k3_004C1630, game::exe::fn::other::fn_4C1630, 0); }
inline s32 function_57F4A0(Word self) { return callVia<s32>(k3_0057F4A0, game::exe::fn::other::fn_57F4A0, self); }
inline char* function_5827F0() { return callVia<char*>(k3_005827F0, game::exe::fn::other::fn_5827F0, 0); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058AD40, game::exe::fn::script::STL_MissionScalarTree_EraseRange_0058ad40, self, {a1, a2, a3, a4, a5}); }
inline Object_8* WeaponDirector_CurrentCommand(Word self) { return callVia<Object_8*>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline String* PlaneSquadron_LeaderFirstOrdnance(Word self) { return callVia<String*>(k3_007ED500, game::exe::fn::planes::BSP_PlaneSquadron_LeaderFirstOrdnance, self); }
}
}
