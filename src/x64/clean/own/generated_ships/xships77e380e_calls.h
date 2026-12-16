// xships77e380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships77e380e_types.h"

namespace game::xships77e380e {
constexpr u32 kFunction_ReconDetectionRecord_Destruct = 0x804300;
constexpr u32 kTable_ShipyardCamera = 0xD044B8;   // table of functions
constexpr u32 kTable_ShipyardCamera_ = 0xD0449C;   // table of functions
constexpr u32 kTable_ShipyardCamera__ = 0xD04494;   // table of functions
constexpr u32 kTable_ShipyardCamera___ = 0xD0447C;   // table of functions
constexpr u32 kTable_UnitOwnerEntity = 0xD03E80;   // table of functions
constexpr u32 kTable_UnitOwnerEntity_ = 0xD03E68;   // table of functions
constexpr u32 kTable_UnitOwnerEntity__ = 0xD03E60;   // table of functions
constexpr u32 kTable_UnitOwnerEntity___ = 0xD03E5C;   // table of functions
constexpr u32 kTable_UnitOwnerEntity____ = 0xD03E54;   // table of functions
constexpr u32 kText_Invincible = 0xCF8800;   // "Invincible"
constexpr u32 kText_OwnerPlayer = 0xCF882C;   // "OwnerPlayer"
inline u8& g_E0AF20 = global<u8>(0xE0AF20);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<Object_9>& g_F87198 = global<Ref<Object_9>>(0xF87198);
inline s32& g_F876B0 = global<s32>(0xF876B0);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 CameraMover_ConstructBase(Word self) { return call<s32>(0x432750, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E9F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_10* function_4C2220(Word a1, Word a2, Word a3) { return call<Object_10*>(0x4C2220, 0, {a1, a2, a3}); }
inline s32 NativeUnitRegistry_GrowCount(Word self, Word a1) { return call<s32>(0x4CEE30, self, {a1}); }
inline s32 ObserverMember9348_Destruct(Word self) { return call<s32>(0x6E0860, self); }
inline s32 SessionMessage_ConstructEntityRelease(Word self, Word a1) { return callVia<s32>(k3_00779780, 0x779780, self, {a1}); }
inline s32 STL_List_Tidy(Word self) { return call<s32>(0x77B980, self); }
inline s32 STL_List_Remove(Word self, Word a1) { return call<s32>(0x77BEA0, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 List_Clear(Word self) { return callVia<s32>(k3_0077D930, 0x77D930, self); }
inline Object_13* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_13*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, 0x9277E0, self); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
