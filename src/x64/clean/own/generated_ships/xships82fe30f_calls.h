// xships82fe30f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships82fe30f_types.h"

namespace game::xships82fe30f {
constexpr u32 kText_bottomline = 0xD09A00;   // "bottomline"
constexpr u32 kText_debarkation = 0xD099F4;   // "debarkation"
constexpr u32 kText_deckline = 0xD09A0C;   // "deckline"
constexpr u32 kText_explosion = 0xD05A18;   // "explosion"
constexpr u32 kText_farviz = 0xD099C8;   // "farviz"
constexpr u32 kText_idle = 0xD099B8;   // "idle"
constexpr u32 kText_kemeny = 0xCFFD90;   // "kemeny"
constexpr u32 kText_orrhullam = 0xD099E8;   // "orrhullam"
constexpr u32 kText_path = 0xD099C0;   // "path"
constexpr u32 kText_shipcenter = 0xD099DC;   // "shipcenter"
constexpr u32 kText_wave = 0xD06560;   // "wave"
constexpr u32 kText_wave_stern = 0xD099D0;   // "wave_stern"
namespace exe {
inline s32 function_82C560_placed(Word self, Word a1, const void* arguments) { return callPlaced<s32>(0x82C560, {{&Cpu::ecx, self}}, {a1}, arguments); }
inline s32 ShipClass_ResizeIdleRecords_placed(Word self, const void* arguments) { return callPlaced<s32>(0x82F8E0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline s32 STL_inst(Word self, Word a1, Word a2) { return call<s32>(0x484270, self, {a1, a2}); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4D1510, self, {a1, a2, a3, a4}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
inline s32 PointGroup_CountPoints(Word self) { return callVia<s32>(k3_004FBA10, 0x4FBA10, self); }
inline s32 GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return call<s32>(0x718000, self, {a1, a2}); }
inline PointGroup* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<PointGroup*>(k3_00718870, 0x718870, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, 0x74D190, self, {a1}); }
inline s32 ShipIndexedPointArray_ReserveCapacity(Word self, Word a1) { return call<s32>(0x829180, self, {a1}); }
inline s32 function_82CA40(Word self, Word a1) { return call<s32>(0x82CA40, self, {a1}); }
inline s32 ShipClass_BuildBuoyancyElements(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082D040, 0x82D040, self, {a1, a2, a3}); }
inline s32 ShipClass_AppendModelType54Pointers_Provisional(Word self) { return callVia<s32>(k3_0082D700, 0x82D700, self); }
inline s32 ShipIdleRecord_Construct(Word self) { return callVia<s32>(k3_0082E1F0, 0x82E1F0, self); }
inline s32 function_82E990(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0082E990, 0x82E990, self, {a1, a2, a3, a4, a5}); }
inline s32 function_82F4E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0082F4E0, 0x82F4E0, self, {a1, a2, a3, a4, a5}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 VehicleClass_BindModelData(Word self) { return call<s32>(0x95F500, self); }
}
}
