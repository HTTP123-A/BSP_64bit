// xships748b30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships748b30e_types.h"

namespace game::xships748b30e {
constexpr u32 kTable_VehicleClassCFF790 = 0xCFF790;   // table of functions
constexpr u32 kTable_VehicleClassCFF790_ = 0xCFF78C;   // table of functions
constexpr u32 kText_ID = 0xCE59B4;   // "ID"
constexpr u32 kText_gameUnit = 0xCF8E4C;   // "gameUnit"
constexpr u32 kText_gazdi = 0xCFF398;   // "gazdi"
constexpr u32 kText_landFort = 0xCFF3A0;   // "_landFort"
constexpr u32 kText_section = 0xCFF390;   // "section"
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_43F8E0(Word self, Word a1) { return call<s32>(0x43F8E0, self, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, 0x4CC760, self, edx_, {a1, a2}); }
inline s32 SaveReader_ReadObserverRef(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007453C0, 0x7453C0, self, {a1, a2, a3}); }
inline s32 StationaryProp_Destruct(Word self, Word ebx_) { return callWith<s32>(0x748B70, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 UnitRepairZoneSlot_Load(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00809BC0, 0x809BC0, self, {a1, a2, a3}); }
inline s32 WeaponDirector_VisitEnables(Word self, Word a1) { return callVia<s32>(k3_00836510, 0x836510, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 Unit_ReadCommonLuaProperties(Word self) { return call<s32>(0x95E5B0, self); }
inline s32 VehicleClass_DestructBase(Word self) { return callVia<s32>(k3_0095F1C0, 0x95F1C0, self); }
}
}
