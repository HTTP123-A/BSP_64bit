#include "../exe/addresses.h"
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
ENTER_LISTS(0x700980, ::game::exe::fn::entity::enterWorld, 0x30, 0x48, 0x54, 0x294)  // DummyTargetVehicle_RegisterInWorldLists
ENTER_LISTS(0x700B10, ::game::exe::fn::entity::enterWorld, 0x30, 0x210, 0x234, 0x240)  // DummyTarget_RegisterInWorldLists
ENTER_LISTS(0x74DE10, ::game::exe::fn::entity::enterWorld, 0x30, 0x48, 0x54, 0x144)  // LandVehicle_RegisterInWorldLists
ENTER_LISTS(0x4F1910, ::game::exe::fn::entity::enterWorld, 0x30, 0x3B4)  // SpawnPoint_RegisterInWorldLists
ENTER_LISTS(0x4F25D0, ::game::exe::fn::entity::enterWorld, 0x30, 0x150)  // LandConvoy_RegisterInWorldLists
ENTER_LISTS(0x6D35F0, ::game::exe::fn::entity::enterWorld, 0x30, 0x48)  // Unit_RegisterInWorldLists
ENTER_LISTS(0x7811D0, ::game::exe::fn::entity::enterWorld, 0x30, 0x498)  // EntityD040B8_RegisterInWorldLists
ENTER_LISTS(0x6D3670, ::game::exe::fn::entity::enterWorld, 0x30, 0x48, 0x54)  // Unit_RegisterInWorldLists
ENTER_LISTS(0x6FEA80, ::game::exe::fn::entity::enterWorld, 0x30, 0x210, 0x234)  // Dummy2D_RegisterInWorldLists
ENTER_LISTS(0x7ABAB0, ::game::exe::fn::entity::enterWorld, 0x30, 0x210, 0x264)  // MParatrooper_RegisterInWorldLists
ENTER_LISTS(0x487210, ::game::exe::fn::entity::enterWorld, 0x36C)  // SceneNode_AttachToKind41Lists
ENTER_LISTS(0x4E78D0, ::game::exe::fn::entity::enterWorld, 0x324)  // NavPoint_RegisterInWorldLists
ENTER_LISTS(0x4F1400, ::game::exe::fn::entity::enterWorld, 0x348)  // Landscape_RegisterInWorldLists
LEAVE_LISTS(0x4F2600, ::game::exe::fn::entity::leaveWorld, 0x30, 0x150)  // LandConvoy_UnregisterFromWorldLists
LEAVE_LISTS(0x7009C0, ::game::exe::fn::worldList::leaveListsOfBuilding, 0x54, 0x294)  // DummyTargetVehicle_DetachFromWorldLists
LEAVE_LISTS(0x74DE50, ::game::exe::fn::worldList::leaveListsOfBuilding, 0x54, 0x144)  // LandVehicle_DetachFromWorldLists
LEAVE_LISTS(0x781200, ::game::exe::fn::entity::leaveWorld, 0x30, 0x498)  // EntityD040B8_DetachFromWorldLists
LEAVE_LISTS(0x487230, ::game::exe::fn::entity::leaveWorld, 0x36C)  // Path_UnregisterFromWorldLists
LEAVE_LISTS(0x4E78F0, ::game::exe::fn::entity::leaveWorld, 0x324)  // NavPoint_UnregisterFromWorldLists
LEAVE_LISTS(0x4F1420, ::game::exe::fn::entity::leaveWorld, 0x348)  // Landscape_UnregisterFromWorldLists
LEAVE_LISTS(0x6F5AA0, ::game::exe::fn::landFort::detachFromWorldLists, 0x168)  // CommandBuilding_DetachFromWorldLists
LEAVE_LISTS(0x6FEAC0, ::game::exe::fn::ordnance::leaves, 0x234)  // Dummy2D_DetachFromWorldLists
LEAVE_LISTS(0x7ABAF0, ::game::exe::fn::ordnance::leaves, 0x264)  // MParatrooper_UnregisterFromWorldLists
TYPE_NAME(0x7186E0, ::game::exe::var::noteResourceParser::text)  // NoteResourceParser_GetName
TYPE_NAME(0x7187E0, ::game::exe::var::zoneDescResourceParser::text)  // ZoneDescResourceParser_GetName
TYPE_NAME(0x7258F0, ::game::exe::var::geomMeshResourceParser::text)  // GeomMeshResourceParser_GetName
TYPE_NAME(0xB7EB60, ::game::exe::var::scene::textMesh)  // MeshParser_GetTypeName
TYPE_NAME(0xB8B050, ::game::exe::var::animationChannelsParser::text)  // AnimationChannelsParser_GetTypeName
TYPE_NAME(0xB8B080, ::game::exe::var::boneParser::text)  // BoneParser_GetTypeName
TYPE_NAME(0xB8F8E0, ::game::exe::var::groupParamsParser::text)  // GroupParamsParser_GetTypeName
TYPE_NAME(0xB94170, ::game::exe::var::skinedMeshParser::text)  // SkinedMeshParser_GetTypeName
TYPE_NAME(0xB941A0, ::game::exe::var::matrixIndexedMeshParser::text)  // MatrixIndexedMeshParser_GetTypeName
TYPE_NAME(0xB92A20, ::game::exe::var::skinedMeshAnimationParser::text)  // SkinedMeshAnimationParser_GetTypeName
TYPE_NAME(0xB94170, ::game::exe::var::skinedMeshParser::text)  // SkinedMeshParser_GetTypeName
TYPE_NAME(0xB941A0, ::game::exe::var::matrixIndexedMeshParser::text)  // MatrixIndexedMeshParser_GetTypeName
CONSTANT(0x4F16E0, ::game::exe::var::scene::textSpawnPoint)  // SceneSpawnPoint_GetClassName
CONSTANT(0x4F24E0, 0xE)
CONSTANT(0x4F2500, ::game::exe::var::scene::textLandConvoy)  // SceneLandConvoy_GetClassName
CONSTANT(0x6F8EF0, ::game::exe::var::scene::textMoveonpath)  // CommandClass_MoveOnPath_Name
CONSTANT(0x7B1B00, ::game::exe::var::constant::value)
CONSTANT(0x80D770, ::game::exe::var::entityPath::value)  // EntityPath_GetClassName
CONSTANT(0x951E70, ::game::exe::var::mCommandBuilding::value)  // MCommandBuilding_GetTypeName
CONSTANT(0xB8A270, ::game::exe::var::resourceInterface::value)  // ResourceInterface_GetTypeDescriptor
CONSTANT(0xB930A0, ::game::exe::var::constant::value2)
CONSTANT(0xB931A0, ::game::exe::var::constant::value3)
CONSTANT(0xB932A0, ::game::exe::var::constant::value4)
END_SINGLETON(0x47A080, ::game::exe::var::vehicleVisualClassRegistry::at)  // VehicleVisualClassRegistry_ClearSingletonPointer
END_SINGLETON(0x4B7ED0, ::game::exe::var::missionEntityLock::at)  // MissionEntityLock_BaseUnwind
END_SINGLETON(0x693C50, ::game::exe::var::observerLockOwner::at)  // ObserverLockOwner_DestroyBase
END_SINGLETON(0x693C70, ::game::exe::var::observerDispatchOwnerBase::at)  // ObserverDispatchOwnerBase_Clear
END_SINGLETON(0x923640, ::game::exe::var::entityRegistry::at)  // EntityRegistry_PendingInitLockBaseUnwind
END_SINGLETON(0x923660, ::game::exe::var::pendingEntityLock::at)  // PendingEntityLock_BaseUnwind
END_SINGLETON(0x927A60, ::game::exe::var::entityRegistry::at2)  // EntityRegistry_SceneLockBaseUnwind
END_SINGLETON(0xBF14F0, ::game::exe::var::errorReporter::at)  // ErrorReporter_ResetBase
END_AS_BASE(0x7AC950, ::game::exe::vtable::OwnedPointsPathSource, ::game::exe::fn::counted::end)  // PathSource_Destruct
END_AS_BASE(0x7B1BD0, ::game::exe::var::scene::textX, ::game::exe::fn::point3PtrArray::destruct)  // PathComponent_Destruct
END_AS_BASE(0x8F4160, ::game::exe::vtable::ScenePropertyBag, ::game::exe::fn::scenePropertyRecordMap::clearOwnedValues)  // ScenePropertyRecordMap_Destruct
END_AS_BASE(0x8F4D50, ::game::exe::vtable::CEnum, ::game::exe::fn::enumSymbolMap::clear)  // EnumSymbolMap_Destruct
END_AS_BASE(0x8F4D60, ::game::exe::vtable::PropertyTreeLibrary, ::game::exe::fn::propertyLibraryMap::clearOwnedBags)  // PropertyLibraryMap_Destruct
END_AS_BASE(0x93CC80, ::game::exe::vtable::Simple3dScene, ::game::exe::fn::simple3dScene::release)  // Simple3dScene_Destruct
END_AS_BASE(0x94CAD0, ::game::exe::vtable::TOrderedMapPBDVZStringIostdnet, ::game::exe::fn::ordered::mapDestruct)  // IostdnetOrderedMap_Destruct
END_ARRAY(0x504E10, ::game::exe::fn::loadingWorkItems::resize)  // DestroyNativeLoadingWorkVector
END_ARRAY(0x6F55F0, ::game::exe::fn::garrisonVector::resize)  // GarrisonVector_Destruct
END_ARRAY(0x8E5F60, ::game::exe::fn::tmpl::array12Resize)
END_ARRAY(0xB5BF50, ::game::exe::fn::nativeSystemConstants::resizeRecordsProvisional)  // NativeSystemConstants_DestroyArray_Provisional
END_ARRAY(0xB78F60, ::game::exe::fn::postprocessNodeTracks::resize)  // PostprocessNodeTracks_Destroy
END_ARRAY(0xB7E600, ::game::exe::fn::resourceDumpEntries::resize)  // ResourceDumpEntries_DestroyForUnwind
END_ARRAY(0xB811A0, ::game::exe::fn::stringTableRows::resize)  // StringTableRows_DestroyForUnwind
END_ARRAY(0xB87B20, ::game::exe::fn::resourceItemArray::resizeRawPointers)  // ResourceItemArray_DestroyRawPointers
END_ARRAY(0xB98AF0, ::game::exe::fn::vector0C::resize)  // Vector0C_Destroy
END_ARRAY(0xBE0350, ::game::exe::fn::nativeVfsPairVector::resize)  // NativeVfsPairVector_Destroy
END_ARRAY(0xBF0980, ::game::exe::fn::resourceReaderBuffer::resize)  // ResourceReaderBuffer_Destroy
END_ARRAY(0xBF4B80, ::game::exe::fn::physicalPendingQueue::resize)  // PhysicalPendingQueue_Destroy
END_TREE(0x445900, ::game::exe::fn::stl::stringScalarTreeEraseRangeN1C)  // WeatherFloatMap_Destroy
END_TREE(0x4D74A0, ::game::exe::fn::rawStringTree::eraseRange)  // RawStringTree_Destroy
END_TREE(0x590020, ::game::exe::fn::stl::nativeStringIntTreeEraseRange)
END_TREE(0x87B7F0, ::game::exe::fn::scene::listErase87ae70)
END_TREE(0xB79A10, ::game::exe::fn::animationMap::f)  // AnimationMap_DestroyForUnwind
END_TREE(0xB80C00, ::game::exe::fn::scene::loadedEraseAll)  // ResourceNameTree_Destroy
END_TREE(0xB80E90, ::game::exe::fn::scene::parserEraseAll)  // ResourceParserTree_Destroy
END_TREE(0xBE16C0, ::game::exe::fn::vfsMountTree::eraseRange)  // VfsMountTree_Destroy
END_TREE(0xBE1700, ::game::exe::fn::nativePhysicalIndex::eraseRange)  // NativePhysicalIndex_Destroy_00BE1700
END_TREE(0xBE7A70, ::game::exe::fn::fileStorePendingTree::eraseRange)  // FileStorePendingTree_DestroyUnwindEntry
END_TREE(0xBE7BB0, ::game::exe::fn::fileStoreResidentTree::eraseRange)  // FileStoreResidentTree_DestroyForUnwind
END_TREE(0xBF2B50, ::game::exe::fn::errorContextMap::eraseRange)  // ErrorContextMap_DestroyForUnwind
