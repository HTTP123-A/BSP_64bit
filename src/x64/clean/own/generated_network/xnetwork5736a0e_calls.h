// xnetwork5736a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5736a0e_types.h"

namespace game::xnetwork5736a0e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_MultiSessionBrowserScreen = 0xCEF134;   // table of functions
constexpr u32 kTable_MultiSessionBrowserScreen_ = 0xCEF120;   // table of functions
constexpr u32 kTable_MultiSessionBrowserScreen__ = 0xCEF100;   // table of functions
constexpr u32 kText_RANK = 0xCEF15C;   // "RANK"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 TMPL_SessionRecordHeap_PopHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0x5729B0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, 0xA3EAE0, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<String*>(0x436630, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline u8* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return call<u8*>(0x5070C0, self, {a1}); }
inline bool SessionRecord_HasRequiredContent(Word self) { return callVia<bool>(k3_00568490, 0x568490, self); }
inline s32 MultiSessionBrowserScreen_LayoutFilterRows(Word self) { return callVia<s32>(k3_00568930, 0x568930, self); }
inline s32 function_56A090(Word self, Word a1) { return call<s32>(0x56A090, self, {a1}); }
inline Object_11* function_56A430() { return call<Object_11*>(0x56A430, 0); }
inline bool SessionRecord_LessBySortKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_0056A870, 0x56A870, self, {a1, a2}); }
inline s32 SessionRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0x570A30, self, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, 0x571AF0, self, edx_, {a1, a2}); }
inline s32 TMPL_SessionRecord_SortHelper(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00571CE0, 0x571CE0, self, edx_, {a1, a2, a3}); }
inline s32 function_5720E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5720E0, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionRecord_Swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_005725A0, 0x5725A0, self, edx_); }
inline s32 function_572F90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x572F90, self, edx_, {a1, a2, a3, a4}); }
inline s32 TMPL_SessionRecord_Median(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00573030, 0x573030, self, edx_, {a1, a2}); }
inline s32 function_573490(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00573490, 0x573490, self, {a1, a2, a3, a4, a5}); }
inline bool SessionFilter_ReadRankSetting(Word self) { return callVia<bool>(k3_00574050, 0x574050, self); }
inline s32 GuiScroller_RecaptureBasePositions(Word self) { return callVia<s32>(k3_006833F0, 0x6833F0, self); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, 0x683610, self); }
}
}
