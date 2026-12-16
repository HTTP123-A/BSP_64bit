#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h683820_types.h"

namespace game::h683820 {
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(0xF8BBF4);
namespace exe {
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline Object_6* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return call<Object_6*>(0x4BA6D0, self, {a1, a2}); }
inline Object_4* InputManager_GetSingleton(Word self) { return call<Object_4*>(0x4BEC00, self); }
inline Object_7* GuiManager_GetOrCreate(Word self) { return call<Object_7*>(0x4C12B0, self); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, 0x683680, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, 0x683700, self, {a1}); }
}
}
