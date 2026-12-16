// xships853e10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships853e10e_types.h"

namespace game::xships853e10e {
constexpr u32 kText_AutoAttackTarget = 0xCF87EC;   // "AutoAttackTarget"
constexpr u32 kText_air = 0xD0BF18;   // "air"
constexpr u32 kText_airSupply = 0xD0BF1C;   // "airSupply"
constexpr u32 kText_depthLevel = 0xD0BEF4;   // "depthLevel"
constexpr u32 kText_needAir = 0xD0BF10;   // "needAir"
constexpr u32 kText_periscopeOut = 0xD0BEC8;   // "periscopeOut"
constexpr u32 kText_periscopeState = 0xD0BEE4;   // "periscopeState"
constexpr u32 kText_periscopeY = 0xD0BED8;   // "periscopeY"
constexpr u32 kText_submarine = 0xD0BF28;   // "_submarine"
constexpr u32 kText_sullyesztoEro = 0xD0BEB8;   // "sullyesztoEro"
constexpr u32 kText_unlimitedAir = 0xD0BF00;   // "unlimitedAir"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline Object_5* CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_00465080, 0x465080, self, {a1, a2}); }
inline s32 EntityHandleTable_Resolve(Word self) { return call<s32>(0x521E30, self); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline s32 Math_HeadingToDirectionXZ(Word self, Word a1) { return call<s32>(0x7BA2E0, self, {a1}); }
inline s32 ShipUnit_BindSectionPoints_Provisional(Word self) { return call<s32>(0x81F980, self); }
inline Object_7* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_7*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
}
}
