// xshared5d5690e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared5d5690e_types.h"

namespace game::xshared5d5690e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kTable_LogoSequence = game::exe::var::rdata::rdata_CF76E4;   // table of functions
constexpr u32 kTable_ShipyardStockRecord = game::exe::var::rdata::rdata_CF69A8;   // table of functions
constexpr u32 kText__8e = game::exe::var::rdata::rdata_CF6494;   // " 8e"
constexpr u32 kText_h = game::exe::var::rdata::rdata_CF7184;   // "@!h"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Game>& g_E195CC = global<Ref<Game>>(game::exe::var::data::data_E195CC);
inline s32& g_E195D0 = global<s32>(game::exe::var::data::data_E195D0);
inline s32& g_E198A4 = global<s32>(game::exe::var::menu::logoMovieDoneValue);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(game::exe::var::view);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 ProfileManager_GetSingleton(Word self) { return callVia<s32>(k3_00425C20, game::exe::fn::mission::checkpoints, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 ProfileManager_ClearCheckpointAndRewrite() { return callVia<s32>(k3_00437C70, game::exe::fn::mission::clearCheckpoint, 0); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 OptionRow_Destruct(Word self) { return callVia<s32>(k3_005EFDC0, game::exe::fn::other::BSP_OptionRow_Destruct, self); }
inline s32 HudPauseScreen_Resume(Word self) { return callVia<s32>(k3_005FD440, game::exe::fn::mission::closePauseMenu, self); }
inline Object_12* function_625420(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_12*>(k3_00625420, game::exe::fn::other::fn_625420, self, {a1, a2, a3, a4}); }
inline u8 Unit_IsSelectableForControl(Word self, Word edx_, Word a1) { return callRegistersVia<u8>(k3_00645060, game::exe::fn::entity::isSelectable, self, edx_, {a1}); }
inline s32 ObserverMember_Cleanup(Word self) { return callVia<s32>(k3_00653390, game::exe::fn::other::BSP_ObserverMember_Cleanup, self); }
inline s32 FrontEndManager_DestroyBase(Word self) { return callVia<s32>(k3_00684FA0, game::exe::fn::menu::endManager, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline Game* Session_KickPlayerPeer(Word self, Word a1) { return callVia<Game*>(k3_0076C790, game::exe::fn::network::BSP_Session_KickPlayerPeer, self, {a1}); }
}
}
