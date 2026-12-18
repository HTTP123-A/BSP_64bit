// game_calls.h - every function and variable of the game this module uses, by name. The only place with addresses (and the tables *.inc: what we replace).
// Functions we replaced are called through the game's address too: a switched-off one then still works. Arguments go over as they are given, so pass what the game takes.
#pragma once
#include "../gui/gui_abi.h"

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
constexpr uint32_t kAnimClassRegistry = ::game::exe::var::scene::animClassRegistry;
constexpr uint32_t kAnimClassVtable = ::game::exe::var::rdata::animClassVtable;
constexpr uint32_t kCollisionElementVtable = ::game::exe::var::rdata::collisionElementVtable;
constexpr uint32_t kCollisionResourceName = ::game::exe::var::rdata::collisionResourceName;
constexpr uint32_t kCollisionTypeHigh = ::game::exe::var::data::collisionTypeHigh;
constexpr uint32_t kCollisionTypeIsRegistered = ::game::exe::var::data::collisionTypeIsRegistered;
constexpr uint32_t kCollisionTypeLow = ::game::exe::var::data::collisionTypeLow;
constexpr uint32_t kCollisionTypeName = ::game::exe::var::data::collisionTypeName;
constexpr uint32_t kCollisionTypeNumber = ::game::exe::var::data::collisionTypeNumber;
constexpr uint32_t kDestroyNodePool = ::game::exe::fn::scene::ModelBase_DestroyStaticNodePool;
constexpr uint32_t kFlagVtable = ::game::exe::var::rdata::flagVtable;
constexpr uint32_t kGame = ::game::exe::var::theGame;
constexpr uint32_t kGameClock = ::game::exe::var::gameTime;
constexpr uint32_t kGpuNames = ::game::exe::var::data::gpuNames;
constexpr uint32_t kGuiCurveTypes = ::game::exe::var::data::guiCurveTypes;
constexpr uint32_t kGuiCurveTypesEnd = ::game::exe::var::data::guiCurveTypesEnd;
constexpr uint32_t kGuiModelPoolVtable = ::game::exe::var::rdata::guiModelPoolVtable;
constexpr uint32_t kImportDeleteCriticalSection = ::game::exe::var::imports::deleteCriticalSection;
constexpr uint32_t kImportEnterCriticalSection = ::game::exe::var::imports::enterCriticalSection;
constexpr uint32_t kImportInterlockedDecrement = ::game::exe::var::imports::interlockedDecrement;
constexpr uint32_t kImportInterlockedIncrement = ::game::exe::var::imports::interlockedIncrement;
constexpr uint32_t kImportLeaveCriticalSection = ::game::exe::var::imports::leaveCriticalSection;
constexpr uint32_t kLastPool = ::game::exe::var::scene::newestPool;
constexpr uint32_t kMeshCategoryWords = ::game::exe::var::data::meshCategoryWords;
constexpr uint32_t kMeshPool = ::game::exe::var::scene::meshPool;
constexpr uint32_t kMeshResourceType = ::game::exe::var::data::meshResourceType;
constexpr uint32_t kMeshVtable = ::game::exe::vtable::Mesh;
constexpr uint32_t kModelPool = ::game::exe::var::scene::modelPool;
constexpr uint32_t kModelResourceVtable = ::game::exe::vtable::ModelsModels;
constexpr uint32_t kModelVtable = ::game::exe::var::rdata::modelVtable;
constexpr uint32_t kNodePool = ::game::exe::var::scene::nodePool2;
constexpr uint32_t kPoolBaseVtable = ::game::exe::var::scene::poolBase;
constexpr uint32_t kPreviewVtable = ::game::exe::var::rdata::previewVtable;
constexpr uint32_t kRefCountedVtable = ::game::exe::vtable::CountedObject;
constexpr uint32_t kRenderDevice = ::game::exe::var::mission::renderer;
constexpr uint32_t kSceneResourceType = ::game::exe::var::data::sceneResourceType;
constexpr uint32_t kSceneResourceTypeHigh = ::game::exe::var::data::sceneResourceTypeHigh;
constexpr uint32_t kSceneTypes = ::game::exe::var::data::sceneTypes;
constexpr uint32_t kSceneTypesEnd = ::game::exe::var::data::sceneTypesEnd;
constexpr uint32_t kSingletonBaseVtable = ::game::exe::vtable::NoTable;
constexpr uint32_t kSortItems = ::game::exe::var::data::sortItems;
constexpr uint32_t kSortScratch = ::game::exe::var::data::sortScratch;

