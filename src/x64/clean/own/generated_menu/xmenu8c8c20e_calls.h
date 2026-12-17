// xmenu8c8c20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu8c8c20e_types.h"

namespace game::xmenu8c8c20e {
constexpr u32 kImport_CreateDirectoryA = game::exe::var::imports::createDirectory;   // import
constexpr u32 kImport_SHGetSpecialFolderPathA = game::exe::var::imports::specialFolder;   // import
constexpr u32 kText_Battlestations_Pacific = game::exe::var::text::Battlestations_Pacific;   // "\Battlestations-Pacific"
constexpr u32 kText_FE_opt_game_imperial = game::exe::var::text::FE_opt_game_imperial;   // "FE.opt_game_imperial"
constexpr u32 kText_FE_opt_game_metric = game::exe::var::text::FE_opt_game_metric;   // "FE.opt_game_metric"
constexpr u32 kText_options_txt = game::exe::var::text::options_txt_D15AE0;   // "\options.txt"
inline Ref<Object_10>& g_F88974 = global<Ref<Object_10>>(game::exe::var::mission::languages);
inline s32& g_F88978 = global<s32>(game::exe::var::data::data_F88978);
inline Ref<TRIV>& g_F8ABE8 = global<Ref<TRIV>>(game::exe::var::users);
namespace exe {
inline s32 TRIV_body(Word self) { return callVia<s32>(k3_00A3E500, game::exe::fn::other::TRIV_body_00a3e500, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline GuiWidget* GuiManager_FindPageByName(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AA3140, game::exe::fn::hud::BSP_GuiManager_FindPageByName, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 TextScanner_AcceptToken(Word self) { return callVia<s32>(k3_00BEE800, game::exe::fn::mission::takeWord, self); }
inline CString* TextScanner_PeekToken(Word self) { return callVia<CString*>(k3_00BEE8E0, game::exe::fn::mission::peekWord, self); }
inline s32 strcspn(Word a1, Word a2) { return callVia<s32>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 Settings_RestoreSelectedUserControls(Word self) { return callVia<s32>(k3_008D45D0, game::exe::fn::other::BSP_Settings_RestoreSelectedUserControls, self); }
}
}
