// xmenu54c050f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu54c050f_types.h"

namespace game::xmenu54c050f {
constexpr u32 kText_Buttonhelp = game::exe::var::text::Buttonhelp;   // "_Buttonhelp"
constexpr u32 kText_CenterIcon_Text = game::exe::var::text::CenterIcon_Text;   // "CenterIcon_Text"
constexpr u32 kText_CenterText_Text = game::exe::var::text::CenterText_Text;   // "CenterText_Text"
constexpr u32 kText_CenterText_pc_Text = game::exe::var::text::CenterText_pc_Text;   // "CenterText_pc_Text"
constexpr u32 kText_Center_pc_FrameBox = game::exe::var::text::Center_pc_FrameBox;   // "Center_pc_FrameBox"
constexpr u32 kText_FE_helpline = game::exe::var::text::FE_helpline;   // "FE_helpline"
constexpr u32 kText_Left1Icon_Text = game::exe::var::text::Left1Icon_Text;   // "Left1Icon_Text"
constexpr u32 kText_Left1Text_Text = game::exe::var::text::Left1Text_Text;   // "Left1Text_Text"
constexpr u32 kText_Left1Text_pc_Text = game::exe::var::text::Left1Text_pc_Text;   // "Left1Text_pc_Text"
constexpr u32 kText_Left1_pc_FrameBox = game::exe::var::text::Left1_pc_FrameBox;   // "Left1_pc_FrameBox"
constexpr u32 kText_Left2Icon_Text = game::exe::var::text::Left2Icon_Text;   // "Left2Icon_Text"
constexpr u32 kText_Left2Text_Text = game::exe::var::text::Left2Text_Text;   // "Left2Text_Text"
constexpr u32 kText_Left2Text_pc_Text = game::exe::var::text::Left2Text_pc_Text;   // "Left2Text_pc_Text"
constexpr u32 kText_Left2_pc_FrameBox = game::exe::var::text::Left2_pc_FrameBox;   // "Left2_pc_FrameBox"
constexpr u32 kText_Right1Icon_Text = game::exe::var::text::Right1Icon_Text;   // "Right1Icon_Text"
constexpr u32 kText_Right1Text_Text = game::exe::var::text::Right1Text_Text;   // "Right1Text_Text"
constexpr u32 kText_Right1Text_pc_Text = game::exe::var::text::Right1Text_pc_Text;   // "Right1Text_pc_Text"
constexpr u32 kText_Right1_pc_FrameBox = game::exe::var::text::Right1_pc_FrameBox;   // "Right1_pc_FrameBox"
constexpr u32 kText_Right2Icon_Text = game::exe::var::text::Right2Icon_Text;   // "Right2Icon_Text"
constexpr u32 kText_Right2Text_Text = game::exe::var::text::Right2Text_Text;   // "Right2Text_Text"
constexpr u32 kText_Right2Text_pc_Text = game::exe::var::text::Right2Text_pc_Text;   // "Right2Text_pc_Text"
constexpr u32 kText_Right2_pc_FrameBox = game::exe::var::text::Right2_pc_FrameBox;   // "Right2_pc_FrameBox"
constexpr u32 kText_button_FrameBox = game::exe::var::text::button_FrameBox;   // "button_FrameBox"
constexpr u32 kText_content_helpline2_Text = game::exe::var::text::content_helpline2_Text;   // "content_helpline2_Text"
constexpr u32 kText_content_helpline_Text = game::exe::var::text::content_helpline_Text;   // "content_helpline_Text"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
inline s32 TextContext_SetGlyphReference(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00531130, game::exe::fn::hud::BSP_TextContext_SetGlyphReference, self, {a1, a2, a3}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
}
}
