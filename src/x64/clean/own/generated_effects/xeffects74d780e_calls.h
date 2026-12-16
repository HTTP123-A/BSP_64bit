// xeffects74d780e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects74d780e_types.h"

namespace game::xeffects74d780e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_EffectVector = 0xD05AB8;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD00518;   // table of functions
constexpr u32 kTable_SessionMessage99 = 0xD02F6C;   // table of functions
constexpr u32 kText_enginefire = 0xD05A04;   // "enginefire"
constexpr u32 kText_explosion = 0xD05A18;   // "explosion"
constexpr u32 kText_explosion_delayed = 0xCE54C4;   // "explosion_delayed"
constexpr u32 kText_leftspinning = 0xD059DC;   // "leftspinning"
constexpr u32 kText_powerlost = 0xD059F8;   // "powerlost"
constexpr u32 kText_rightspinning = 0xD059CC;   // "rightspinning"
constexpr u32 kText_spinning = 0xD059EC;   // "spinning"
constexpr u32 kText_splash = 0xD05A10;   // "splash"
inline float& g_E0B044 = global<float>(0xE0B044);
inline float& g_E0B048 = global<float>(0xE0B048);
inline s32& g_E1870C = global<s32>(0xE1870C);
inline s32& g_E18710 = global<s32>(0xE18710);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
namespace exe {
inline Object_14* LuaObject_GetInteger(Word self) { return call<Object_14*>(0xB66290, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline Object_39* operator_new(Word a1) { return call<Object_39*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline Object_14* PointEffect_SetWorldPoint(Word self, Word a1) { return call<Object_14*>(0x4842C0, self, {a1}); }
inline s32 LiveEffectReferences_Reserve(Word self, Word a1) { return call<s32>(0x4C5CE0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline SessionMessage* SessionMessage100_Construct(Word self) { return callVia<SessionMessage*>(k3_0075C450, 0x75C450, self); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline Vec3* GameWorld_BisectWaterCrossing(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Vec3*>(k3_0078D1B0, 0x78D1B0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline SessionMessage* SessionMessage_ENGINEFIREFAILURE_Construct(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_007BA170, 0x7BA170, self, {a1, a2}); }
inline SessionMessage* SessionMessage_ENGINESLOSTFAILURE_Construct(Word self, Word a1) { return callVia<SessionMessage*>(k3_007BA1C0, 0x7BA1C0, self, {a1}); }
inline SessionMessage* SessionMessage_SPINNINGFAILURE_Construct(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_007BA200, 0x7BA200, self, {a1, a2}); }
inline SessionMessage* SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane(Word self, Word a1) { return callVia<SessionMessage*>(k3_007BA8D0, 0x7BA8D0, self, {a1}); }
inline PlaneEngineEffectRecord* PlaneEngineEffectRecord_CopyConstruct(Word self, Word a1) { return callVia<PlaneEngineEffectRecord*>(k3_007C34B0, 0x7C34B0, self, {a1}); }
inline s32 PlaneEngineEffectVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_007C9170, 0x7C9170, self, {a1}); }
inline s32 Vector3_FillOne(Word self) { return callVia<s32>(k3_007DDDE0, 0x7DDDE0, self); }
inline Object_19* Effect_SpawnOrientedPointEffect(Word self, Word edx_, Word a1) { return callRegisters<Object_19*>(0x84B6F0, self, edx_, {a1}); }
inline s32 PointEffect_FindChildByType(Word self, Word a1, Word a2) { return call<s32>(0x866E60, self, {a1, a2}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<PointEffect>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Ref<PointEffect>*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
}
}
