// trace.cpp - where a shot or a line of sight meets a thing of the battle. A node holds the box of a thing and its parts; a part knows how to look itself up.
#include "node.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"
#include "../shared/geometry.h"
#include "own/shared/exe_frame.h"

namespace game::physics {
namespace {
constexpr int kMeetsSphere = 1, kMeetsWay = 0x3C / 4;                     // functions in the tables of a part and of a drawn thing
constexpr s32 kThing = 10;
constexpr u32 kNodeInLand = 0x1E4; // the second: of the solids of a unit part

struct Hit {
    Ref<void> thing;
    u32 unused;
    Vec3 place;
    u8 unused2[0x30 - 0x14];
    s32 kind, part;
};
static_assert(offsetof(Hit, part) == 0x34);
struct Shot { Vec3 start, direction; float length; };
struct Part { Ref<u32> table; Box box; };

// Derived objects contain their part somewhere inside
template <u32 OFFSET, class T = void> T* field(void* object) { return reinterpret_cast<Ref<T>*>(static_cast<u8*>(object) + OFFSET)->get(); }
template <u32 OFFSET> const Matrix& matrix(void* object) { return *reinterpret_cast<const Matrix*>(static_cast<u8*>(object) + OFFSET); }

bool tell(Hit& hit, void* thing, Vec3 place) {
    setRef(hit.thing, thing);
    hit.place = place;
    hit.kind = kThing;
    hit.part = -1;
    return true;
}

bool meetsSphere(const Node* node, const Vec3* middle, float radius, u32, u32 found) {
    const Vec3 reach{radius, radius, radius};
    if (!node->box.touches({*middle - reach, *middle + reach})) return false;
    bool isMet = false;
    for (s32 i = 0; i < node->partCount; ++i) isMet |= callVirtual<bool>(node->parts[i].get(), kMeetsSphere, {middle, radius, found});                          // all of them: each adds to the list
    return isMet;
}
bool meetsWay(const Node* node, const Vec3* start, const Vec3* end, u32 hit, u32 flags) {
    if (!callRegisters<bool>(::game::exe::fn::other::BSP_Geometry_SegmentOverlapsAabb, &node->box.low, &node->box.high, {start, end})) return false;         // 98B9DB
    return call<bool>(::game::exe::fn::hit::traceInTree, node, {start, end, hit, flags, 0});
}
// 87FEC0: the exe's frame is 24 bytes of locals and the saved esi, edi; the end of the shot's way (entry - 12) and the point met (entry - 24)
// lie in it, where the drawn part's virtual call finds them
constexpr u32 kThingMeetsShotFrame = 32;
constexpr s32 kWayEnd = -12, kPointMet = -24;
bool drawnThingMeetsShot(void* thing, const Shot* shot, Hit* hit) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kThingMeetsShotFrame);
    void* drawn = field<0x3D0>(thing);
    Vec3& place = frameWord<Vec3>(entry, kPointMet);
    place = shot->direction * shot->length;                               // the exe makes the three products in the words of the point met, then adds the start
    Vec3& end = frameWord<Vec3>(entry, kWayEnd);
    end = shot->start + place;
    return drawn && callVirtual<bool>(drawn, kMeetsWay, {&shot->start, &end, &place}) && tell(*hit, thing, place);
}
constexpr u32 kPartInThing = 0x344, kPartInFallen = 0x1A4;
bool drawnPartMeetsWay(u8* part, const Vec3* start, const Vec3* end, Hit* hit) {
    void* drawn = field<0x8C>(part);
    Vec3 place;
    return drawn && callVirtual<bool>(drawn, kMeetsWay, {start, end, &place}) && tell(*hit, part - kPartInThing, place);
}
bool fallenPartMeetsWay(u8* part, const Vec3* start, const Vec3* end, Hit* hit) {                                                                               // the box of its body
    const Pose toLocal = matrix<0xB0>(part).pose(), toWorld = matrix<0x70>(part).pose();
    Vec3 place;
    if (!enterBox(field<0x1B0, Body>(part)->box, {toLocal.toWorld(*start), toLocal.toWorld(*end)}, place)) return false;
    return tell(*hit, part - kPartInFallen, toWorld.toWorld(place));
}
void* nodeOfLand(void* land) { return land ? static_cast<u8*>(land) + kNodeInLand : nullptr; }
void partMeetsAll(const u32* part, u32 found) { if (part[9]) call(::game::exe::fn::physics::meetAll, part[9], {found}); }
void boxOfNode(const Node* node, Vec3* low, Vec3* high) {
    *low = node->box.low;
    *high = node->box.high;
}
Node* startNode(Node* node) {                                             // the box is empty, no parts, in no list (4E6480)
    auto* words = reinterpret_cast<u32*>(node);                           // only the words the exe writes: +8, +3C and the matrices stay as they are
    words[1] = ~0u;
    for (int list : {3, 6, 9, 12}) {                                      // four places in the tree of the battle: 0, 0, itself
        words[list] = words[list + 1] = 0;
        words[list + 2] = addressOf(node);
    }
    words[16] = words[17] = words[18] = words[19] = 0;                    // +40 .. +4C
    node->partCount = 0;
    setRef(node->cells.items, allocateArray<u32>(2));
    node->cells.count = node->isFarOut = 0;
    node->cells.capacity = 2;
    node->local = emptyBox();
    node->lastSearch = ~0u;
    node->isInTree = 0;
    return node;
}
void endNode(Node* node) {
    node->table = ::game::exe::vtable::Node;
    release(node->cells.items.get());
}
void setBox(Part* part, const Vec3* low, const Vec3* high) { part->box = {*low, *high}; }
}  // namespace

static x32::Rep rows[] = {
    {0x98AAE0, "physics_trace", "node_meets_sphere", GAME_MEMBER(meetsSphere)},
    {0x98B9C0, "physics_trace", "node_meets_way", GAME_MEMBER(meetsWay)},
    {0x98A8E0, "physics_trace", "box_of_node", GAME_MEMBER(boxOfNode)},
    {0x4E6480, "physics_trace", "start_node", GAME_MEMBER(startNode)},
    {0x4E6570, "physics_trace", "end_node", GAME_MEMBER(endNode)},
    {0x4F1390, "physics_trace", "node_of_land", GAME_MEMBER(nodeOfLand)},
    {0x70F710, "physics_trace", "part_meets_all", GAME_MEMBER(partMeetsAll)},
    {0x98AAB0, "physics_trace", "set_box", GAME_MEMBER(setBox)},
    {0x87FEC0, "physics_trace", "thing_meets_shot", GAME_MEMBER(drawnThingMeetsShot)},
    {0x87FF80, "physics_trace", "part_meets_way", GAME_MEMBER(drawnPartMeetsWay)},
    {0x929B80, "physics_trace", "fallen_part_meets_way", GAME_MEMBER(fallenPartMeetsWay)},
};
extern "C" const x32::Fn k3a_004E6480 = GAME_MEMBER(startNode); extern "C" void k3_004E6480(x32::Cpu& c) { k3a_004E6480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098A8E0 = GAME_MEMBER(boxOfNode); extern "C" void k3_0098A8E0(x32::Cpu& c) { k3a_0098A8E0(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_physics_trace() { return registered; }
}  // namespace game::physics
