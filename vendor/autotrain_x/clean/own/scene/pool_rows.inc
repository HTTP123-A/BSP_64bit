// pool_rows.inc - the pools of scene objects (bodies: pools.cpp). Bytes of one object, objects in a block
POOL_CONSTRUCT(0x411050, 0xCE37A4)  // EnumNodePool_Construct14h
POOL_CONSTRUCT(0x7086C0, 0xCFD410)  // FishSchoolPool_Construct
POOL_CONSTRUCT(0x70AE10, 0xCFD480)  // FlagPool_Construct
POOL_CONSTRUCT(0xAE16F0, 0xD5D4FC)  // BushGroupModelPool_Construct
POOL_CONSTRUCT(0xB6E980, 0xD62C78)  // NativeNodePool_Construct
POOL_CONSTRUCT(0xB73890, 0xD62D50)  // MeshObjectPool_Construct
POOL_CONSTRUCT(0xB74B80, 0xD62DD0)  // NativeModelPool_Construct
POOL_CONSTRUCT(0xB8F190, 0xD634D4)  // GroupPool_Construct
POOL_CONSTRUCT(0xB90680, 0xD6355C)  // Mit_PoolAllocator_404_32_Construct
POOL_CONSTRUCT(0xB90940, 0xD63560)  // Mit_PoolAllocator_400_32_Construct
POOL_CONSTRUCT(0xBF3250, 0xD68E68)  // NativePhysicalProviderPool_Construct
POOL_DESTROY(0x410A60, 0xCE37A4)  // EnumNodePool_Destroy14h
POOL_DESTROY(0x7087F0, 0xCFD410)  // FishSchoolPool_Destruct
POOL_DESTROY(0x70AF40, 0xCFD480)  // FlagPool_Destruct
POOL_DESTROY(0xAE12F0, 0xD5D4FC)  // BushGroupModelPool_Destroy
POOL_DESTROY(0xB6E3D0, 0xD62C78)  // NativeNodePool_Destroy
POOL_DESTROY(0xB72CE0, 0xD62D50)  // MeshObjectPool_Destroy
POOL_DESTROY(0xB74690, 0xD62DD0)  // NativeModelPool_Destroy
POOL_DESTROY(0xB8EC80, 0xD634D4)  // GroupPool_Destroy
POOL_DESTROY(0xB8FF60, 0xD6355C)  // Mit_PoolAllocator_404_32_Destruct
POOL_DESTROY(0xB90090, 0xD63560)  // Mit_PoolAllocator_400_32_Destruct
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
POOL_GIVE_TO(0x707AF0, 0xE19ACC, 0x7079A0)  // FishSchoolPool_Free_Thunk
POOL_GIVE_TO(0x70AE00, 0xE19B14, 0x70ACB0)  // FlagPool_Free_Thunk
POOL_GIVE_TO(0xAE15D0, 0xF8C228, 0xAE13D0)  // BushGroupModelPool_FreeThunk
POOL_GIVE_TO(0xB6E670, 0x108FF58, 0xB6E490)  // NativeNode_ReturnRawSlot
POOL_GIVE_TO(0xB72F70, 0x108FFF8, 0xB72DA0)  // MeshObjectPool_ReturnStaticSlot
POOL_GIVE_TO(0xB748C0, 0x1090054, 0xB74750)  // NativeModelPool_ReturnCanonicalSlot
POOL_GIVE_TO(0xB748D0, 0x109008C, 0xB6E490)  // ModelBase_ReturnRawSlot
POOL_GIVE_TO(0xB8EEB0, 0x10902F4, 0xB8ED40)  // GroupPool_ReturnStaticRawSlot
POOL_GIVE_TO(0xB91BF0, 0x10903F0, 0xB90020)  // QuadTreeNode_FreeThunk
POOL_GIVE_TO(0xBF3200, 0x109DBF0, 0xBF2FC0)  // PhysicalProviderPool_ReturnGlobalSlot
CALL_FOR(0x57D0C0, 0xE0879C, 0x57CFF0)
CALL_FOR(0x70B210, 0xE19B14, 0x70B070)
CALL_FOR(0xB6ED70, 0x108FF58, 0xB6EB00)  // NativeNode_AllocateRawSlot
CALL_FOR(0xB74EB0, 0x1090054, 0xB74D00)  // NativeModelPool_AllocateCanonicalSlot
CALL_FOR(0xB74EC0, 0x109008C, 0xB6EB00)  // ModelBase_AllocateRawSlot
CALL_FOR(0xB87A90, 0x109022C, 0xB185A0)  // AllocateStaticNativeHierarchySlot
CALL_FOR(0xB90C10, 0x1090358, 0xB90800)  // Mit_PoolAllocator_404_32_AllocateFromPool01090358
CALL_FOR(0xB90C20, 0x1090390, 0xB90AC0)  // Mit_PoolAllocator_400_32_AllocateFromPool01090390
CALL_FOR(0xB93080, 0xE130A8, 0xB93020)  // MeshResource_CreateGeneratedModelThunk
CALL_FOR(0xB93150, 0xE130AC, 0xB930F0)  // SkinMeshResource_CreateModelThunk
CALL_FOR(0xB93250, 0xE130B0, 0xB931F0)
CALL_FOR(0xCD9270, 0xE17540, 0x410A60)  // PropertyLibraryNodePool_AtExit
CALL_FOR(0xCD9280, 0xE17578, 0x410A60)  // EnumSymbolNodePool_AtExit
CALL_FOR(0xCD9290, 0xE175E8, 0x410A60)  // EnumTableNodePool_AtExit
CALL_FOR(0xCDF4C0, 0xF899CC, 0x924A70)  // EntityRegistry_DestroyPendingInitOwner
CALL_SHIFTED(0x470B60, 0x24, 0x470C40)
CALL_SHIFTED(0x470B70, 0x10, 0x470C40)
CALL_SHIFTED(0x480290, 0x24, 0x480970)
CALL_SHIFTED(0x4802A0, 0x10, 0x480970)
CALL_SHIFTED(0x4802B0, 0x1E4, 0x480970)
CALL_SHIFTED(0x4802C0, 0x1E4, 0x7B0B40)  // Compiler_PathSecondarySaveAdjustor
CALL_SHIFTED(0x4E7F50, 0x10, 0x4E7F70)
CALL_SHIFTED(0x4E7F60, 0x24, 0x4E7F70)
CALL_SHIFTED(0x4E8030, 0x24, 0x4E82D0)
CALL_SHIFTED(0x4E8040, 0x10, 0x4E82D0)
CALL_SHIFTED(0x4E8050, 0x1E4, 0x4E82D0)
CALL_SHIFTED(0x4F2530, 0x10, 0x4F2AE0)
CALL_SHIFTED(0x4F2540, 0x24, 0x4F2AE0)
CALL_SHIFTED(0x4F2550, 0x310, 0x4F2AE0)
CALL_SHIFTED(0x7161C0, 0x4, 0x716380)  // GeomMeshResourceParser_SecondaryScalarDelete
CALL_SHIFTED(0x716280, 0x4, 0x716400)  // NoteResourceParser_SecondaryScalarDelete
CALL_SHIFTED(0x7162E0, 0x4, 0x716440)  // ZoneDescResourceParser_SecondaryScalarDelete
CALL_SHIFTED(0x716340, 0x4, 0x716480)  // AuxResourceParser_SecondaryScalarDelete
CALL_SHIFTED(0x716520, 0x4, 0x716560)  // GameResourceFactory_DeleteSecondaryScalar
CALL_SHIFTED(0x735D30, 0x4, 0x7370D0)  // MpakFactory_SecondaryDeletingDestructor
CALL_SHIFTED(0x735D60, 0x4, 0x737110)
CALL_SHIFTED(0x735D90, 0x4, 0x737150)  // AnimationChannelsParser_DeleteSecondary
CALL_SHIFTED(0x735DC0, 0x4, 0x737190)  // BoneParser_DeleteSecondary
CALL_SHIFTED(0x9258D0, 0x24, 0x925F00)
CALL_SHIFTED(0x9258E0, 0x10, 0x925F00)
CALL_SHIFTED(0xB7DAE0, 0x4, 0xB7DD00)  // GroupParamsParser_DeleteSecondary
CALL_SHIFTED(0xB7DB40, 0x4, 0xB7DD40)  // MeshParser_DeleteSecondary
CALL_SHIFTED(0xB7DBA0, 0x4, 0xB7DD80)  // SkinedMeshParser_DeleteSecondary
CALL_SHIFTED(0xB7DC00, 0x4, 0xB7DDC0)  // MatrixIndexedMeshParser_DeleteSecondary
CALL_SHIFTED(0xB7DCC0, 0x4, 0xB7DE40)  // SkinedMeshAnimationParser_DeleteSecondary
CALL_SHIFTED(0xBE5340, 0x4, 0xBE5790)  // FileStoreFactory_SecondaryScalarDelete
START_POOL(0xCC8A10, 0xE175E8, 0xCD9290)  // EnumTableNodePool_StaticInit
START_POOL(0xCC8A50, 0xE17578, 0xCD9280)  // EnumSymbolNodePool_StaticInit
START_POOL(0xCC8A70, 0xE17540, 0xCD9270)  // PropertyLibraryNodePool_StaticInit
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
POOL_GIVE_TO(0xB71350, 0x108FFB0, 0xB711E0)
POOL_GIVE_TO(0xB90470, 0x1090358, 0xB90020)
POOL_GIVE_TO(0xB90480, 0x1090390, 0xB90150)
CALL_FOR(0xB71930, 0x108FFB0, 0xB71770)
CALL_FOR(0xB8F450, 0x10902F4, 0xB8F310)
DELETE_TO_POOL(0xB6F8D0, 0xB6F440, 0x108FF58, 0xB6E490)  // node
DELETE_TO_POOL(0xB71FE0, 0xB71F10, 0x108FFB0, 0xB711E0)  // camera
