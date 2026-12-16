// xships4e9910e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4e9910e_types.h"

namespace game::xships4e9910e {
constexpr u32 kText_Type = 0xCE4780;   // "Type"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
namespace exe {
inline LandingPoint* operator_new(Word a1) { return call<LandingPoint*>(0xBF55BE, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 SceneEntity_SetName(Word self, Word a1) { return callVia<s32>(k3_0048D6C0, 0x48D6C0, self, {a1}); }
inline Object_4* LandingPoint_ConstructBody(Word self, Word a1) { return callVia<Object_4*>(k3_004E9520, 0x4E9520, self, {a1}); }
inline s32 SceneUnit_RegisterLaunchStock(Word self, Word ebx_) { return callWith<s32>(0x4E96D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneUnit_PlaceOrDefer(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004F04C0, 0x4F04C0, self, edx_, {a1, a2}); }
inline s32 EntityNetworkId_FromNameStub(Word a1, Word a2) { return callVia<s32>(k3_006AF3D0, 0x6AF3D0, 0, {a1, a2}); }
inline s32 Shipyard_RegisterStockFromProperties(Word self) { return callVia<s32>(k3_008433C0, 0x8433C0, self); }
inline Object_9* StationaryClass_GetOrCreate(Word self) { return callVia<Object_9*>(k3_00851CB0, 0x851CB0, self); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
