// xmenu638b20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu638b20e_types.h"

namespace game::xmenu638b20e {
constexpr u32 kTable_HudBefogoMarker = game::exe::vtable::FogMarker;   // table of functions
constexpr u32 kTable_HudColourIconSet = game::exe::var::rdata::hudColourIconSetVtable;   // table of functions
constexpr u32 kTable_HudNameMarker = game::exe::var::rdata::rdata_CF5778;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_GUI_markers = game::exe::var::text::GUI_markers;   // "GUI_markers"
constexpr u32 kText_NameMarker_Text = game::exe::var::text::NameMarker_Text;   // "NameMarker_Text"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
inline Ref<EntityPose>& g_E188D8 = global<Ref<EntityPose>>(game::exe::var::playerObject);
inline float& g_E197C8 = global<float>(game::exe::var::data::lowestY);
inline float& g_E197D0 = global<float>(game::exe::var::data::leftEdgeX);
inline float& g_E197D8 = global<float>(game::exe::var::data::leftLimitX);
inline Ref<Object_4>& g_109CF04 = global<Ref<Object_4>>(game::exe::var::application);
namespace exe {
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline Object_15* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<Object_15*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 Camera_GetViewMatrix(Word self) { return callVia<s32>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline UnitInstance* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<UnitInstance*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline UnitInstance* Game_GetControlledVehicle() { return callVia<UnitInstance*>(k3_004B4B00, game::exe::fn::hud::playerUnit, 0); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
}
}
