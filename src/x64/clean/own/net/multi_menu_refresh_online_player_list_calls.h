#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "multi_menu_refresh_online_player_list_types.h"

namespace game::net_multi_menu_refresh_online_player_list {
inline u8& g_E08701 = global<u8>(game::exe::var::data::data_E08701);
inline Ref<OnlineService>& g_F8A2FC = global<Ref<OnlineService>>(game::exe::var::networkSession);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
inline s32 OnlinePlayerInfo_Assign(Word self, Word a1) { return callVia<s32>(k3_006883B0, game::exe::fn::other::BSP_OnlinePlayerInfo_Assign, self, {a1}); }
inline s32 STL_List_ClearStrings(Word self) { return callVia<s32>(k3_00688780, game::exe::fn::other::STL_List_ClearStrings_00688780, self); }
}
}
