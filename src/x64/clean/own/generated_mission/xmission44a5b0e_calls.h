// xmission44a5b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission44a5b0e_types.h"

namespace game::xmission44a5b0e {
constexpr u32 kTable_DialogCommandHidePanel = game::exe::var::rdata::rdata_CE4940;   // table of functions
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_hidepanel = game::exe::var::text::hidepanel;   // "hidepanel"
constexpr u32 kText_msg = game::exe::var::text::msg;   // "msg"
constexpr u32 kText_panel = game::exe::var::text::panel;   // "panel"
constexpr u32 kText_pause = game::exe::var::text::pause;   // "pause"
constexpr u32 kText_setpanel = game::exe::var::text::setpanel;   // "setpanel"
constexpr u32 kText_time = game::exe::var::text::time;   // "time"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline Ref<Object_12>& g_E19A70 = global<Ref<Object_12>>(game::exe::var::data::data_E19A70);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 DialogCommand_WriteBase(Word self, Word a1) { return callVia<s32>(k3_0044C060, game::exe::fn::other::BSP_DialogCommand_WriteBase, self, {a1}); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, game::exe::fn::sea::modifierProduct, self, {a1, a2}); }
}
}
