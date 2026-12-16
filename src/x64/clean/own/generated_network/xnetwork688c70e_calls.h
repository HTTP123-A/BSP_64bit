// xnetwork688c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork688c70e_types.h"

namespace game::xnetwork688c70e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_SessionMessage = 0xCF85F0;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCF8624;   // table of functions
constexpr u32 kText_GVMultiMenu_Init = 0xCF78B0;   // "GVMultiMenu::Init"
constexpr u32 kText_GVMultiMenu_PushRequestInterface_req_s_s = 0xCF7834;   // "GVMultiMenu::PushRequestInterface() req:%s set:%s"
inline s32* const table_E08CD8 = &global<s32>(0xE08CD8);
inline s32& g_E08D34 = global<s32>(0xE08D34);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline Ref<Object_20>& g_E198E4 = global<Ref<Object_20>>(0xE198E4);
inline u8& g_F88950 = global<u8>(0xF88950);
inline Ref<Object_31>& g_F8A2FC = global<Ref<Object_31>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, 0xA3EAD0, self); }
inline s32 GuiManager_SetEnabled(Word self, Word a1) { return call<s32>(0xAA0E00, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline Object_19* MultiSessionBrowserScreen_Construct(Word self) { return callVia<Object_19*>(k3_00574240, 0x574240, self); }
inline MultiGlobals* MultiLobbyOptionRegistry_GetSingleton(Word self) { return call<MultiGlobals*>(0x576B10, self); }
inline Object_10* MultiChatScreen_Construct(Word self) { return callVia<Object_10*>(k3_005CFDA0, 0x5CFDA0, self); }
inline s32 MultiErrorScreen_SetErrorCode(Word self, Word a1) { return call<s32>(0x5D2E70, self, {a1}); }
inline MultiErrorScreen* MultiErrorScreen_Construct(Word self) { return callVia<MultiErrorScreen*>(k3_005D2F90, 0x5D2F90, self); }
inline Object_18* MultiGameLobbyScreen_Construct(Word self) { return callVia<Object_18*>(k3_005E3290, 0x5E3290, self); }
inline Object_16* MultiMainMenuScreen_Construct(Word self) { return call<Object_16*>(0x5E6D90, self); }
inline Object_17* MultiModeSelectorScreen_Construct(Word self) { return call<Object_17*>(0x5EA8C0, self); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, 0x684600, self, {a1, a2}); }
inline s32 FrontEndManager_Activate(Word self) { return call<s32>(0x684700, self); }
inline s32 Singleton_Destroy(Word self) { return call<s32>(0x687C00, self); }
inline s32 function_688830(Word self, Word a1) { return call<s32>(0x688830, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 MultiMenu_PopRequestInterfaceUpTo(Word self, Word a1) { return callVia<s32>(k3_00688B20, 0x688B20, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, 0x688C70, self); }
inline s32 MultiMenu_RefreshOnlinePlayerList() { return callVia<s32>(k3_00689310, 0x689310, 0); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, 0x68AB80, self, {a1, a2}); }
inline s32 function_693830(Word self) { return call<s32>(0x693830, self); }
inline Object_23* ObserverLockOwner_Get(Word self) { return call<Object_23*>(0x694280, self); }
inline s32 function_695940() { return callVia<s32>(k3_00695940, 0x695940, 0); }
inline s32 function_695C50(Word self, Word a1) { return callVia<s32>(k3_00695C50, 0x695C50, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 Session_RefreshFromOnlineSession(Word self) { return callVia<s32>(k3_0076F0E0, 0x76F0E0, self); }
inline s32 MultiGlobals_LoadLobbyTables(Word self) { return call<s32>(0x8D2F50, self); }
inline s32 VehicleClass_GetRegistryId(Word self) { return call<s32>(0x95B9C0, self); }
}
}
