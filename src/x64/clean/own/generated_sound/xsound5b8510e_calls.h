// xsound5b8510e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsound5b8510e_types.h"

namespace game::xsound5b8510e {
constexpr u32 kText_Shortcut_Icon = game::exe::var::text::Shortcut_Icon;   // "Shortcut_Icon"
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(game::exe::var::view);
inline u8& g_F88989 = global<u8>(game::exe::var::data::subtitlesOn);
namespace exe {
inline Object_11* GuiWidget_GetSize(Word self) { return call<Object_11*>(game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(game::exe::fn::widget::place, self, {a1}); }
inline s32* GuiWidget_GetLocalPosition(Word self) { return call<s32*>(game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline Object_7* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_7*>(game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(game::exe::fn::widget::clone, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
}
}
