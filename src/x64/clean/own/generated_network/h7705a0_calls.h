#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7705a0_types.h"

namespace game::h7705a0 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_4>& g_E198AC = global<Ref<Object_4>>(0xE198AC);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(0xE198B4);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Game_SetLocalPlayerSlot(Word self, Word a1) { return callVia<s32>(k3_004B4740, 0x4B4740, self, {a1}); }
inline s32 Game_BindParticipantRecordToSlot(Word self, Word a1, Word a2) { return call<s32>(0x4BB630, self, {a1, a2}); }
inline s32 Game_RestoreMissionParticipantRecord(Word self, Word a1) { return callVia<s32>(k3_004BB660, 0x4BB660, self, {a1}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(0x515BC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_OnLocalSlotChanged(Word self) { return callVia<s32>(k3_005D9D60, 0x5D9D60, self); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, 0x687860, self, {a1, a2}); }
}
}
