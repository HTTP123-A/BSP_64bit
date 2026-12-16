// xships846320e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships846320e_types.h"

namespace game::xships846320e {
constexpr u32 kText_classid = 0xCF8878;   // "classid"
constexpr u32 kText_count = 0xCF86D8;   // "count"
constexpr u32 kText_stock = 0xCF86B8;   // "stock"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 LuaObject_SetNewTableAtIndex(Word self, Word a1) { return call<s32>(0xB66670, self, {a1}); }
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return call<s32>(0xB67460, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return call<s32>(0xB67930, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 Unit_GetPropertyReconLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779BB0, 0x779BB0, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return call<Vec3*>(0x7AF800, self, {a1, a2}); }
inline s32 Shipyard_CreateLaunchedUnit(Word self, Word a1) { return call<s32>(0x844FC0, self, {a1}); }
inline s32 UnitGameObject_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_00953CC0, 0x953CC0, self, {a1}); }
}
}
