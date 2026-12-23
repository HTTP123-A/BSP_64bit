#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "local_host_transport_types.h"

namespace game::net_local_host_transport {
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
inline Ref<NetworkSystem>& g_F8A2FC = global<Ref<NetworkSystem>>(game::exe::var::networkSession);
}  // namespace game::net_local_host_transport
