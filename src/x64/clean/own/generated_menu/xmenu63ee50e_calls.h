// xmenu63ee50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu63ee50e_types.h"

namespace game::xmenu63ee50e {
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_HudMarkersScreen = game::exe::var::rdata::rdata_CF5950;   // table of functions
constexpr u32 kTable_HudMarkersScreen_ = game::exe::var::rdata::rdata_CF5938;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_GUI_spectator = game::exe::var::text::GUI_spectator;   // "GUI_spectator"
constexpr u32 kText_ingame_sections_engine = game::exe::var::text::ingame_sections_engine;   // "ingame.sections_engine"
constexpr u32 kText_ingame_sections_fuel = game::exe::var::text::ingame_sections_fuel;   // "ingame.sections_fuel"
constexpr u32 kText_ingame_sections_magazine = game::exe::var::text::ingame_sections_magazine;   // "ingame.sections_magazine"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF5984;   // "] "
inline Ref<GlobalConfig>& g_E188A8 = global<Ref<GlobalConfig>>(game::exe::var::theGame);
inline float& g_E197A8 = global<float>(game::exe::var::data::data_E197A8);
inline float& g_E197AC = global<float>(game::exe::var::data::data_E197AC);
inline float& g_E197B0 = global<float>(game::exe::var::data::data_E197B0);
inline float& g_E197B4 = global<float>(game::exe::var::data::data_E197B4);
inline u8& g_E197B8 = global<u8>(game::exe::var::data::data_E197B8);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline HudMarker* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<HudMarker*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<s32>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 GlobalConfig_GetSingleton(Word self) { return callVia<s32>(k3_00432650, game::exe::fn::score::settings, self); }
inline Object_22* Entity_GetVisualClassField160(Word self) { return callVia<Object_22*>(k3_00476B90, game::exe::fn::entity::getVisualClassField160, self); }
inline Unit* Game_GetControlledVehicle() { return callVia<Unit*>(k3_004B4B00, game::exe::fn::hud::playerUnit, 0); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 function_637660(Word self, Word a1) { return callVia<s32>(k3_00637660, game::exe::fn::menu::fn_637660, self, {a1}); }
inline GlobalConfig* function_637850(Word self, Word a1) { return callVia<GlobalConfig*>(k3_00637850, game::exe::fn::menu::fn_637850, self, {a1}); }
inline GlobalConfig* HudMarker_GetEndpoints(Word self, Word a1, Word a2) { return callVia<GlobalConfig*>(k3_00638B20, game::exe::fn::hud::BSP_HudMarker_GetEndpoints_00638B20, self, {a1, a2}); }
inline u8 HudMarker_ProjectAndClip(Word self, Word edx_) { return callRegistersVia<u8>(k3_00638E50, game::exe::fn::hud::project, self, edx_); }
inline s32 HudMarker_ProjectUnitScreenBounds(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<s32>(k3_0063A6C0, game::exe::fn::hud::bounds, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline Object_21* function_63AC70(Word self, Word a1) { return callVia<Object_21*>(k3_0063AC70, game::exe::fn::menu::fn_63AC70, self, {a1}); }
inline s32* function_63ACE0(Word self) { return callVia<s32*>(k3_0063ACE0, game::exe::fn::menu::fn_63ACE0, self); }
inline Object_7* function_63B110() { return callVia<Object_7*>(k3_0063B110, game::exe::fn::other::fn_63B110, 0); }
inline s32 function_63BED0(Word self) { return callVia<s32>(k3_0063BED0, game::exe::fn::other::fn_63BED0, self); }
inline s32 HudMarker_EmitBoxMarker(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return callVia<s32>(k3_0063C620, game::exe::fn::hud::emitBox, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline HudNameMarker* HudNameMarker_Construct(Word self, Word a1) { return callVia<HudNameMarker*>(k3_0063E1C0, game::exe::fn::hud::BSP_HudNameMarker_Construct, self, {a1}); }
inline s32 function_63FB30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0063FB30, game::exe::fn::other::fn_63FB30, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6402C0(Word self, Word a1) { return callVia<s32>(k3_006402C0, game::exe::fn::other::fn_6402C0, self, {a1}); }
inline s32 function_6403F0(Word self, Word a1) { return callVia<s32>(k3_006403F0, game::exe::fn::other::fn_6403F0, self, {a1}); }
inline HudMarker* InGameHudMarkers_AcquireMarkerWidgets(Word self, Word a1) { return callVia<HudMarker*>(k3_006407A0, game::exe::fn::hud::BSP_InGameHudMarkers_AcquireMarkerWidgets, self, {a1}); }
inline Object_11* InGameHudMarkers_AcquireCommandUnitMarker(Word self) { return callVia<Object_11*>(k3_00640940, game::exe::fn::hud::BSP_InGameHudMarkers_AcquireCommandUnitMarker, self); }
inline s32* function_644290(Word self, Word a1) { return callVia<s32*>(k3_00644290, game::exe::fn::menu::fn_644290, self, {a1}); }
inline Object_39* InGameHudRootScreen_FindPrimaryUnitSelection(Word self, Word a1, Word a2) { return callVia<Object_39*>(k3_00644C20, game::exe::fn::hud::BSP_InGameHudRootScreen_FindPrimaryUnitSelection, self, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
template <class... A> Unit* Unit_FormationLeader(Word self, A... a) { return callVia<Unit*>(k3_007788D0, game::exe::fn::entity::leaderOf, self, {Word(a)...}); }
inline bool Unit_SensorsDetectPoint(Word self, Word edx_, Word a1) { return callRegistersVia<bool>(k3_00804620, game::exe::fn::other::BSP_Unit_SensorsDetectPoint, self, edx_, {a1}); }
inline Object_17* UnitInstance_GetPartsObject(Word self) { return callVia<Object_17*>(k3_0080E490, game::exe::fn::unitInstance::getPartsObject, self); }
inline bool Entity_IsBelowAltitudeThird(Word self) { return callVia<bool>(k3_00852860, game::exe::fn::entity::isBelowAltitudeThird, self); }
}
}
