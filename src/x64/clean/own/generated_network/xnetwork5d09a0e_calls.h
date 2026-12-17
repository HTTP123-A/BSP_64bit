// xnetwork5d09a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d09a0e_types.h"

namespace game::xnetwork5d09a0e {
constexpr u32 kText_ChatModeOff_Group = game::exe::var::text::ChatModeOff_Group;   // "ChatModeOff_Group"
constexpr u32 kText_ChatModeOn_Group = game::exe::var::text::ChatModeOn_Group;   // "ChatModeOn_Group"
constexpr u32 kText_Lobby_Group = game::exe::var::text::Lobby_Group;   // "Lobby_Group"
constexpr u32 kText_MessageTemplate_Text = game::exe::var::text::MessageTemplate_Text;   // "MessageTemplate_Text"
constexpr u32 kText_SendMessage_Text = game::exe::var::text::SendMessage_Text;   // "SendMessage_Text"
inline Ref<SoundRequestQueue>& g_E188A8 = global<Ref<SoundRequestQueue>>(game::exe::var::theGame);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<InGameInterfaceManager>& g_E198C4 = global<Ref<InGameInterfaceManager>>(game::exe::var::view);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(game::exe::var::inputDevices);
namespace exe {
inline s32 TextEditor_SetActive(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A966E0, game::exe::fn::textEditor::setActive, self, {a1, a2}); }
inline s32 TextOwner_DispatchQueuedEvents(Word self, Word a1) { return callVia<s32>(k3_00A96F40, game::exe::fn::hud::BSP_TextOwner_DispatchQueuedEvents, self, {a1}); }
inline float* GuiWidget_GetSize(Word self) { return callVia<float*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return callVia<Vec3*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_DetachChild(Word self, Word a1) { return callVia<s32>(k3_00AA83A0, game::exe::fn::hud::BSP_GuiWidget_DetachChild, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, game::exe::fn::network::fn_AA83F0, self); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiText*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SubmitUtf16(Word self, Word a1) { return callVia<s32>(k3_00AB6AB0, game::exe::fn::hud::BSP_GuiText_SubmitUtf16, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Ref<Object_26>* function_425AC0(Word self) { return callVia<Ref<Object_26>*>(k3_00425AC0, game::exe::fn::network::fn_425AC0, self); }
inline s32 GlobalConfig_GetSingleton(Word self) { return callVia<s32>(k3_00432650, game::exe::fn::score::settings, self); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline Object_25* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return callVia<Object_25*>(k3_004BA6D0, game::exe::fn::menu::device, self, {a1, a2}); }
inline Object_12* SoundRequestQueue_GetSingleton(Word self) { return callVia<Object_12*>(k3_004C1B90, game::exe::fn::sound::requests, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline WideString* WideString_ConstructFromCString(Word self, Word a1) { return callVia<WideString*>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 GuiScreens_ParkWidgets(Word a1, Word a2) { return callVia<s32>(k3_004D6480, game::exe::fn::mission::hidePanels, 0, {a1, a2}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 function_519E00(Word self) { return callVia<s32>(k3_00519E00, game::exe::fn::network::fn_519E00, self); }
inline s32 WideString_ConstructFromWide(Word self, Word a1) { return callVia<s32>(k3_0052E0F0, game::exe::fn::other::BSP_WideString_ConstructFromWide_0052e0f0, self, {a1}); }
inline bool InGameInterfaceManager_TransitionPending(Word self) { return callVia<bool>(k3_005B66D0, game::exe::fn::other::BSP_InGameInterfaceManager_TransitionPending, self); }
inline float* function_5CF010(Word self) { return callVia<float*>(k3_005CF010, game::exe::fn::network::fn_5CF010, self); }
inline WideString* WideString_Concat(Word self, Word a1, Word a2) { return callVia<WideString*>(k3_005CF570, game::exe::fn::other::BSP_WideString_Concat, self, {a1, a2}); }
inline Object_28* STL_ChatOverlayList_Erase(Word self, Word a1, Word a2, Word a3) { return callVia<Object_28*>(k3_005CF8A0, game::exe::fn::other::STL_ChatOverlayList_Erase, self, {a1, a2, a3}); }
inline s32 MultiChatScreen_RefreshModeLabel(Word self) { return callVia<s32>(k3_005D07E0, game::exe::fn::models::BSP_MultiChatScreen_RefreshModeLabel, self); }
inline s32 MultiChatScreen_FormatMessageRow(Word ebx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callWith<s32>(game::exe::fn::other::BSP_MultiChatScreen_FormatMessageRow, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4, a5}); }
inline bool MultiChatScreen_RebuildMessageRows(Word self, Word a1, Word a2) { return callVia<bool>(k3_005D0C60, game::exe::fn::other::BSP_MultiChatScreen_RebuildMessageRows, self, {a1, a2}); }
inline s32 MultiChatScreen_SetChatMode(Word self, Word a1) { return callVia<s32>(k3_005D11F0, game::exe::fn::other::BSP_MultiChatScreen_SetChatMode, self, {a1}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 MultiMenu_ClosePauseInterface(Word self) { return callVia<s32>(k3_006882A0, game::exe::fn::hud::BSP_MultiMenu_ClosePauseInterface, self); }
inline s32 Session_SendChat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00772170, game::exe::fn::network::BSP_Session_SendChat, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
