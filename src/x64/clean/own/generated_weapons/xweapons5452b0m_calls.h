// xweapons5452b0m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons5452b0m_types.h"

namespace game::xweapons5452b0m {
constexpr u32 kText_FE_multi_createdroprate = 0xCEED10;   // "FE.multi_createdroprate"
constexpr u32 kText_FE_multi_createrankmax = 0xCEED28;   // "FE.multi_createrankmax"
constexpr u32 kText_FE_multi_createrankmin = 0xCEED44;   // "FE.multi_createrankmin"
inline Ref<Object_7>& g_F8A2FC = global<Ref<Object_7>>(0xF8A2FC);
namespace exe {
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 CameraMover_OrbitTargetFromYaw(Word self, Word a1) { return call<s32>(0x42C940, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
}
}
