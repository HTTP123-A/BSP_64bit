// xships97f7e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships97f7e0e_types.h"

namespace game::xships97f7e0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kTable_WarningManager_ = 0xD1AF24;   // table of functions
constexpr u32 kTable_WarningManager__ = 0xD1AF2C;   // table of functions
constexpr u32 kText_player = 0xD199D0;   // "player"
constexpr u32 kText_repair = 0xCFD994;   // "repair"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<WarningMessageTable>& g_F8A0C4 = global<Ref<WarningMessageTable>>(0xF8A0C4);
namespace exe {
inline s32 SpatialIndex_CellOfPoint(Word self, Word edx_) { return callRegisters<s32>(0x98AD60, self, edx_); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline bool Aabb_Overlaps(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<bool>(k3_0085BF20, 0x85BF20, self, edx_, {a1, a2}); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, 0x884A00, self, {a1}); }
inline s32 variant_construct_entity(Word self, Word a1) { return callVia<s32>(k3_00884A90, 0x884A90, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline s32 PowerupRandomNameMap_LookupOrInsert(Word self, Word a1) { return callVia<s32>(k3_008EC460, 0x8EC460, self, {a1}); }
inline s32 function_975EA0(Word self, Word a1) { return call<s32>(0x975EA0, self, {a1}); }
inline s32 Warning_AddMessage(Word self, Word a1) { return call<s32>(0x976B00, self, {a1}); }
inline String* WarningMessageTable_PickVariant(Word self, Word a1) { return call<String*>(0x979B50, self, {a1}); }
inline s32 WarningChannel_Evaluate(Word a1, Word a2, Word a3) { return call<s32>(0x97B8C0, 0, {a1, a2, a3}); }
inline s32 Warning_ResolveEntitySoundKeys(Word self, Word a1, Word a2) { return call<s32>(0x97D650, self, {a1, a2}); }
inline Object_10* WarningManager_ChannelIndex(Word self, Word a1) { return call<Object_10*>(0x980150, self, {a1}); }
}
}
