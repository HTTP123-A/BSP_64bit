// xnetwork5d09a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d09a0e_types.h"

namespace game::xnetwork5d09a0e {
constexpr u32 kText_ChatModeOff_Group = 0xCF1A98;   // "ChatModeOff_Group"
constexpr u32 kText_ChatModeOn_Group = 0xCF1AD8;   // "ChatModeOn_Group"
constexpr u32 kText_Lobby_Group = 0xCF1A8C;   // "Lobby_Group"
constexpr u32 kText_MessageTemplate_Text = 0xCF1AAC;   // "MessageTemplate_Text"
constexpr u32 kText_SendMessage_Text = 0xCF1AC4;   // "SendMessage_Text"
inline Ref<SoundRequestQueue>& g_E188A8 = global<Ref<SoundRequestQueue>>(0xE188A8);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<InGameInterfaceManager>& g_E198C4 = global<Ref<InGameInterfaceManager>>(0xE198C4);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(0xF8BBF4);
namespace exe {
inline s32 TextEditor_SetActive(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A966E0, 0xA966E0, self, {a1, a2}); }
inline s32 TextOwner_DispatchQueuedEvents(Word self, Word a1) { return call<s32>(0xA96F40, self, {a1}); }
inline float* GuiWidget_GetSize(Word self) { return call<float*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return call<Vec3*>(0xAA67F0, self); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_DetachChild(Word self, Word a1) { return call<s32>(0xAA83A0, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, 0xAA83F0, self); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiText*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SubmitUtf16(Word self, Word a1) { return call<s32>(0xAB6AB0, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Ref<Object_26>* function_425AC0(Word self) { return callVia<Ref<Object_26>*>(k3_00425AC0, 0x425AC0, self); }
inline s32 GlobalConfig_GetSingleton(Word self) { return call<s32>(0x432650, self); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline Object_25* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return call<Object_25*>(0x4BA6D0, self, {a1, a2}); }
inline Object_12* SoundRequestQueue_GetSingleton(Word self) { return call<Object_12*>(0x4C1B90, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline WideString* WideString_ConstructFromCString(Word self, Word a1) { return call<WideString*>(0x4C5E60, self, {a1}); }
inline s32 GuiScreens_ParkWidgets(Word a1, Word a2) { return call<s32>(0x4D6480, 0, {a1, a2}); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline s32 function_519E00(Word self) { return call<s32>(0x519E00, self); }
inline s32 WideString_ConstructFromWide(Word self, Word a1) { return callVia<s32>(k3_0052E0F0, 0x52E0F0, self, {a1}); }
inline bool InGameInterfaceManager_TransitionPending(Word self) { return call<bool>(0x5B66D0, self); }
inline float* function_5CF010(Word self) { return call<float*>(0x5CF010, self); }
inline WideString* WideString_Concat(Word self, Word a1, Word a2) { return callVia<WideString*>(k3_005CF570, 0x5CF570, self, {a1, a2}); }
inline Object_28* STL_ChatOverlayList_Erase(Word self, Word a1, Word a2, Word a3) { return call<Object_28*>(0x5CF8A0, self, {a1, a2, a3}); }
inline s32 MultiChatScreen_RefreshModeLabel(Word self) { return callVia<s32>(k3_005D07E0, 0x5D07E0, self); }
inline s32 MultiChatScreen_FormatMessageRow(Word ebx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callWith<s32>(0x5D09A0, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4, a5}); }
inline bool MultiChatScreen_RebuildMessageRows(Word self, Word a1, Word a2) { return callVia<bool>(k3_005D0C60, 0x5D0C60, self, {a1, a2}); }
inline s32 MultiChatScreen_SetChatMode(Word self, Word a1) { return callVia<s32>(k3_005D11F0, 0x5D11F0, self, {a1}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline s32 MultiMenu_ClosePauseInterface(Word self) { return callVia<s32>(k3_006882A0, 0x6882A0, self); }
inline s32 Session_SendChat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x772170, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
