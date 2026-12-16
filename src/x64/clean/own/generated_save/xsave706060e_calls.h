// xsave706060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave706060e_types.h"

namespace game::xsave706060e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_EntityPathSource = 0xD0534C;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_VoiceLine = 0xCF0DD0;   // table of functions
constexpr u32 kText_Om = 0xD06860;   // "Om"
constexpr u32 kText_Turbo = 0xD06858;   // "Turbo"
constexpr u32 kText_airBase = 0xCF88BC;   // "_airBase"
constexpr u32 kText_convoyID = 0xCFFD74;   // "convoyID"
constexpr u32 kText_convoyPosition = 0xCFFD64;   // "convoyPosition"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_gyorsPartraszallas = 0xCFF974;   // "gyorsPartraszallas"
constexpr u32 kText_horgony = 0xCFF998;   // "horgony"
constexpr u32 kText_horgonyMatrix = 0xCFF91C;   // "horgonyMatrix"
constexpr u32 kText_horgonyPont = 0xCFF92C;   // "horgonyPont"
constexpr u32 kText_landVehicle = 0xCFFD80;   // "_landVehicle"
constexpr u32 kText_landingship = 0xCFF9A8;   // "_landingship"
constexpr u32 kText_lastTalaj = 0xCFF948;   // "lastTalaj"
constexpr u32 kText_motherShip = 0xD01884;   // "_motherShip"
constexpr u32 kText_msg = 0xCE4AD8;   // "msg"
constexpr u32 kText_nyitva = 0xCFF9A0;   // "nyitva"
constexpr u32 kText_nyitzarTimer = 0xCFF938;   // "nyitzarTimer"
constexpr u32 kText_partraszallas = 0xCFF988;   // "partraszallas"
constexpr u32 kText_partraszalltunk = 0xCFF964;   // "partraszalltunk"
constexpr u32 kText_rampaElfordulas = 0xCFF954;   // "rampaElfordulas"
constexpr u32 kText_simple = 0xD05344;   // "simple"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
constexpr u32 kText_whoSaysThat = 0xCFD2E8;   // "whoSaysThat"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline s32& g_10904D8 = global<s32>(0x10904D8);
namespace exe {
inline s32 PakArchiveRegistry_Ctor(Word self) { return callVia<s32>(k3_00BB4FB0, 0xBB4FB0, self); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline u32 STL_CheckedVector12_Size(Word self) { return call<u32>(0x415290, self); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x42D2E0, self, edx_, {a1, a2}); }
inline s32 AirOpsBlock_DeclareLuaProperties(Word self, Word a1) { return call<s32>(0x6C19D0, self, {a1}); }
inline s32 MessageRecord_ResolveNamed(Word self, Word a1, Word a2) { return call<s32>(0x705E00, self, {a1, a2}); }
inline Object_23* OwnedPointsPathSource_ConstructEmpty(Word self) { return callVia<Object_23*>(k3_007B2D80, 0x7B2D80, self); }
inline s32 PlaneStateRecord_Copy(Word self, Word a1) { return callVia<s32>(k3_007BAA80, 0x7BAA80, self, {a1}); }
inline Object_30* PlaneStateRecord_GetOrCreate(Word a1) { return callVia<Object_30*>(k3_007C2810, 0x7C2810, 0, {a1}); }
inline s32 PlaneFlightController_WriteStateRecord(Word self, Word a1) { return call<s32>(0x7D8330, self, {a1}); }
inline s32 ShipUnit_DescribeState(Word self, Word a1) { return call<s32>(0x818340, self, {a1}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return call<s32>(0x95BB10, self, {a1}); }
}
}
