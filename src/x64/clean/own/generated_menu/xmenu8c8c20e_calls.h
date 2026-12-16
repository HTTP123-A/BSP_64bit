// xmenu8c8c20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu8c8c20e_types.h"

namespace game::xmenu8c8c20e {
constexpr u32 kImport_CreateDirectoryA = 0xCE227C;   // import
constexpr u32 kImport_SHGetSpecialFolderPathA = 0xCE22F0;   // import
constexpr u32 kText_Battlestations_Pacific = 0xD15AF0;   // "\Battlestations-Pacific"
constexpr u32 kText_FE_opt_game_imperial = 0xD15AC0;   // "FE.opt_game_imperial"
constexpr u32 kText_FE_opt_game_metric = 0xD15AAC;   // "FE.opt_game_metric"
constexpr u32 kText_options_txt = 0xD15AE0;   // "\options.txt"
inline Ref<Object_10>& g_F88974 = global<Ref<Object_10>>(0xF88974);
inline s32& g_F88978 = global<s32>(0xF88978);
inline Ref<TRIV>& g_F8ABE8 = global<Ref<TRIV>>(0xF8ABE8);
namespace exe {
inline s32 TRIV_body(Word self) { return call<s32>(0xA3E500, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline GuiWidget* GuiManager_FindPageByName(Word self, Word a1) { return call<GuiWidget*>(0xAA3140, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 TextScanner_AcceptToken(Word self) { return callVia<s32>(k3_00BEE800, 0xBEE800, self); }
inline CString* TextScanner_PeekToken(Word self) { return callVia<CString*>(k3_00BEE8E0, 0xBEE8E0, self); }
inline s32 strcspn(Word a1, Word a2) { return call<s32>(0xBF9A50, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 Settings_RestoreSelectedUserControls(Word self) { return callVia<s32>(k3_008D45D0, 0x8D45D0, self); }
}
}
