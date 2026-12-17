// xmenu51f830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu51f830e_types.h"

namespace game::xmenu51f830e {
constexpr u32 kTable_CheatMenuScreen = game::exe::vtable::CheatMenuScreen;   // table of functions
constexpr u32 kTable_ObserverHandle = game::exe::vtable::EntityWatcher;   // table of functions
constexpr u32 kText_CheatMenu = game::exe::var::text::CheatMenu;   // "_CheatMenu"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(game::exe::var::view);
namespace exe {
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, game::exe::fn::ai::BSP_CameraMover_SetTarget, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline BSP* ShipCamera_ConstructBase(Word self) { return callVia<BSP*>(k3_00519290, game::exe::fn::ships::BSP_ShipCamera_ConstructBase, self); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return callVia<s32>(k3_0051E730, game::exe::fn::weaponGroups::aimBinoculars, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return callVia<s32>(k3_0051E8E0, game::exe::fn::binoculars::reset, self); }
inline Object_3* DebugRenderFlags_GetSingleton(Word self) { return callVia<Object_3*>(k3_0051F520, game::exe::fn::hotScene::makeDebugOptions, self); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00521370, game::exe::fn::other::BSP_Direction_ToPitchYaw, self, edx_, {a1}); }
inline s32 TMPL_PtrFloatHeap_PushHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00521D40, game::exe::fn::other::TMPL_PtrFloatHeap_PushHeap_00521d40, self, edx_, {a1, a2, a3}); }
inline s32 TMPL_PtrFloat_Med3(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00522CF0, game::exe::fn::other::TMPL_PtrFloat_Med3_00522cf0, self, edx_, {a1}); }
inline s32 TMPL_PtrFloatHeap_AdjustHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00522D60, game::exe::fn::other::TMPL_PtrFloatHeap_AdjustHeap_00522d60, self, edx_, {a1, a2, a3}); }
inline s32 TMPL_PtrFloat_Median(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00523740, game::exe::fn::other::TMPL_PtrFloat_Median_00523740, self, edx_, {a1}); }
inline s32 DebugTextList_DestroyRows(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::hud::BSP_DebugTextList_DestroyRows, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return callVia<s32>(k3_005470C0, game::exe::fn::weaponGroups::release, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00549260, game::exe::fn::weaponGroups::bind, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline u8 SzurkeNyil_ContainsUnit(Word self, Word a1) { return callVia<u8>(k3_008DDF90, game::exe::fn::hud::isTarget, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
}
