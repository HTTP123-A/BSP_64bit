#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h671d60_types.h"

namespace game::h671d60 {
constexpr u32 kText_globals_unitclass_spawnpoint = 0xCF6B24;   // "globals.unitclass_spawnpoint"
constexpr u32 kText_ingame_sm_cp = 0xCF69CC;   // "ingame.sm_cp|.: "
constexpr u32 kText_ingame_sm_slots = 0xCF6B10;   // "ingame.sm_slots|.: "
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 GuiText_SetLocalisedSource(Word self, Word a1, Word a2) { return call<s32>(0xABAED0, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word a1, Word a2) { return call<s32>(0xABBE50, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(0x4263B0, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline Ref<UnitClass>* UnitIterator_ClassOf(Word self) { return call<Ref<UnitClass>*>(0x59FB60, self); }
inline s32 UnitList_Destroy(Word self) { return call<s32>(0x5A0B80, self); }
inline s32 UnitList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, 0x5AAAF0, self, {a1}); }
inline Ref<Shipyard>* UnitNodeIterator_Shipyard(Word self) { return call<Ref<Shipyard>*>(0x658A60, self); }
inline SelectedGroup* GroupIterator_Group(Word self) { return call<SelectedGroup*>(0x658B50, self); }
inline s32 HudSupportManager_LayoutNameLabel(Word self) { return call<s32>(0x65BBC0, self); }
inline s32 HudSupportManagerScreen_RefreshView(Word self) { return call<s32>(0x670020, self); }
inline s32 AirOps_CountIdleSlots(Word self) { return callVia<s32>(k3_006BDC30, 0x6BDC30, self); }
inline s32 Shipyard_CountIdleSlots(Word self) { return callVia<s32>(k3_008434D0, 0x8434D0, self); }
inline float player_support_points(Word self) { return callFloatVia(k3_00946F00, 0x946F00, self); }
}
}
