// xnetwork656670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork656670e_types.h"

namespace game::xnetwork656670e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_MultiMenu = game::exe::var::rdata::rdata_CF7820;   // table of functions
constexpr u32 kTable_SessionMessageA9 = game::exe::var::rdata::rdata_CF6500;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_GVMultiMenu_PushRequestInterface_req_s_s = game::exe::var::text::GVMultiMenu_PushRequestInterface_req_s_s;   // "GVMultiMenu::PushRequestInterface() req:%s set:%s"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_E08700 = global<u8>(game::exe::var::data::data_E08700);
inline s32* const table_E08CD8 = &global<s32>(game::exe::var::data::data_E08CD8);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(game::exe::var::view);
inline Ref<Object_8>& g_F8894C = global<Ref<Object_8>>(game::exe::var::data::data_F8894C);
inline Ref<Object_16>& g_F8A2FC = global<Ref<Object_16>>(game::exe::var::networkSession);
namespace exe {
inline s32 function_4254B0_0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AA0E00, game::exe::fn::guiManager::setEnabled, self, {a1}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 STL_WString_AssignN(Word self, Word a1, Word a2) { return callVia<s32>(k3_0067D5A0, game::exe::fn::other::STL_WString_AssignN_0067d5a0, self, {a1, a2}); }
inline s32 FrontEndManager_Deactivate(Word self) { return callVia<s32>(k3_00683AA0, game::exe::fn::other::BSP_FrontEndManager_Deactivate, self); }
inline s32 FrontEndManager_ConstructBase(Word self) { return callVia<s32>(k3_00684E10, game::exe::fn::menu::managerBase, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 function_688830(Word self, Word a1) { return callVia<s32>(k3_00688830, game::exe::fn::other::fn_688830, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
}
}
