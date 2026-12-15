// trace.h - does a shot or a sphere touch the simple collision mesh of a model? A tree of boxes over triangles.
#pragma once
#include "mesh_types.h"

namespace anim::trace {

// ------------------------------------------------------------------------------------------------ segment against box
// on one axis: half length and middle (from the middle of the box) of the segment, half size of the box
struct Axis { float half, size, middle; };
inline Axis axisOf(float from, float to, float low, float high) { return {(to - from) * 0.5f, (high - low) * 0.5f, ((to + from) - (low + high)) * 0.5f}; }
inline bool apart(const Axis& a) { return absolute(a.middle) > absolute(a.half) + a.size; }
// the direction at right angles to the segment and to the third coordinate axis
inline bool apartAcross(const Axis& a, const Axis& b) {
    return absolute(a.middle * b.half - b.middle * a.half) > absolute(a.half) * b.size + absolute(b.half) * a.size;
}

// separating axes, the three of the box and the three crossed with the segment
inline bool __fastcall segmentOverlapsBox(const Vec3* low, const Vec3* high, const Vec3* from, const Vec3* to) {
    const Axis x = axisOf(from->x, to->x, low->x, high->x);
    if (apart(x)) return false;
    const Axis z = axisOf(from->z, to->z, low->z, high->z);
    if (apart(z)) return false;
    const Axis y = axisOf(from->y, to->y, low->y, high->y);
    if (apart(y)) return false;
    return !apartAcross(z, y) && !apartAcross(y, x) && !apartAcross(x, z);
}

// ------------------------------------------------------------------------------------------------ collision mesh
struct Triangle { int16_t corner[3]; };
struct CollisionShape {              // corners and triangles that the elements share
    uint8_t unknown00[0x18];
    Vector<Vec3> corners;            // +18
    Vector<Triangle> triangles;      // +28
};
static_assert(offsetof(CollisionShape, triangles) == 0x28);
struct Element {                     // one part of the mesh with its own tree
    uint32_t vtable;
    uint32_t value04, value08;       // told to whoever is hit (part and material? not known)
    Ptr32<CollisionShape> shape;     // +0C
    uint32_t unknown10;
    Ptr32<uint16_t> order, orderEnd, orderCapacity;   // +14: numbers of triangles in the order of the tree
    Ptr32<Vec3> lows, highs;         // +20: the boxes; node n has the nodes 2n + 1 and 2n + 2 below it
    uint32_t unknown28;
};
static_assert(offsetof(Element, shape) == 0xC && offsetof(Element, order) == 0x14 && offsetof(Element, lows) == 0x20 && sizeof(Element) == 0x2C);
struct CollisionMesh {
    uint8_t unknown00[0xC];
    Ptr32<Element> first, last;      // +0C
    int32_t count() const { return first ? static_cast<int32_t>(addressOf(last) - addressOf(first)) / static_cast<int32_t>(sizeof(Element)) : 0; }
};
static_assert(offsetof(CollisionMesh, first) == 0xC);
struct Segment {                     // a question to the tree: `to` moves nearer with every hit
    Vec3 low, high;
    Vec3 from, to;
    Vec3 hit;
};
static_assert(sizeof(Segment) == 0x3C);

// up to 20 triangles are tried one by one, more are halved
inline bool __fastcall traceNode(const Element* self, int /*edx*/, Segment* segment, int32_t node, int32_t first, int32_t count) {
    if (!game::geometrySegmentOverlapsAabb(self->lows + node, addressOf(self->highs + node), &segment->from, &segment->to)) return false;
    if (count > 20) {
        const int32_t half = count >> 1;
        const bool left = game::geomMeshElementTraceSegmentNode(self, segment, 2 * node + 1, first, half);
        const bool right = game::geomMeshElementTraceSegmentNode(self, segment, 2 * node + 2, first + half, count - half);
        return left || right;
    }
    const Triangle* const triangles = self->shape->triangles.first;
    const uint16_t* const order = self->order + first;
    const Vec3* const corners = self->shape->corners.first;
    bool hit = false;
    for (int32_t i = 0; i < count; ++i) {
        const Triangle& t = triangles[order[i]];
        if (game::geometrySegmentIntersectTriangle(&segment->from, addressOf(&segment->to), &corners[t.corner[0]], &corners[t.corner[1]], &corners[t.corner[2]], &segment->hit)) {
            hit = true;
            segment->to = segment->hit;
        }
    }
    return hit;
}

// one part of the mesh; true = `hit` holds the nearest point
inline bool __fastcall traceElement(const Element* self, int /*edx*/, const Vec3* from, const Vec3* to, Vec3* hit) {
    Segment segment;
    segment.from = *from;
    segment.to = *to;
    game::vector3fMinMax(&segment.from, addressOf(&segment.to), &segment.low, &segment.high);
    const int32_t count = self->order ? static_cast<int32_t>(addressOf(self->orderEnd) - addressOf(self->order)) >> 1 : 0;
    if (!game::geomMeshElementTraceSegmentNode(self, &segment, 0, 0, count)) return false;
    *hit = segment.hit;
    return true;
}

// the part that is hit first, nullptr = none
inline const Element* __fastcall traceClosest(const CollisionMesh* self, int /*edx*/, const Vec3* from, const Vec3* to, Vec3* hit) {
    Vec3 end = *to;
    const Element* closest = nullptr;
    const int32_t count = self->count();
    for (int32_t i = 0; i < count; ++i) {
        if (game::geomMeshElementTraceSegment(self->first + i, from, &end, hit)) {
            end = *hit;
            closest = self->first + i;
        }
    }
    return closest;
}

inline void transformPoint(const Vec3* point, Vec3* out, const float* matrix) { game::vector3fTransformAffinePoint(point, out, matrix); }

struct HitRecord {
    uint8_t unknown00[8];
    Vec3 place;                      // +08: in the world
    uint8_t unknown14[0x1C];
    uint32_t value30, value34;       // of the element
    Ptr32<const Element> element;    // +38
};
static_assert(offsetof(HitRecord, value30) == 0x30 && offsetof(HitRecord, element) == 0x38);

// a shot in world coordinates
inline bool __fastcall traceWorld(const CollisionMesh* self, int /*edx*/, const float* world, const float* worldInverse, const Vec3* from, const Vec3* to, HitRecord* record) {
    Vec3 moved;
    transformPoint(to, &moved, worldInverse);
    const Vec3 localTo = moved;
    transformPoint(from, &moved, worldInverse);
    const Vec3 localFrom = moved;
    const Element* const element = game::geomMeshTraceSegmentClosestElement(self, &localFrom, &localTo, &moved);
    if (element == nullptr) return false;
    Vec3 place;
    transformPoint(&moved, &place, world);
    record->place = place;
    record->value30 = element->value04;
    record->element = element;
    record->value34 = element->value08;
    return true;
}

struct PartHit { uint32_t value04, value08, unknown08; float distance; };
// every part a sphere touches, with its distance
inline bool __fastcall collectSphereHits(const CollisionMesh* self, int /*edx*/, uint32_t /*world matrix, not read*/, const float* worldInverse, const Vec3* centre, float radius, void* record) {
    Vec3 moved;
    transformPoint(centre, &moved, worldInverse);
    const Vec3 local = moved;
    bool any = false;
    const int32_t count = self->count();
    for (int32_t i = 0; i < count; ++i) {
        float distance;
        if (!game::geomMeshElementTestSphere(self->first + i, &local, &radius, &distance)) continue;
        const PartHit part = {self->first[i].value04, self->first[i].value08, 0, distance};
        game::hitRecordAppendPartHit(record, &part);
        any = true;
    }
    return any;
}

// ------------------------------------------------------------------------------------------------ sorting, when the tree is built
struct SortItem { uint32_t key[3]; uint32_t triangle; };
static_assert(sizeof(SortItem) == 16);

// four passes of 8 bits, lowest first; `scratch` has room for all items; the result is in `items` again
template <int AXIS> inline void sortByKey(SortItem* items, int32_t count, SortItem* scratch) {
    if (count <= 0) return;
    int32_t place[4][256];
    std::memset(place, 0, sizeof place);
    for (int32_t i = 0; i < count; ++i)
        for (int pass = 0; pass < 4; ++pass) ++place[pass][items[i].key[AXIS] >> 8 * pass & 255];
    for (auto& counts : place) {
        int32_t before = 0;
        for (int32_t& n : counts) {
            const int32_t here = n;
            n = before;
            before += here;
        }
    }
    for (int pass = 0; pass < 4; ++pass) {
        const SortItem* const from = pass & 1 ? scratch : items;
        SortItem* const to = pass & 1 ? items : scratch;
        for (int32_t i = 0; i < count; ++i) to[place[pass][from[i].key[AXIS] >> 8 * pass & 255]++] = from[i];
    }
}

inline void __fastcall sortByX(SortItem* items, int32_t count, SortItem* scratch) { sortByKey<0>(items, count, scratch); }
inline void __fastcall sortByY(SortItem* items, int32_t count, SortItem* scratch) { sortByKey<1>(items, count, scratch); }
inline void __fastcall sortByZ(SortItem* items, int32_t count, SortItem* scratch) { sortByKey<2>(items, count, scratch); }

// sorts part of the global list of items
inline void __stdcall sortByAxis(int32_t axis, int32_t first, int32_t count) {
    SortItem* const scratch = global<Ptr32<SortItem>>(game::kSortScratch);
    SortItem* const items = global<Ptr32<SortItem>>(game::kSortItems) + first;
    switch (axis) {
    case 0: game::geomMeshRadixSortKey0(items, static_cast<uint32_t>(count), scratch); break;
    case 1: game::geomMeshRadixSortKey4(items, static_cast<uint32_t>(count), scratch); break;
    case 2: game::geomMeshRadixSortKey8(items, static_cast<uint32_t>(count), scratch); break;
    default: break;
    }
}

}  // namespace anim::trace
