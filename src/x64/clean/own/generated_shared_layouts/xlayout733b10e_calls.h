// xlayout733b10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout733b10e_types.h"

namespace game::xlayout733b10e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CFF2BC;   // table of functions
constexpr u32 kTable_SessionMessage53 = game::exe::var::rdata::rdata_CFE96C;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CFF354;   // table of functions
constexpr u32 kText_ColumnGap = game::exe::var::text::ColumnGap;   // "ColumnGap"
constexpr u32 kText_Columns = game::exe::var::text::Columns;   // "Columns"
constexpr u32 kText_HP = game::exe::var::text::HP;   // "HP"
constexpr u32 kText_Offset = game::exe::var::text::Offset;   // "Offset"
constexpr u32 kText_Position = game::exe::var::text::Position;   // "Position"
constexpr u32 kText_Reverse = game::exe::var::text::Reverse;   // "Reverse"
constexpr u32 kText_RowGap = game::exe::var::text::RowGap;   // "RowGap"
constexpr u32 kText_Rows = game::exe::var::text::Rows;   // "Rows"
constexpr u32 kText_Speed = game::exe::var::text::Speed;   // "Speed"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_23>& g_F89A54 = global<Ref<Object_23>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_22>& g_F89AA8 = global<Ref<Object_22>>(game::exe::var::data::secondUnitTable);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedUsername, self); }
inline u16* operator_new(Word a1) { return call<u16*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_743350(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00743350, game::exe::fn::other::fn_743350, self, {a1, a2, a3, a4}); }
inline s32 PlayerProfile_SetName(Word self, Word a1) { return callVia<s32>(k3_007F9290, game::exe::fn::files::BSP_PlayerProfile_SetName, self, {a1}); }
inline s32 PlayerProfile_SetDisplayName(Word self, Word a1) { return callVia<s32>(k3_007F9340, game::exe::fn::files::BSP_PlayerProfile_SetDisplayName, self, {a1}); }
}
}
