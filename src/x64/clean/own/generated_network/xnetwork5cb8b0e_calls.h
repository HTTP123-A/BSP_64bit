// xnetwork5cb8b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5cb8b0e_types.h"

namespace game::xnetwork5cb8b0e {
constexpr u32 kTable_MultiChatScreen = 0xCF19C0;   // table of functions
constexpr u32 kTable_MultiChatScreen_ = 0xCF1998;   // table of functions
constexpr u32 kText_Chat = 0xCF1990;   // "_Chat"
constexpr u32 kText_x = 0xCF1A80;   // ": "
inline u8& g_E12F34 = global<u8>(0xE12F34);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
namespace exe {
inline s32 TextListenerBase_Destroy(Word self) { return callVia<s32>(k3_00A97140, 0xA97140, self); }
inline s32 TextListenerBase_Construct(Word self) { return callVia<s32>(k3_00A97260, 0xA97260, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetCursorMode(Word self, Word a1) { return call<s32>(0xAB95F0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 GlobalConfig_GetSingleton(Word self) { return call<s32>(0x432650, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline Object_10* function_5CEE20() { return call<Object_10*>(0x5CEE20, 0); }
inline Object_11* function_5CEE40() { return call<Object_11*>(0x5CEE40, 0); }
inline s32 STL_ChatOverlayList_DestroyNodeValue(Word self) { return call<s32>(0x5CF0F0, self); }
inline s32 STL_ChatHistoryList_DestroyNodeValue(Word self) { return call<s32>(0x5CF180, self); }
inline s32 function_5CF910(Word self) { return callVia<s32>(k3_005CF910, 0x5CF910, self); }
inline s32 function_5CF950(Word self) { return callVia<s32>(k3_005CF950, 0x5CF950, self); }
inline s32 MultiChatScreen_ClearLogs(Word self) { return callVia<s32>(k3_005CFB80, 0x5CFB80, self); }
inline s32 GuiText_FitRangeToOneLine(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0067D940, 0x67D940, self, edx_, {a1, a2}); }
inline s32 Session_SendChat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x772170, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
