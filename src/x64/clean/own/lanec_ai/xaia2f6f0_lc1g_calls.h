// xaia2f6f0_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia2f6f0_lc1g_types.h"

namespace game::xaia2f6f0_lc1g {
constexpr u32 kText_NoEquip = 0xD230D4;   // ", NoEquip"
constexpr u32 kText_autoGrouping = 0xD23110;   // "autoGrouping: "
constexpr u32 kText_leader = 0xD230E0;   // "leader: "
constexpr u32 kText_members = 0xD23104;   // "members: "
constexpr u32 kText_objectiveMembers = 0xD2314C;   // "objectiveMembers:"
constexpr u32 kText_off = 0xD23120;   // "off"
constexpr u32 kText_on = 0xD23124;   // "on"
constexpr u32 kText_party = 0xD230F8;   // " (party:"
constexpr u32 kText_player = 0xD230EC;   // "player: "
constexpr u32 kText_reconRatio = 0xD23128;   // "reconRatio: "
constexpr u32 kText_unitTypes = 0xD2313C;   // "unitTypes:"
constexpr u32 kText_x = 0xD23148;   // " -"
constexpr u32 kText_x_ = 0xD21D68;   // " : "
constexpr u32 kText_x__ = 0xD23138;   // "%%\n"
constexpr u32 kText_x___ = 0xD18C14;   // ")\n"
constexpr u32 kText_x____ = 0xCE42FC;   // ", "
inline s32* const table_E0B590 = &global<s32>(0xE0B590);
namespace exe {
inline String* AiCommand_DescribeString(Word self, Word a1) { return call<String*>(0xA137D0, self, {a1}); }
inline float AiGroup_ReconRatio(Word self) { return callFloatVia(k3_00A2C3D0, 0xA2C3D0, self); }
inline s32 AiGroup_CollectMembersInWorldSet(Word self, Word a1, Word a2) { return call<s32>(0xA2DEF0, self, {a1, a2}); }
inline s32 AiGroup_CountUnitTypes(Word self, Word a1) { return callVia<s32>(k3_00A2E1E0, 0xA2E1E0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_3* NativeString_Assign(Word self, Word a1) { return callVia<Object_3*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline Object_4* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<Object_4*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline char* function_4C1630() { return call<char*>(0x4C1630, 0); }
inline s32 function_57F4A0(Word self) { return call<s32>(0x57F4A0, self); }
inline char* function_5827F0() { return call<char*>(0x5827F0, 0); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x58AD40, self, {a1, a2, a3, a4, a5}); }
inline Object_8* WeaponDirector_CurrentCommand(Word self) { return callVia<Object_8*>(k3_0071BE40, 0x71BE40, self); }
inline String* PlaneSquadron_LeaderFirstOrdnance(Word self) { return call<String*>(0x7ED500, self); }
}
}
