// xshared84e640_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared84e640_types.h"

namespace game::xshared84e640 {
constexpr u32 kText_TurboRechargingTime = game::exe::var::text::TurboRechargingTime;   // "TurboRechargingTime"
constexpr u32 kText_TurboStrength = game::exe::var::text::TurboStrength;   // "TurboStrength"
constexpr u32 kText_TurboTime = game::exe::var::text::TurboTime;   // "TurboTime"
constexpr u32 kText_accel = game::exe::var::text::accel;   // "accel"
constexpr u32 kText_bubor = game::exe::var::text::bubor;   // "bubor"
constexpr u32 kText_depthsmoothrate = game::exe::var::text::depthsmoothrate;   // "depthsmoothrate"
constexpr u32 kText_dragfront = game::exe::var::text::dragfront;   // "dragfront"
constexpr u32 kText_dragside = game::exe::var::text::dragside;   // "dragside"
constexpr u32 kText_heading = game::exe::var::text::heading;   // "heading"
constexpr u32 kText_swimdepth = game::exe::var::text::swimdepth;   // "swimdepth"
constexpr u32 kText_torpedo = game::exe::var::text::torpedo_D0C350;   // "_torpedo"
constexpr u32 kText_waverate = game::exe::var::text::waverate;   // "waverate"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline Object_8* free(Word a1) { return call<Object_8*>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return callVia<GameplaySettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline Object_8* BombProjectile_Activate(Word self) { return callVia<Object_8*>(k3_006E2E10, game::exe::fn::bomb::activate, self); }
inline Object_8* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline s32 UnitVehicleBase_Destruct(Word self) { return callVia<s32>(k3_0081F3A0, game::exe::fn::unitLife::destructShip, self); }
inline bool ShipClass_DeriveTurnFields(Word self) { return callVia<bool>(k3_00828F20, game::exe::fn::ships::BSP_ShipClass_DeriveTurnFields, self); }
inline s32 ShipClass_NavigationGroupAtDepth(Word self, Word a1) { return callVia<s32>(k3_0082ADA0, game::exe::fn::ship::createBody, self, {a1}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00831840, game::exe::fn::ships::BSP_ShipClass_ReadLuaFields, self, {a1}); }
inline Object_16* GameplaySettings_GetShipTuningBlock(Word self) { return callVia<Object_16*>(k3_00837DE0, game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, self); }
inline u8 Vector3_AllAbsLessThan(Word self, Word a1) { return callVia<u8>(k3_00855C20, game::exe::fn::other::BSP_Vector3_AllAbsLessThan, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
}
}
