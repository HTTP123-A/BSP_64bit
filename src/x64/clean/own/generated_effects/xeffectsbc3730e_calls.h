// xeffectsbc3730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbc3730e_types.h"

namespace game::xeffectsbc3730e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CloudClass = 0xD64860;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kText_CloudSystem = 0xD64854;   // "CloudSystem"
constexpr u32 kText_Resource = 0xD63108;   // "Resource"
constexpr u32 kText_cloud_mshd = 0xD64868;   // "cloud.mshd"
inline Ref<Object_27>& g_F8D394 = global<Ref<Object_27>>(0xF8D394);
inline CloudRenderModelPool& g_10909F4 = global<CloudRenderModelPool>(0x10909F4);
inline Ref<Object_28>& g_109CEEC = global<Ref<Object_28>>(0x109CEEC);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline Object_8* Vector4f_Transform(Word self, Word a1, Word a2) { return call<Object_8*>(0xB62D10, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_GetInverseWorldMatrix(Word self) { return call<s32>(0xB6E0D0, self); }
inline s32 NativeCamera_ClassifySphere(Word self, Word a1) { return call<s32>(0xB71530, self, {a1}); }
inline Object_21* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Object_21*>(0xB74640, self, {a1}); }
inline u32 NativeTaggedBCBD_ReadDword20(Word self) { return call<u32>(0xBC3100, self); }
inline s32 CloudSphereVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BC31E0, 0xBC31E0, self, {a1}); }
inline s32 CloudPuffPtrVector_Resize(Word self, Word a1) { return call<s32>(0xBC3270, self, {a1}); }
inline s32 WeatherLayerSet_IndexThunk(Word self, Word a1) { return callVia<s32>(k3_00BC3410, 0xBC3410, self, {a1}); }
inline s32 CloudClass_SortPuffsAlong(Word self, Word a1) { return callVia<s32>(k3_00BC3430, 0xBC3430, self, {a1}); }
inline s32 CloudClass_ScatterPuffs(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BC40F0, 0xBC40F0, self, {a1, a2, a3, a4, a5}); }
inline s32 CloudClass_ReadSystemSpheres(Word self, Word a1) { return callVia<s32>(k3_00BC42E0, 0xBC42E0, self, {a1}); }
inline s32 CloudClass_ReadResource(Word self, Word a1) { return callVia<s32>(k3_00BC43D0, 0xBC43D0, self, {a1}); }
inline s32 CloudClass_ReadResourceFile(Word self, Word a1) { return callVia<s32>(k3_00BC4480, 0xBC4480, self, {a1}); }
inline s32 CloudClass_LoadResource(Word self, Word a1) { return callVia<s32>(k3_00BC4530, 0xBC4530, self, {a1}); }
inline s32 CloudClass_Load(Word self) { return callVia<s32>(k3_00BC47D0, 0xBC47D0, self); }
inline s32 CloudRenderModelPool_Free(Word self, Word a1) { return callVia<s32>(k3_00BC5070, 0xBC5070, self, {a1}); }
inline Vec3* CloudPuff_GetPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00BC7A70, 0xBC7A70, self, {a1}); }
inline float CloudPuff_GetSize(Word self) { return callFloatVia(k3_00BC7AB0, 0xBC7AB0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, 0xBE99D0, self); }
inline s32 StructuredNode_ReadU32(Word self) { return call<s32>(0xBE9A00, self); }
inline s32 StructuredNode_ReadControlWord(Word self) { return callVia<s32>(k3_00BE9A40, 0xBE9A40, self); }
inline s32 StructuredNode_SkipAndDetach(Word self) { return callVia<s32>(k3_00BE9C40, 0xBE9C40, self); }
inline s32 StructuredNodeHandle_Release(Word self) { return call<s32>(0xBE9ED0, self); }
inline s32 StructuredReader_Destroy(Word self) { return call<s32>(0xBE9F10, self); }
inline s32 StructuredReader_Construct(Word self) { return callVia<s32>(k3_00BEA150, 0xBEA150, self); }
inline s32 StructuredNode_CreateChild(Word self, Word a1) { return call<s32>(0xBEA680, self, {a1}); }
inline s32 StructuredReader_CreateRoot(Word self, Word a1) { return callVia<s32>(k3_00BEA700, 0xBEA700, self, {a1}); }
inline s32 StreamReader_AssignStream(Word self, Word a1) { return callVia<s32>(k3_00BF0430, 0xBF0430, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
inline bool StructuredNode_HasRemaining(Word self) { return call<bool>(0x715BF0, self); }
}
}
