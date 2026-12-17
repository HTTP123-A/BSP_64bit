// xeffectsbc3730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbc3730e_types.h"

namespace game::xeffectsbc3730e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CloudClass = game::exe::var::rdata::rdata_D64860;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kText_CloudSystem = game::exe::var::text::CloudSystem;   // "CloudSystem"
constexpr u32 kText_Resource = game::exe::var::text::Resource;   // "Resource"
constexpr u32 kText_cloud_mshd = game::exe::var::text::cloud_mshd;   // "cloud.mshd"
inline Ref<Object_27>& g_F8D394 = global<Ref<Object_27>>(game::exe::var::mission::renderer);
inline CloudRenderModelPool& g_10909F4 = global<CloudRenderModelPool>(game::exe::var::data::data_10909F4);
inline Ref<Object_28>& g_109CEEC = global<Ref<Object_28>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18A40, game::exe::fn::menu::setOwner, self, {a1, a2}); }
inline Object_8* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_GetInverseWorldMatrix(Word self) { return callVia<s32>(k3_00B6E0D0, game::exe::fn::physics::matrixToPart, self); }
inline s32 NativeCamera_ClassifySphere(Word self, Word a1) { return callVia<s32>(k3_00B71530, game::exe::fn::effects::isInView, self, {a1}); }
inline Object_21* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Object_21*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 NativeTaggedBCBD_ReadDword20(Word self) { return callVia<u32>(k3_00BC3100, game::exe::fn::other::BSP_NativeTaggedBCBD_ReadDword20_00bc3100, self); }
inline s32 CloudSphereVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BC31E0, game::exe::fn::ocean::BSP_CloudSphereVector_Reserve, self, {a1}); }
inline s32 CloudPuffPtrVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00BC3270, game::exe::fn::ocean::BSP_CloudPuffPtrVector_Resize, self, {a1}); }
inline s32 WeatherLayerSet_IndexThunk(Word self, Word a1) { return callVia<s32>(k3_00BC3410, game::exe::fn::ocean::BSP_WeatherLayerSet_IndexThunk, self, {a1}); }
inline s32 CloudClass_SortPuffsAlong(Word self, Word a1) { return callVia<s32>(k3_00BC3430, game::exe::fn::ocean::BSP_CloudClass_SortPuffsAlong, self, {a1}); }
inline s32 CloudClass_ScatterPuffs(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BC40F0, game::exe::fn::ocean::BSP_CloudClass_ScatterPuffs, self, {a1, a2, a3, a4, a5}); }
inline s32 CloudClass_ReadSystemSpheres(Word self, Word a1) { return callVia<s32>(k3_00BC42E0, game::exe::fn::ocean::BSP_CloudClass_ReadSystemSpheres, self, {a1}); }
inline s32 CloudClass_ReadResource(Word self, Word a1) { return callVia<s32>(k3_00BC43D0, game::exe::fn::files::BSP_CloudClass_ReadResource, self, {a1}); }
inline s32 CloudClass_ReadResourceFile(Word self, Word a1) { return callVia<s32>(k3_00BC4480, game::exe::fn::files::BSP_CloudClass_ReadResourceFile, self, {a1}); }
inline s32 CloudClass_LoadResource(Word self, Word a1) { return callVia<s32>(k3_00BC4530, game::exe::fn::files::BSP_CloudClass_LoadResource, self, {a1}); }
inline s32 CloudClass_Load(Word self) { return callVia<s32>(k3_00BC47D0, game::exe::fn::ocean::BSP_CloudClass_Load, self); }
inline s32 CloudRenderModelPool_Free(Word self, Word a1) { return callVia<s32>(k3_00BC5070, game::exe::fn::render::BSP_CloudRenderModelPool_Free, self, {a1}); }
inline Vec3* CloudPuff_GetPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00BC7A70, game::exe::fn::ocean::BSP_CloudPuff_GetPosition, self, {a1}); }
inline float CloudPuff_GetSize(Word self) { return callFloatVia(k3_00BC7AB0, game::exe::fn::ocean::BSP_CloudPuff_GetSize, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, game::exe::fn::scene::fileReadFloat, self); }
inline s32 StructuredNode_ReadU32(Word self) { return callVia<s32>(k3_00BE9A00, game::exe::fn::scene::fileReadNumber, self); }
inline s32 StructuredNode_ReadControlWord(Word self) { return callVia<s32>(k3_00BE9A40, game::exe::fn::other::BSP_StructuredNode_ReadControlWord, self); }
inline s32 StructuredNode_SkipAndDetach(Word self) { return callVia<s32>(k3_00BE9C40, game::exe::fn::scene::fileSkip, self); }
inline s32 StructuredNodeHandle_Release(Word self) { return callVia<s32>(k3_00BE9ED0, game::exe::fn::scene::fileClosePart, self); }
inline s32 StructuredReader_Destroy(Word self) { return callVia<s32>(k3_00BE9F10, game::exe::fn::other::BSP_StructuredReader_Destroy, self); }
inline s32 StructuredReader_Construct(Word self) { return callVia<s32>(k3_00BEA150, game::exe::fn::other::BSP_StructuredReader_Construct, self); }
inline s32 StructuredNode_CreateChild(Word self, Word a1) { return callVia<s32>(k3_00BEA680, game::exe::fn::scene::fileOpenPart, self, {a1}); }
inline s32 StructuredReader_CreateRoot(Word self, Word a1) { return callVia<s32>(k3_00BEA700, game::exe::fn::other::BSP_StructuredReader_CreateRoot, self, {a1}); }
inline s32 StreamReader_AssignStream(Word self, Word a1) { return callVia<s32>(k3_00BF0430, game::exe::fn::files::BSP_StreamReader_AssignStream, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
inline bool StructuredNode_HasRemaining(Word self) { return callVia<bool>(k3_00715BF0, game::exe::fn::scene::fileHasMore, self); }
}
}
