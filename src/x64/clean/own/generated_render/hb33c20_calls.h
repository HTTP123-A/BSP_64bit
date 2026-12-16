#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb33c20_types.h"

namespace game::hb33c20 {
constexpr u32 kImport_ExitThread = game::exe::var::import::kernel32_ExitThread;   // import
inline s32& g_CE2144 = global<s32>(game::exe::var::import::kernel32_SwitchToThread);
inline s32& g_CE2230 = global<s32>(game::exe::var::import::kernel32_Sleep);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline float& g_108D6E4 = global<float>(game::exe::var::data::data_108D6E4);
inline Ref<Object_6>& g_1090AB0 = global<Ref<Object_6>>(game::exe::var::timer);
namespace exe {
inline bool D3D9Renderer_IsDeviceLifecycleBusy(Word self) { return callVia<bool>(k3_00B20220, game::exe::fn::render::BSP_D3D9Renderer_IsDeviceLifecycleBusy, self); }
}
}
