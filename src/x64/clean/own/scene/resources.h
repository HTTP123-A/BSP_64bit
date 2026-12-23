// resources.h - what a model file turns into, as the game keeps it in memory.
//
//   Resource          one loaded file: a list of items (meshes, tracks, skin data, animation) and the hierarchy of its nodes
//   ResourceInstance  one use of it in the scene: the nodes made from the hierarchy and, for each, the item it shows
//   NodeFile          the structured file the loaders read, one named part after the other
#pragma once
#include "../shared/containers.h"
#include "../shared/vectors.h"

namespace game {
struct Sphere { Vec3 centre; float radius; };
static_assert(sizeof(Box) == 24);
inline constexpr float kFar = 1.0e10f;                                    // size of "everything", and turned round of "nothing yet"
inline constexpr Box kEverything{{-kFar, -kFar, -kFar}, {kFar, kFar, kFar}};
inline constexpr Box kNothing{{kFar, kFar, kFar}, {-kFar, -kFar, -kFar}};
inline void include(Box& box, const Vec3& p) {
    box.low = {std::min(box.low.x, p.x), std::min(box.low.y, p.y), std::min(box.low.z, p.z)};
    box.high = {std::max(box.high.x, p.x), std::max(box.high.y, p.y), std::max(box.high.z, p.z)};
}

// everything that is counted begins like this; function 1 of the table deletes the object
struct ResourceItem { u32 table; s32 users; };
inline void letGo(ResourceItem* item) { if (item && _InterlockedDecrement(reinterpret_cast<WinLong*>(&item->users)) == 0) callVirtual(item, 0); }

// ---- animation
struct AnimationKey {
    u32 shape;                                                            // how the curve runs INTO this key, see animation.cpp
    float value, time;
    float tension, continuity, bias;
    float curve[4];                                                       // slopes or Bezier handles, depending on the shape
};
static_assert(sizeof(AnimationKey) == 40);
struct AnimationTrack : ResourceItem {                                    // one number over time
    String name;
    u32 unused;
    u32 before, after;                                                    // what happens outside the first and the last key
    Array<AnimationKey> keys;
};
static_assert(sizeof(AnimationTrack) == 0x28);
enum TrackNumber { kPositionX, kPositionY, kPositionZ, kRotationH, kRotationP, kRotationB, kScaleX, kScaleY, kScaleZ, kZoomFactor, kDissolve, kTrackCount };
struct AnimationGroup : ResourceItem {                                    // all tracks of one node in one movement
    String name;
    Array<Ref<AnimationTrack>> tracks;                                    // kTrackCount entries, null = this number stays as it is
    float length;
};
static_assert(sizeof(AnimationGroup) == 0x20);
struct AnimationItem : ResourceItem { Array<Ref<AnimationGroup>> groups; };
static_assert(sizeof(AnimationItem) == 0x14);
float sample(const AnimationTrack& track, float time);

// ---- a loaded file
struct HierarchyItem {                                                    // one node of the model
    s32 parent;                                                           // -1 = none
    String name;
    Matrix place;
    Array<s32> items;                                                     // numbers of the Resource's items that hang here
    u32 flags;
    Sphere sphere;
    Box box;
};
static_assert(sizeof(HierarchyItem) == 0x84);
struct Resource : ResourceItem {
    String name;
    Array<Ref<ResourceItem>> items;
    Array<Ref<HierarchyItem>> hierarchy;
    float extent[6];
    u32 state;
};
static_assert(sizeof(Resource) == 0x44);

struct SceneNode;                                                         // the game's scene node; only its box is needed here
struct Binding { Ref<SceneNode> node; Ref<ResourceItem> item; };
struct BindingsOfType { u32 type; Vector<Binding> list; };
struct ResourceInstance : ResourceItem {
    Ref<Resource> resource;
    u32 unused;
    Vector<Ref<SceneNode>> nodes;
    Vector<Binding> bindings;
    Tree<BindingsOfType> byType;
};
static_assert(sizeof(ResourceInstance) == 0x3C);

// ---- reading a structured file. A part has a name and content: numbers, text or further parts
struct FilePart { u8 other[0x10]; String name; };
class NodeFile {                                                          // a place in the file; the game passes a pointer to it
public:
    bool hasMore();                                                       // another part or number follows inside this one
    u32 readNumber();
    float readFloat();
    void readText(String& to);
    void skip();
    bool isNamed(const char* name) const {                                // as the game: its text is compared whenever it has one (the length is not looked at)
        return part_ && part_->name.characters && compareNames(part_->name.characters.get(), name) == 0;
    }
private:
    friend class FilePartReader;
    Ref<FilePart> part_;
};
class FilePartReader {                                                    // the next part inside another one; closed at the end of the block
public:
    explicit FilePartReader(NodeFile& inside);
    ~FilePartReader();
    FilePartReader(const FilePartReader&) = delete;
    FilePartReader& operator=(const FilePartReader&) = delete;
    NodeFile* operator->() { return &file_; }
    NodeFile& operator*() { return file_; }
private:
    NodeFile file_;
};
}  // namespace game
