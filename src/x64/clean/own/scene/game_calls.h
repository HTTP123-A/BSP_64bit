// game_calls.h - functions of the game that the scene code calls.
#pragma once
#include "../shared/game.h"
#include "../exe/addresses.h"

namespace game::scene {
// files
// counted objects
// animation
// resources
// nodes and meshes
// resource manager: two trees by name, the parsers and the loaded files; registry: one tree, the makers of generated resources
// a mesh (scene/mesh.cpp destructMesh, copyMesh): names from src/game/exe/exe.tsv (exe/addresses.h)
enum MeshCopy : u32 { kCopyMaterials = 6, kCopyIndices = 8, kCopyVertices = 0x10 };                         // flags of copyMesh: else shared
// what the camera sees
// pools
// lists of the world
// nodes
// nodes: place, parents, lights
// camera
}  // namespace game::scene
