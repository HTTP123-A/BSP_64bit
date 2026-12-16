#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h68ac30_types.h"

namespace game::h68ac30 {
inline u8& g_E08880 = global<u8>(0xE08880);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline s32& g_E188D8 = global<s32>(0xE188D8);
namespace exe {
inline Object_2* SoundRequestQueue_GetSingleton(Word self) { return call<Object_2*>(0x4C1B90, self); }
inline Object_2* GameInputContexts_PushLevel(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<Object_2*>(k3_004D8AE0, 0x4D8AE0, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 FrontEndScreens_SetLevel2Set(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004F85D0, 0x4F85D0, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 InGameInterface_LeaveUnitRequestLevel(Word self) { return callVia<s32>(k3_0068AB30, 0x68AB30, self); }
}
}
