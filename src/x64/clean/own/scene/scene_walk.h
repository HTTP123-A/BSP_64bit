// scene_walk.h (module hot_scene) - the walk over the scene tree, for code that walks in its own way (one walk for several shadow cameras).
#pragma once
#include "../hot_entry.h"

namespace hot {
struct EntryList { Ref<Ref<DrawEntry>> entries; s32 count, capacity; };
struct Batch { u8 unknown00[0x0C]; EntryList list; };
struct InstanceGroup { u8 unknown00[0x0C]; u32 solid, faded; u8 unknown14[0x10]; EntryList solidList, fadedList; };
AT(InstanceGroup, solidList, 0x24);
struct Walk;
struct Renderer {
    u8 unknown00[0x0C];
    Ref<Batch> batches[7];                                                // [1] = the blended one
    Ref<Walk> walk;
    Ref<Ref<InstanceGroup>> groups;
    s32 groupCount;
};
AT(Renderer, walk, 0x28); AT(Renderer, groupCount, 0x30);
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

// ---- the parts of a walk
const Sphere& boundsOf(Cpu& c, Node& node);                               // in the world, made when needed
u32 sidesOf(Cpu& c, Camera& camera, const Sphere& sphere);                // kOutside, or the planes it lies wholly inside of
u32 sidesOf(Cpu& c, Camera& camera, Node& node, u32 sides);               // sides = what is known of the parent
float sizeOnScreen(Cpu& c, Camera& camera, const Sphere& sphere);         // 0 fills the screen .. 1 a point
struct Look { Node* node; float size, opacity; u32 sides; };
void drawNode(Cpu& c, const Walk& walk, Node& node, float size, float opacity, u32 sides);   // any kind, with its children
void drawMesh(Cpu& c, const Walk& walk, Mesh& mesh, Look look);           // tests the mesh's own bounds, picks the detail level
void drawSurface(Cpu& c, const Walk& walk, Mesh& mesh, const Look& look, Surface& surface, float depth);   // makes one entry and sorts it in
float depthInView(Cpu& c, const Walk& walk, Node& node);                  // for drawSurface, the same for all surfaces of a node
}  // namespace hot
