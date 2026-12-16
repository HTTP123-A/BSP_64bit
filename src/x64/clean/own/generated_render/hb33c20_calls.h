#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb33c20_types.h"

namespace game::hb33c20 {
constexpr u32 kImport_ExitThread = 0xCE22C8;   // import
inline s32& g_CE2144 = global<s32>(0xCE2144);
inline s32& g_CE2230 = global<s32>(0xCE2230);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline float& g_108D6E4 = global<float>(0x108D6E4);
inline Ref<Object_6>& g_1090AB0 = global<Ref<Object_6>>(0x1090AB0);
namespace exe {
inline bool D3D9Renderer_IsDeviceLifecycleBusy(Word self) { return callVia<bool>(k3_00B20220, 0xB20220, self); }
}
}