// ---- functions
template <class... A> inline void* allocate(A... a) { return cdecl_<void*, ::game::exe::fn::crt::newMemory>(a...); }
template <class... A> inline void* allocateArray(A... a) { return cdecl_<void*, ::game::exe::fn::memory::takeBytes>(a...); }
template <class... A> inline void animationChannelPointersReserve(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_AnimationChannelPointers_Reserve>(self, a...); }
template <class... A> inline pose::NameNode* animationNameTreeLowerBound(const void* self, A... a) { return thiscall<pose::NameNode*, ::game::exe::fn::models::STL_AnimationNameTree_LowerBound>(self, a...); }
template <class... A> inline uint32_t animationTrackFrameAddress(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::scene::packedFrame>(self, a...); }
template <class... A> inline uint32_t atExit(A... a) { return cdecl_<uint32_t, ::game::exe::fn::scene::atEnd>(a...); }
template <class... A> inline int32_t cStringCompareInsensitive(const void* first, uint32_t second, A... a) { return fastcall<int32_t, ::game::exe::fn::cString::compareInsensitive>(first, second, a...); }
template <class... A> inline IndexStream* d3D9LogicalIndexStreamClone(const void* self, A... a) { return thiscall<IndexStream*, ::game::exe::fn::render::D3D9LogicalIndexStream_Clone>(self, a...); }
template <class... A> inline VertexStream* d3D9LogicalVertexStreamClone(const void* self, A... a) { return thiscall<VertexStream*, ::game::exe::fn::render::D3D9LogicalVertexStream_Clone>(self, a...); }
template <class... A> inline void drawSectionAppendVertexStream(const void* self, A... a) { return thiscall<void, ::game::exe::fn::render::addStream>(self, a...); }
template <class... A> inline void drawSectionClearVertexStreams(const void* self, A... a) { return thiscall<void, ::game::exe::fn::render::clearStreams>(self, a...); }
template <class... A> inline DrawSection* drawSectionCopyConstruct(const void* self, A... a) { return thiscall<DrawSection*, ::game::exe::fn::render::BSP_DrawSection_CopyConstruct>(self, a...); }
template <class... A> inline DrawSection* drawSectionCreate(A... a) { return cdecl_<DrawSection*, ::game::exe::fn::menu::createSection>(a...); }
template <class... A> inline void* drawSectionPoolAllocateStaticSlot(A... a) { return cdecl_<void*, ::game::exe::fn::section::take>(a...); }
template <class... A> inline void drawSectionRebuildVertexLayout(const void* self, A... a) { return thiscall<void, ::game::exe::fn::menu::rebuildLayout>(self, a...); }
template <class... A> inline void drawSectionSetMaterial(const void* self, A... a) { return thiscall<void, ::game::exe::fn::section::setMaterial>(self, a...); }
template <class... A> inline void entityPoseRefreshWorld(const void* self, A... a) { return thiscall<void, ::game::exe::fn::entity::refreshWorld>(self, a...); }
template <class... A> inline uint32_t fallbackResourceDispatchToVisitor(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::files::BSP_FallbackResource_DispatchToVisitor>(self, a...); }
template <class... A> inline void finalizeNativeMeshSectionGenerator(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_FinalizeNativeMeshSectionGenerator_00b85610>(self, a...); }
template <class... A> inline int32_t findAnimation(const void* self, A... a) { return thiscall<int32_t, ::game::exe::fn::scene::movementNumber>(self, a...); }
template <class... A> inline void flagModelSetup(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_FlagModel_Setup>(self, a...); }
template <class... A> inline void flagParamsInitDefaults(const void* self, A... a) { return thiscall<void, ::game::exe::fn::scene::FlagParams_InitDefaults>(self, a...); }
template <class... A> inline float floatClampByPointer(const void* first, uint32_t second, A... a) { return fastcall<float, ::game::exe::fn::other::BSP_Float_ClampByPointer>(first, second, a...); }
template <class... A> inline uint32_t freeArray(A... a) { return cdecl_<uint32_t, ::game::exe::fn::crt::free>(a...); }
template <class... A> inline uint32_t freeObject(A... a) { return cdecl_<uint32_t, ::game::exe::fn::ship::deleteSlot>(a...); }
template <class R, class... A> inline R generatedModelConstruct(const void* self, A... a) { return thiscall<R, ::game::exe::fn::effects::generatedModel>(self, a...); }
template <class... A> inline uint32_t generatedModelGetCurrentType(A... a) { return cdecl_<uint32_t, ::game::exe::fn::render::modelType>(a...); }
template <class... A> inline Mesh* generatedModelGetGeometry(const void* self, A... a) { return thiscall<Mesh*, ::game::exe::fn::effects::geometry>(self, a...); }
template <class... A> inline void generatedModelSetGeometry(const void* self, A... a) { return thiscall<void, ::game::exe::fn::menu::setMesh>(self, a...); }
template <class... A> inline void generatedModelSetLocalBounds(const void* self, A... a) { return thiscall<void, ::game::exe::fn::render::modelBounds>(self, a...); }
template <class... A> inline bool geomMeshElementTestSphere(const void* self, A... a) { return thiscall<bool, ::game::exe::fn::models::BSP_GeomMeshElement_TestSphere>(self, a...); }
template <class... A> inline bool geomMeshElementTraceSegment(const void* self, A... a) { return thiscall<bool, ::game::exe::fn::models::BSP_GeomMeshElement_TraceSegment>(self, a...); }
template <class... A> inline bool geomMeshElementTraceSegmentNode(const void* self, A... a) { return thiscall<bool, ::game::exe::fn::models::BSP_GeomMeshElement_TraceSegmentNode>(self, a...); }
template <class... A> inline void geomMeshPartBuildTree(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_GeomMeshPart_BuildTree>(self, a...); }
template <class... A> inline void geomMeshRadixSortKey0(const void* first, uint32_t second, A... a) { return fastcall<void, ::game::exe::fn::models::BSP_GeomMesh_RadixSortKey0>(first, second, a...); }
template <class... A> inline void geomMeshRadixSortKey4(const void* first, uint32_t second, A... a) { return fastcall<void, ::game::exe::fn::models::BSP_GeomMesh_RadixSortKey4>(first, second, a...); }
template <class... A> inline void geomMeshRadixSortKey8(const void* first, uint32_t second, A... a) { return fastcall<void, ::game::exe::fn::models::BSP_GeomMesh_RadixSortKey8>(first, second, a...); }
template <class... A> inline assorted::CollisionResource* geomMeshResourceItemConstruct(const void* self, A... a) { return thiscall<assorted::CollisionResource*, ::game::exe::fn::scene::GeomMeshResourceItem_Construct>(self, a...); }
template <class... A> inline void geomMeshResourceParserParsePayload(const void* self, A... a) { return thiscall<void, ::game::exe::fn::scene::GeomMeshResourceParser_ParsePayload>(self, a...); }
template <class... A> inline const trace::Element* geomMeshTraceSegmentClosestElement(const void* self, A... a) { return thiscall<const trace::Element*, ::game::exe::fn::models::BSP_GeomMesh_TraceSegmentClosestElement>(self, a...); }
template <class... A> inline void geometryAppendDrawSection(const void* self, A... a) { return thiscall<void, ::game::exe::fn::menu::appendSection>(self, a...); }
template <class... A> inline VertexStream* geometryGetVertexStream(const void* self, A... a) { return thiscall<VertexStream*, ::game::exe::fn::effects::vertexStream>(self, a...); }
template <class... A> inline bool geometrySegmentIntersectTriangle(const void* first, uint32_t second, A... a) { return fastcall<bool, ::game::exe::fn::weapons::Geometry_SegmentIntersectTriangle>(first, second, a...); }
template <class... A> inline bool geometrySegmentOverlapsAabb(const void* first, uint32_t second, A... a) { return fastcall<bool, ::game::exe::fn::other::BSP_Geometry_SegmentOverlapsAabb>(first, second, a...); }
template <class... A> inline void geometrySetIndexStream(const void* self, A... a) { return thiscall<void, ::game::exe::fn::menu::setNumbers>(self, a...); }
template <class... A> inline void geometrySetVertexStream(const void* self, A... a) { return thiscall<void, ::game::exe::fn::menu::setCorners>(self, a...); }
template <class... A> inline void guiIconResetToFirstState(const void* self, A... a) { return thiscall<void, ::game::exe::fn::hud::BSP_GuiIcon_ResetToFirstState>(self, a...); }
template <class... A> inline void guiWidgetReleaseSceneNodes(const void* self, A... a) { return thiscall<void, ::game::exe::fn::hud::BSP_GuiWidget_ReleaseSceneNodes>(self, a...); }
template <class... A> inline void hitRecordAppendPartHit(const void* self, A... a) { return thiscall<void, ::game::exe::fn::planes::HitRecord_AppendPartHit>(self, a...); }
template <class... A> inline bool hudWeaponGroupAnyEntryHasRole(const void* self, A... a) { return thiscall<bool, ::game::exe::fn::weaponGroups::servesAnyUnit>(self, a...); }
template <class... A> inline void initializeSceneResource(const void* self, A... a) { return thiscall<void, ::game::exe::fn::files::BSP_InitializeSceneResource_00b869c0>(self, a...); }
template <class... A> inline void* materialAllocateRawSlot(A... a) { return cdecl_<void*, ::game::exe::fn::material::take>(a...); }
template <class... A> inline Material* materialCloneConstruct(const void* self, A... a) { return thiscall<Material*, ::game::exe::fn::material::copyConstruct>(self, a...); }
template <class... A> inline Material* materialCreateForEffectName(const void* self, A... a) { return thiscall<Material*, ::game::exe::fn::menu::createMaterial>(self, a...); }
template <class... A> inline Colour4* materialGetDiffuseColor(const void* self, A... a) { return thiscall<Colour4*, ::game::exe::fn::menu::materialColour>(self, a...); }
template <class... A> inline void materialReadLightingSettingsField(A... a) { return stdcall_<void, ::game::exe::fn::render::BSP_Material_ReadLightingSettingsField>(a...); }
template <class... A> inline void materialReadTextureField(A... a) { return stdcall_<void, ::game::exe::fn::render::BSP_Material_ReadTextureField>(a...); }
template <class... A> inline float mathInterpolateClamped(A... a) { return stdcall_<float, ::game::exe::fn::math::rampThroughTwo>(a...); }
template <class... A> inline uint32_t matrixCopy4x4X87(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87>(self, a...); }
template <class... A> inline void meshAppendWeightMapName(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_Mesh_AppendWeightMapName>(self, a...); }
template <class... A> inline void meshConsumeBoundingBoxField(A... a) { return stdcall_<void, ::game::exe::fn::models::BSP_Mesh_ConsumeBoundingBoxField>(a...); }
template <class... A> inline void meshConsumeBoundingSphereField(A... a) { return stdcall_<void, ::game::exe::fn::models::BSP_Mesh_ConsumeBoundingSphereField>(a...); }
template <class... A> inline void meshCopyCloneState(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_Mesh_CopyCloneState>(self, a...); }
template <class... A> inline void meshCopyLodPhaseArray(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_Mesh_CopyLodPhaseArray>(self, a...); }
template <class... A> inline uint32_t meshHandleConstructFromStructuredNode(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::scene::readMesh>(self, a...); }
template <class... A> inline void meshHandleReadStructuredFields(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_MeshHandle_ReadStructuredFields>(self, a...); }
template <class... A> inline void* meshObjectAllocationContextEntry(A... a) { return cdecl_<void*, ::game::exe::fn::menu::allocateMesh>(a...); }
template <class... A> inline void meshObjectClearDrawSectionOwners(const void* self, A... a) { return thiscall<void, ::game::exe::fn::mesh::forgetSections>(self, a...); }
template <class... A> inline Mesh* meshObjectConstruct(const void* self, A... a) { return thiscall<Mesh*, ::game::exe::fn::menu::constructMesh>(self, a...); }
template <class... A> inline void meshObjectDestroy(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_MeshObject_Destroy>(self, a...); }
template <class... A> inline uint32_t meshObjectGetCount58(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::menu::elements>(self, a...); }
template <class... A> inline DrawSection* meshObjectGetElement(const void* self, A... a) { return thiscall<DrawSection*, ::game::exe::fn::effects::part>(self, a...); }
template <class R, class... A> inline R meshObjectPoolAllocateSlot(const void* self, A... a) { return thiscall<R, ::game::exe::fn::models::BSP_MeshObjectPool_AllocateSlot>(self, a...); }
template <class... A> inline void* meshObjectPoolConstructChunk(const void* self, A... a) { return thiscall<void*, ::game::exe::fn::models::BSP_MeshObjectPool_ConstructChunk>(self, a...); }
template <class... A> inline void meshObjectPoolReturnSlot(const void* self, A... a) { return thiscall<void, ::game::exe::fn::meshObjectPool::returnSlot>(self, a...); }
template <class... A> inline void meshReadCompressedVertexFormatData(A... a) { return stdcall_<void, ::game::exe::fn::render::BSP_Mesh_ReadCompressedVertexFormatData>(a...); }
template <class... A> inline void meshReadIndices(A... a) { return stdcall_<void, ::game::exe::fn::models::BSP_Mesh_ReadIndices>(a...); }
template <class... A> inline void meshReadLodPhasesField(A... a) { return stdcall_<void, ::game::exe::fn::models::BSP_Mesh_ReadLodPhasesField>(a...); }
template <class... A> inline void meshReadSubsetField(A... a) { return stdcall_<void, ::game::exe::fn::render::Mesh_ReadSubsetField>(a...); }
template <class... A> inline void meshReadVertexStream(A... a) { return stdcall_<void, ::game::exe::fn::render::BSP_Mesh_ReadVertexStream>(a...); }
template <class... A> inline void meshReadWeightMapNamesField(A... a) { return stdcall_<void, ::game::exe::fn::models::BSP_Mesh_ReadWeightMapNamesField>(a...); }
template <class... A> inline void meshSectionPointersReserve(const void* self, A... a) { return thiscall<void, ::game::exe::fn::sectionArray::reserve>(self, a...); }
template <class... A> inline void meshSetLodValue(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_Mesh_SetLodValue>(self, a...); }
template <class... A> inline void modelDestroy(const void* self, A... a) { return thiscall<void, ::game::exe::fn::effects::endModel>(self, a...); }
template <class... A> inline void modelGroupsSelectVisibleGroup(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup>(self, a...); }
template <class... A> inline void modelPoolReturnSlot(const void* self, A... a) { return thiscall<void, ::game::exe::fn::modelPool::returnSlot>(self, a...); }
template <class... A> inline void moveToNextTreeNode(const void* self, A... a) { return thiscall<void, 0xB76AE0>(self, a...); }
template <class... A> inline void namedClassBaseConstruct(const void* self, A... a) { return thiscall<void, ::game::exe::fn::other::NamedClassBase_Construct_00489E60>(self, a...); }
template <class... A> inline void* nativeModelPoolAllocateCanonicalSlot(A... a) { return cdecl_<void*, ::game::exe::fn::menu::allocateNode>(a...); }
template <class... A> inline void* nativeModelPoolAllocateRawSlot(const void* self, A... a) { return thiscall<void*, ::game::exe::fn::nativeModelPool::allocateRawSlot>(self, a...); }
template <class... A> inline void* nativeModelPoolInitializeSlab(const void* self, A... a) { return thiscall<void*, ::game::exe::fn::models::BSP_NativeModelPool_InitializeSlab>(self, a...); }
template <class... A> inline void* nativeNodeAllocateRawSlot(A... a) { return cdecl_<void*, ::game::exe::fn::node::memory>(a...); }
template <class... A> inline void nativeNodePoolConstruct(const void* self, A... a) { return thiscall<void, ::game::exe::fn::other::BSP_NativeNodePool_Construct>(self, a...); }
template <class... A> inline uint32_t nativeStringAssign(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::other::BSP_NativeString_Assign>(self, a...); }
template <class... A> inline bool nativeStringEqualsCStringInsensitive(const void* self, A... a) { return thiscall<bool, ::game::exe::fn::nativeString::equalsCStringInsensitive>(self, a...); }
template <class... A> inline bool nativeStringLessCaseInsensitive(A... a) { return stdcall_<bool, ::game::exe::fn::other::BSP_NativeString_LessCaseInsensitive>(a...); }
template <class... A> inline void nativeStringResize(const void* self, A... a) { return thiscall<void, ::game::exe::fn::other::BSP_NativeString_Resize>(self, a...); }
template <class... A> inline void nativeStringVectorAppend(const void* self, A... a) { return thiscall<void, ::game::exe::fn::stringArray::append>(self, a...); }
template <class... A> inline void nativeStringVectorReserve(const void* self, A... a) { return thiscall<void, ::game::exe::fn::stringArray::reserve>(self, a...); }
template <class... A> inline void nativeStringVectorResize(const void* self, A... a) { return thiscall<void, ::game::exe::fn::stringArray::resize>(self, a...); }
template <class... A> inline float nodeAnimationLength(const void* self, A... a) { return thiscall<float, ::game::exe::fn::shared::fn_B6DC90>(self, a...); }
template <class... A> inline void nodeApplyAnimation(const void* self, A... a) { return thiscall<void, ::game::exe::fn::scene::applyAnimation>(self, a...); }
template <class R, class... A> inline R nodeConstruct(const void* self, A... a) { return thiscall<R, ::game::exe::fn::node::construct>(self, a...); }
template <class... A> inline void nodeCopyCloneBaseState(const void* self, A... a) { return thiscall<void, ::game::exe::fn::scene::copyState>(self, a...); }
template <class... A> inline void nodeDestroy(const void* self, A... a) { return thiscall<void, ::game::exe::fn::render::endNode>(self, a...); }
template <class... A> inline const NativeString* nodeGetNameHeader(const void* self, A... a) { return thiscall<const NativeString*, ::game::exe::fn::node::nameOf>(self, a...); }
template <class... A> inline void nodeSetParent(const void* self, A... a) { return thiscall<void, ::game::exe::fn::node::putBelow>(self, a...); }
template <class... A> inline uint32_t optimized3dNodeAnimatorGetTypeId(A... a) { return cdecl_<uint32_t, ::game::exe::fn::render::BSP_Optimized3dNodeAnimator_GetTypeId>(a...); }
template <class... A> inline void pointAnnouncementCreate(const void* self, A... a) { return thiscall<void, ::game::exe::fn::other::BSP_PointAnnouncement_Create_Provisional>(self, a...); }
template <class... A> inline void pointerVectorResizeZeroed(const void* self, A... a) { return thiscall<void, ::game::exe::fn::sectionArray::resize>(self, a...); }
template <class... A> inline float randomUniformFloatRange(const void* self, A... a) { return thiscall<float, ::game::exe::fn::random::between>(self, a...); }
template <class... A> inline void refCountedDestroyBase(const void* self, A... a) { return thiscall<void, ::game::exe::fn::counted::end>(self, a...); }
template <class... A> inline void resourceItemConstructReferenceBase(const void* self, A... a) { return thiscall<void, ::game::exe::fn::physics::startResource>(self, a...); }
template <class... A> inline void resourceItemDestroyReferenceBase(const void* self, A... a) { return thiscall<void, ::game::exe::fn::physics::endResource>(self, a...); }
template <class... A> inline void sceneEntityRefreshVisibilityFactor(const void* self, A... a) { return thiscall<void, ::game::exe::fn::other::BSP_SceneEntity_RefreshVisibilityFactor>(self, a...); }
template <class... A> inline void sceneNodeSetVisibilityFactor(const void* self, A... a) { return thiscall<void, ::game::exe::fn::node::setVisibility>(self, a...); }
template <class... A> inline void shipCameraCopyState(const void* self, A... a) { return thiscall<void, ::game::exe::fn::ships::BSP_ShipCamera_CopyState>(self, a...); }
template <class... A> inline void* sizedStoragePoolGetSingleton(A... a) { return cdecl_<void*, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton>(a...); }
template <class... A> inline uint32_t sizedStoragePoolReturnBlock(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock>(self, a...); }
template <class... A> inline void skinedWaterTracerAppendPoint(const void* self, A... a) { return thiscall<void, ::game::exe::fn::models::BSP_SkinedWaterTracer_AppendPoint>(self, a...); }
template <class... A> inline void skinedWaterTracerSetAlpha(const void* self, A... a) { return thiscall<void, ::game::exe::fn::fx::trailSetAlpha>(self, a...); }
template <class... A> inline const Sphere* sphereTransformAffine(const void* self, A... a) { return thiscall<const Sphere*, ::game::exe::fn::planes::sphereInView>(self, a...); }
template <class... A> inline int32_t stricmp(A... a) { return cdecl_<int32_t, ::game::exe::fn::other::stricmp>(a...); }
template <class... A> inline void structuredNodeCreateChild(const void* self, A... a) { return thiscall<void, ::game::exe::fn::scene::fileOpenPart>(self, a...); }
template <class... A> inline const NativeString* structuredNodeHandleReadString(const void* self, A... a) { return thiscall<const NativeString*, ::game::exe::fn::scene::fileReadText>(self, a...); }
template <class... A> inline void structuredNodeHandleRelease(const void* self, A... a) { return thiscall<void, ::game::exe::fn::scene::fileClosePart>(self, a...); }
template <class... A> inline bool structuredNodeHasRemaining(const void* self, A... a) { return thiscall<bool, ::game::exe::fn::scene::fileHasMore>(self, a...); }
template <class... A> inline uint32_t structuredNodeReadDwordSlot38(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::scene::fileReadCount>(self, a...); }
template <class... A> inline float structuredNodeReadFloat(const void* self, A... a) { return thiscall<float, ::game::exe::fn::scene::fileReadFloat>(self, a...); }
template <class... A> inline void structuredNodeReadRawBytes(const void* self, A... a) { return thiscall<void, ::game::exe::fn::scene::readBytes>(self, a...); }
template <class... A> inline void structuredNodeSkipAndDetach(const void* self, A... a) { return thiscall<void, ::game::exe::fn::scene::fileSkip>(self, a...); }
template <class... A> inline void transformRefreshWorldMatrix(const void* self, A... a) { return thiscall<void, ::game::exe::fn::node::refreshWorld>(self, a...); }
template <class... A> inline uint32_t* typeIdGetCounterSingleton(A... a) { return cdecl_<uint32_t*, ::game::exe::fn::scene::typeCounter>(a...); }
template <class... A> inline const Vec2* vector2fComponentMaximum(const void* first, uint32_t second, A... a) { return fastcall<const Vec2*, ::game::exe::fn::ocean::Vector2f_ComponentMaximum>(first, second, a...); }
template <class... A> inline const Vec2* vector2fComponentMinimum(const void* first, uint32_t second, A... a) { return fastcall<const Vec2*, ::game::exe::fn::ocean::Vector2f_ComponentMinimum>(first, second, a...); }
template <class... A> inline float vector2fLength(const void* self, A... a) { return thiscall<float, ::game::exe::fn::effects::Vector2f_Length>(self, a...); }
template <class... A> inline float vector2fReciprocalLength(const void* self, A... a) { return thiscall<float, ::game::exe::fn::other::BSP_Vector2f_ReciprocalLength>(self, a...); }
template <class... A> inline float vector3LengthFloatThreshold(const void* self, A... a) { return thiscall<float, ::game::exe::fn::math::length>(self, a...); }
template <class... A> inline float vector3fLength(const void* self, A... a) { return thiscall<float, ::game::exe::fn::other::BSP_Vector3f_Length>(self, a...); }
template <class... A> inline void vector3fMinMax(const void* first, uint32_t second, A... a) { return fastcall<void, ::game::exe::fn::other::BSP_Vector3f_MinMax>(first, second, a...); }
template <class... A> inline const Vec3* vector3fNormalize(const void* first, uint32_t second, A... a) { return fastcall<const Vec3*, ::game::exe::fn::other::BSP_Vector3f_Normalize>(first, second, a...); }
template <class... A> inline uint32_t vector3fTransformAffinePoint(const void* self, A... a) { return thiscall<uint32_t, ::game::exe::fn::ship::showImpact>(self, a...); }
template <class... A> inline void vectorTidyGeomMeshElement(const void* self, A... a) { return thiscall<void, ::game::exe::fn::network::STL_Vector_Tidy_GeomMeshElement>(self, a...); }
template <class... A> inline const float* weatherFloatMapLookupOrInsert(const void* self, A... a) { return thiscall<const float*, ::game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert>(self, a...); }
}  // namespace anim::game
