// xlayout5da000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout5da000e_types.h"

namespace game::xlayout5da000e {
constexpr u32 kFunction_PromptResult_CloseGame = game::exe::fn::other::BSP_PromptResult_CloseGame;
constexpr u32 kFunction_PromptResult_LeaveLobby = game::exe::fn::network::BSP_PromptResult_LeaveLobby;
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_multi_lobby_clientleaveconfirm = game::exe::var::text::FE_multi_lobby_clientleaveconfirm;   // "FE.multi_lobby_clientleaveconfirm"
constexpr u32 kText_FE_multi_lobby_serverleaveconfirm = game::exe::var::text::FE_multi_lobby_serverleaveconfirm;   // "FE.multi_lobby_serverleaveconfirm"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_E19594 = global<s32>(game::exe::var::data::data_E19594);
inline String& g_E195C4 = global<String>(game::exe::var::data::data_E195C4);
inline Ref<Object_12>& g_E198AC = global<Ref<Object_12>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
namespace exe {
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return callVia<s32>(k3_004C8950, game::exe::fn::hud::BSP_Game_SetCommandLineText, self, {a1}); }
inline s32 function_5D5160(Word self) { return callVia<s32>(k3_005D5160, game::exe::fn::network::fn_5D5160, self); }
inline s32 MultiGameLobby_ApplySettings() { return callVia<s32>(k3_005D62B0, game::exe::fn::network::BSP_MultiGameLobby_ApplySettings, 0); }
inline u64 MultiGameLobby_SelectedMapNumberMask(Word a1) { callVia<u32>(k3_005D9C50, game::exe::fn::network::BSP_MultiGameLobby_SelectedMapNumberMask, 0, {a1}); return bothWords(); }
inline s32 MultiGameLobby_ConfirmLeave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_ConfirmLeave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
