// game_calls.h - functions of the game that the scene code calls.
#pragma once
#include "../shared/game.h"
#include "../exe/addresses.h"

namespace game::scene {
// files
inline constexpr u32 kFileHasMore = 0x715BF0, kFileOpenPart = 0xBEA680, kFileClosePart = 0xBE9ED0, kFileSkip = 0xBE9C40;
inline constexpr u32 kFileReadNumber = 0xBE9A00, kFileReadFloat = 0xBE99D0, kFileReadText = 0xBEA010;
inline constexpr u32 kFileReadMatrix = 0xB936E0, kFileReadSphere = 0xB932E0, kFileReadBox = 0xB93310;      // ecx = file, edx = where to
// counted objects
inline constexpr u32 kBeginItem = 0xB868B0, kEndItem = 0xB86890, kEndCounted = 0xBD30F0, kEndSingleton = 0xBD0C30;
inline constexpr u32 kTypeCounter = 0x6FAC20, kRootType = 0xBEA780, kRootTypeId = 0x109DB84;
// animation
inline constexpr u32 kMatrixFromPose = 0xB64CE0;                          // ecx = matrix, edx = place; angles, scale
inline constexpr u32 kPackedFrame = 0xB92500, kPackedInclude = 0xB92610, kTrackName = 0xB75D20, kRegisterName = 0xB79740;
// resources
inline constexpr u32 kResourceManager = 0x4C1400, kForgetName = 0xB801C0, kRegisterParser = 0xB80A50;
inline constexpr u32 kTakeHierarchyItem = 0xB87A90, kNewTypeTree = 0xB87930, kBindingsForType = 0xB89C50;
inline constexpr u32 kTypePackedTrack = 0xB922C0, kTypeTrack = 0xB8A040, kTypeSkin = 0xB8A120, kTypeMesh = 0xB931B0;
// nodes and meshes
inline constexpr u32 kNodeMemory = 0xB6ED70, kNodeConstruct = 0xB6F5A0, kModelMemory = 0xB74EC0, kModelConstruct = 0xB743C0;
inline constexpr u32 kNodeName = 0xB6D800, kModelGeometry = 0xB74640, kModelType = 0xB74310;
inline constexpr u32 kBoneNames = 0xB72730, kSetBoneCount = 0xB90E30, kSetBone = 0xB90600, kBone = 0xB90620;
inline constexpr u32 kStreamCount = 0xB72B20, kStream = 0xB73260, kStreamHasPart = 0xB47C90, kStreamPartOffset = 0xB47C40, kStreamPosition = 0x4768D0;
// resource manager: two trees by name, the parsers and the loaded files; registry: one tree, the makers of generated resources
inline constexpr u32 kParserTreeHead = 0xB7E000, kParserFind = 0xB7E740, kParserInsert = 0xB80290, kParserEraseAll = 0xB80500;
inline constexpr u32 kLoadedTreeHead = 0xB7E050, kLoadedFind = 0xB7E7B0, kLoadedErase = 0xB7FA60, kLoadedEraseAll = 0xB805D0, kLoadedFree = 0xB7FF20;
inline constexpr u32 kLoad = 0xB80720;
inline constexpr u32 kFactoryTreeHead = 0xB19C30, kFactoryFind = 0xB19D60, kFactoryPlace = 0xB1B2B0, kFactoryEraseAll = 0xB1A2F0;
inline constexpr u32 kMeshParser = 0xB7E1D0, kSkinnedMeshParser = 0xB7E2A0, kSkinnedAnimationParser = 0xB7E530, kMatrixMeshParser = 0xB7E370, kCameraParser = 0xB7E460, kGroupParser = 0xB7E100;
inline constexpr u32 kFileReadCount = 0xBE99F0;
// a mesh (scene/mesh.cpp destructMesh, copyMesh): names from src/game/exe/exe.tsv (exe/addresses.h)
inline constexpr u32 kMeshTable = exe::vtable::Mesh, kCountedTable = exe::vtable::CountedObject, kFreeMemory = exe::fn::crt::free;
inline constexpr u32 kStringArrayResize = exe::fn::stringArray::resize, kStringArrayReserve = exe::fn::stringArray::reserve, kStringArrayAppend = exe::fn::stringArray::append;
inline constexpr u32 kSectionArrayResize = exe::fn::sectionArray::resize, kSectionArrayReserve = exe::fn::sectionArray::reserve, kForgetMeshSections = exe::fn::mesh::forgetSections;
inline constexpr u32 kTakeSection = exe::fn::section::take, kTakeMaterial = exe::fn::material::take, kCopyMaterial = exe::fn::material::copyConstruct, kSetSectionMaterial = exe::fn::section::setMaterial;
enum MeshCopy : u32 { kCopyMaterials = 6, kCopyIndices = 8, kCopyVertices = 0x10 };                         // flags of copyMesh: else shared
// what the camera sees
inline constexpr u32 kGame = 0xE188A8, kGameSees = 0x4B48E0, kCameraAngle = 0xB6FC30, kRefreshPlace = 0x414DB0, kSoldierSettings = 0x485520;
inline constexpr u32 kEndEntity = 0x926D90, kNodeVisible = 0xB6DA70, kWaterHeight = 0x78CF20;
inline constexpr u32 kTrafficMember = 0x498790, kTrafficBoxes = 0x481510, kTrafficCell = 0x4879B0;
// pools
inline constexpr u32 kNewestPool = 0xE188B4, kStartLock = 0xCE220C, kEndLock = 0xCE2214, kStartNamePool = 0x411050, kAtEnd = 0xBF6FF5;
// lists of the world
inline constexpr u32 kEnterList = 0x484540, kLeaveList = 0x4837D0;
// nodes
inline constexpr u32 kLeaveGroup = 0xB8F4C0, kEnterGroup = 0xB8F460, kSetRoot = 0xB6D890, kForgetWorldPlace = 0xB6DA30, kFindWorldPlace = 0xB6DB70;
inline constexpr u32 kMovementNumber = 0xB78670, kNodePool = 0x108FF58, kTakeNode = 0xB6EB00, kSetParent = 0xB6E680, kNodeOfLight = 0xB7BE40, kEndNode = 0xB6DFA0;
inline constexpr u32 kBuildQuadTree = 0xB91D70, kTypeQuadTree = 0xB916F0, kEndWeakOwner = 0x925540, kApplyAnimation = 0xB6E150;
inline constexpr u32 kVertexPartType = 0xB47C20, kSetBoneRoom = 0xB90630, kSetBindingRoom = 0xB91460, kAppendWeightMap = 0xB72C20, kAttachGenerator = 0xB451D0;
// nodes: place, parents, lights
inline constexpr u32 kSizeOfMembers = 0xB8EBE0, kTypeGroup = 0xB8E600, kTypeSkinModel = 0xB8F920, kTypeBoneModel = 0xB8F9C0, kUnlinkChild = 0xB6D940, kAddChild = 0xB6E010, kLeaveGroups = 0xB6D850;
inline constexpr u32 kLightForgetsNode = 0xB7C1A0, kSetLightCount = 0xB6EC70, kLightEnters = 0xB83D50, kLightLeaves = 0xB83EC0, kAppendLight = 0xB6EED0, kBeginWeakOwner = 0x925490;
// camera
inline constexpr u32 kDrawChildren = 0xB6D990, kRenderer = 0xF8D394, kProjectionOfCamera = 0xB6FCF0, kViewOfCamera = 0xB70490, kBoxInPlanes = 0xB65710, kCameraMoved = 0xB70660;
inline constexpr u32 kSetNodePosition = 0xB6DAB0, kSetNodeWorldPosition = 0xB6DAE0, kSetNodePlace = 0xB6DB10, kSetNodeWorldPlace = 0xB6E870, kDestroyNode = 0xB6F440;
inline constexpr u32 kNewChecked = 0xBF681B, kViewportConstruct = 0xB1F850, kViewportSetOrigin = 0xB1F920, kViewportSetSize = 0xB1F940, kViewportSetNearest = 0xB1F750, kViewportSetFarthest = 0xB1F760;
}  // namespace game::scene
