// xmenu50fdb0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu50fdb0f_types.h"

namespace game::xmenu50fdb0f {
constexpr u32 kText_AO = game::exe::var::text::AO;   // "AO_"
constexpr u32 kText_CA = game::exe::var::text::CA;   // "CA_"
constexpr u32 kText_FE_tactical = game::exe::var::text::FE_tactical;   // "FE_tactical"
constexpr u32 kText_FE_tactical_listbox = game::exe::var::text::FE_tactical_listbox;   // "FE_tactical_listbox"
constexpr u32 kText_FE_tactical_text = game::exe::var::text::FE_tactical_text;   // "FE_tactical_text"
constexpr u32 kText_FE_unitlib_nounit_d1 = game::exe::var::text::FE_unitlib_nounit_d1;   // "FE.unitlib_nounit_d1"
constexpr u32 kText_FE_unitlib_nounit_d2 = game::exe::var::text::FE_unitlib_nounit_d2;   // "FE.unitlib_nounit_d2"
constexpr u32 kText_FE_unitlib_nounit_d3 = game::exe::var::text::FE_unitlib_nounit_d3;   // "FE.unitlib_nounit_d3"
constexpr u32 kText_FE_unitlib_nounlock = game::exe::var::text::FE_unitlib_nounlock;   // "FE.unitlib_nounlock"
constexpr u32 kText_GA = game::exe::var::text::GA;   // "GA_"
constexpr u32 kText_MA = game::exe::var::text::MA;   // "MA_"
constexpr u32 kText_RANK = game::exe::var::text::RANK_CEBC28;   // "RANK_"
constexpr u32 kText_RUA = game::exe::var::text::RUA;   // "RUA_"
constexpr u32 kText_SA = game::exe::var::text::SA;   // "SA_"
constexpr u32 kText_colourremap_tga = game::exe::var::text::colourremap_tga;   // "colourremap.tga"
constexpr u32 kText_common_whiteGui_tga = game::exe::var::text::common_whiteGui_tga;   // "common/whiteGui.tga"
constexpr u32 kText_fe_lobby_unlock_disabled_tga = game::exe::var::text::fe_lobby_unlock_disabled_tga;   // "fe/lobby/unlock_disabled.tga"
constexpr u32 kText_hdr_RCS_usn_04_Defend_G_tga = game::exe::var::text::hdr_RCS_usn_04_Defend_G_tga;   // "hdr_RCS_usn_04_Defend_G.tga"
constexpr u32 kText_hdr_rcs_usn_04_defend_g_ocean_tga = game::exe::var::text::hdr_rcs_usn_04_defend_g_ocean_tga;   // "hdr_rcs_usn_04_defend_g_ocean.tga"
constexpr u32 kText_oceannormalmap04_tga = game::exe::var::text::oceannormalmap04_tga;   // "oceannormalmap04.tga"
inline Ref<Object_7>& g_E19900 = global<Ref<Object_7>>(game::exe::var::mission::awards);
inline Ref<Object_14>& g_F8D394 = global<Ref<Object_14>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_6* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_6*>(k3_00AA2660, game::exe::fn::gui::textureOf, 0, {a1, a2, a3, a4}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_13* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, game::exe::fn::other::BSP_TacticalLibraryEntry_Destruct, self); }
inline s32 TacticalLibraryPreview_SetupEnvironment(Word self) { return callVia<s32>(k3_00502480, game::exe::fn::other::BSP_TacticalLibraryPreview_SetupEnvironment, self); }
inline s32 TacticalLibraryScreen_LoadClassTables(Word self) { return callVia<s32>(k3_00504130, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadClassTables, self); }
inline s32 function_50AD00(Word self, Word a1) { return callVia<s32>(k3_0050AD00, game::exe::fn::other::fn_50AD00, self, {a1}); }
inline s32 TacticalLibraryScreen_LoadPowerUpLib(Word self) { return callVia<s32>(k3_0050B8E0, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadPowerUpLib, self); }
inline s32 TacticalLibraryScreen_LoadNoseArt(Word self) { return callVia<s32>(k3_0050BF00, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadNoseArt, self); }
inline s32 TacticalLibraryScreen_LoadMovieList(Word self) { return callVia<s32>(k3_0050C300, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadMovieList, self); }
inline s32 TacticalLibraryScreen_LoadTutorialLib(Word self) { return callVia<s32>(k3_0050C760, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib, self); }
inline s32 TacticalLibraryScreen_LoadUnitLib(Word self) { return callVia<s32>(k3_0050CE70, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib, self); }
inline Object_10* AwardTable_FindRecord(Word self, Word a1) { return callVia<Object_10*>(k3_0050FC30, game::exe::fn::mission::findAward, self, {a1}); }
}
}
