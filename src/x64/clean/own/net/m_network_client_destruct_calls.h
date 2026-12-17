#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "m_network_client_destruct_types.h"

namespace game::net_m_network_client_destruct {
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 MNetwork_Destruct(Word self) { return callVia<s32>(k3_007844E0, game::exe::fn::network::BSP_MNetwork_Destruct, self); }
}
}
