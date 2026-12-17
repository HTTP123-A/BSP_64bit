// xships6bd7a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6bd7a0e_types.h"

namespace game::xships6bd7a0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_MotherShipSite = game::exe::var::rdata::rdata_CF8A58;   // table of functions
constexpr u32 kTable_MotherShipSite_ = game::exe::vtable::Watcher;   // table of functions
constexpr u32 kTable_MotherShipSite__ = game::exe::var::rdata::rdata_CF8928;   // table of functions
constexpr u32 kText_Sound = game::exe::var::text::Sound;   // "Sound"
constexpr u32 kText_elevator = game::exe::var::text::elevator;   // "elevator"
constexpr u32 kText_justLiftedUpID = game::exe::var::text::justLiftedUpID;   // "justLiftedUpID"
constexpr u32 kText_loadDelay = game::exe::var::text::loadDelay;   // "loadDelay"
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_3>& g_F89A54 = global<Ref<Object_3>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_2>& g_F89AA8 = global<Ref<Object_2>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline Object_14* GameSettings_GetSingleton(Word self) { return callVia<Object_14*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 FollowObserverMember_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_006CE8A0, game::exe::fn::other::BSP_FollowObserverMember_CopyConstruct, self, {a1}); }
inline s32 SaveWriter_WriteObserverRef(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_006CEAD0, game::exe::fn::other::BSP_SaveWriter_WriteObserverRef, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 SaveReader_ReadObserverRef(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006CF0A0, game::exe::fn::other::BSP_SaveReader_ReadObserverRef, self, edx_, {a1, a2}); }
inline s32 AirOpsSite_Construct(Word self) { return callVia<s32>(k3_006CF100, game::exe::fn::other::BSP_AirOpsSite_Construct, self); }
inline s32 AirOpsSite_ReadState(Word self, Word a1) { return callVia<s32>(k3_006CF1C0, game::exe::fn::other::BSP_AirOpsSite_ReadState, self, {a1}); }
inline s32 AirOpsSite_WriteState(Word self, Word a1) { return callVia<s32>(k3_006CF2A0, game::exe::fn::other::BSP_AirOpsSite_WriteState, self, {a1}); }
inline s32 OwnedPtrWithDefault_Assign(Word self, Word a1) { return callVia<s32>(k3_006FBC20, game::exe::fn::other::BSP_OwnedPtrWithDefault_Assign_006fbc20, self, {a1}); }
inline s32 ElevatorPlatform_ReadState(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006FBF00, game::exe::fn::other::BSP_ElevatorPlatform_ReadState, self, {a1, a2, a3}); }
inline s32 ElevatorPlatform_WriteState(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006FBFD0, game::exe::fn::other::BSP_ElevatorPlatform_WriteState, self, {a1, a2, a3}); }
inline s32 ElevatorPlatform_Construct(Word self) { return callVia<s32>(k3_006FC2A0, game::exe::fn::other::BSP_ElevatorPlatform_Construct, self); }
inline s32 ElevatorPlatform_Setup(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006FC380, game::exe::fn::other::BSP_ElevatorPlatform_Setup, self, {a1, a2, a3, a4}); }
inline s32 MotherShip_StepElevatorFrame(Word self, Word a1) { return callVia<s32>(k3_007586D0, game::exe::fn::ships::BSP_MotherShip_StepElevatorFrame, self, {a1}); }
inline s32 PointEffect_FindOrCreateNamedChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00866CD0, game::exe::fn::other::BSP_PointEffect_FindOrCreateNamedChild, self, {a1, a2}); }
inline Ref<PointEffect>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<PointEffect>*>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
}
}
