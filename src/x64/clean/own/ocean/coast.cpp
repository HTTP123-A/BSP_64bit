// coast.cpp - lines of surf along a coast, and the trail of foam behind a ship.
#include "ocean_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ocean {
namespace {
// ---- surf: the coast comes as loose pieces, whose ends have to find each other
struct CoastSegment { Vec3 from, to, side; float unknown24, length; };
static_assert(sizeof(CoastSegment) == 0x2C);
struct CoastLink { Vec3 ends[2]; u32 used; };                             // used: bit 0 = first end, bit 1 = second end
static_assert(sizeof(CoastLink) == 0x1C);
struct Coast { u8 a[8]; Array<CoastLink> links; u8 b[0x34 - 0x14]; float reach; u8 c[0xBC - 0x38]; float time; };
AT(Coast, reach, 0x34); AT(Coast, time, 0xBC);
struct CoastMesh { u8 a[0x120]; float time; };
void setCoastTime(Coast* self, float time) { self->time = time; }
void setCoastMeshTime(CoastMesh* self, float time) { self->time = time; }

CoastSegment* constructSegment(CoastSegment* self, const Vec3* from, const Vec3* to) {
    const Vec3 way = *to - *from;
    const float size = lengthAsExe(way);
    *self = {*from, *to, cross({0, 1, 0}, way * (size > 0 ? 1 / size : 0.0f)), 0, size};
    return self;
}
constexpr s32 kNone = -1;
s32 findNeighbour(Coast* self, const Vec3* at, s32* index, s32 exceptFor) {       // answers which end of the found piece is near: 0, 1 or kNone
    for (u32 i = 0; i < static_cast<u32>(self->links.count); ++i) {
        const CoastLink& link = self->links[i];
        if (i == static_cast<u32>(exceptFor)) continue;
        for (s32 end = 0; end < 2; ++end) {
            if (link.used >> end & 1 || !(lengthAsExe(*at - link.ends[end]) <= self->reach)) continue;
            *index = i;
            return end;
        }
    }
    return kNone;
}
s32 findStart(Coast* self, s32* start) {                                  // of a line nobody has taken yet; answers the free end
    s32 first = 0;
    while (static_cast<u32>(first) < static_cast<u32>(self->links.count) && self->links[first].used != 0) ++first;
    if (first == self->links.count) { *start = kNone; return kNone; }
    s32 at = first, end = 0, next = 0, steps = 0;                         // the game goes round for ever in a ring that the first piece only touches
    for (s32 near = findNeighbour(self, &self->links[first].ends[0], &next, first); near != kNone && next != first && static_cast<u32>(steps) < static_cast<u32>(self->links.count); ++steps) {
        at = next;
        end = near == 0 ? 1 : 0;
        near = findNeighbour(self, &self->links[at].ends[end], &next, at);
    }
    *start = at;
    return end;
}
struct CoastPoint { Vec3 a, b; float unknown18, unknown1C, unknown20; u32 unknown24, unknown28; };
static_assert(sizeof(CoastPoint) == 0x2C);
void appendPoint(Array<CoastPoint>* self, const CoastPoint* point) {
    if (self->count == self->capacity) self->reserve(std::max(2 * self->capacity, 32));
    self->append(*point);
}
void destroySegments(Array<CoastLink>* self) {
    self->count = 0;
    release(self->items.get());
}

// ---- trail behind a ship: a mesh along a curve, bent by the shader
struct CurvePoint { Vec2 place, direction; float start, unknown14, strength, unknown1C, unknown20, width; Ref<CurvePoint> next; };
static_assert(sizeof(CurvePoint) == 0x2C);
struct TracerResource : CountedObject { u8 a[4]; Counted<Geometry> geometry; };
constexpr int kTrailPoints = 40;
struct Trail : Node {
    u8 a[8]; float unknown18C; Ref<TracerResource> resource;
    u8 b[0x1B8 - 0x194]; Ref<CurvePoint> curve;
    u8 c[0x1C4 - 0x1BC]; float end;
    u8 d[0x1D8 - 0x1C8]; float unknown1D8, unknown1DC, unknown1E0, unknown1E4, unknown1E8, unknown1EC, strength, brightness, unknown1F8, unknown1FC;
    u8 e[2], isSimple, f; float simpleA, simpleB;
    u8 g[0x24C - 0x20C]; u8 hasNewMesh, h[7]; Ref<Model> second;
    float simpleValues[3]; float unknown264; float values[8];
    Vec4 points[kTrailPoints], looks[kTrailPoints];
    u8 i[0x798 - 0x788]; float unknown798;
};
AT(Trail, unknown18C, 0x18C); AT(Trail, curve, 0x1B8); AT(Trail, strength, 0x1F0); AT(Trail, isSimple, 0x202); AT(Trail, hasNewMesh, 0x24C); AT(Trail, second, 0x254); AT(Trail, values, 0x268);
AT(Trail, points, 0x288); AT(Trail, looks, 0x508); AT(Trail, unknown798, 0x798);
float headingOf(Vec2 direction) {                                         // 0 ... 2 pi, 0 along x
    const float size = std::sqrt(direction.x * direction.x + direction.y * direction.y), scale = size > 0 ? 1 / size : 0;
    const float angle = std::acos(std::clamp(direction.x * scale, -1.0f, 1.0f));
    return direction.y * scale < 0 ? 6.28318548f - angle : angle;
}
void tellCurve(Trail* self) {
    const CurvePoint* point = self->curve.get();
    self->unknown798 = self->unknown18C;
    const float values[8] = {point->unknown14, self->unknown1E4, self->unknown1E8, 0, self->unknown1D8, self->unknown1EC, self->unknown1FC, self->end};
    std::copy(std::begin(values), std::end(values), self->values);
    for (int i = 0; point && i < kTrailPoints; ++i, point = point->next.get()) {
        self->points[i] = {point->place.x, point->place.y, headingOf(point->direction), point->unknown1C};
        const float fade = 1 - std::clamp(0.25f / (self->end - point->start), 0.0f, 1.0f);
        self->looks[i] = {fade * point->width, point->start - self->end, point->strength * self->strength, point->unknown20};
    }
}
void shareMesh(Trail* self, Model* with) {
    VertexStream* stream = self->resource->geometry->streams[0].get();
    call(::game::exe::fn::menu::setCorners, with->geometry, {0, stream});
    call(::game::exe::fn::menu::rebuildLayout, sectionOf(with), {self->geometry});
}
bool drawTrail(Trail* self, const u8* view, u32) {
    constexpr u32 kPassAt = 0x198, kWaterPass = 4;
    if (*reinterpret_cast<const u32*>(view + kPassAt) != kWaterPass) return false;
    if (self->second) show(self->second.get(), true);
    if (self->isSimple) {
        self->simpleValues[0] = self->simpleA;
        self->simpleValues[1] = self->unknown1DC;
        self->simpleValues[2] = std::clamp(self->brightness * self->unknown1DC * self->simpleB, 0.0f, 1.0f);
    } else {
        tellCurve(self);
    }
    if (self->hasNewMesh == 1) {
        shareMesh(self, self);
        self->hasNewMesh = 0;
        if (self->second) shareMesh(self, self->second.get());
    }
    return true;
}
// how one row of the mesh hangs between the points of the curve: the three nearest points and their shares
struct RowProfile { float unknown0, distance[3], point[3], share[3], whole, next, rest, isInside, unknown38, unknown3C; };
static_assert(sizeof(RowProfile) == 0x40);
struct ProfileMaker { u8 a[0x10]; s32 count; };
void makeProfile(ProfileMaker* self, RowProfile* out, float unknown0, float at, float unknown38, float unknown3C) {
    constexpr float kWidth = 1.25f, kSame = 0.1f;
    const int count = std::max(self->count, 1);
    const auto placeOfPoint = [](int i) { return -static_cast<float>(i) - 1; };
    const auto shareOf = [&](int i) {
        const float distance = std::fabs(placeOfPoint(i) - at);
        return distance < kSame ? 1.0f : std::clamp(1 - distance / kWidth, 0.0f, 1.0f);
    };
    int best = 0;
    for (int i = 1; i < count; ++i) if (shareOf(i) > shareOf(best)) best = i;
    const int points[3] = {std::max(best - 1, 0), best, std::min(best + 1, count - 1)};
    const float sum = shareOf(points[0]) + shareOf(points[1]) + shareOf(points[2]);
    out->unknown0 = unknown0;
    for (int i = 0; i < 3; ++i) {
        out->distance[i] = at - placeOfPoint(points[i]);
        out->point[i] = static_cast<float>(points[i]);
        out->share[i] = shareOf(points[i]) / sum;
    }
    out->whole = std::floor(-at);
    out->next = std::min(out->whole + 1, static_cast<float>(self->count - 1));
    out->rest = -at - out->whole;
    out->isInside = out->whole == 0 && out->next == 1 ? 0.0f : 1.0f;
    out->unknown38 = unknown38;
    out->unknown3C = unknown3C;
}
struct TrailResource : CountedObject { u8 a[4]; Counted<Geometry> geometry; u8 b[4]; Counted<CountedObject> unknown14; Array<u32> first, second; };
AT(TrailResource, unknown14, 0x14); AT(TrailResource, second, 0x24);
void destructTrailResource(TrailResource* self) {
    self->table = ::game::exe::vtable::DestructTrailResourceTable;
    self->unknown14.set(nullptr);
    self->geometry.set(nullptr);
    self->second.destroy();
    self->first.destroy();
    call(::game::exe::fn::counted::end, self);
}
struct SprayResource : CountedObject { Counted<CountedObject> first, second; };
void destructSprayResource(SprayResource* self) {
    self->table = ::game::exe::vtable::WaterSprayResource;
    clearAll(self->second, self->first);
    call(::game::exe::fn::counted::end, self);
}

x32::Rep rows[] = {
    {0xBAEC50, "ocean_coast", "setCoastTime", GAME_MEMBER(setCoastTime)},
    {0xBB0A90, "ocean_coast", "setCoastMeshTime", GAME_MEMBER(setCoastMeshTime)},
    {0xBAED40, "ocean_coast", "constructSegment", GAME_MEMBER(constructSegment)},
    {0xBAF0C0, "ocean_coast", "findNeighbour", GAME_MEMBER(findNeighbour)},
    {0xBAFAA0, "ocean_coast", "findStart", GAME_MEMBER(findStart)},
    {0xBAFC00, "ocean_coast", "appendPoint", GAME_MEMBER(appendPoint)},
    {0xBB0240, "ocean_coast", "destroySegments", GAME_MEMBER(destroySegments)},
    {0xBABA50, "ocean_coast", "drawTrail", GAME_MEMBER(drawTrail)},
    {0xBAA0F0, "ocean_coast", "makeProfile", GAME_MEMBER(makeProfile)},
    {0xBAC8A0, "ocean_coast", "destructTrailResource", GAME_MEMBER(destructTrailResource)},
    {0xBAE170, "ocean_coast", "destructSprayResource", GAME_MEMBER(destructSprayResource)},
};
extern "C" const x32::Fn k3a_00BAA0F0 = GAME_MEMBER(makeProfile); extern "C" void k3_00BAA0F0(x32::Cpu& c) { k3a_00BAA0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BAEC50 = GAME_MEMBER(setCoastTime); extern "C" void k3_00BAEC50(x32::Cpu& c) { k3a_00BAEC50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB0A90 = GAME_MEMBER(setCoastMeshTime); extern "C" void k3_00BB0A90(x32::Cpu& c) { k3a_00BB0A90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ocean
