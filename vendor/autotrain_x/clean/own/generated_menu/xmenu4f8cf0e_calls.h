// xmenu4f8cf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmenu4f8cf0e_types.h"

namespace game::xmenu4f8cf0e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_BlackMovie_Icon = 0xCEAEBC;   // "BlackMovie_Icon"
constexpr u32 kText_FullScreenMovies = 0xCEAEF4;   // "_FullScreenMovies"
constexpr u32 kText_MoviePlay_Movie = 0xCEAECC;   // "MoviePlay_Movie"
constexpr u32 kText_ShrinkWideScreen_Movie = 0xCEAEDC;   // "ShrinkWideScreen_Movie"
inline float& g_E18D50 = global<float>(0xE18D50);
inline float& g_E18D54 = global<float>(0xE18D54);
inline float& g_E18D58 = global<float>(0xE18D58);
inline float& g_E18D5C = global<float>(0xE18D5C);
inline u8& g_E18D60 = global<u8>(0xE18D60);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_5* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_5*>(0xAA7E00, self, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
}
}
