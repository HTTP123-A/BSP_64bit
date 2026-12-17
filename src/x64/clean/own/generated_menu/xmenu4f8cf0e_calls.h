// xmenu4f8cf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4f8cf0e_types.h"

namespace game::xmenu4f8cf0e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_BlackMovie_Icon = game::exe::var::text::BlackMovie_Icon;   // "BlackMovie_Icon"
constexpr u32 kText_FullScreenMovies = game::exe::var::text::FullScreenMovies;   // "_FullScreenMovies"
constexpr u32 kText_MoviePlay_Movie = game::exe::var::text::MoviePlay_Movie;   // "MoviePlay_Movie"
constexpr u32 kText_ShrinkWideScreen_Movie = game::exe::var::text::ShrinkWideScreen_Movie;   // "ShrinkWideScreen_Movie"
inline float& g_E18D50 = global<float>(game::exe::var::data::data_E18D50);
inline float& g_E18D54 = global<float>(game::exe::var::data::data_E18D54);
inline float& g_E18D58 = global<float>(game::exe::var::data::data_E18D58);
inline float& g_E18D5C = global<float>(game::exe::var::data::data_E18D5C);
inline u8& g_E18D60 = global<u8>(game::exe::var::data::data_E18D60);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_5* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
}
}
