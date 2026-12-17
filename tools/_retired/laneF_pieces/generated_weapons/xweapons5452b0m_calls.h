// xweapons5452b0m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons5452b0m_types.h"

namespace game::xweapons5452b0m {
constexpr u32 kText_FE_multi_createdroprate = game::exe::var::text::FE_multi_createdroprate;   // "FE.multi_createdroprate"
constexpr u32 kText_FE_multi_createrankmax = game::exe::var::text::FE_multi_createrankmax;   // "FE.multi_createrankmax"
constexpr u32 kText_FE_multi_createrankmin = game::exe::var::text::FE_multi_createrankmin;   // "FE.multi_createrankmin"
inline Ref<Object_7>& g_F8A2FC = global<Ref<Object_7>>(game::exe::var::networkSession);
namespace exe {
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 CameraMover_OrbitTargetFromYaw(Word self, Word a1) { return callVia<s32>(k3_0042C940, game::exe::fn::weaponGroups::turnCamera, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
}
}
