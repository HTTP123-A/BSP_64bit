// xnetwork688c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork688c70e_types.h"

namespace game::xnetwork688c70e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SessionMessage = game::exe::vtable::QueueMessage;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CF8624;   // table of functions
constexpr u32 kText_GVMultiMenu_Init = game::exe::var::text::GVMultiMenu_Init;   // "GVMultiMenu::Init"
constexpr u32 kText_GVMultiMenu_PushRequestInterface_req_s_s = game::exe::var::text::GVMultiMenu_PushRequestInterface_req_s_s;   // "GVMultiMenu::PushRequestInterface() req:%s set:%s"
inline s32* const table_E08CD8 = &global<s32>(game::exe::var::data::data_E08CD8);
inline s32& g_E08D34 = global<s32>(game::exe::var::data::data_E08D34);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline Ref<Object_20>& g_E198E4 = global<Ref<Object_20>>(game::exe::var::shared::telling);
inline u8& g_F88950 = global<u8>(game::exe::var::data::data_F88950);
inline Ref<Object_31>& g_F8A2FC = global<Ref<Object_31>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AA0E00, game::exe::fn::guiManager::setEnabled, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline Object_19* MultiSessionBrowserScreen_Construct(Word self) { return callVia<Object_19*>(k3_00574240, game::exe::fn::network::BSP_MultiSessionBrowserScreen_Construct, self); }
inline MultiGlobals* MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<MultiGlobals*>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
inline Object_10* MultiChatScreen_Construct(Word self) { return callVia<Object_10*>(k3_005CFDA0, game::exe::fn::other::BSP_MultiChatScreen_Construct, self); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return callVia<s32>(k3_005D2E70, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, self, {a1}); }
inline MultiErrorScreen* MultiErrorScreen_Construct(Word self) { return callVia<MultiErrorScreen*>(k3_005D2F90, game::exe::fn::other::BSP_MultiErrorScreen_Construct, self); }
inline Object_18* MultiGameLobbyScreen_Construct(Word self) { return callVia<Object_18*>(k3_005E3290, game::exe::fn::network::BSP_MultiGameLobbyScreen_Construct, self); }
inline Object_16* MultiMainMenuScreen_Construct(Word self) { return callVia<Object_16*>(k3_005E6D90, game::exe::fn::hud::BSP_MultiMainMenuScreen_Construct, self); }
inline Object_17* MultiModeSelectorScreen_Construct(Word self) { return callVia<Object_17*>(k3_005EA8C0, game::exe::fn::other::BSP_MultiModeSelectorScreen_Construct, self); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, game::exe::fn::other::BSP_FrontEndManager_ApplyInterfaceRequest, self, {a1, a2}); }
inline s32 FrontEndManager_Activate(Word self) { return callVia<s32>(k3_00684700, game::exe::fn::menu::activateManager, self); }
inline s32 Singleton_Destroy(Word self) { return callVia<s32>(k3_00687C00, game::exe::fn::app::BSP_Singleton_Destroy_00f8894c, self); }
inline s32 function_688830(Word self, Word a1) { return callVia<s32>(k3_00688830, game::exe::fn::other::fn_688830, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 MultiMenu_PopRequestInterfaceUpTo(Word self, Word a1) { return callVia<s32>(k3_00688B20, game::exe::fn::hud::BSP_MultiMenu_PopRequestInterfaceUpTo, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, self); }
inline s32 MultiMenu_RefreshOnlinePlayerList() { return callVia<s32>(k3_00689310, game::exe::fn::hud::BSP_MultiMenu_RefreshOnlinePlayerList, 0); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
inline s32 function_693830(Word self) { return callVia<s32>(k3_00693830, game::exe::fn::other::fn_693830, self); }
inline Object_23* ObserverLockOwner_Get(Word self) { return callVia<Object_23*>(k3_00694280, game::exe::fn::shared::lockOfLinks, self); }
inline s32 function_695940() { return callVia<s32>(k3_00695940, game::exe::fn::scene::fn_695940, 0); }
inline s32 function_695C50(Word self, Word a1) { return callVia<s32>(k3_00695C50, game::exe::fn::network::fn_695C50, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 Session_RefreshFromOnlineSession(Word self) { return callVia<s32>(k3_0076F0E0, game::exe::fn::network::BSP_Session_RefreshFromOnlineSession, self); }
inline s32 MultiGlobals_LoadLobbyTables(Word self) { return callVia<s32>(k3_008D2F50, game::exe::fn::network::BSP_MultiGlobals_LoadLobbyTables, self); }
inline s32 VehicleClass_GetRegistryId(Word self) { return callVia<s32>(k3_0095B9C0, game::exe::fn::other::BSP_VehicleClass_GetRegistryId, self); }
}
}
