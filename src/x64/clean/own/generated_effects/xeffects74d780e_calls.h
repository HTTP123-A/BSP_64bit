// xeffects74d780e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects74d780e_types.h"

namespace game::xeffects74d780e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_EffectVector = game::exe::var::rdata::rdata_D05AB8;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D00518;   // table of functions
constexpr u32 kTable_SessionMessage99 = game::exe::var::rdata::rdata_D02F6C;   // table of functions
constexpr u32 kText_enginefire = game::exe::var::text::enginefire;   // "enginefire"
constexpr u32 kText_explosion = game::exe::var::text::explosion;   // "explosion"
constexpr u32 kText_explosion_delayed = game::exe::var::text::explosion_delayed;   // "explosion_delayed"
constexpr u32 kText_leftspinning = game::exe::var::text::leftspinning;   // "leftspinning"
constexpr u32 kText_powerlost = game::exe::var::text::powerlost;   // "powerlost"
constexpr u32 kText_rightspinning = game::exe::var::text::rightspinning;   // "rightspinning"
constexpr u32 kText_spinning = game::exe::var::text::spinning;   // "spinning"
constexpr u32 kText_splash = game::exe::var::text::splash;   // "splash"
inline float& g_E0B044 = global<float>(game::exe::var::data::data_E0B044);
inline float& g_E0B048 = global<float>(game::exe::var::data::data_E0B048);
inline s32& g_E1870C = global<s32>(game::exe::var::data::data_E1870C);
inline s32& g_E18710 = global<s32>(game::exe::var::data::data_E18710);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
namespace exe {
inline Object_14* LuaObject_GetInteger(Word self) { return callVia<Object_14*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline Object_39* operator_new(Word a1) { return call<Object_39*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline Object_14* PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<Object_14*>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline s32 LiveEffectReferences_Reserve(Word self, Word a1) { return callVia<s32>(k3_004C5CE0, game::exe::fn::other::BSP_LiveEffectReferences_Reserve, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline SessionMessage* SessionMessage100_Construct(Word self) { return callVia<SessionMessage*>(k3_0075C450, game::exe::fn::network::BSP_SessionMessage100_Construct, self); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline Vec3* GameWorld_BisectWaterCrossing(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Vec3*>(k3_0078D1B0, game::exe::fn::sea::meetWave, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline SessionMessage* SessionMessage_ENGINEFIREFAILURE_Construct(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_007BA170, game::exe::fn::planes::BSP_SessionMessage_ENGINEFIREFAILURE_Construct, self, {a1, a2}); }
inline SessionMessage* SessionMessage_ENGINESLOSTFAILURE_Construct(Word self, Word a1) { return callVia<SessionMessage*>(k3_007BA1C0, game::exe::fn::planes::BSP_SessionMessage_ENGINESLOSTFAILURE_Construct, self, {a1}); }
inline SessionMessage* SessionMessage_SPINNINGFAILURE_Construct(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_007BA200, game::exe::fn::network::BSP_SessionMessage_SPINNINGFAILURE_Construct, self, {a1, a2}); }
inline SessionMessage* SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane(Word self, Word a1) { return callVia<SessionMessage*>(k3_007BA8D0, game::exe::fn::planes::BSP_SessionMessage_PLANE_DEADMEATROT_ConstructFr, self, {a1}); }
inline PlaneEngineEffectRecord* PlaneEngineEffectRecord_CopyConstruct(Word self, Word a1) { return callVia<PlaneEngineEffectRecord*>(k3_007C34B0, game::exe::fn::planes::BSP_PlaneEngineEffectRecord_CopyConstruct, self, {a1}); }
inline s32 PlaneEngineEffectVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_007C9170, game::exe::fn::planes::BSP_PlaneEngineEffectVector_Reserve, self, {a1}); }
inline s32 Vector3_FillOne(Word self) { return callVia<s32>(k3_007DDDE0, game::exe::fn::other::BSP_Vector3_FillOne_007ddde0, self); }
inline Object_19* Effect_SpawnOrientedPointEffect(Word self, Word edx_, Word a1) { return callRegistersVia<Object_19*>(k3_0084B6F0, game::exe::fn::shot::endEffect, self, edx_, {a1}); }
inline s32 PointEffect_FindChildByType(Word self, Word a1, Word a2) { return callVia<s32>(k3_00866E60, game::exe::fn::effect::childOfKind, self, {a1, a2}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<PointEffect>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<PointEffect>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
}
}
