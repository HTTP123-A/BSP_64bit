// xsave706060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave706060e_types.h"

namespace game::xsave706060e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_EntityPathSource = game::exe::var::rdata::rdata_D0534C;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_VoiceLine = game::exe::vtable::Clip;   // table of functions
constexpr u32 kText_Om = game::exe::var::text::Om;   // "Om"
constexpr u32 kText_Turbo = game::exe::var::text::Turbo;   // "Turbo"
constexpr u32 kText_airBase = game::exe::var::text::airBase;   // "_airBase"
constexpr u32 kText_convoyID = game::exe::var::text::convoyID;   // "convoyID"
constexpr u32 kText_convoyPosition = game::exe::var::text::convoyPosition;   // "convoyPosition"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_gyorsPartraszallas = game::exe::var::text::gyorsPartraszallas;   // "gyorsPartraszallas"
constexpr u32 kText_horgony = game::exe::var::text::horgony;   // "horgony"
constexpr u32 kText_horgonyMatrix = game::exe::var::text::horgonyMatrix;   // "horgonyMatrix"
constexpr u32 kText_horgonyPont = game::exe::var::text::horgonyPont;   // "horgonyPont"
constexpr u32 kText_landVehicle = game::exe::var::text::landVehicle;   // "_landVehicle"
constexpr u32 kText_landingship = game::exe::var::text::landingship;   // "_landingship"
constexpr u32 kText_lastTalaj = game::exe::var::text::lastTalaj;   // "lastTalaj"
constexpr u32 kText_motherShip = game::exe::var::text::motherShip;   // "_motherShip"
constexpr u32 kText_msg = game::exe::var::text::msg;   // "msg"
constexpr u32 kText_nyitva = game::exe::var::text::nyitva;   // "nyitva"
constexpr u32 kText_nyitzarTimer = game::exe::var::text::nyitzarTimer;   // "nyitzarTimer"
constexpr u32 kText_partraszallas = game::exe::var::text::partraszallas;   // "partraszallas"
constexpr u32 kText_partraszalltunk = game::exe::var::text::partraszalltunk;   // "partraszalltunk"
constexpr u32 kText_rampaElfordulas = game::exe::var::text::rampaElfordulas;   // "rampaElfordulas"
constexpr u32 kText_simple = game::exe::var::text::simple;   // "simple"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
constexpr u32 kText_whoSaysThat = game::exe::var::text::whoSaysThat;   // "whoSaysThat"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline s32& g_10904D8 = global<s32>(game::exe::var::data::data_10904D8);
namespace exe {
inline s32 PakArchiveRegistry_Ctor(Word self) { return callVia<s32>(k3_00BB4FB0, game::exe::fn::files::BSP_PakArchiveRegistry_Ctor, self); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline u32 STL_CheckedVector12_Size(Word self) { return callVia<u32>(k3_00415290, game::exe::fn::other::STL_CheckedVector12_Size_00415290, self); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D2E0, game::exe::fn::matrix::extractNormalizedBasisAngles, self, edx_, {a1, a2}); }
inline s32 AirOpsBlock_DeclareLuaProperties(Word self, Word a1) { return callVia<s32>(k3_006C19D0, game::exe::fn::script::BSP_AirOpsBlock_DeclareLuaProperties, self, {a1}); }
inline s32 MessageRecord_ResolveNamed(Word self, Word a1, Word a2) { return callVia<s32>(k3_00705E00, game::exe::fn::mission::findVoice, self, {a1, a2}); }
inline Object_23* OwnedPointsPathSource_ConstructEmpty(Word self) { return callVia<Object_23*>(k3_007B2D80, game::exe::fn::other::BSP_OwnedPointsPathSource_ConstructEmpty, self); }
inline s32 PlaneStateRecord_Copy(Word self, Word a1) { return callVia<s32>(k3_007BAA80, game::exe::fn::planes::BSP_PlaneStateRecord_Copy, self, {a1}); }
inline Object_30* PlaneStateRecord_GetOrCreate(Word a1) { return callVia<Object_30*>(k3_007C2810, game::exe::fn::planes::recordOf, 0, {a1}); }
inline s32 PlaneFlightController_WriteStateRecord(Word self, Word a1) { return callVia<s32>(k3_007D8330, game::exe::fn::render::BSP_PlaneFlightController_WriteStateRecord, self, {a1}); }
inline s32 ShipUnit_DescribeState(Word self, Word a1) { return callVia<s32>(k3_00818340, game::exe::fn::sceneFile::writeShip, self, {a1}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return callVia<s32>(k3_0095BB10, game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, self, {a1}); }
}
}
