// xmission44a5b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission44a5b0e_types.h"

namespace game::xmission44a5b0e {
constexpr u32 kTable_DialogCommandHidePanel = 0xCE4940;   // table of functions
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_hidepanel = 0xCE4AB8;   // "hidepanel"
constexpr u32 kText_msg = 0xCE4AD8;   // "msg"
constexpr u32 kText_panel = 0xCE499C;   // "panel"
constexpr u32 kText_pause = 0xCE4AB0;   // "pause"
constexpr u32 kText_setpanel = 0xCE4AC4;   // "setpanel"
constexpr u32 kText_time = 0xCE37A8;   // "time"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline Ref<Object_12>& g_E19A70 = global<Ref<Object_12>>(0xE19A70);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 DialogCommand_WriteBase(Word self, Word a1) { return callVia<s32>(k3_0044C060, 0x44C060, self, {a1}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, 0x8E6430, self, {a1, a2}); }
}
}
