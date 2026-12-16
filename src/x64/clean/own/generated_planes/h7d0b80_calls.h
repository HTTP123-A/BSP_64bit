#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7d0b80_types.h"

namespace game::h7d0b80 {
constexpr u32 kText_aileron_l = 0xD06184;   // "aileron_l"
constexpr u32 kText_aileron_r = 0xD06178;   // "aileron_r"
constexpr u32 kText_balszarny_letorik = 0xD06190;   // "balszarny letorik"
constexpr u32 kText_jobbszarny_letorik = 0xD061A4;   // "jobbszarny letorik"
constexpr u32 kText_lwing = 0xCE4454;   // "lwing"
constexpr u32 kText_rwing = 0xCE444C;   // "rwing"
inline Ref<Session>& g_session = global<Ref<Session>>(0xE188A8);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline u32 Node_GetInverseWorldMatrix(Word self) { return call<u32>(0xB6E0D0, self); }
inline s32 Node_CollectDescendantsMatching(Word self, Word a1, Word a2) { return call<s32>(0xB6F9A0, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<Vec3*>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 RefCountedHandle_Release(Word self) { return call<s32>(0x41DE40, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Vector3f_DivideByScalarInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AE80, 0x42AE80, self, {a1}); }
inline s32 Vector3f_AddInPlace(Word self, Word a1) { return call<s32>(0x42AEB0, self, {a1}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return call<s32>(0x42D7E0, self); }
inline s32 EffectHandle_Copy(Word self, Word a1) { return callVia<s32>(k3_00440490, 0x440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return call<s32>(0x440A30, self); }
inline PlaneDebris* PlaneDebrisSpawner_Create(Word self, Word a1) { return callVia<PlaneDebris*>(k3_00498F80, 0x498F80, self, {a1}); }
inline s32 PlaneDebris_Spawn(Word self) { return call<s32>(0x49A760, self); }
inline Ref<Node>* NodeList_At(Word self, Word a1) { return call<Ref<Node>*>(0x4FB230, self, {a1}); }
inline s32 NodeList_Destroy(Word self) { return call<s32>(0x4FDC20, self); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return call<Node*>(0x71AD50, self, {a1}); }
inline s32 Node_CollectChildrenByNamePrefix(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071BA20, 0x71BA20, self, {a1, a2}); }
inline Vec3* Aabb_Center(Word self, Word a1) { return call<Vec3*>(0x7B8F20, self, {a1}); }
inline s32 Plane_HideModel(Word self) { return callVia<s32>(k3_007BAC80, 0x7BAC80, self); }
inline s32 Plane_BindCrashEffect(Word self) { return call<s32>(0x7BC4E0, self); }
inline s32 Plane_SpawnDebrisParts(Word self, Word a1, Word a2) { return call<s32>(0x7CAAD0, self, {a1, a2}); }
inline s32 Plane_HideOtherMeshHolders(Word self) { return callVia<s32>(k3_007D0820, 0x7D0820, self); }
inline s32 PlaneEngineList_StopAll(Word self) { return callVia<s32>(k3_007DE600, 0x7DE600, self); }
inline s32 PlaneEngineList_DestroyEngineAt(Word self, Word a1) { return callVia<s32>(k3_007EB0B0, 0x7EB0B0, self, {a1}); }
inline Ref<Effect>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Ref<Effect>*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline Ref<Effect>* PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Effect>*>(k3_008689C0, 0x8689C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
