// xships822c20f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships822c20f_types.h"

namespace game::xships822c20f {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_AADirector = game::exe::var::text::AADirector;   // "AADirector"
constexpr u32 kText_ArtilleryDirector = game::exe::var::text::ArtilleryDirector;   // "ArtilleryDirector"
constexpr u32 kText_CamoColor = game::exe::var::text::CamoColor;   // "CamoColor"
constexpr u32 kText_CamoColorGun = game::exe::var::text::CamoColorGun;   // "CamoColorGun"
constexpr u32 kText_DCDirector = game::exe::var::text::DCDirector;   // "DCDirector"
constexpr u32 kText_FireStance = game::exe::var::text::FireStance;   // "FireStance"
constexpr u32 kText_LandCollAvoid = game::exe::var::text::LandCollAvoid;   // "LandCollAvoid"
constexpr u32 kText_Navigator = game::exe::var::text::Navigator;   // "Navigator"
constexpr u32 kText_NavigatorAllowMaxDepth = game::exe::var::text::NavigatorAllowMaxDepth;   // "NavigatorAllowMaxDepth"
constexpr u32 kText_PlayerCommandsEnabled = game::exe::var::text::PlayerCommandsEnabled;   // "PlayerCommandsEnabled"
constexpr u32 kText_ShipCollAvoid = game::exe::var::text::ShipCollAvoid;   // "ShipCollAvoid"
constexpr u32 kText_ShipYardLaunch = game::exe::var::text::ShipYardLaunch;   // "ShipYardLaunch"
constexpr u32 kText_Sound = game::exe::var::text::Sound;   // "Sound"
constexpr u32 kText_StartSpeed = game::exe::var::text::StartSpeed;   // "StartSpeed"
constexpr u32 kText_TorpedoDirector = game::exe::var::text::TorpedoDirector;   // "TorpedoDirector"
constexpr u32 kText_TorpedoEvasion = game::exe::var::text::TorpedoEvasion;   // "TorpedoEvasion"
constexpr u32 kText_waterclip = game::exe::var::text::waterclip;   // "waterclip"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline Ref<WeaponDirectorStateMessage>& g_E188A8 = global<Ref<WeaponDirectorStateMessage>>(game::exe::var::theGame);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(game::exe::var::modifiers);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_24* GameSettings_GetSingleton(Word self) { return callVia<Object_24*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<s32>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline s32 UnitTraffic_Create(Word self, Word a1) { return callVia<s32>(k3_004A6830, game::exe::fn::other::BSP_UnitTraffic_Create, self, {a1}); }
inline s32 RetainedReference_AssignFromSlot(Word self, Word a1) { return callVia<s32>(k3_006FBEB0, game::exe::fn::other::BSP_RetainedReference_AssignFromSlot, self, {a1}); }
inline s32 PartNamedRecord_CopyLegacyName(Word self, Word a1) { return callVia<s32>(k3_00711C30, game::exe::fn::other::BSP_PartNamedRecord_CopyLegacyName, self, {a1}); }
inline s32 WeaponDirectorStateMessage_BuildEnables(Word self, Word a1) { return callVia<s32>(k3_007214C0, game::exe::fn::weapons::BSP_WeaponDirectorStateMessage_BuildEnables, self, {a1}); }
inline s32 LiveEffectReferences_Append(Word self, Word a1) { return callVia<s32>(k3_0074D780, game::exe::fn::planes::appendEffect, self, {a1}); }
inline s32 LeakManager_Init(Word self, Word a1, Word a2) { return callVia<s32>(k3_0074F490, game::exe::fn::app::BSP_LeakManager_Init, self, {a1, a2}); }
inline s32 EntityPath_Construct(Word self) { return callVia<s32>(k3_0080D690, game::exe::fn::other::BSP_EntityPath_Construct, self); }
inline s32 UnitOrderRing_SetThrottleImmediate(Word self, Word a1) { return callVia<s32>(k3_0080D9B0, game::exe::fn::planes::BSP_UnitOrderRing_SetThrottleImmediate, self, {a1}); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, game::exe::fn::hullBody::referenceSpeed, self); }
inline s32 STL_String_Find(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00814870, game::exe::fn::other::STL_String_Find_00814870, self, {a1, a2, a3}); }
inline s32 UnitInstance_ResetPoseDependentState(Word self) { return callVia<s32>(k3_00818EA0, game::exe::fn::ship::resetAfterMove, self); }
inline s32 function_81DA30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0081DA30, game::exe::fn::other::fn_81DA30, self, {a1, a2, a3, a4}); }
inline s32 STL_RefPtrVector_Assign(Word self, Word a1) { return callVia<s32>(k3_0081E350, game::exe::fn::other::STL_RefPtrVector_Assign_0081e350, self, {a1}); }
inline s32 function_822460(Word self, Word a1, Word a2) { return callVia<s32>(k3_00822460, game::exe::fn::ships::fn_822460, self, {a1, a2}); }
inline s32 UnitInstance_ResetNavigatorParams(Word self, Word a1) { return callVia<s32>(k3_00822B70, game::exe::fn::ship::resetNavigator, self, {a1}); }
inline s32 function_834690(Word eax_) { return callWith<s32>(game::exe::fn::ships::fn_834690, {{&Cpu::eax, eax_}}, {}); }
inline bool ShipUnit_BindScrewAndRudderNodes(Word self) { return callVia<bool>(k3_008346E0, game::exe::fn::ships::BSP_ShipUnit_BindScrewAndRudderNodes, self); }
inline s32 PointEffect_FindOrCreateNamedChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00866CD0, game::exe::fn::other::BSP_PointEffect_FindOrCreateNamedChild, self, {a1, a2}); }
inline s32 Effect_UpdateChildren(Word self, Word a1, Word a2) { return callVia<s32>(k3_00867790, game::exe::fn::other::BSP_Effect_UpdateChildren, self, {a1, a2}); }
inline s32* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32*>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline Ref<PointEffect>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<PointEffect>*>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, game::exe::fn::sea::modifierProduct, self, {a1, a2}); }
inline Object_21* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_21*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, game::exe::fn::other::BSP_PropertyBag_GetSkill, self); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
inline s32 UnitController_SetAxialSpeed(Word self, Word a1) { return callVia<s32>(k3_0092D770, game::exe::fn::other::BSP_UnitController_SetAxialSpeed, self, {a1}); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return callVia<s32>(k3_00955420, game::exe::fn::units::initializeScene, self); }
}
}
