// xships8206f0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships8206f0f_types.h"

namespace game::xships8206f0f {
constexpr u32 kText_CommandBuilding = game::exe::var::text::CommandBuilding;   // "CommandBuilding"
constexpr u32 kText_LandingCommanderPlayer = game::exe::var::text::LandingCommanderPlayer;   // "LandingCommanderPlayer"
constexpr u32 kText_LandingPoint = game::exe::var::text::LandingPoint;   // "LandingPoint"
constexpr u32 kText_LandingShip = game::exe::var::text::LandingShip;   // "LandingShip"
constexpr u32 kText_OwnerPlayer = game::exe::var::planes::nameOwnerPlayer;   // "OwnerPlayer"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Race = game::exe::var::planes::nameRace;   // "Race"
constexpr u32 kText_Skill = game::exe::var::planes::nameSkill;   // "Skill"
constexpr u32 kText_SpawnPhase = game::exe::var::text::SpawnPhase;   // "SpawnPhase"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline float& g_E0B68C = global<float>(game::exe::var::data::data_E0B68C);
inline float& g_E0B690 = global<float>(game::exe::var::data::data_E0B690);
inline float& g_E0B694 = global<float>(game::exe::var::data::data_E0B694);
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
namespace exe {
inline Object_25* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<Object_25*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_22* operator_new(Word a1) { return call<Object_22*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float Segment2f_SegmentDistance(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_004F49F0, game::exe::fn::other::BSP_Segment2f_SegmentDistance, self, edx_, {a1, a2}); }
inline s32 BuildingPad_SetOccupant(Word self, Word a1) { return callVia<s32>(k3_006AC490, game::exe::fn::buildingPad::setOccupant, self, {a1}); }
inline s32 Object764_EnterCriticalSection(Word self) { return callVia<s32>(k3_006F1EE0, game::exe::fn::other::BSP_Object764_EnterCriticalSection, self); }
inline s32 Object764_LeaveCriticalSection(Word self) { return callVia<s32>(k3_006F1F00, game::exe::fn::other::BSP_Object764_LeaveCriticalSection, self); }
inline s32 CommandBuilding_TakeLandingPad(Word self, Word a1) { return callVia<s32>(k3_006F2A50, game::exe::fn::base::takeLandingPlace, self, {a1}); }
inline s32 CommandBuilding_FindNearestLandingSite(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006F2C30, game::exe::fn::base::nearestLandingPlace, self, edx_, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 PointsArray_PushBack(Word self, Word a1) { return callVia<s32>(k3_0074D450, game::exe::fn::other::BSP_PointsArray_PushBack_0074d450, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 FloatArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_008153E0, game::exe::fn::other::BSP_FloatArray_Reserve, self, {a1}); }
inline s32 FloatArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00818030, game::exe::fn::floatArray::resize, self, {a1}); }
inline s32 function_81DAC0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0081DAC0, game::exe::fn::other::fn_81DAC0, self, {a1, a2, a3, a4}); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3710, game::exe::fn::bag::addInt, self, {a1, a2}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, game::exe::fn::bag::end, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, game::exe::fn::bag::keep, self, {a1}); }
}
}
