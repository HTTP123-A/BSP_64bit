// kind_rows.inc - classes of game objects: what kind they are, what they are called, in which lists of the world they stand (bodies: kinds.cpp)
OBJECT_KIND(0x470BE0, 0x37)  // ClassId37_IsKindOf
OBJECT_KIND(0x472870, 0x39, 0x37)  // ClassId39_IsKindOf
OBJECT_KIND(0x4740E0, 0x3C, 0x37)  // ClassId3C_IsKindOf
OBJECT_KIND(0x479F60, 0x38, 0x37)  // ClassId38_IsKindOf
OBJECT_KIND(0x47F190, 0x1)  // ClassId01_IsKindOf
OBJECT_KIND(0x480930, 0x47, 0x1)  // Path_IsKindOf
OBJECT_KIND(0x4A7BC0, 0x3F, 0x37)  // ClassId3F_IsKindOf
OBJECT_KIND(0x4AC8E0, 0x40, 0x37)  // ClassId40_IsKindOf
OBJECT_KIND(0x4E6970, 0x41, 0x1)  // NavPoint_IsKindOf
OBJECT_KIND(0x4F1360, 0x44, 0x1)  // Landscape_IsKindOf
OBJECT_KIND(0x4F1750, 0x2, 0x1)  // ClassId02_IsKindOf
OBJECT_KIND(0x4F1800, 0x4D, 0x2, 0x1)  // SpawnPoint_IsKindOf
OBJECT_KIND(0x4F2560, 0x1A, 0x2, 0x1)  // LandConvoy_IsKindOf
OBJECT_KIND(0x5177D0, 0x53, 0x4C)  // ClassId53_IsKindOf
OBJECT_KIND(0x519380, 0x56, 0x4C)  // ClassId56_IsKindOf
OBJECT_KIND(0x6051E0, 0x51, 0x4C)  // ClassId51_IsKindOf
OBJECT_KIND(0x64B720, 0x50, 0x56, 0x4C)  // ClassId50_IsKindOf
OBJECT_KIND(0x6508B0, 0x4F, 0x56, 0x4C)  // ClassId4F_IsKindOf
OBJECT_KIND(0x6D1610, 0x4, 0x2, 0x1)  // ClassId04_IsKindOf
OBJECT_KIND(0x6D1650, 0x5, 0x4, 0x2, 0x1)  // ClassId05_IsKindOf
OBJECT_KIND(0x6DFE50, 0x6, 0x5, 0x4, 0x2, 0x1)  // ClassId06_IsKindOf
OBJECT_KIND(0x6DFE90, 0xD, 0x6, 0x5, 0x4, 0x2, 0x1)  // MBattleship_IsKindOf
OBJECT_KIND(0x6E3D50, 0x20, 0x1E, 0x4, 0x2, 0x1)  // ClassId20_IsKindOf
OBJECT_KIND(0x6E7C00, 0x29)  // MBullet_IsKindOf
CLASS_KIND(0x6EA6F0, 0x2E, 0x2A, 0x29)  // DummyTargetBulletClass_IsKindOf
CLASS_KIND(0x6EA760, 0x31, 0x2A, 0x29)  // ParatrooperClass_IsKindOf
OBJECT_KIND(0x6F58E0, 0x1C, 0x1B, 0x5, 0x4, 0x2, 0x1)  // MCommandBuilding_IsKindOf
OBJECT_KIND(0x6FDE40, 0x22, 0x20, 0x1E, 0x4, 0x2, 0x1)  // ClassId22_IsKindOf
OBJECT_KIND(0x6FE9F0, 0x2D, 0x2A, 0x2, 0x1)  // ClassId2D_IsKindOf
OBJECT_KIND(0x7004B0, 0x35, 0x5, 0x4, 0x2, 0x1)  // ClassId35_IsKindOf
OBJECT_KIND(0x700AC0, 0x2E, 0x2D, 0x2A, 0x2, 0x1)  // MDummyTarget_IsKindOf
OBJECT_KIND(0x74DD90, 0x19, 0x5, 0x4, 0x2, 0x1)  // MLandVehicle_IsKindOf
OBJECT_KIND(0x758510, 0x9, 0x6, 0x5, 0x4, 0x2, 0x1)  // MMothership_IsKindOf
OBJECT_KIND(0x7810F0, 0x60, 0x2, 0x1)  // ClassId60_IsKindOf
OBJECT_KIND(0x78FAC0, 0x52, 0x4C)  // ClassId52_IsKindOf
OBJECT_KIND(0x79A380, 0x54, 0x4C)  // ClassId54_IsKindOf
OBJECT_KIND(0x79D840, 0x55, 0x4C)  // ClassId55_IsKindOf
OBJECT_KIND(0x7ABA50, 0x31, 0x2A, 0x2, 0x1)  // MParatrooper_IsKindOf
OBJECT_KIND(0x7B3320, 0x49, 0x2, 0x1)  // ClassId49_IsKindOf
CLASS_KIND(0x953680, 0x1C, 0x1B, 0x5, 0x4)  // CommandBuildingClass_IsKindOf
CLASS_KIND(0x9600A0, 0x35, 0x5, 0x4)  // DummyTargetClass_IsKindOf
CLASS_KIND(0x963D80, 0xD, 0x6, 0x5, 0x4)  // BattleshipClass_IsKindOf
CLASS_KIND(0x963F10, 0x9, 0x6, 0x5, 0x4)  // MothershipClass_IsKindOf
OBJECT_KIND(0xA31C60, 0x4B)  // ClassId4B_IsKindOf
CAST_KIND(0x465020, 0x20)  // Unit_CastToKind20
CAST_KIND(0x523560, 0x18)  // Entity_CastIfKind18
CAST_KIND(0x6D3440, 0x1B)  // Entity_AsKind1B
CAST_KIND(0x72B9B0, 0x6)  // Entity_AsKind06
CAST_KIND(0x8FE120, 0x5)  // Entity_AsClass05OrNull
ENTER_LISTS(0x700980, 0x928560, 0x30, 0x48, 0x54, 0x294)  // DummyTargetVehicle_RegisterInWorldLists
ENTER_LISTS(0x700B10, 0x928560, 0x30, 0x210, 0x234, 0x240)  // DummyTarget_RegisterInWorldLists
ENTER_LISTS(0x74DE10, 0x928560, 0x30, 0x48, 0x54, 0x144)  // LandVehicle_RegisterInWorldLists
ENTER_LISTS(0x4F1910, 0x928560, 0x30, 0x3B4)  // SpawnPoint_RegisterInWorldLists
ENTER_LISTS(0x4F25D0, 0x928560, 0x30, 0x150)  // LandConvoy_RegisterInWorldLists
ENTER_LISTS(0x6D35F0, 0x928560, 0x30, 0x48)  // Unit_RegisterInWorldLists
ENTER_LISTS(0x7811D0, 0x928560, 0x30, 0x498)  // EntityD040B8_RegisterInWorldLists
ENTER_LISTS(0x6D3670, 0x928560, 0x30, 0x48, 0x54)  // Unit_RegisterInWorldLists
ENTER_LISTS(0x6FEA80, 0x928560, 0x30, 0x210, 0x234)  // Dummy2D_RegisterInWorldLists
ENTER_LISTS(0x7ABAB0, 0x928560, 0x30, 0x210, 0x264)  // MParatrooper_RegisterInWorldLists
ENTER_LISTS(0x487210, 0x928560, 0x36C)  // SceneNode_AttachToKind41Lists
ENTER_LISTS(0x4E78D0, 0x928560, 0x324)  // NavPoint_RegisterInWorldLists
ENTER_LISTS(0x4F1400, 0x928560, 0x348)  // Landscape_RegisterInWorldLists
LEAVE_LISTS(0x4F2600, 0x928570, 0x30, 0x150)  // LandConvoy_UnregisterFromWorldLists
LEAVE_LISTS(0x7009C0, 0x6D3620, 0x54, 0x294)  // DummyTargetVehicle_DetachFromWorldLists
LEAVE_LISTS(0x74DE50, 0x6D3620, 0x54, 0x144)  // LandVehicle_DetachFromWorldLists
LEAVE_LISTS(0x781200, 0x928570, 0x30, 0x498)  // EntityD040B8_DetachFromWorldLists
LEAVE_LISTS(0x487230, 0x928570, 0x36C)  // Path_UnregisterFromWorldLists
LEAVE_LISTS(0x4E78F0, 0x928570, 0x324)  // NavPoint_UnregisterFromWorldLists
LEAVE_LISTS(0x4F1420, 0x928570, 0x348)  // Landscape_UnregisterFromWorldLists
LEAVE_LISTS(0x6F5AA0, 0x6F59F0, 0x168)  // CommandBuilding_DetachFromWorldLists
LEAVE_LISTS(0x6FEAC0, 0x6E29C0, 0x234)  // Dummy2D_DetachFromWorldLists
LEAVE_LISTS(0x7ABAF0, 0x6E29C0, 0x264)  // MParatrooper_UnregisterFromWorldLists
TYPE_NAME(0x7186E0, 0xCFD8B4)  // NoteResourceParser_GetName
TYPE_NAME(0x7187E0, 0xCFD8C0)  // ZoneDescResourceParser_GetName
TYPE_NAME(0x7258F0, 0xCFDBCC)  // GeomMeshResourceParser_GetName
TYPE_NAME(0xB7EB60, 0xCE5FD0)  // MeshParser_GetTypeName
TYPE_NAME(0xB8B050, 0xD633AC)  // AnimationChannelsParser_GetTypeName
TYPE_NAME(0xB8B080, 0xD633C0)  // BoneParser_GetTypeName
TYPE_NAME(0xB8F8E0, 0xD63550)  // GroupParamsParser_GetTypeName
TYPE_NAME(0xB94170, 0xD637F8)  // SkinedMeshParser_GetTypeName
TYPE_NAME(0xB941A0, 0xD63804)  // MatrixIndexedMeshParser_GetTypeName
TYPE_NAME(0xB92A20, 0xD636EC)  // SkinedMeshAnimationParser_GetTypeName
TYPE_NAME(0xB94170, 0xD637F8)  // SkinedMeshParser_GetTypeName
TYPE_NAME(0xB941A0, 0xD63804)  // MatrixIndexedMeshParser_GetTypeName
CONSTANT(0x4F16E0, 0xCE56B8)  // SceneSpawnPoint_GetClassName
CONSTANT(0x4F24E0, 0xE)
CONSTANT(0x4F2500, 0xCEA700)  // SceneLandConvoy_GetClassName
CONSTANT(0x6F8EF0, 0xCFB654)  // CommandClass_MoveOnPath_Name
CONSTANT(0x7B1B00, 0xD053CC)
CONSTANT(0x80D770, 0xD09404)  // EntityPath_GetClassName
CONSTANT(0x951E70, 0xD1A564)  // MCommandBuilding_GetTypeName
CONSTANT(0xB8A270, 0xE13084)  // ResourceInterface_GetTypeDescriptor
CONSTANT(0xB930A0, 0xE130A8)
CONSTANT(0xB931A0, 0xE130AC)
CONSTANT(0xB932A0, 0xE130B0)
END_SINGLETON(0x47A080, 0xE186DC)  // VehicleVisualClassRegistry_ClearSingletonPointer
END_SINGLETON(0x4B7ED0, 0xF878FC)  // MissionEntityLock_BaseUnwind
END_SINGLETON(0x693C50, 0xE198E0)  // ObserverLockOwner_DestroyBase
END_SINGLETON(0x693C70, 0xE198DC)  // ObserverDispatchOwnerBase_Clear
END_SINGLETON(0x923640, 0xF899E4)  // EntityRegistry_PendingInitLockBaseUnwind
END_SINGLETON(0x923660, 0xF899E8)  // PendingEntityLock_BaseUnwind
END_SINGLETON(0x927A60, 0xF899FC)  // EntityRegistry_SceneLockBaseUnwind
END_SINGLETON(0xBF14F0, 0x109DBDC)  // ErrorReporter_ResetBase
END_AS_BASE(0x7AC950, 0xD052DC, 0xBD30F0)  // PathSource_Destruct
END_AS_BASE(0x7B1BD0, 0xD053D8, 0x7B1A80)  // PathComponent_Destruct
END_AS_BASE(0x8F4160, 0xD162C4, 0x8F3F30)  // ScenePropertyRecordMap_Destruct
END_AS_BASE(0x8F4D50, 0xD162C0, 0x8F4B60)  // EnumSymbolMap_Destruct
END_AS_BASE(0x8F4D60, 0xD162C8, 0x8F4C50)  // PropertyLibraryMap_Destruct
END_AS_BASE(0x93CC80, 0xD19724, 0x93CC20)  // Simple3dScene_Destruct
END_AS_BASE(0x94CAD0, 0xD25170, 0x94CA40)  // IostdnetOrderedMap_Destruct
END_ARRAY(0x504E10, 0x5019D0)  // DestroyNativeLoadingWorkVector
END_ARRAY(0x6F55F0, 0x6F4BA0)  // GarrisonVector_Destruct
END_ARRAY(0x8E5F60, 0x8E5170)
END_ARRAY(0xB5BF50, 0xB5BE10)  // NativeSystemConstants_DestroyArray_Provisional
END_ARRAY(0xB78F60, 0xB78D70)  // PostprocessNodeTracks_Destroy
END_ARRAY(0xB7E600, 0xB7D820)  // ResourceDumpEntries_DestroyForUnwind
END_ARRAY(0xB811A0, 0xB80E10)  // StringTableRows_DestroyForUnwind
END_ARRAY(0xB87B20, 0xB873C0)  // ResourceItemArray_DestroyRawPointers
END_ARRAY(0xB98AF0, 0xB989F0)  // Vector0C_Destroy
END_ARRAY(0xBE0350, 0xBDEC70)  // NativeVfsPairVector_Destroy
END_ARRAY(0xBF0980, 0xBF0700)  // ResourceReaderBuffer_Destroy
END_ARRAY(0xBF4B80, 0xBF3ED0)  // PhysicalPendingQueue_Destroy
END_TREE(0x445900, 0x444B10)  // WeatherFloatMap_Destroy
END_TREE(0x4D74A0, 0x4D1A50)  // RawStringTree_Destroy
END_TREE(0x590020, 0x58D860)
END_TREE(0x87B7F0, 0x87AE70)
END_TREE(0xB79A10, 0xB798C0)  // AnimationMap_DestroyForUnwind
END_TREE(0xB80C00, 0xB805D0)  // ResourceNameTree_Destroy
END_TREE(0xB80E90, 0xB80500)  // ResourceParserTree_Destroy
END_TREE(0xBE16C0, 0xBE0D00)  // VfsMountTree_Destroy
END_TREE(0xBE1700, 0xBE0C30)  // NativePhysicalIndex_Destroy_00BE1700
END_TREE(0xBE7A70, 0xBE7580)  // FileStorePendingTree_DestroyUnwindEntry
END_TREE(0xBE7BB0, 0xBE7690)  // FileStoreResidentTree_DestroyForUnwind
END_TREE(0xBF2B50, 0xBF2A00)  // ErrorContextMap_DestroyForUnwind
