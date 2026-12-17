// xmenu5a6ad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5a6ad0e_types.h"

namespace game::xmenu5a6ad0e {
constexpr u32 kTable_HudMapObject = game::exe::var::rdata::rdata_CF00AC;   // table of functions
constexpr u32 kTable_HudMapScreen = game::exe::var::rdata::rdata_CEFFE8;   // table of functions
constexpr u32 kText_alphablend = game::exe::var::text::alphablend;   // "alphablend"
constexpr u32 kText_cAlpha = game::exe::var::text::cAlpha;   // "cAlpha"
constexpr u32 kText_cCapRadOutSquared = game::exe::var::text::cCapRadOutSquared;   // "cCapRadOutSquared"
constexpr u32 kText_cCapRadSquared = game::exe::var::text::cCapRadSquared;   // "cCapRadSquared"
constexpr u32 kText_cCirclePosition = game::exe::var::text::cCirclePosition;   // "cCirclePosition"
constexpr u32 kText_cLandRadOutSquared = game::exe::var::text::cLandRadOutSquared;   // "cLandRadOutSquared"
constexpr u32 kText_cLandRadSquared = game::exe::var::text::cLandRadSquared;   // "cLandRadSquared"
constexpr u32 kText_cShadowFade = game::exe::var::text::cShadowFade;   // "cShadowFade"
constexpr u32 kText_mapmodel = game::exe::var::text::mapmodel;   // "mapmodel"
constexpr u32 kText_terkep_alap_hdtv_Layer2 = game::exe::var::text::terkep_alap_hdtv_Layer2;   // "terkep_alap_hdtv:Layer2"
inline s32* const table_E08884 = &global<s32>(game::exe::var::data::sessionPictures);
inline float& g_E08890 = global<float>(game::exe::var::data::mapOriginX);
inline float& g_E08894 = global<float>(game::exe::var::data::mapOriginY);
inline Ref<World>& g_E188A8 = global<Ref<World>>(game::exe::var::theGame);
inline Ref<Object_10>& g_E198C4 = global<Ref<Object_10>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(game::exe::var::modifiers);
namespace exe {
inline GuiIcon* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiIcon*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, game::exe::fn::hud::BSP_GuiIcon_AddState, self, {a1, a2}); }
inline s32 GuiCurve_ClearPoints(Word self) { return callVia<s32>(k3_00ABC920, game::exe::fn::hud::BSP_GuiCurve_ClearPoints, self); }
inline s32 GuiCurve_AddPoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ABC970, game::exe::fn::hud::BSP_GuiCurve_AddPoint, self, {a1, a2}); }
inline s32 GuiCurve_RebuildControlPoints(Word self) { return callVia<s32>(k3_00ABCA10, game::exe::fn::hud::BSP_GuiCurve_RebuildControlPoints, self); }
inline s32 GuiCurve_SetTexture(Word self, Word a1) { return callVia<s32>(k3_00ABDD80, game::exe::fn::render::BSP_GuiCurve_SetTexture, self, {a1}); }
inline Object_77* Material_GetDiffuseColor(Word self, Word a1) { return callVia<Object_77*>(k3_00B179F0, game::exe::fn::menu::materialColour, self, {a1}); }
inline u32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<u32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline Transform* Node_FindChildByName(Word self, Word a1, Word a2) { return callVia<Transform*>(k3_00B6E750, game::exe::fn::scene::findChild, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_58* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_58*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<u32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline Object_73* GlobalConfig_GetSingleton(Word self) { return callVia<Object_73*>(k3_00432650, game::exe::fn::score::settings, self); }
inline s32 function_43DB60(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0043DB60, game::exe::fn::other::addPowerUpIcon, self, {a1, a2, a3, a4}); }
inline s32 function_43DCA0(Word self, Word a1) { return callVia<s32>(k3_0043DCA0, game::exe::fn::other::fn_43DCA0, self, {a1}); }
inline s32 function_535110(Word self) { return callVia<s32>(k3_00535110, game::exe::fn::other::fn_535110, self); }
inline s32 function_537F20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00537F20, game::exe::fn::other::fn_537F20, self, {a1, a2, a3}); }
inline Ref<HudMap>* function_538910(Word self, Word a1) { return callVia<Ref<HudMap>*>(k3_00538910, game::exe::fn::AI::fn_538910, self, {a1}); }
inline bool World_PointBeyondMapMargin(Word self, Word a1, Word a2) { return callVia<bool>(k3_0059C9B0, game::exe::fn::border::isFarOutside, self, {a1, a2}); }
inline s32 function_59CAC0(Word self) { return callVia<s32>(k3_0059CAC0, game::exe::fn::planes::countPoints, self); }
inline GuiIcon* Unit_GetHudIconIndex(Word self, Word edx_) { return callRegistersVia<GuiIcon*>(k3_0059CB90, game::exe::fn::hud::iconOfUnit, self, edx_); }
inline bool HudMapScreen_IsUnitShownAtZoom(Word self, Word a1) { return callVia<bool>(k3_0059D940, game::exe::fn::hud::BSP_HudMapScreen_IsUnitShownAtZoom, self, {a1}); }
inline s32 function_59F0E0(Word self) { return callVia<s32>(k3_0059F0E0, game::exe::fn::other::fn_59F0E0, self); }
inline s32 function_59F160(Word self) { return callVia<s32>(k3_0059F160, game::exe::fn::other::fn_59F160, self); }
inline s32 HudMapScreen_HideUnusedArrowWidgets(Word self) { return callVia<s32>(k3_0059F9B0, game::exe::fn::hud::BSP_HudMapScreen_HideUnusedArrowWidgets, self); }
inline s32* function_59FD60() { return callVia<s32*>(k3_0059FD60, game::exe::fn::other::fn_59FD60, 0); }
inline s32 function_59FDB0(Word self, Word a1) { return callVia<s32>(k3_0059FDB0, game::exe::fn::other::fn_59FDB0, self, {a1}); }
inline s32 function_59FE60(Word self, Word a1) { return callVia<s32>(k3_0059FE60, game::exe::fn::other::fn_59FE60, self, {a1}); }
inline Object_63* function_5A0300() { return callVia<Object_63*>(k3_005A0300, game::exe::fn::other::fn_5A0300, 0); }
inline Material* GeneratedModel_FindMaterialByEffectName(Word self, Word edx_) { return callRegistersVia<Material*>(k3_005A07B0, game::exe::fn::render::BSP_GeneratedModel_FindMaterialByEffectName, self, edx_); }
inline s32 function_5A18E0(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A18E0, game::exe::fn::menu::fn_5A18E0, self, {a1, a2}); }
inline s32 HudMap_CreateAlphaBlendModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_005A1B40, game::exe::fn::models::BSP_HudMap_CreateAlphaBlendModel, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 HudMapScreen_FindUnitIcon(Word self, Word a1) { return callVia<s32>(k3_005A22D0, game::exe::fn::hud::BSP_HudMapScreen_FindUnitIcon, self, {a1}); }
inline u32 HudMap_CreateBuildingQuadModel() { return callVia<u32>(k3_005A2340, game::exe::fn::models::BSP_HudMap_CreateBuildingQuadModel, 0); }
inline s32 HudMapScreen_SetSpeakingUnit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005A2650, game::exe::fn::weapons::BSP_HudMapScreen_SetSpeakingUnit, self, {a1, a2, a3}); }
inline s32 HudMapScreen_DeleteMarkerObjects(Word self) { return callVia<s32>(k3_005A3AA0, game::exe::fn::hud::BSP_HudMapScreen_DeleteMarkerObjects, self); }
inline s32 function_5A59C0(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A59C0, game::exe::fn::other::fn_5A59C0, self, {a1, a2}); }
inline s32 function_5A5A80(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A5A80, game::exe::fn::other::fn_5A5A80, self, {a1, a2}); }
inline s32 function_5A6420(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005A6420, game::exe::fn::other::fn_5A6420, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5A6580(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005A6580, game::exe::fn::other::fn_5A6580, self, {a1, a2, a3, a4}); }
inline s32 function_5A6650(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005A6650, game::exe::fn::other::fn_5A6650, self, {a1, a2, a3, a4}); }
inline Object_32* function_5A6770(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_32*>(k3_005A6770, game::exe::fn::other::fn_5A6770, self, {a1, a2, a3, a4}); }
inline s32 function_5A69B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_005A69B0, game::exe::fn::other::fn_5A69B0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline HudMap* HudMap_CreateUnitMarkerModel(Word self, Word a1, Word a2, Word a3) { return callVia<HudMap*>(k3_005A6AD0, game::exe::fn::models::BSP_HudMap_CreateUnitMarkerModel, self, {a1, a2, a3}); }
inline s32 function_5A7A10(Word self, Word a1) { return callVia<s32>(k3_005A7A10, game::exe::fn::other::fn_5A7A10, self, {a1}); }
inline s32 function_5A7A80(Word self, Word a1) { return callVia<s32>(k3_005A7A80, game::exe::fn::other::fn_5A7A80, self, {a1}); }
inline Object_33* function_5A7AF0(Word self, Word a1) { return callVia<Object_33*>(k3_005A7AF0, game::exe::fn::menu::fn_5A7AF0, self, {a1}); }
inline s32 HudMapScreen_BuildUnitOrderOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A9DB0, game::exe::fn::hud::BSP_HudMapScreen_BuildUnitOrderOverlays, self, {a1, a2}); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, game::exe::fn::menu::fn_5AAAF0, self, {a1}); }
inline s32 HudMapScreen_UpdateUnitIcon(Word self, Word a1) { return callVia<s32>(k3_005ADDA0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon, self, {a1}); }
inline s32 HudMapScreen_GetOrCreateLayer(Word self, Word a1) { return callVia<s32>(k3_005B2CB0, game::exe::fn::hud::BSP_HudMapScreen_GetOrCreateLayer, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Object_13* Unit_BombRackLoadedDevice(Word self) { return callVia<Object_13*>(k3_006E40F0, game::exe::fn::weapons::BSP_Unit_BombRackLoadedDevice, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, game::exe::fn::side::relation, self, edx_); }
inline s32 Unit_TorpedoBarrelCount(Word self) { return callVia<s32>(k3_00818300, game::exe::fn::weapons::BSP_Unit_TorpedoBarrelCount, self); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0084D560, game::exe::fn::supportSite::buildSupplyClassList, self, {a1, a2, a3}); }
inline s32 Unit_CountBombPlatformChildren(Word self) { return callVia<s32>(k3_00852350, game::exe::fn::weapons::BSP_Unit_CountBombPlatformChildren, self); }
inline bool Objective_IsActive(Word self) { return callVia<bool>(k3_008DA130, game::exe::fn::script::BSP_Objective_IsActive, self); }
inline bool Objective_IsShownInHud(Word self) { return callVia<bool>(k3_008DA140, game::exe::fn::script::BSP_Objective_IsShownInHud, self); }
inline s32 function_8DA180(Word self) { return callVia<s32>(k3_008DA180, game::exe::fn::menu::fn_8DA180, self); }
inline bool ObjectiveEntry_IsRevealedToLocalSide_Provisional(Word self) { return callVia<bool>(k3_008DACD0, game::exe::fn::script::BSP_ObjectiveEntry_IsRevealedToLocalSide_Provisi, self); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return callVia<bool>(k3_008DDF90, game::exe::fn::hud::isTarget, self, {a1}); }
inline bool PowerUp_AppliesToUnit(Word self, Word a1) { return callVia<bool>(k3_008E62A0, game::exe::fn::other::BSP_PowerUp_AppliesToUnit, self, {a1}); }
inline s32 PowerUpManager_CollectActive(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_008E9AF0, game::exe::fn::other::BSP_PowerUpManager_CollectActive, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
