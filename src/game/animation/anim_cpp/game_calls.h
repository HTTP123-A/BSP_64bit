// game_calls.h - every function and variable of the game this module uses, by name. The only place with addresses (and the tables *.inc: what we replace).
// Functions we replaced are called through the game's address too: a switched-off one then still works. Arguments go over as they are given, so pass what the game takes.
#pragma once
#include "../../ui/gui/gui_abi.h"

namespace anim {
struct Colour4;
struct DrawSection;
struct IndexStream;
struct Material;
struct Mesh;
struct Model;
struct Sphere;
struct VertexStream;
using namespace gui;
namespace pose { struct NameNode; }
namespace assorted { struct CollisionResource; }
namespace trace { struct Element; }
}  // namespace anim

namespace anim::game {
// ---- variables, tables and vtables
constexpr uint32_t kAnimClassRegistry = 0xE18688;
constexpr uint32_t kAnimClassVtable = 0xCE5B44;
constexpr uint32_t kCollisionElementVtable = 0xCFDBC8;
constexpr uint32_t kCollisionResourceName = 0xCFDBBC;
constexpr uint32_t kCollisionTypeHigh = 0xE19BEC;
constexpr uint32_t kCollisionTypeIsRegistered = 0xE19BD4;
constexpr uint32_t kCollisionTypeLow = 0xE19BE8;
constexpr uint32_t kCollisionTypeName = 0xE19BF0;
constexpr uint32_t kCollisionTypeNumber = 0xE19BE4;
constexpr uint32_t kDestroyNodePool = 0xCE0E60;
constexpr uint32_t kFlagVtable = 0xCFD488;
constexpr uint32_t kGame = 0xE188A8;
constexpr uint32_t kGameClock = 0xF876A4;
constexpr uint32_t kGpuNames = 0xE0CFF8;
constexpr uint32_t kGuiCurveTypes = 0xF8BE94;
constexpr uint32_t kGuiCurveTypesEnd = 0xF8BEA0;
constexpr uint32_t kGuiModelPoolVtable = 0xD5CEF0;
constexpr uint32_t kImportDeleteCriticalSection = 0xCE2214;
constexpr uint32_t kImportEnterCriticalSection = 0xCE2218;
constexpr uint32_t kImportInterlockedDecrement = 0xCE2220;
constexpr uint32_t kImportInterlockedIncrement = 0xCE221C;
constexpr uint32_t kImportLeaveCriticalSection = 0xCE2210;
constexpr uint32_t kLastPool = 0xE188B4;
constexpr uint32_t kMeshCategoryWords = 0xE08138;
constexpr uint32_t kMeshPool = 0x108FFF8;
constexpr uint32_t kMeshResourceType = 0x1090444;
constexpr uint32_t kMeshVtable = 0xD62D60;
constexpr uint32_t kModelPool = 0x1090054;
constexpr uint32_t kModelResourceVtable = 0xD63738;
constexpr uint32_t kModelVtable = 0xD62DE8;
constexpr uint32_t kNodePool = 0x109008C;
constexpr uint32_t kPoolBaseVtable = 0xD7A0C0;
constexpr uint32_t kPreviewVtable = 0xCEB168;
constexpr uint32_t kRefCountedVtable = 0xD5C104;
constexpr uint32_t kRenderDevice = 0xF8D394;
constexpr uint32_t kSceneResourceType = 0x1090210;
constexpr uint32_t kSceneResourceTypeHigh = 0x1090214;
constexpr uint32_t kSceneTypes = 0xF8D428;
constexpr uint32_t kSceneTypesEnd = 0xF8D430;
constexpr uint32_t kSingletonBaseVtable = 0xCE3818;
constexpr uint32_t kSortItems = 0xE19BD8;
constexpr uint32_t kSortScratch = 0xE19BDC;

// ---- functions
template <class... A> inline void* allocate(A... a) { return cdecl_<void*, 0xBF681B>(a...); }
template <class... A> inline void* allocateArray(A... a) { return cdecl_<void*, 0xBF55BE>(a...); }
template <class... A> inline void animationChannelPointersReserve(const void* self, A... a) { return thiscall<void, 0xB76710>(self, a...); }
template <class... A> inline pose::NameNode* animationNameTreeLowerBound(const void* self, A... a) { return thiscall<pose::NameNode*, 0xB76910>(self, a...); }
template <class... A> inline uint32_t animationTrackFrameAddress(const void* self, A... a) { return thiscall<uint32_t, 0xB92500>(self, a...); }
template <class... A> inline uint32_t atExit(A... a) { return cdecl_<uint32_t, 0xBF6FF5>(a...); }
template <class... A> inline int32_t cStringCompareInsensitive(const void* first, uint32_t second, A... a) { return fastcall<int32_t, 0x438E10>(first, second, a...); }
template <class... A> inline IndexStream* d3D9LogicalIndexStreamClone(const void* self, A... a) { return thiscall<IndexStream*, 0xB729A0>(self, a...); }
template <class... A> inline VertexStream* d3D9LogicalVertexStreamClone(const void* self, A... a) { return thiscall<VertexStream*, 0xB72A70>(self, a...); }
template <class... A> inline void drawSectionAppendVertexStream(const void* self, A... a) { return thiscall<void, 0xB85B80>(self, a...); }
template <class... A> inline void drawSectionClearVertexStreams(const void* self, A... a) { return thiscall<void, 0xB86550>(self, a...); }
template <class... A> inline DrawSection* drawSectionCopyConstruct(const void* self, A... a) { return thiscall<DrawSection*, 0xB85EF0>(self, a...); }
template <class... A> inline DrawSection* drawSectionCreate(A... a) { return cdecl_<DrawSection*, 0x533FA0>(a...); }
template <class... A> inline void* drawSectionPoolAllocateStaticSlot(A... a) { return cdecl_<void*, 0xB85EE0>(a...); }
template <class... A> inline void drawSectionRebuildVertexLayout(const void* self, A... a) { return thiscall<void, 0xB865A0>(self, a...); }
template <class... A> inline void drawSectionSetMaterial(const void* self, A... a) { return thiscall<void, 0xB864C0>(self, a...); }
template <class... A> inline void entityPoseRefreshWorld(const void* self, A... a) { return thiscall<void, 0x414DB0>(self, a...); }
template <class... A> inline uint32_t fallbackResourceDispatchToVisitor(const void* self, A... a) { return thiscall<uint32_t, 0xB86820>(self, a...); }
template <class... A> inline void finalizeNativeMeshSectionGenerator(const void* self, A... a) { return thiscall<void, 0xB85610>(self, a...); }
template <class... A> inline int32_t findAnimation(const void* self, A... a) { return thiscall<int32_t, 0xB78670>(self, a...); }
template <class... A> inline void flagModelSetup(const void* self, A... a) { return thiscall<void, 0x70BEE0>(self, a...); }
template <class... A> inline void flagParamsInitDefaults(const void* self, A... a) { return thiscall<void, 0x70BBA0>(self, a...); }
template <class... A> inline float floatClampByPointer(const void* first, uint32_t second, A... a) { return fastcall<float, 0x4155B0>(first, second, a...); }
template <class... A> inline uint32_t freeArray(A... a) { return cdecl_<uint32_t, 0xBF6989>(a...); }
template <class... A> inline uint32_t freeObject(A... a) { return cdecl_<uint32_t, 0xBF65AC>(a...); }
template <class R, class... A> inline R generatedModelConstruct(const void* self, A... a) { return thiscall<R, 0xB75030>(self, a...); }
template <class... A> inline uint32_t generatedModelGetCurrentType(A... a) { return cdecl_<uint32_t, 0xB74310>(a...); }
template <class... A> inline Mesh* generatedModelGetGeometry(const void* self, A... a) { return thiscall<Mesh*, 0xB74640>(self, a...); }
template <class... A> inline void generatedModelSetGeometry(const void* self, A... a) { return thiscall<void, 0xB75170>(self, a...); }
template <class... A> inline void generatedModelSetLocalBounds(const void* self, A... a) { return thiscall<void, 0xB74390>(self, a...); }
template <class... A> inline bool geomMeshElementTestSphere(const void* self, A... a) { return thiscall<bool, 0x723B70>(self, a...); }
template <class... A> inline bool geomMeshElementTraceSegment(const void* self, A... a) { return thiscall<bool, 0x723AA0>(self, a...); }
template <class... A> inline bool geomMeshElementTraceSegmentNode(const void* self, A... a) { return thiscall<bool, 0x7238E0>(self, a...); }
template <class... A> inline void geomMeshPartBuildTree(const void* self, A... a) { return thiscall<void, 0x724CE0>(self, a...); }
template <class... A> inline void geomMeshRadixSortKey0(const void* first, uint32_t second, A... a) { return fastcall<void, 0x722210>(first, second, a...); }
template <class... A> inline void geomMeshRadixSortKey4(const void* first, uint32_t second, A... a) { return fastcall<void, 0x722400>(first, second, a...); }
template <class... A> inline void geomMeshRadixSortKey8(const void* first, uint32_t second, A... a) { return fastcall<void, 0x7225F0>(first, second, a...); }
template <class... A> inline assorted::CollisionResource* geomMeshResourceItemConstruct(const void* self, A... a) { return thiscall<assorted::CollisionResource*, 0x7268D0>(self, a...); }
template <class... A> inline void geomMeshResourceParserParsePayload(const void* self, A... a) { return thiscall<void, 0x727310>(self, a...); }
template <class... A> inline const trace::Element* geomMeshTraceSegmentClosestElement(const void* self, A... a) { return thiscall<const trace::Element*, 0x723D60>(self, a...); }
template <class... A> inline void geometryAppendDrawSection(const void* self, A... a) { return thiscall<void, 0xB73C60>(self, a...); }
template <class... A> inline VertexStream* geometryGetVertexStream(const void* self, A... a) { return thiscall<VertexStream*, 0xB73260>(self, a...); }
template <class... A> inline bool geometrySegmentIntersectTriangle(const void* first, uint32_t second, A... a) { return fastcall<bool, 0x85D020>(first, second, a...); }
template <class... A> inline bool geometrySegmentOverlapsAabb(const void* first, uint32_t second, A... a) { return fastcall<bool, 0x85CAD0>(first, second, a...); }
template <class... A> inline void geometrySetIndexStream(const void* self, A... a) { return thiscall<void, 0xB73B70>(self, a...); }
template <class... A> inline void geometrySetVertexStream(const void* self, A... a) { return thiscall<void, 0xB73BB0>(self, a...); }
template <class... A> inline void guiIconResetToFirstState(const void* self, A... a) { return thiscall<void, 0xAB10F0>(self, a...); }
template <class... A> inline void guiWidgetReleaseSceneNodes(const void* self, A... a) { return thiscall<void, 0xAA8320>(self, a...); }
template <class... A> inline void hitRecordAppendPartHit(const void* self, A... a) { return thiscall<void, 0x6D2E30>(self, a...); }
template <class... A> inline bool hudWeaponGroupAnyEntryHasRole(const void* self, A... a) { return thiscall<bool, 0x545B80>(self, a...); }
template <class... A> inline void initializeSceneResource(const void* self, A... a) { return thiscall<void, 0xB869C0>(self, a...); }
template <class... A> inline void* materialAllocateRawSlot(A... a) { return cdecl_<void*, 0xB18780>(a...); }
template <class... A> inline Material* materialCloneConstruct(const void* self, A... a) { return thiscall<Material*, 0xB18B60>(self, a...); }
template <class... A> inline Material* materialCreateForEffectName(const void* self, A... a) { return thiscall<Material*, 0x535320>(self, a...); }
template <class... A> inline Colour4* materialGetDiffuseColor(const void* self, A... a) { return thiscall<Colour4*, 0xB179F0>(self, a...); }
template <class... A> inline void materialReadLightingSettingsField(A... a) { return stdcall_<void, 0xB937A0>(a...); }
template <class... A> inline void materialReadTextureField(A... a) { return stdcall_<void, 0xB93D30>(a...); }
template <class... A> inline float mathInterpolateClamped(A... a) { return stdcall_<float, 0x419010>(a...); }
template <class... A> inline uint32_t matrixCopy4x4X87(const void* self, A... a) { return thiscall<uint32_t, 0x4134F0>(self, a...); }
template <class... A> inline void meshAppendWeightMapName(const void* self, A... a) { return thiscall<void, 0xB73D50>(self, a...); }
template <class... A> inline void meshConsumeBoundingBoxField(A... a) { return stdcall_<void, 0xB935C0>(a...); }
template <class... A> inline void meshConsumeBoundingSphereField(A... a) { return stdcall_<void, 0xB93590>(a...); }
template <class... A> inline void meshCopyCloneState(const void* self, A... a) { return thiscall<void, 0xB73F50>(self, a...); }
template <class... A> inline void meshCopyLodPhaseArray(const void* self, A... a) { return thiscall<void, 0xB72BD0>(self, a...); }
template <class... A> inline uint32_t meshHandleConstructFromStructuredNode(const void* self, A... a) { return thiscall<uint32_t, 0xB94710>(self, a...); }
template <class... A> inline void meshHandleReadStructuredFields(const void* self, A... a) { return thiscall<void, 0xB944E0>(self, a...); }
template <class... A> inline void* meshObjectAllocationContextEntry(A... a) { return cdecl_<void*, 0xB73B60>(a...); }
template <class... A> inline void meshObjectClearDrawSectionOwners(const void* self, A... a) { return thiscall<void, 0xB73C10>(self, a...); }
template <class... A> inline Mesh* meshObjectConstruct(const void* self, A... a) { return thiscall<Mesh*, 0xB73D70>(self, a...); }
template <class... A> inline void meshObjectDestroy(const void* self, A... a) { return thiscall<void, 0xB73E60>(self, a...); }
template <class... A> inline uint32_t meshObjectGetCount58(const void* self, A... a) { return thiscall<uint32_t, 0xB72B40>(self, a...); }
template <class... A> inline DrawSection* meshObjectGetElement(const void* self, A... a) { return thiscall<DrawSection*, 0xB732C0>(self, a...); }
template <class R, class... A> inline R meshObjectPoolAllocateSlot(const void* self, A... a) { return thiscall<R, 0xB73A10>(self, a...); }
template <class... A> inline void* meshObjectPoolConstructChunk(const void* self, A... a) { return thiscall<void*, 0xB727F0>(self, a...); }
template <class... A> inline void meshObjectPoolReturnSlot(const void* self, A... a) { return thiscall<void, 0xB72DA0>(self, a...); }
template <class... A> inline void meshReadCompressedVertexFormatData(A... a) { return stdcall_<void, 0xB93800>(a...); }
template <class... A> inline void meshReadIndices(A... a) { return stdcall_<void, 0xB93AA0>(a...); }
template <class... A> inline void meshReadLodPhasesField(A... a) { return stdcall_<void, 0xB93710>(a...); }
template <class... A> inline void meshReadSubsetField(A... a) { return stdcall_<void, 0xB941D0>(a...); }
template <class... A> inline void meshReadVertexStream(A... a) { return stdcall_<void, 0xB93E60>(a...); }
template <class... A> inline void meshReadWeightMapNamesField(A... a) { return stdcall_<void, 0xB93F90>(a...); }
template <class... A> inline void meshSectionPointersReserve(const void* self, A... a) { return thiscall<void, 0xB72E10>(self, a...); }
template <class... A> inline void meshSetLodValue(const void* self, A... a) { return thiscall<void, 0xB72710>(self, a...); }
template <class... A> inline void modelDestroy(const void* self, A... a) { return thiscall<void, 0xB750C0>(self, a...); }
template <class... A> inline void modelGroupsSelectVisibleGroup(const void* self, A... a) { return thiscall<void, 0x710BB0>(self, a...); }
template <class... A> inline void modelPoolReturnSlot(const void* self, A... a) { return thiscall<void, 0xB74750>(self, a...); }
template <class... A> inline void moveToNextTreeNode(const void* self, A... a) { return thiscall<void, 0xB76AE0>(self, a...); }
template <class... A> inline void namedClassBaseConstruct(const void* self, A... a) { return thiscall<void, 0x489E60>(self, a...); }
template <class... A> inline void* nativeModelPoolAllocateCanonicalSlot(A... a) { return cdecl_<void*, 0xB74EB0>(a...); }
template <class... A> inline void* nativeModelPoolAllocateRawSlot(const void* self, A... a) { return thiscall<void*, 0xB74D00>(self, a...); }
template <class... A> inline void* nativeModelPoolInitializeSlab(const void* self, A... a) { return thiscall<void*, 0xB74450>(self, a...); }
template <class... A> inline void* nativeNodeAllocateRawSlot(A... a) { return cdecl_<void*, 0xB6ED70>(a...); }
template <class... A> inline void nativeNodePoolConstruct(const void* self, A... a) { return thiscall<void, 0xB6E980>(self, a...); }
template <class... A> inline uint32_t nativeStringAssign(const void* self, A... a) { return thiscall<uint32_t, 0x41E870>(self, a...); }
template <class... A> inline bool nativeStringEqualsCStringInsensitive(const void* self, A... a) { return thiscall<bool, 0x425850>(self, a...); }
template <class... A> inline bool nativeStringLessCaseInsensitive(A... a) { return stdcall_<bool, 0x443D00>(a...); }
template <class... A> inline void nativeStringResize(const void* self, A... a) { return thiscall<void, 0x41DD40>(self, a...); }
template <class... A> inline void nativeStringVectorAppend(const void* self, A... a) { return thiscall<void, 0x4CDC20>(self, a...); }
template <class... A> inline void nativeStringVectorReserve(const void* self, A... a) { return thiscall<void, 0x426520>(self, a...); }
template <class... A> inline void nativeStringVectorResize(const void* self, A... a) { return thiscall<void, 0x427110>(self, a...); }
template <class... A> inline float nodeAnimationLength(const void* self, A... a) { return thiscall<float, 0xB6DC90>(self, a...); }
template <class... A> inline void nodeApplyAnimation(const void* self, A... a) { return thiscall<void, 0xB6E150>(self, a...); }
template <class R, class... A> inline R nodeConstruct(const void* self, A... a) { return thiscall<R, 0xB6F5A0>(self, a...); }
template <class... A> inline void nodeCopyCloneBaseState(const void* self, A... a) { return thiscall<void, 0xB6F150>(self, a...); }
template <class... A> inline void nodeDestroy(const void* self, A... a) { return thiscall<void, 0xB6F440>(self, a...); }
template <class... A> inline const NativeString* nodeGetNameHeader(const void* self, A... a) { return thiscall<const NativeString*, 0xB6D800>(self, a...); }
template <class... A> inline void nodeSetParent(const void* self, A... a) { return thiscall<void, 0xB6E680>(self, a...); }
template <class... A> inline uint32_t optimized3dNodeAnimatorGetTypeId(A... a) { return cdecl_<uint32_t, 0xB75E50>(a...); }
template <class... A> inline void pointAnnouncementCreate(const void* self, A... a) { return thiscall<void, 0x49C940>(self, a...); }
template <class... A> inline void pointerVectorResizeZeroed(const void* self, A... a) { return thiscall<void, 0xB73840>(self, a...); }
template <class... A> inline float randomUniformFloatRange(const void* self, A... a) { return thiscall<float, 0xBD2F10>(self, a...); }
template <class... A> inline void refCountedDestroyBase(const void* self, A... a) { return thiscall<void, 0xBD30F0>(self, a...); }
template <class... A> inline void resourceItemConstructReferenceBase(const void* self, A... a) { return thiscall<void, 0xB868B0>(self, a...); }
template <class... A> inline void resourceItemDestroyReferenceBase(const void* self, A... a) { return thiscall<void, 0xB86890>(self, a...); }
template <class... A> inline void sceneEntityRefreshVisibilityFactor(const void* self, A... a) { return thiscall<void, 0x484940>(self, a...); }
template <class... A> inline void sceneNodeSetVisibilityFactor(const void* self, A... a) { return thiscall<void, 0xB6DA70>(self, a...); }
template <class... A> inline void shipCameraCopyState(const void* self, A... a) { return thiscall<void, 0x42DC20>(self, a...); }
template <class... A> inline void* sizedStoragePoolGetSingleton(A... a) { return cdecl_<void*, 0x419CC0>(a...); }
template <class... A> inline uint32_t sizedStoragePoolReturnBlock(const void* self, A... a) { return thiscall<uint32_t, 0xBD1510>(self, a...); }
template <class... A> inline void skinedWaterTracerAppendPoint(const void* self, A... a) { return thiscall<void, 0xBAA670>(self, a...); }
template <class... A> inline void skinedWaterTracerSetAlpha(const void* self, A... a) { return thiscall<void, 0xBA9960>(self, a...); }
template <class... A> inline const Sphere* sphereTransformAffine(const void* self, A... a) { return thiscall<const Sphere*, 0x7C1180>(self, a...); }
template <class... A> inline int32_t stricmp(A... a) { return cdecl_<int32_t, 0xBF7FBF>(a...); }
template <class... A> inline void structuredNodeCreateChild(const void* self, A... a) { return thiscall<void, 0xBEA680>(self, a...); }
template <class... A> inline const NativeString* structuredNodeHandleReadString(const void* self, A... a) { return thiscall<const NativeString*, 0xBEA010>(self, a...); }
template <class... A> inline void structuredNodeHandleRelease(const void* self, A... a) { return thiscall<void, 0xBE9ED0>(self, a...); }
template <class... A> inline bool structuredNodeHasRemaining(const void* self, A... a) { return thiscall<bool, 0x715BF0>(self, a...); }
template <class... A> inline uint32_t structuredNodeReadDwordSlot38(const void* self, A... a) { return thiscall<uint32_t, 0xBE99F0>(self, a...); }
template <class... A> inline float structuredNodeReadFloat(const void* self, A... a) { return thiscall<float, 0xBE99D0>(self, a...); }
template <class... A> inline void structuredNodeReadRawBytes(const void* self, A... a) { return thiscall<void, 0xBE9A20>(self, a...); }
template <class... A> inline void structuredNodeSkipAndDetach(const void* self, A... a) { return thiscall<void, 0xBE9C40>(self, a...); }
template <class... A> inline void transformRefreshWorldMatrix(const void* self, A... a) { return thiscall<void, 0xB6DB70>(self, a...); }
template <class... A> inline uint32_t* typeIdGetCounterSingleton(A... a) { return cdecl_<uint32_t*, 0x6FAC20>(a...); }
template <class... A> inline const Vec2* vector2fComponentMaximum(const void* first, uint32_t second, A... a) { return fastcall<const Vec2*, 0xB9A820>(first, second, a...); }
template <class... A> inline const Vec2* vector2fComponentMinimum(const void* first, uint32_t second, A... a) { return fastcall<const Vec2*, 0xB9A7A0>(first, second, a...); }
template <class... A> inline float vector2fLength(const void* self, A... a) { return thiscall<float, 0x419210>(self, a...); }
template <class... A> inline float vector2fReciprocalLength(const void* self, A... a) { return thiscall<float, 0x419260>(self, a...); }
template <class... A> inline float vector3LengthFloatThreshold(const void* self, A... a) { return thiscall<float, 0x42B2F0>(self, a...); }
template <class... A> inline float vector3fLength(const void* self, A... a) { return thiscall<float, 0x419440>(self, a...); }
template <class... A> inline void vector3fMinMax(const void* first, uint32_t second, A... a) { return fastcall<void, 0x722B20>(first, second, a...); }
template <class... A> inline const Vec3* vector3fNormalize(const void* first, uint32_t second, A... a) { return fastcall<const Vec3*, 0x419510>(first, second, a...); }
template <class... A> inline uint32_t vector3fTransformAffinePoint(const void* self, A... a) { return thiscall<uint32_t, 0x4142E0>(self, a...); }
template <class... A> inline void vectorTidyGeomMeshElement(const void* self, A... a) { return thiscall<void, 0x7256A0>(self, a...); }
template <class... A> inline const float* weatherFloatMapLookupOrInsert(const void* self, A... a) { return thiscall<const float*, 0x444BE0>(self, a...); }
}  // namespace anim::game
