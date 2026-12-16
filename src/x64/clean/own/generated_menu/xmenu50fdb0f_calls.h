// xmenu50fdb0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu50fdb0f_types.h"

namespace game::xmenu50fdb0f {
constexpr u32 kText_AO = 0xCEBC1C;   // "AO_"
constexpr u32 kText_CA = 0xCEBC24;   // "CA_"
constexpr u32 kText_FE_tactical = 0xCEBD24;   // "FE_tactical"
constexpr u32 kText_FE_tactical_listbox = 0xCEBCFC;   // "FE_tactical_listbox"
constexpr u32 kText_FE_tactical_text = 0xCEBD10;   // "FE_tactical_text"
constexpr u32 kText_FE_unitlib_nounit_d1 = 0xCEBC74;   // "FE.unitlib_nounit_d1"
constexpr u32 kText_FE_unitlib_nounit_d2 = 0xCEBC5C;   // "FE.unitlib_nounit_d2"
constexpr u32 kText_FE_unitlib_nounit_d3 = 0xCEBC44;   // "FE.unitlib_nounit_d3"
constexpr u32 kText_FE_unitlib_nounlock = 0xCEB184;   // "FE.unitlib_nounlock"
constexpr u32 kText_GA = 0xCEBC10;   // "GA_"
constexpr u32 kText_MA = 0xCEBC20;   // "MA_"
constexpr u32 kText_RANK = 0xCEBC28;   // "RANK_"
constexpr u32 kText_RUA = 0xCEBC14;   // "RUA_"
constexpr u32 kText_SA = 0xCEBC0C;   // "SA_"
constexpr u32 kText_colourremap_tga = 0xCEBCEC;   // "colourremap.tga"
constexpr u32 kText_common_whiteGui_tga = 0xCEBC30;   // "common/whiteGui.tga"
constexpr u32 kText_fe_lobby_unlock_disabled_tga = 0xCEBC8C;   // "fe/lobby/unlock_disabled.tga"
constexpr u32 kText_hdr_RCS_usn_04_Defend_G_tga = 0xCEBCAC;   // "hdr_RCS_usn_04_Defend_G.tga"
constexpr u32 kText_hdr_rcs_usn_04_defend_g_ocean_tga = 0xCEBCC8;   // "hdr_rcs_usn_04_defend_g_ocean.tga"
constexpr u32 kText_oceannormalmap04_tga = 0xCEB4F0;   // "oceannormalmap04.tga"
inline Ref<Object_7>& g_E19900 = global<Ref<Object_7>>(0xE19900);
inline Ref<Object_14>& g_F8D394 = global<Ref<Object_14>>(0xF8D394);
namespace exe {
inline Object_6* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return call<Object_6*>(0xAA2660, 0, {a1, a2, a3, a4}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_13* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<Object_13*>(0x469840, self, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, 0x4FD1D0, self); }
inline s32 TacticalLibraryPreview_SetupEnvironment(Word self) { return call<s32>(0x502480, self); }
inline s32 TacticalLibraryScreen_LoadClassTables(Word self) { return call<s32>(0x504130, self); }
inline s32 function_50AD00(Word self, Word a1) { return call<s32>(0x50AD00, self, {a1}); }
inline s32 TacticalLibraryScreen_LoadPowerUpLib(Word self) { return call<s32>(0x50B8E0, self); }
inline s32 TacticalLibraryScreen_LoadNoseArt(Word self) { return call<s32>(0x50BF00, self); }
inline s32 TacticalLibraryScreen_LoadMovieList(Word self) { return callVia<s32>(k3_0050C300, 0x50C300, self); }
inline s32 TacticalLibraryScreen_LoadTutorialLib(Word self) { return call<s32>(0x50C760, self); }
inline s32 TacticalLibraryScreen_LoadUnitLib(Word self) { return call<s32>(0x50CE70, self); }
inline Object_10* AwardTable_FindRecord(Word self, Word a1) { return callVia<Object_10*>(k3_0050FC30, 0x50FC30, self, {a1}); }
}
}
