// xlayouta4b7f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayouta4b7f0e_types.h"

namespace game::xlayouta4b7f0e {
constexpr u32 kFunction_XLiveIpc_DecodeProbe = game::exe::fn::network::BSP_XLiveIpc_DecodeProbe;
constexpr u32 kFunction_XLiveIpc_EncodeProbe = game::exe::fn::network::BSP_XLiveIpc_EncodeProbe;
constexpr u32 kImport_GetLastError = game::exe::var::import::kernel32_GetLastError;   // import
constexpr u32 kImport_GetSystemTime = game::exe::var::imports::systemTime;   // import
constexpr u32 kImport_SetEvent = game::exe::var::import::kernel32_SetEvent;   // import
constexpr u32 kImport_Sleep = game::exe::var::import::kernel32_Sleep;   // import
constexpr u32 kImport_WaitForSingleObject = game::exe::var::import::kernel32_WaitForSingleObject;   // import
constexpr u32 kText_MatchMaking_Query_ID_s = game::exe::var::text::MatchMaking_Query_ID_s;   // "MatchMaking Query ID %s"
constexpr u32 kText_MatchMaking_Query_Set_Mode_COMPETITIVE = game::exe::var::text::MatchMaking_Query_Set_Mode_COMPETITIVE;   // "MatchMaking Query Set Mode COMPETITIVE"
constexpr u32 kText_MatchMaking_Query_Set_Mode_DUEL = game::exe::var::text::MatchMaking_Query_Set_Mode_DUEL;   // "MatchMaking Query Set Mode DUEL"
constexpr u32 kText_MatchMaking_Query_Set_Mode_ESCORT = game::exe::var::text::MatchMaking_Query_Set_Mode_ESCORT;   // "MatchMaking Query Set Mode ESCORT"
constexpr u32 kText_MatchMaking_Query_Set_Mode_IC = game::exe::var::text::MatchMaking_Query_Set_Mode_IC;   // "MatchMaking Query Set Mode IC"
constexpr u32 kText_MatchMaking_Query_Set_Mode_SIEGE = game::exe::var::text::MatchMaking_Query_Set_Mode_SIEGE;   // "MatchMaking Query Set Mode SIEGE"
inline s32& g_CE225C = global<s32>(game::exe::var::imports::closeHandle);
inline Ref<Object_8>& g_F8A2FC = global<Ref<Object_8>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline s32& g_F8AC38 = global<s32>(game::exe::var::data::data_F8AC38);
inline s32& g_F8AC3C = global<s32>(game::exe::var::data::data_F8AC3C);
inline s32& g_F8AC40 = global<s32>(game::exe::var::data::data_F8AC40);
inline s32& g_F8AC44 = global<s32>(game::exe::var::data::data_F8AC44);
inline s32& g_F8AC50 = global<s32>(game::exe::var::data::data_F8AC50);
inline u8& g_F8AC58 = global<u8>(game::exe::var::data::data_F8AC58);
inline s32& g_F8AC60 = global<s32>(game::exe::var::data::data_F8AC60);
inline s32& g_F8AC68 = global<s32>(game::exe::var::data::data_F8AC68);
inline u8& g_F8AC70 = global<u8>(game::exe::var::data::data_F8AC70);
inline s32& g_F8AC78 = global<s32>(game::exe::var::data::data_F8AC78);
inline s32& g_F8AC80 = global<s32>(game::exe::var::data::data_F8AC80);
inline u8& g_F8AC88 = global<u8>(game::exe::var::data::data_F8AC88);
inline u32& g_F8AC90 = global<u32>(game::exe::var::data::data_F8AC90);
inline Ref<Object_26>& g_F8B9A0 = global<Ref<Object_26>>(game::exe::var::data::data_F8B9A0);
namespace exe {

}
}
