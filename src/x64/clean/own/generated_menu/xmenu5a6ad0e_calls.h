// xmenu5a6ad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5a6ad0e_types.h"

namespace game::xmenu5a6ad0e {
constexpr u32 kTable_HudMapObject = 0xCF00AC;   // table of functions
constexpr u32 kTable_HudMapScreen = 0xCEFFE8;   // table of functions
constexpr u32 kText_alphablend = 0xCF0020;   // "alphablend"
constexpr u32 kText_cAlpha = 0xCF000C;   // "cAlpha"
constexpr u32 kText_cCapRadOutSquared = 0xCF015C;   // "cCapRadOutSquared"
constexpr u32 kText_cCapRadSquared = 0xCF0170;   // "cCapRadSquared"
constexpr u32 kText_cCirclePosition = 0xCED564;   // "cCirclePosition"
constexpr u32 kText_cLandRadOutSquared = 0xCF0180;   // "cLandRadOutSquared"
constexpr u32 kText_cLandRadSquared = 0xCF0194;   // "cLandRadSquared"
constexpr u32 kText_cShadowFade = 0xCF0100;   // "cShadowFade"
constexpr u32 kText_mapmodel = 0xCF0014;   // "mapmodel"
constexpr u32 kText_terkep_alap_hdtv_Layer2 = 0xCF0B98;   // "terkep_alap_hdtv:Layer2"
inline s32* const table_E08884 = &global<s32>(0xE08884);
inline float& g_E08890 = global<float>(0xE08890);
inline float& g_E08894 = global<float>(0xE08894);
inline Ref<World>& g_E188A8 = global<Ref<World>>(0xE188A8);
inline Ref<Object_10>& g_E198C4 = global<Ref<Object_10>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(0xF88C30);
namespace exe {
inline GuiIcon* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiIcon*>(0xAAB4C0, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, 0xAB64C0, self, {a1, a2}); }
inline s32 GuiCurve_ClearPoints(Word self) { return call<s32>(0xABC920, self); }
inline s32 GuiCurve_AddPoint(Word self, Word a1, Word a2) { return call<s32>(0xABC970, self, {a1, a2}); }
inline s32 GuiCurve_RebuildControlPoints(Word self) { return callVia<s32>(k3_00ABCA10, 0xABCA10, self); }
inline s32 GuiCurve_SetTexture(Word self, Word a1) { return callVia<s32>(k3_00ABDD80, 0xABDD80, self, {a1}); }
inline Object_77* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_77*>(0xB179F0, self, {a1}); }
inline u32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<u32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline Transform* Node_FindChildByName(Word self, Word a1, Word a2) { return call<Transform*>(0xB6E750, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline Object_58* MeshObject_GetElement(Word self, Word a1) { return call<Object_58*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline u32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<u32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline Object_73* GlobalConfig_GetSingleton(Word self) { return call<Object_73*>(0x432650, self); }
inline s32 function_43DB60(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x43DB60, self, {a1, a2, a3, a4}); }
inline s32 function_43DCA0(Word self, Word a1) { return call<s32>(0x43DCA0, self, {a1}); }
inline s32 function_535110(Word self) { return call<s32>(0x535110, self); }
inline s32 function_537F20(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x537F20, self, {a1, a2, a3}); }
inline Ref<HudMap>* function_538910(Word self, Word a1) { return callVia<Ref<HudMap>*>(k3_00538910, 0x538910, self, {a1}); }
inline bool World_PointBeyondMapMargin(Word self, Word a1, Word a2) { return call<bool>(0x59C9B0, self, {a1, a2}); }
inline s32 function_59CAC0(Word self) { return call<s32>(0x59CAC0, self); }
inline GuiIcon* Unit_GetHudIconIndex(Word self, Word edx_) { return callRegisters<GuiIcon*>(0x59CB90, self, edx_); }
inline bool HudMapScreen_IsUnitShownAtZoom(Word self, Word a1) { return callVia<bool>(k3_0059D940, 0x59D940, self, {a1}); }
inline s32 function_59F0E0(Word self) { return call<s32>(0x59F0E0, self); }
inline s32 function_59F160(Word self) { return call<s32>(0x59F160, self); }
inline s32 HudMapScreen_HideUnusedArrowWidgets(Word self) { return callVia<s32>(k3_0059F9B0, 0x59F9B0, self); }
inline s32* function_59FD60() { return call<s32*>(0x59FD60, 0); }
inline s32 function_59FDB0(Word self, Word a1) { return call<s32>(0x59FDB0, self, {a1}); }
inline s32 function_59FE60(Word self, Word a1) { return call<s32>(0x59FE60, self, {a1}); }
inline Object_63* function_5A0300() { return call<Object_63*>(0x5A0300, 0); }
inline Material* GeneratedModel_FindMaterialByEffectName(Word self, Word edx_) { return callRegistersVia<Material*>(k3_005A07B0, 0x5A07B0, self, edx_); }
inline s32 function_5A18E0(Word self, Word a1, Word a2) { return call<s32>(0x5A18E0, self, {a1, a2}); }
inline s32 HudMap_CreateAlphaBlendModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_005A1B40, 0x5A1B40, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 HudMapScreen_FindUnitIcon(Word self, Word a1) { return callVia<s32>(k3_005A22D0, 0x5A22D0, self, {a1}); }
inline u32 HudMap_CreateBuildingQuadModel() { return callVia<u32>(k3_005A2340, 0x5A2340, 0); }
inline s32 HudMapScreen_SetSpeakingUnit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005A2650, 0x5A2650, self, {a1, a2, a3}); }
inline s32 HudMapScreen_DeleteMarkerObjects(Word self) { return callVia<s32>(k3_005A3AA0, 0x5A3AA0, self); }
inline s32 function_5A59C0(Word self, Word a1, Word a2) { return call<s32>(0x5A59C0, self, {a1, a2}); }
inline s32 function_5A5A80(Word self, Word a1, Word a2) { return call<s32>(0x5A5A80, self, {a1, a2}); }
inline s32 function_5A6420(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5A6420, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5A6580(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5A6580, self, {a1, a2, a3, a4}); }
inline s32 function_5A6650(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5A6650, self, {a1, a2, a3, a4}); }
inline Object_32* function_5A6770(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_32*>(0x5A6770, self, {a1, a2, a3, a4}); }
inline s32 function_5A69B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x5A69B0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline HudMap* HudMap_CreateUnitMarkerModel(Word self, Word a1, Word a2, Word a3) { return call<HudMap*>(0x5A6AD0, self, {a1, a2, a3}); }
inline s32 function_5A7A10(Word self, Word a1) { return call<s32>(0x5A7A10, self, {a1}); }
inline s32 function_5A7A80(Word self, Word a1) { return call<s32>(0x5A7A80, self, {a1}); }
inline Object_33* function_5A7AF0(Word self, Word a1) { return callVia<Object_33*>(k3_005A7AF0, 0x5A7AF0, self, {a1}); }
inline s32 HudMapScreen_BuildUnitOrderOverlays(Word self, Word a1, Word a2) { return call<s32>(0x5A9DB0, self, {a1, a2}); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, 0x5AAAF0, self, {a1}); }
inline s32 HudMapScreen_UpdateUnitIcon(Word self, Word a1) { return call<s32>(0x5ADDA0, self, {a1}); }
inline s32 HudMapScreen_GetOrCreateLayer(Word self, Word a1) { return callVia<s32>(k3_005B2CB0, 0x5B2CB0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Object_13* Unit_BombRackLoadedDevice(Word self) { return callVia<Object_13*>(k3_006E40F0, 0x6E40F0, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, 0x803CE0, self, edx_); }
inline s32 Unit_TorpedoBarrelCount(Word self) { return callVia<s32>(k3_00818300, 0x818300, self); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x84D560, self, {a1, a2, a3}); }
inline s32 Unit_CountBombPlatformChildren(Word self) { return call<s32>(0x852350, self); }
inline bool Objective_IsActive(Word self) { return call<bool>(0x8DA130, self); }
inline bool Objective_IsShownInHud(Word self) { return call<bool>(0x8DA140, self); }
inline s32 function_8DA180(Word self) { return callVia<s32>(k3_008DA180, 0x8DA180, self); }
inline bool ObjectiveEntry_IsRevealedToLocalSide_Provisional(Word self) { return call<bool>(0x8DACD0, self); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<bool>(0x8DDF90, self, {a1}); }
inline bool PowerUp_AppliesToUnit(Word self, Word a1) { return call<bool>(0x8E62A0, self, {a1}); }
inline s32 PowerUpManager_CollectActive(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x8E9AF0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
