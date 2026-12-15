// nodes.h - the nodes a scene is made of.
//
//   SceneNode     a place in the tree, relative to its parent
//   GroupNode     a node that knows the size of everything below it; far groups are drawn as one picture
//   ModelNode     a node that shows a mesh
//   BoneModel     a mesh whose parts each follow one node
//   SkinModel     a mesh whose vertices follow several nodes at once
//   QuadTreeNode  keeps its children sorted by place, for large static scenes
#pragma once
#include "resources.h"

namespace game {
struct SceneNode {
    u32 table;
    s32 users;
    Sphere sphere;
    Box box;
    Ref<SceneNode> parent, firstChild;
    s32 childCount;
    Ref<SceneNode> next, previous;
    u8 isReleased;
    u8 b[3];
    u32 shownTo;                                                          // one bit for each kind of camera
    float scaleOfSize, sizeLimit;
    String name;
    u32 state;                                                            // kPlaceKnown ...
    Matrix inverseWorld;                                                  // from the world to this node
    Ref<void> group, root;
    u8 d[4];
    float visibility;
    Matrix place;                                                         // relative to the parent
    Matrix worldPlace;
    Counted<CountedObject> animator;
    u8 f[4];
    u32 sizeState;                                                        // kWorldSizeKnown ...
    Sphere worldSphere;
    u8 g[0x18];
    Array<Ref<void>> lights;
    Counted<CountedObject> lighting;                                      // the lights of the scene it stands in
};
static_assert(offsetof(SceneNode, name) == 0x54 && offsetof(SceneNode, group) == 0xA0 && offsetof(SceneNode, place) == 0xB0);
static_assert(offsetof(SceneNode, animator) == 0x130 && offsetof(SceneNode, sizeState) == 0x138 && offsetof(SceneNode, lights) == 0x164 && sizeof(SceneNode) == 0x174);

static_assert(offsetof(SceneNode, worldPlace) == 0xF0);

struct GroupNode : SceneNode {
    u8 isPicture;
    u8 findsOwnSize;
    u8 h[2];
    Array<Ref<SceneNode>> members;
    float ratio;
};
static_assert(offsetof(GroupNode, members) == 0x178 && sizeof(GroupNode) == 0x188);
struct ModelNode : SceneNode {
    Counted<CountedObject> material;
    float geometryNumbers[2];
    Counted<CountedObject> geometry;                                      // a Mesh or something generated
};
static_assert(offsetof(ModelNode, geometry) == 0x180 && sizeof(ModelNode) == 0x184);
struct BoneModel : ModelNode { Array<Ref<SceneNode>> bones; };
static_assert(sizeof(BoneModel) == 0x190);
struct SkinBinding {                                                      // one bone of a skin
    Counted<CountedObject> node;
    Vec3 position, angles;                                                // where the bone was when the skin was made
    float length;
    Matrix toBone;                                                        // from the skin to the bone
};
static_assert(sizeof(SkinBinding) == 0x60);
struct SkinModel : ModelNode { Array<SkinBinding> bindings; u32 unused; };
static_assert(sizeof(SkinModel) == 0x194);
struct QuadTreeNode : SceneNode { u8 h[4]; u32 root; };
struct Scene {
    u32 table;
    s32 users;
    u8 a[4];
    Ref<SceneNode> first;                                                 // the nodes without a parent
    String name;
    float unused18;
    Counted<CountedObject> lighting;
    u32 unused20;
};
static_assert(offsetof(Scene, lighting) == 0x1C && sizeof(Scene) == 0x24);

inline constexpr Matrix kNoChange{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
template <> struct Element<SkinBinding> {
    static void begin(SkinBinding& b) { b = {}; b.toBone = kNoChange; }
    static void copy(SkinBinding& to, const SkinBinding& from) { to = from; to.node.address = 0; to.node.set(from.node.get()); }
    static void end(SkinBinding& b) { b.node.set(nullptr); }
};

enum NodeState : u32 { kPlaceKnown = 2, kInverseKnown = 8, kWorldSizeKnown = 0x30 };
enum NodeFunction {
    kIsKind = 3, kCopy = 4, kRelease = 6, kGroupChanged = 7, kDraw = 8, kAnimate = 9, kSetWorldPosition = 12, kSetWorldPlace = 13, kSetPlace = 14, kSizeChanged = 15,
    kParentChanged = 16, kWorldSphere = 18, kSetLighting = 20, kRemoveLighting = 21
};
void placeInWorld(SceneNode* node);                                      // brings worldPlace up to date
const Matrix& inverseWorldOf(SceneNode* node);
template <class F> void forChildren(SceneNode* first, F&& f) { for (SceneNode* node = first; node; node = node->next.get()) f(node); }

}  // namespace game
