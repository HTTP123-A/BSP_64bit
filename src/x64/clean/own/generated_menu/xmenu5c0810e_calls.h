// xmenu5c0810e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5c0810e_types.h"

namespace game::xmenu5c0810e {
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_HudMinimapScreen = game::exe::var::rdata::rdata_CF1404;   // table of functions
constexpr u32 kTable_HudMinimapScreen_ = game::exe::var::rdata::rdata_CF13EC;   // table of functions
constexpr u32 kTable_HudMovieScreen = game::exe::vtable::BlackBarsMessage;   // table of functions
constexpr u32 kText_DeckPosName_Text = game::exe::var::text::DeckPosName_Text;   // "DeckPosName_Text"
constexpr u32 kText_DefaultDeviationFactor = game::exe::var::text::DefaultDeviationFactor;   // "DefaultDeviationFactor"
constexpr u32 kText_GUI_movie = game::exe::var::text::GUI_movie;   // "GUI_movie"
constexpr u32 kText_GUI_moviecamera_debug = game::exe::var::text::GUI_moviecamera_debug;   // "GUI_moviecamera_debug"
constexpr u32 kText_GeneralAccelerationDefaultTime = game::exe::var::text::GeneralAccelerationDefaultTime;   // "GeneralAccelerationDefaultTime"
constexpr u32 kText_MoveSpeedDefaultLimit = game::exe::var::text::MoveSpeedDefaultLimit;   // "MoveSpeedDefaultLimit"
constexpr u32 kText_MovieCamera = game::exe::var::text::MovieCamera;   // "MovieCamera"
constexpr u32 kText_OverviewModeDefaultHeight = game::exe::var::text::OverviewModeDefaultHeight;   // "OverviewModeDefaultHeight"
constexpr u32 kText_RotationSpeedDefaultLimit = game::exe::var::text::RotationSpeedDefaultLimit;   // "RotationSpeedDefaultLimit"
constexpr u32 kText_Scripts_datatables_MovieCamera_lua = game::exe::var::text::Scripts_datatables_MovieCamera_lua;   // "Scripts\datatables\MovieCamera.lua"
constexpr u32 kText_TargetNames_Text = game::exe::var::text::TargetNames_Text;   // "TargetNames_Text"
constexpr u32 kText_TempEditArrow_Icon = game::exe::var::text::TempEditArrow_Icon;   // "TempEditArrow_Icon"
constexpr u32 kText_TempEditCursor_Icon = game::exe::var::text::TempEditCursor_Icon;   // "TempEditCursor_Icon"
constexpr u32 kText_down_Icon = game::exe::var::text::down_Icon;   // "down_Icon"
constexpr u32 kText_up_Icon = game::exe::var::text::up_Icon;   // "up_Icon"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_38>& g_109CF04 = global<Ref<Object_38>>(game::exe::var::application);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_36* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_36*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline HudMovieCamera* operator_new(Word a1) { return call<HudMovieCamera*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline Object_3* function_5BDD40() { return callVia<Object_3*>(k3_005BDD40, game::exe::fn::other::fn_5BDD40, 0); }
inline Object_5* MissionTreeScreen_FindMissionByName(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_005C3470, game::exe::fn::missionTreeScreen::findMissionByName, self, {a1, a2}); }
inline s32 MissionTree_DestroyGroup(Word self) { return callVia<s32>(k3_005C9B60, game::exe::fn::script::BSP_MissionTree_DestroyGroup, self); }
inline s32 HudMovieScreen_EnsureMovCam(Word self) { return callVia<s32>(k3_005CC000, game::exe::fn::hud::BSP_HudMovieScreen_EnsureMovCam, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline BSP* HudMovieCamera_Construct(Word self) { return callVia<BSP*>(k3_0079D020, game::exe::fn::camera::BSP_HudMovieCamera_Construct, self); }
inline s32 HudMovieCamera_SeedFromMatrix(Word self, Word a1) { return callVia<s32>(k3_007A0860, game::exe::fn::camera::HudMovieCamera_SeedFromMatrix, self, {a1}); }
inline bool MissionProgress_IsCompleted(Word self, Word a1) { return callVia<bool>(k3_0090C560, game::exe::fn::script::BSP_MissionProgress_IsCompleted, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
}
