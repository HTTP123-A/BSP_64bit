// scene_walk.h (module hot_scene) - the walk over the scene tree, for code that walks in its own way (one walk for several shadow cameras).
#pragma once
#include "../hot_entry.h"
#include "own/shared/strings.h"

namespace game { struct MeshLevel; }                                       // shared/mesh_levels.h: the renderer's side of the Linux lane has only this header

namespace hot {
struct EntryList { Ref<Ref<DrawEntry>> entries; s32 count, capacity; };
struct Batch { u8 unknown00[0x0C]; EntryList list; };
// the things of one kind in the picture that are drawn as copies in one go: each side (solid, faded) has one draw entry and one model for all of its copies
struct InstanceGroup {
    Ref<InstanceKind> kind;
    game::String name;                                                    // "<effect> - <first thing>"
    u32 solid, faded;                                                     // copies in this picture
    Ref<DrawEntry> drawnAs[2];
    Ref<Node> models[2];
    EntryList solidList, fadedList;
    u8 unknown3C[0x10];
};
AT(InstanceGroup, solid, 0x0C); AT(InstanceGroup, drawnAs, 0x14); AT(InstanceGroup, solidList, 0x24);
static_assert(sizeof(InstanceGroup) == 0x4C);
struct GroupList { Ref<Ref<InstanceGroup>> items; s32 count, capacity; };
struct Walk;
struct Renderer {
    u8 unknown00[0x0C];
    Ref<Batch> batches[7];                                                // [1] = the blended one
    Ref<Walk> walk;
    GroupList groups;                                                     // by the number of the kind; null = nothing of that kind was seen yet
    GroupList madeGroups;                                                 // the same without gaps, in the order they were made
};
AT(Renderer, walk, 0x28); AT(Renderer, groups, 0x2C); AT(Renderer, madeGroups, 0x38);
struct Walk { u8 unknown00[8]; Ref<Camera> camera, sizeCamera; Ref<Renderer> renderer; };   // sizeCamera decides how large a thing looks
struct Scene { u8 unknown00[0x0C]; Ref<Node> first; u8 unknown10[8]; float size; };
AT(Scene, size, 0x18);


struct Group : Node { u8 unknown14C[0x29], boundsFromChildren, unknown176[0x0E]; float smallest; };
struct MeshNode : Node { u8 unknown14C[0x34]; Ref<Mesh> mesh; };
struct DetailNode : Node { u8 unknown14C[0x38]; u32 models; };
struct ParticleKind { u8 unknown00[0x70], group, unknown71[9], inReflection; };
struct ParticleNode : Node {
    u8 unknown14C[0x40];
    Ref<ParticleKind> kind;
    u8 unknown190[0x24];
    Ref<Mesh> mesh;
    u8 unknown1B8[0x20];
    float strength;
};
AT(Group, boundsFromChildren, 0x175); AT(Group, smallest, 0x184); AT(MeshNode, mesh, 0x180); AT(DetailNode, models, 0x184);
AT(ParticleKind, inReflection, 0x7A); AT(ParticleNode, kind, 0x18C); AT(ParticleNode, mesh, 0x1B4); AT(ParticleNode, strength, 0x1D8);

// asked first for every walk; true = this view is done. One owner, set before the first frame
using OwnWalk = bool (*)(Cpu& c, const Scene& scene, const Walk& walk);
extern OwnWalk ownWalk;
// asked for every mesh in sight of the camera; true = leave it out (d3d9/less_draws.cpp)
using TooSmall = bool (*)(Cpu& c, Camera& camera, const Sphere& sphere);
extern TooSmall tooSmall;
// asked for a mesh of the main view that is smaller than its smallest detail level reaches (the game draws nothing then); true = draw that level all the
// same (menu/aids/aa_aids.cpp: the planes the player's side knows, so that a dot and a model meet without a jump)
using KeepsLastLevel = bool (*)(const Node& node, float size, const game::MeshLevel& last);
extern KeepsLastLevel keepsLastLevel;

// ---- the parts of a walk
const Sphere& boundsOf(Cpu& c, Node& node);                               // in the world, made when needed
u32 sidesOf(Cpu& c, Camera& camera, const Sphere& sphere);                // kOutside, or the planes it lies wholly inside of
u32 sidesOf(Cpu& c, Camera& camera, Node& node, u32 sides);               // sides = what is known of the parent
float sizeOnScreen(Cpu& c, Camera& camera, const Sphere& sphere);         // 0 fills the screen .. 1 a point
struct Look { Node* node; float size, opacity; u32 sides; };
void drawNode(Cpu& c, const Walk& walk, Node& node, float size, float opacity, u32 sides);   // any kind, with its children
void drawMesh(Cpu& c, const Walk& walk, Mesh& mesh, Look look);           // tests the mesh's own bounds, picks the detail level
void drawSurface(Cpu& c, const Walk& walk, Mesh& mesh, const Look& look, Surface& surface);   // makes one entry and sorts it in
float depthInView(Cpu& c, const Walk& walk, Node& node);                  // for drawSurface, asked again for every entry
}  // namespace hot
