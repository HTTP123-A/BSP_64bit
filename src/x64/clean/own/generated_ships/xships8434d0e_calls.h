// xships8434d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships8434d0e_types.h"

namespace game::xships8434d0e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D035A4;   // table of functions
constexpr u32 kTable_SessionMessageA8 = game::exe::var::rdata::rdata_CF64EC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_Dive = game::exe::var::text::Dive;   // "Dive"
constexpr u32 kText_Equipment = game::exe::var::planes::nameEquipment;   // "Equipment"
constexpr u32 kText_OwnerPlayer = game::exe::var::planes::nameOwnerPlayer;   // "OwnerPlayer"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Race = game::exe::var::planes::nameRace;   // "Race"
constexpr u32 kText_ShipYardLaunch = game::exe::var::text::ShipYardLaunch;   // "ShipYardLaunch"
constexpr u32 kText_Skill = game::exe::var::planes::nameSkill;   // "Skill"
constexpr u32 kText_State = game::exe::var::planes::nameState;   // "State"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_VelocitySI = game::exe::var::planes::nameVelocity;   // "VelocitySI"
constexpr u32 kText_WingCount = game::exe::var::planes::nameWingCount;   // "WingCount"
constexpr u32 kText_pge = game::exe::var::text::pge;   // "pge"
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_12>& g_F89A54 = global<Ref<Object_12>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_11>& g_F89AA8 = global<Ref<Object_11>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_8* Matrix_Copy4x4X87(Word self, Word a1) { return callVia<Object_8*>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Entity* SceneUnit_CreateDestroyerGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Entity*>(k3_004F0520, game::exe::fn::other::BSP_SceneUnit_CreateDestroyerGen, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreateSubmarineGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Entity*>(k3_004F05F0, game::exe::fn::ships::BSP_SceneUnit_CreateSubmarineGen, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreateTBoatGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Entity*>(k3_004F06C0, game::exe::fn::other::BSP_SceneUnit_CreateTBoatGen, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreateLandingShipGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Entity*>(k3_004F0790, game::exe::fn::planes::BSP_SceneUnit_CreateLandingShipGen, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreateMotherShipGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Entity*>(k3_004F0860, game::exe::fn::ships::BSP_SceneUnit_CreateMotherShipGen, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreatePlaneSquadronGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Entity*>(k3_004F0AD0, game::exe::fn::squadron::create, 0, edx_, {a1, a2, a3, a4}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline Object_8* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_007AF800, game::exe::fn::planes::pointOfPath, self, {a1, a2}); }
inline s32 function_843320(Word self, Word a1) { return callVia<s32>(k3_00843320, game::exe::fn::ships::fn_843320, self, {a1}); }
inline Object_22* Shipyard_FindFreeLiveHangar(Word self) { return callVia<Object_22*>(k3_00844CE0, game::exe::fn::ships::BSP_Shipyard_FindFreeLiveHangar, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3710, game::exe::fn::bag::addInt, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddFloatProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3770, game::exe::fn::bag::addFloat, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddBoolProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3940, game::exe::fn::other::BSP_ScenePropertyBag_AddBoolProperty, self, {a1, a2}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, game::exe::fn::bag::end, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, game::exe::fn::bag::keep, self, {a1}); }
inline s32 function_951F10(Word self) { return callVia<s32>(k3_00951F10, game::exe::fn::shared::fn_951F10, self); }
}
}
