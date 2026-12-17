// xeffects4b2030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects4b2030e_types.h"

namespace game::xeffects4b2030e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_Wreck = game::exe::var::rdata::rdata_CE71A8;   // table of functions
constexpr u32 kTable_WreckClass = game::exe::var::rdata::rdata_CE72CC;   // table of functions
constexpr u32 kTable_Wreck_ = game::exe::var::rdata::rdata_CE7190;   // table of functions
constexpr u32 kTable_Wreck__ = game::exe::var::rdata::rdata_CE7188;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Duration = game::exe::var::text::Duration;   // "Duration"
constexpr u32 kText_Fire = game::exe::var::text::Fire;   // "Fire"
constexpr u32 kText_Smoke = game::exe::var::text::Smoke;   // "Smoke"
constexpr u32 kText_WreckClass = game::exe::var::text::WreckClass;   // "WreckClass"
constexpr u32 kText__0_K = game::exe::var::rdata::rdata_CE734C;   // "0<K"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
constexpr u32 kText_timeLeft = game::exe::var::text::timeLeft;   // "timeLeft"
constexpr u32 kText_wreck = game::exe::var::text::wreck;   // "_wreck"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_E187F8 = global<s32>(game::exe::var::data::data_E187F8);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_F8765C = global<s32>(game::exe::var::effects::liveEffectsSlot);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline Ref<PointEffect>* PointEffect_CreateWithParentMatrix_placed(Word self, Word edx_, const void* arguments) { return callPlaced<Ref<PointEffect>*>(game::exe::fn::effect::startOnNode, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline ClassEntity37* operator_new(Word a1) { return call<ClassEntity37*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline Vec3* Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_00439820, game::exe::fn::other::BSP_Vector3f_TransformProjectPoint, self, edx_, {a1, a2}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 ClassEntity_SetClass(Word self, Word a1) { return callVia<s32>(k3_0047B9E0, game::exe::fn::classEntity::setClass, self, {a1}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_ClassEntity37_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, game::exe::fn::other::NamedClassBase_Construct_00489E60, self); }
inline s32 ClassEntity37_ConstructBase(Word self) { return callVia<s32>(k3_00489F30, game::exe::fn::ship::createBuoy, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, game::exe::fn::app::BSP_ClassEntity37_SEntityInitBase, self); }
inline s32 function_4B1B70(Word self) { return callVia<s32>(k3_004B1B70, game::exe::fn::other::fn_4B1B70, self); }
inline Object_21* function_4B1DD0() { return callVia<Object_21*>(k3_004B1DD0, game::exe::fn::other::fn_4B1DD0, 0); }
inline s32 Wreck_PlaceOnSurface(Word self) { return callVia<s32>(k3_004B2760, game::exe::fn::render::BSP_Wreck_PlaceOnSurface, self); }
inline s32 function_4B29B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004B29B0, game::exe::fn::shared::fn_4B29B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4B2DD0(Word self, Word a1) { return callVia<s32>(k3_004B2DD0, game::exe::fn::other::fn_4B2DD0, self, {a1}); }
inline s32 function_4B3170(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004B3170, game::exe::fn::other::fn_4B3170, self, {a1, a2, a3, a4, a5}); }
inline Ref<NamedClassBase>* function_4B39B0(Word self, Word a1) { return callVia<Ref<NamedClassBase>*>(k3_004B39B0, game::exe::fn::other::fn_4B39B0, self, {a1}); }
inline Object_25* WreckClassRegistry_GetSingleton(Word self) { return callVia<Object_25*>(k3_004B3C50, game::exe::fn::app::BSP_WreckClassRegistry_GetSingleton, self); }
inline NamedClassBase* WreckClass_GetOrCreate(Word self) { return callVia<NamedClassBase*>(k3_004B3D20, game::exe::fn::other::BSP_WreckClass_GetOrCreate, self); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline float Landscape_ForwardLocalHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0087FA20, game::exe::fn::ocean::BSP_Landscape_ForwardLocalHeight, self, {a1, a2}); }
inline Vec3* Landscape_ForwardLocalNormal(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_0087FB90, game::exe::fn::ocean::BSP_Landscape_ForwardLocalNormal, self, {a1, a2, a3}); }
inline Object_16* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_16*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline EntityPose* World_LandscapeAt(Word self, Word a1) { return callVia<EntityPose*>(k3_009039D0, game::exe::fn::ocean::BSP_World_LandscapeAt, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, game::exe::fn::other::BSP_SEntity_PushPending, self); }
}
}
