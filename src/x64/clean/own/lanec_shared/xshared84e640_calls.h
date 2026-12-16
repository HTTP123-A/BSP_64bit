// xshared84e640_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared84e640_types.h"

namespace game::xshared84e640 {
constexpr u32 kText_TurboRechargingTime = 0xD061DC;   // "TurboRechargingTime"
constexpr u32 kText_TurboStrength = 0xD061CC;   // "TurboStrength"
constexpr u32 kText_TurboTime = 0xD061F0;   // "TurboTime"
constexpr u32 kText_accel = 0xD0C348;   // "accel"
constexpr u32 kText_bubor = 0xD0C5D8;   // "bubor"
constexpr u32 kText_depthsmoothrate = 0xD0C32C;   // "depthsmoothrate"
constexpr u32 kText_dragfront = 0xD0C33C;   // "dragfront"
constexpr u32 kText_dragside = 0xCFBC58;   // "dragside"
constexpr u32 kText_heading = 0xCFE758;   // "heading"
constexpr u32 kText_swimdepth = 0xCFE74C;   // "swimdepth"
constexpr u32 kText_torpedo = 0xD0C350;   // "_torpedo"
constexpr u32 kText_waverate = 0xD0C320;   // "waverate"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline Object_8* free(Word a1) { return call<Object_8*>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline Object_8* BombProjectile_Activate(Word self) { return call<Object_8*>(0x6E2E10, self); }
inline Object_8* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00718870, 0x718870, self, {a1, a2}); }
inline s32 UnitVehicleBase_Destruct(Word self) { return call<s32>(0x81F3A0, self); }
inline bool ShipClass_DeriveTurnFields(Word self) { return call<bool>(0x828F20, self); }
inline s32 ShipClass_NavigationGroupAtDepth(Word self, Word a1) { return callVia<s32>(k3_0082ADA0, 0x82ADA0, self, {a1}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x831840, self, {a1}); }
inline Object_16* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_16*>(0x837DE0, self); }
inline u8 Vector3_AllAbsLessThan(Word self, Word a1) { return callVia<u8>(k3_00855C20, 0x855C20, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
}
}
