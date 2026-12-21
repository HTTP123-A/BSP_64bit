#pragma once
#include "../generated_shared_layouts/xlayout688c70e_calls.h"

namespace game::xlayout688c70e::exe {
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AA0E00, game::exe::fn::guiManager::setEnabled, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline MultiGlobals* MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<MultiGlobals*>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
inline Object_10* MultiChatScreen_Construct(Word self) { return callVia<Object_10*>(k3_005CFDA0, game::exe::fn::other::BSP_MultiChatScreen_Construct, self); }
inline MultiErrorScreen* MultiErrorScreen_Construct(Word self) { return callVia<MultiErrorScreen*>(k3_005D2F90, game::exe::fn::other::BSP_MultiErrorScreen_Construct, self); }
inline Object_18* MultiGameLobbyScreen_Construct(Word self) { return callVia<Object_18*>(k3_005E3290, game::exe::fn::network::BSP_MultiGameLobbyScreen_Construct, self); }
inline Object_17* MultiModeSelectorScreen_Construct(Word self) { return callVia<Object_17*>(k3_005EA8C0, game::exe::fn::other::BSP_MultiModeSelectorScreen_Construct, self); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, game::exe::fn::other::BSP_FrontEndManager_ApplyInterfaceRequest, self, {a1, a2}); }
inline s32 FrontEndManager_Activate(Word self) { return callVia<s32>(k3_00684700, game::exe::fn::menu::activateManager, self); }
inline s32 Singleton_Destroy(Word self) { return callVia<s32>(k3_00687C00, game::exe::fn::app::BSP_Singleton_Destroy_00f8894c, self); }
inline s32 function_688830(Word self, Word a1) { return callVia<s32>(k3_00688830, game::exe::fn::other::fn_688830, self, {a1}); }
inline s32 MultiMenu_PopRequestInterfaceUpTo(Word self, Word a1) { return callVia<s32>(k3_00688B20, game::exe::fn::hud::BSP_MultiMenu_PopRequestInterfaceUpTo, self, {a1}); }
inline s32 MultiMenu_RefreshOnlinePlayerList() { return callVia<s32>(k3_00689310, game::exe::fn::hud::BSP_MultiMenu_RefreshOnlinePlayerList, 0); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 Session_RefreshFromOnlineSession(Word self) { return callVia<s32>(k3_0076F0E0, game::exe::fn::network::BSP_Session_RefreshFromOnlineSession, self); }
inline s32 MultiGlobals_LoadLobbyTables(Word self) { return callVia<s32>(k3_008D2F50, game::exe::fn::network::BSP_MultiGlobals_LoadLobbyTables, self); }
inline s32 VehicleClass_GetRegistryId(Word self) { return callVia<s32>(k3_0095B9C0, game::exe::fn::other::BSP_VehicleClass_GetRegistryId, self); }
}
