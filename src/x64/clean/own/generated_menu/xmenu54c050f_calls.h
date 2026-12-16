// xmenu54c050f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu54c050f_types.h"

namespace game::xmenu54c050f {
constexpr u32 kText_Buttonhelp = 0xCEE218;   // "_Buttonhelp"
constexpr u32 kText_CenterIcon_Text = 0xCEE1C8;   // "CenterIcon_Text"
constexpr u32 kText_CenterText_Text = 0xCEE1D8;   // "CenterText_Text"
constexpr u32 kText_CenterText_pc_Text = 0xCEE134;   // "CenterText_pc_Text"
constexpr u32 kText_Center_pc_FrameBox = 0xCEE0D0;   // "Center_pc_FrameBox"
constexpr u32 kText_FE_helpline = 0xCEE224;   // "FE_helpline"
constexpr u32 kText_Left1Icon_Text = 0xCEE1A8;   // "Left1Icon_Text"
constexpr u32 kText_Left1Text_Text = 0xCEE1B8;   // "Left1Text_Text"
constexpr u32 kText_Left1Text_pc_Text = 0xCEE120;   // "Left1Text_pc_Text"
constexpr u32 kText_Left1_pc_FrameBox = 0xCEE0BC;   // "Left1_pc_FrameBox"
constexpr u32 kText_Left2Icon_Text = 0xCEE168;   // "Left2Icon_Text"
constexpr u32 kText_Left2Text_Text = 0xCEE178;   // "Left2Text_Text"
constexpr u32 kText_Left2Text_pc_Text = 0xCEE0F8;   // "Left2Text_pc_Text"
constexpr u32 kText_Left2_pc_FrameBox = 0xCEE094;   // "Left2_pc_FrameBox"
constexpr u32 kText_Right1Icon_Text = 0xCEE188;   // "Right1Icon_Text"
constexpr u32 kText_Right1Text_Text = 0xCEE198;   // "Right1Text_Text"
constexpr u32 kText_Right1Text_pc_Text = 0xCEE10C;   // "Right1Text_pc_Text"
constexpr u32 kText_Right1_pc_FrameBox = 0xCEE0A8;   // "Right1_pc_FrameBox"
constexpr u32 kText_Right2Icon_Text = 0xCEE148;   // "Right2Icon_Text"
constexpr u32 kText_Right2Text_Text = 0xCEE158;   // "Right2Text_Text"
constexpr u32 kText_Right2Text_pc_Text = 0xCEE0E4;   // "Right2Text_pc_Text"
constexpr u32 kText_Right2_pc_FrameBox = 0xCEE080;   // "Right2_pc_FrameBox"
constexpr u32 kText_button_FrameBox = 0xCEE06C;   // "button_FrameBox"
constexpr u32 kText_content_helpline2_Text = 0xCEE1E8;   // "content_helpline2_Text"
constexpr u32 kText_content_helpline_Text = 0xCEE200;   // "content_helpline_Text"
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, 0x531030, self, {a1}); }
inline s32 TextContext_SetGlyphReference(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00531130, 0x531130, self, {a1, a2, a3}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
}
}
