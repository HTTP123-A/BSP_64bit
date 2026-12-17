// xnetwork5736a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5736a0e_types.h"

namespace game::xnetwork5736a0e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_MultiSessionBrowserScreen = game::exe::var::rdata::rdata_CEF134;   // table of functions
constexpr u32 kTable_MultiSessionBrowserScreen_ = game::exe::var::rdata::rdata_CEF120;   // table of functions
constexpr u32 kTable_MultiSessionBrowserScreen__ = game::exe::var::rdata::rdata_CEF100;   // table of functions
constexpr u32 kText_RANK = game::exe::var::text::RANK;   // "RANK"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 TMPL_SessionRecordHeap_PopHeap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::network::TMPL_SessionRecordHeap_PopHeap_005729b0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedUsername, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<String*>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline u8* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<u8*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline bool SessionRecord_HasRequiredContent(Word self) { return callVia<bool>(k3_00568490, game::exe::fn::network::BSP_SessionRecord_HasRequiredContent, self); }
inline s32 MultiSessionBrowserScreen_LayoutFilterRows(Word self) { return callVia<s32>(k3_00568930, game::exe::fn::network::BSP_MultiSessionBrowserScreen_LayoutFilterRows, self); }
inline s32 function_56A090(Word self, Word a1) { return callVia<s32>(k3_0056A090, game::exe::fn::other::fn_56A090, self, {a1}); }
inline Object_11* function_56A430() { return callVia<Object_11*>(k3_0056A430, game::exe::fn::other::fn_56A430, 0); }
inline bool SessionRecord_LessBySortKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_0056A870, game::exe::fn::network::BSP_SessionRecord_LessBySortKey, self, {a1, a2}); }
inline s32 SessionRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00570A30, game::exe::fn::network::BSP_SessionRecord_CopyConstruct, self, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, game::exe::fn::network::BSP_SessionRecord_DestroyRange, self, edx_, {a1, a2}); }
inline s32 TMPL_SessionRecord_SortHelper(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00571CE0, game::exe::fn::network::TMPL_SessionRecord_SortHelper_00571ce0, self, edx_, {a1, a2, a3}); }
inline s32 function_5720E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005720E0, game::exe::fn::other::fn_5720E0, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionRecord_Swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_005725A0, game::exe::fn::network::BSP_SessionRecord_Swap, self, edx_); }
inline s32 function_572F90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00572F90, game::exe::fn::other::fn_572F90, self, edx_, {a1, a2, a3, a4}); }
inline s32 TMPL_SessionRecord_Median(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00573030, game::exe::fn::network::TMPL_SessionRecord_Median_00573030, self, edx_, {a1, a2}); }
inline s32 function_573490(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00573490, game::exe::fn::network::fn_573490, self, {a1, a2, a3, a4, a5}); }
inline bool SessionFilter_ReadRankSetting(Word self) { return callVia<bool>(k3_00574050, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, self); }
inline s32 GuiScroller_RecaptureBasePositions(Word self) { return callVia<s32>(k3_006833F0, game::exe::fn::screen::recaptureScroller, self); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, game::exe::fn::menu::constructScroller, self); }
}
}
