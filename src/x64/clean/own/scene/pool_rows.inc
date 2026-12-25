#include "../exe/addresses.h"
// pool_rows.inc - the pools of scene objects (bodies: pools.cpp). Bytes of one object, objects in a block
POOL_CONSTRUCT(0x411050, ::game::exe::vtable::EnumNodePool)  // EnumNodePool_Construct14h
POOL_CONSTRUCT(0x7086C0, ::game::exe::vtable::FishSchoolPool)  // FishSchoolPool_Construct
POOL_CONSTRUCT(0x70AE10, ::game::exe::vtable::FlagPool)  // FlagPool_Construct
POOL_CONSTRUCT(0xAE16F0, ::game::exe::vtable::BushGroupModelPool)  // BushGroupModelPool_Construct
POOL_CONSTRUCT(0xB6E980, ::game::exe::vtable::NativeNodePool)  // NativeNodePool_Construct
POOL_CONSTRUCT(0xB73890, ::game::exe::vtable::MeshObjectPool)  // MeshObjectPool_Construct
POOL_CONSTRUCT(0xB74B80, ::game::exe::vtable::NativeModelPool)  // NativeModelPool_Construct
POOL_CONSTRUCT(0xB8F190, ::game::exe::vtable::GroupPool)  // GroupPool_Construct
POOL_CONSTRUCT(0xB90680, ::game::exe::vtable::Mit)  // Mit_PoolAllocator_404_32_Construct
POOL_CONSTRUCT(0xB90940, ::game::exe::vtable::Mit2)  // Mit_PoolAllocator_400_32_Construct
POOL_CONSTRUCT(0xBF3250, ::game::exe::vtable::NativePhysicalProviderPool)  // NativePhysicalProviderPool_Construct
POOL_DESTROY(0x410A60, ::game::exe::vtable::EnumNodePool)  // EnumNodePool_Destroy14h
POOL_DESTROY(0x7087F0, ::game::exe::vtable::FishSchoolPool)  // FishSchoolPool_Destruct
POOL_DESTROY(0x70AF40, ::game::exe::vtable::FlagPool)  // FlagPool_Destruct
POOL_DESTROY(0xAE12F0, ::game::exe::vtable::BushGroupModelPool)  // BushGroupModelPool_Destroy
POOL_DESTROY(0xB6E3D0, ::game::exe::vtable::NativeNodePool)  // NativeNodePool_Destroy
POOL_DESTROY(0xB72CE0, ::game::exe::vtable::MeshObjectPool)  // MeshObjectPool_Destroy
POOL_DESTROY(0xB74690, ::game::exe::vtable::NativeModelPool)  // NativeModelPool_Destroy
POOL_DESTROY(0xB8EC80, ::game::exe::vtable::GroupPool)  // GroupPool_Destroy
POOL_DESTROY(0xB8FF60, ::game::exe::vtable::Mit)  // Mit_PoolAllocator_404_32_Destruct
POOL_DESTROY(0xB90090, ::game::exe::vtable::Mit2)  // Mit_PoolAllocator_400_32_Destruct
POOL_START_BLOCK(0x7075D0, 0x188, 2)  // FishSchoolPoolBlock_Init
POOL_START_BLOCK(0x709810, 0x19C, 32)  // FlagPoolBlock_Init
POOL_START_BLOCK(0xAE07C0, 0x188, 8)  // BushGroupModelPool_InitBlock
POOL_START_BLOCK(0xB6DD10, 0x174, 32)  // NativeNodePoolSlab_Construct
POOL_START_BLOCK(0xB727F0, 0xBC, 32)  // MeshObjectPool_ConstructChunk
POOL_START_BLOCK(0xB74450, 0x184, 32)  // NativeModelPool_InitializeSlab
POOL_START_BLOCK(0xB8E7D0, 0x188, 32)  // GroupPool_InitializeSlab
POOL_START_BLOCK(0xB8FA80, 0x194, 32)  // Mit_PoolAllocator_404_32_InitBlock
POOL_START_BLOCK(0xB8FB50, 0x190, 32)  // Mit_PoolAllocator_400_32_InitBlock
POOL_START_BLOCK(0x4E6370, 0x10, 64)  // EnumNodePage_Construct64x14h
POOL_START_BLOCK(0xA9E970, 0x18, 1024)  // StringMapNodePool_InitBlock
POOL_START_BLOCK(0xB48F70, 0x24, 32)  // LogicalIndexPool_InitializeSlab
POOL_START_BLOCK(0xBF2D50, 0x38, 8)  // PhysicalProviderBlock_InitializeMetadata
POOL_TRIM(0x708880, 0x188, 2)  // FishSchoolPool_ReleaseEmptyBlocks
POOL_TRIM(0xB6EA60, 0x174, 32)  // NativeNodePool_TrimEmptySlabs
POOL_TRIM(0xB73970, 0xBC, 32)  // MeshObjectPool_TrimEmptyChunks
POOL_TRIM(0xB74C60, 0x184, 32)  // NativeModelPool_TrimEmptySlabs
POOL_TRIM(0xB90760, 0x194, 32)  // Mit_PoolAllocator_404_32_Trim
POOL_TRIM(0xB90A20, 0x190, 32)  // Mit_PoolAllocator_400_32_Trim
POOL_TAKE(0x708920, 0x188, 2)  // FishSchoolPool_Allocate
POOL_TAKE(0x70B070, 0x19C, 32)  // FlagPool_Allocate
POOL_TAKE(0xAE1870, 0x188, 8)  // BushGroupModelPool_Allocate
POOL_TAKE(0xB8F310, 0x188, 32)  // GroupPool_AllocateRawSlot
POOL_TAKE(0xB90800, 0x194, 32)  // Mit_PoolAllocator_404_32_Allocate
POOL_TAKE(0xB90AC0, 0x190, 32)  // Mit_PoolAllocator_400_32_Allocate
POOL_GIVE(0x7079A0, 0x188, 2)  // FishSchoolPool_Free
POOL_GIVE(0xAE13D0, 0x188, 8)  // BushGroupModelPool_Free
POOL_GIVE(0xB8ED40, 0x188, 32)  // GroupPool_ReturnRawSlot
POOL_GIVE(0xB90020, 0x194, 32)  // Mit_PoolAllocator_404_32_Free
POOL_GIVE(0x43B0A0, 0x10, 64)  // EnumNodePool_Return14h
POOL_GIVE(0x70ACB0, 0x19C, 32)  // FlagPool_Free
POOL_GIVE(0xB90150, 0x190, 32)  // Mit_PoolAllocator_400_32_Free
POOL_GIVE_TO(0x707AF0, ::game::exe::var::fishSchoolPool::pool, ::game::exe::fn::fishSchoolPool::free)  // FishSchoolPool_Free_Thunk
POOL_GIVE_TO(0x70AE00, ::game::exe::var::flagPool::pool, ::game::exe::fn::flagPool::free)  // FlagPool_Free_Thunk
POOL_GIVE_TO(0xAE15D0, ::game::exe::var::bushGroupModelPool::pool, ::game::exe::fn::bushGroupModelPool::free)  // BushGroupModelPool_FreeThunk
POOL_GIVE_TO(0xB6E670, ::game::exe::var::scene::nodePool, ::game::exe::fn::nativeNodePool::returnRawSlot)  // NativeNode_ReturnRawSlot
POOL_GIVE_TO(0xB72F70, ::game::exe::var::scene::meshPool, ::game::exe::fn::meshObjectPool::returnSlot)  // MeshObjectPool_ReturnStaticSlot
POOL_GIVE_TO(0xB748C0, ::game::exe::var::scene::modelPool, ::game::exe::fn::modelPool::returnSlot)  // NativeModelPool_ReturnCanonicalSlot
POOL_GIVE_TO(0xB748D0, ::game::exe::var::scene::nodePool2, ::game::exe::fn::nativeNodePool::returnRawSlot)  // ModelBase_ReturnRawSlot
POOL_GIVE_TO(0xB8EEB0, ::game::exe::var::scene::backValue, ::game::exe::fn::groupPool::returnRawSlot)  // GroupPool_ReturnStaticRawSlot
POOL_GIVE_TO(0xB91BF0, ::game::exe::var::scene::backValue4, ::game::exe::fn::mit::poolAllocator40432Free)  // QuadTreeNode_FreeThunk
POOL_GIVE_TO(0xBF3200, ::game::exe::var::physicalProviderPool::pool, ::game::exe::fn::physicalProviderPool::returnSlot)  // PhysicalProviderPool_ReturnGlobalSlot
CALL_FOR(0x57D0C0, ::game::exe::var::menu::nextLoadingTexts, ::game::exe::fn::loadingScreen::publishConfig)
CALL_FOR(0x70B210, ::game::exe::var::flagPool::pool, ::game::exe::fn::flagPool::allocate)
CALL_FOR(0xB6ED70, ::game::exe::var::scene::nodePool, ::game::exe::fn::scene::takeNode)  // NativeNode_AllocateRawSlot
CALL_FOR(0xB74EB0, ::game::exe::var::scene::modelPool, ::game::exe::fn::nativeModelPool::allocateRawSlot)  // NativeModelPool_AllocateCanonicalSlot
CALL_FOR(0xB74EC0, ::game::exe::var::scene::nodePool2, ::game::exe::fn::scene::takeNode)  // ModelBase_AllocateRawSlot
CALL_FOR(0xB87A90, ::game::exe::var::allocateStaticNativeHierarchySlot::object, ::game::exe::fn::nativeMaterialParameterPool::allocateSlot)  // AllocateStaticNativeHierarchySlot
CALL_FOR(0xB90C10, ::game::exe::var::scene::backValue3, ::game::exe::fn::mit::poolAllocator40432Allocate)  // Mit_PoolAllocator_404_32_AllocateFromPool01090358
CALL_FOR(0xB90C20, ::game::exe::var::scene::backValue2, ::game::exe::fn::mit::poolAllocator40032Allocate)  // Mit_PoolAllocator_400_32_AllocateFromPool01090390
CALL_FOR(0xB93080, ::game::exe::var::constant::value2, ::game::exe::fn::meshResource::createGeneratedModel)  // MeshResource_CreateGeneratedModelThunk
CALL_FOR(0xB93150, ::game::exe::var::constant::value3, ::game::exe::fn::skinMeshResource::createModel)  // SkinMeshResource_CreateModelThunk
CALL_FOR(0xB93250, ::game::exe::var::constant::value4, ::game::exe::fn::boneMeshResource::createModel)
CALL_FOR(0xCD9270, ::game::exe::var::propertyLibraryNodePool::object, ::game::exe::fn::enumNodePool::destroy14h)  // PropertyLibraryNodePool_AtExit
CALL_FOR(0xCD9280, ::game::exe::var::enumSymbolNodePool::object, ::game::exe::fn::enumNodePool::destroy14h)  // EnumSymbolNodePool_AtExit
CALL_FOR(0xCD9290, ::game::exe::var::enumTableNodePool::object, ::game::exe::fn::enumNodePool::destroy14h)  // EnumTableNodePool_AtExit
CALL_FOR(0xCDF4C0, ::game::exe::var::entityRegistry::object, ::game::exe::fn::stl::podListDestruct)  // EntityRegistry_DestroyPendingInitOwner
CALL_SHIFTED(0x470B60, 0x24, ::game::exe::fn::callShifted::function)
CALL_SHIFTED(0x470B70, 0x10, ::game::exe::fn::callShifted::function)
CALL_SHIFTED(0x480290, 0x24, ::game::exe::fn::callShifted::function2)
CALL_SHIFTED(0x4802A0, 0x10, ::game::exe::fn::callShifted::function2)
CALL_SHIFTED(0x4802B0, 0x1E4, ::game::exe::fn::callShifted::function2)
CALL_SHIFTED(0x4802C0, 0x1E4, ::game::exe::fn::path::saveEntityAndPoints)  // Compiler_PathSecondarySaveAdjustor
CALL_SHIFTED(0x4E7F50, 0x10, ::game::exe::fn::callShifted::function3)
CALL_SHIFTED(0x4E7F60, 0x24, ::game::exe::fn::callShifted::function3)
CALL_SHIFTED(0x4E8030, 0x24, ::game::exe::fn::callShifted::function4)
CALL_SHIFTED(0x4E8040, 0x10, ::game::exe::fn::callShifted::function4)
CALL_SHIFTED(0x4E8050, 0x1E4, ::game::exe::fn::callShifted::function4)
CALL_SHIFTED(0x4F2530, 0x10, ::game::exe::fn::callShifted::function5)
CALL_SHIFTED(0x4F2540, 0x24, ::game::exe::fn::callShifted::function5)
CALL_SHIFTED(0x4F2550, 0x310, ::game::exe::fn::callShifted::function5)
CALL_SHIFTED(0x7161C0, 0x4, ::game::exe::fn::geomMeshResourceParser::scalarDelete)  // GeomMeshResourceParser_SecondaryScalarDelete
CALL_SHIFTED(0x716280, 0x4, ::game::exe::fn::noteResourceParser::scalarDelete)  // NoteResourceParser_SecondaryScalarDelete
CALL_SHIFTED(0x7162E0, 0x4, ::game::exe::fn::zoneDescResourceParser::scalarDelete)  // ZoneDescResourceParser_SecondaryScalarDelete
CALL_SHIFTED(0x716340, 0x4, ::game::exe::fn::auxResourceParser::scalarDelete)  // AuxResourceParser_SecondaryScalarDelete
CALL_SHIFTED(0x716520, 0x4, ::game::exe::fn::gameResourceFactory::deleteScalar)  // GameResourceFactory_DeleteSecondaryScalar
CALL_SHIFTED(0x735D30, 0x4, ::game::exe::fn::cg::scalarDeletingDtor)  // MpakFactory_SecondaryDeletingDestructor
CALL_SHIFTED(0x735D60, 0x4, ::game::exe::fn::msarProviderFactory::scalarDeletingDestruct)
CALL_SHIFTED(0x735D90, 0x4, ::game::exe::fn::cg::scalarDeletingDtor2)  // AnimationChannelsParser_DeleteSecondary
CALL_SHIFTED(0x735DC0, 0x4, ::game::exe::fn::cg::scalarDeletingDtor3)  // BoneParser_DeleteSecondary
CALL_SHIFTED(0x9258D0, 0x24, ::game::exe::fn::entity::scalarDeletingDtor)
CALL_SHIFTED(0x9258E0, 0x10, ::game::exe::fn::entity::scalarDeletingDtor)
CALL_SHIFTED(0xB7DAE0, 0x4, ::game::exe::fn::cg::scalarDeletingDtor4)  // GroupParamsParser_DeleteSecondary
CALL_SHIFTED(0xB7DB40, 0x4, ::game::exe::fn::cg::scalarDeletingDtor5)  // MeshParser_DeleteSecondary
CALL_SHIFTED(0xB7DBA0, 0x4, ::game::exe::fn::cg::scalarDeletingDtor6)  // SkinedMeshParser_DeleteSecondary
CALL_SHIFTED(0xB7DC00, 0x4, ::game::exe::fn::cg::scalarDeletingDtor7)  // MatrixIndexedMeshParser_DeleteSecondary
CALL_SHIFTED(0xB7DCC0, 0x4, ::game::exe::fn::cg::scalarDeletingDtor8)  // SkinedMeshAnimationParser_DeleteSecondary
CALL_SHIFTED(0xBE5340, 0x4, ::game::exe::fn::fileStoreFactory::scalarDelete)  // FileStoreFactory_SecondaryScalarDelete
START_POOL(0xCC8A10, ::game::exe::var::enumTableNodePool::object, ::game::exe::fn::enumTableNodePool::atExit)  // EnumTableNodePool_StaticInit
START_POOL(0xCC8A50, ::game::exe::var::enumSymbolNodePool::object, ::game::exe::fn::enumSymbolNodePool::atExit)  // EnumSymbolNodePool_StaticInit
START_POOL(0xCC8A70, ::game::exe::var::propertyLibraryNodePool::object, ::game::exe::fn::propertyLibraryNodePool::atExit)  // PropertyLibraryNodePool_StaticInit
POOL_START_BLOCK(0xB3D120, 0x34, 32)  // D3D9SurfacePool_InitializeSlab
POOL_START_BLOCK(0xB3D1E0, 0x50, 32)  // D3D9Texture2DPool_InitializeSlab
POOL_START_BLOCK(0xB3D2A0, 0x30, 32)  // CubeTexturePool_InitializeSlab
POOL_TRIM(0xB3E390, 0x34, 32)  // D3D9SurfacePool_TrimEmptySlabs
POOL_TRIM(0xB3E510, 0x50, 32)  // D3D9Texture2DPool_TrimEmptySlabs
POOL_TRIM(0xB3E690, 0x30, 32)  // CubeTexturePool_TrimEmptySlabs
POOL_GIVE(0xB3D860, 0x34, 32)  // D3D9SurfacePool_ReturnRawSlot
POOL_TAKE(0xB3ED40, 0x34, 32)  // D3D9SurfacePool_AllocateRawSlot
POOL_TAKE(0xB3EF60, 0x50, 32)  // D3D9Texture2DPool_AllocateRawSlot
POOL_TAKE(0xB3F170, 0x30, 32)  // CubeTexturePool_AllocateSlot
POOL_GIVE(0xB6E490, 0x174, 32)  // nodes
POOL_GIVE_TO(0xB71350, ::game::exe::var::poolGiveTo::pool, ::game::exe::fn::cameraPool::returnRawSlot)
POOL_GIVE_TO(0xB90470, ::game::exe::var::scene::backValue3, ::game::exe::fn::mit::poolAllocator40432Free)
POOL_GIVE_TO(0xB90480, ::game::exe::var::scene::backValue2, ::game::exe::fn::mit::poolAllocator40032Free)
CALL_FOR(0xB71930, ::game::exe::var::poolGiveTo::pool, ::game::exe::fn::cameraPool::allocateRawSlot)
CALL_FOR(0xB8F450, ::game::exe::var::scene::backValue, ::game::exe::fn::groupPool::allocateRawSlot)
DELETE_TO_POOL(0xB6F8D0, ::game::exe::fn::render::endNode, ::game::exe::var::scene::nodePool, ::game::exe::fn::nativeNodePool::returnRawSlot)  // node
DELETE_TO_POOL(0xB71FE0, ::game::exe::fn::camera::destroy, ::game::exe::var::poolGiveTo::pool, ::game::exe::fn::cameraPool::returnRawSlot)  // camera
