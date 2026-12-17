// xmenu57c090e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu57c090e_types.h"

namespace game::xmenu57c090e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_LoadingScreen = game::exe::var::rdata::loadingSingletonVtable;   // table of functions
constexpr u32 kTable_LoadingScreen_ = game::exe::var::rdata::rdata_CEF28C;   // table of functions
constexpr u32 kTable_LoadingScreen__ = game::exe::var::rdata::rdata_CEF264;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_mp_loading_05 = game::exe::var::text::mp_loading_05;   // "mp.loading_05"
constexpr u32 kText_mp_loading_12 = game::exe::var::text::mp_loading_12;   // "mp.loading_12"
constexpr u32 kText_mp_loading_24 = game::exe::var::text::mp_loading_24;   // "mp.loading_24"
constexpr u32 kText_wave_Icon = game::exe::var::text::wave_Icon;   // "wave_Icon"
inline s32& g_E0877C = global<s32>(game::exe::var::data::data_E0877C);
inline s32& g_E08784 = global<s32>(game::exe::var::data::data_E08784);
inline s32& g_E08788 = global<s32>(game::exe::var::data::data_E08788);
inline u8& g_E08798 = global<u8>(game::exe::var::data::sideFrameFlag);
inline String& g_E087AC = global<String>(game::exe::var::data::data_E087AC);
inline u8& g_E087B4 = global<u8>(game::exe::var::data::data_E087B4);
inline Ref<OnlineStats>& g_E188A8 = global<Ref<OnlineStats>>(game::exe::var::theGame);
inline Ref<LoadingScreen>& g_E194B4 = global<Ref<LoadingScreen>>(game::exe::var::data::loadingScreen);
inline float& g_E194BC = global<float>(game::exe::var::data::data_E194BC);
inline s32& g_E194D8 = global<s32>(game::exe::var::data::selectedCampaign);
inline Ref<Object_16>& g_E198AC = global<Ref<Object_16>>(game::exe::var::menus::main);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(game::exe::var::mission::translator);
inline Ref<Object_20>& g_1090AB0 = global<Ref<Object_20>>(game::exe::var::timer);
namespace exe {
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9FAD0, game::exe::fn::mission::translate, self, {a1, a2}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline Object_14* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 OnlineStats_UpdateWrite(Word self) { return callVia<s32>(k3_004CAA90, game::exe::fn::other::BSP_OnlineStats_UpdateWrite, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline Object_11* Timestamp_Subtract(Word self, Word a1, Word a2) { return callVia<Object_11*>(k3_00530890, game::exe::fn::other::BSP_Timestamp_Subtract, self, {a1, a2}); }
inline s32 LoadingScreen_RegisterSingleton(Word self) { return callVia<s32>(k3_0057BFF0, game::exe::fn::app::BSP_LoadingScreen_RegisterSingleton, self); }
inline s32 SingletonCEF260_Destruct(Word self) { return callVia<s32>(k3_0057C090, game::exe::fn::app::BSP_SingletonCEF260_Destruct, self); }
inline s32 LoadingScreen_AdvanceHint(Word self) { return callVia<s32>(k3_0057C360, game::exe::fn::other::BSP_LoadingScreen_AdvanceHint, self); }
inline s32 LoadingScreen_TickHint(Word self) { return callVia<s32>(k3_0057C4C0, game::exe::fn::other::BSP_LoadingScreen_TickHint, self); }
inline s32 LoadingScreen_PublishConfig(Word self) { return callVia<s32>(k3_0057CFF0, game::exe::fn::loadingScreen::publishConfig, self); }
}
}
