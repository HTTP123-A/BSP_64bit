// terrain_tree.cpp - the tree over the tiles of the ground, and where a line hits the ground.
//
// The line is followed from its start, square by square: always into the quarter it enters first, and only where it comes as low as the ground goes.
// To have a single case, a line that runs towards smaller x or z is mirrored; "mirror" then says which quarter is meant.
#include "terrain.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <emmintrin.h>
#include "../exe/addresses.h"

namespace game {
namespace {
constexpr float kUnknownLow = -1000.0f, kUnknownHigh = 1000.0f;           // of a tile that is missing
constexpr float kLeastSlope = 0.001f;

// ---- building
struct Limits { float low, high; };
Limits tileLimits(const HeightTree* tree, s32 column, s32 row) {
    const HeightField* f = tree->field.get();
    const HeightTile* tile = column < f->columns && row < f->rows ? f->tile(column, row) : nullptr;
    return tile ? Limits{tile->low, tile->high} : Limits{kUnknownLow, kUnknownHigh};
}
Limits* tileRange(HeightTree* tree, Limits* out, s32 column, s32 row) {
    *out = tileLimits(tree, column, row);
    return out;
}
Limits* squareRange(HeightTree* tree, Limits* out, s32 column, s32 row, s32 tiles) {
    *out = {kUnknownHigh, kUnknownLow};
    for (s32 c = column; c < column + tiles; ++c) for (s32 r = row; r < row + tiles; ++r) {
        const Limits l = tileLimits(tree, c, r);
        *out = {std::min(out->low, l.low), std::max(out->high, l.high)};
    }
    return out;
}
s32 appendQuarters(HeightTree* tree, s32 column, s32 row, s32 tiles) {    // answers the number of the first
    const s32 first = tree->squares.count, half = tiles / 2;
    for (s32 i = 0; i < 4; ++i) {
        const s32 upperX = i >> 1, upperZ = i & 1;
        Limits l;
        squareRange(tree, &l, column + upperX * half, row + upperZ * half, half);
        tree->squares.append({l.low, l.high, -1, column + upperX, row + upperZ});                                  // the place counts only where half is 1
    }
    if (half > 1) for (s32 i = 0; i < 4; ++i) {
        const s32 child = appendQuarters(tree, column + (i >> 1) * half, row + (i & 1) * half, half);
        tree->squares[first + i].firstChild = child;                      // the array may have moved
    }
    return first;
}
void build(HeightTree* tree) {
    tree->squares.resize(0);
    Limits l;
    squareRange(tree, &l, 0, 0, tree->tilesOnSide);
    tree->squares.append({l.low, l.high, 0, 0, 0});
    const s32 child = appendQuarters(tree, 0, 0, tree->tilesOnSide);
    tree->squares[0].firstChild = child;
}
void setPlace(HeightTree* tree, HeightField* field, const Vec3* low, const Vec3* high, s32 depth) {
    setRef(tree->field, field);
    tree->box = {*low, *high};
    tree->depth = depth;
    tree->tilesOnSide = 1 << depth;
    tree->size = tree->box.high - tree->box.low;
    const float side = static_cast<float>(tree->tilesOnSide);
    tree->tileSize = {tree->size.x / side, tree->size.y / side, tree->size.z / side};
    tree->squares.resize(0);
}
HeightTree* construct(HeightTree* tree) {
    tree->table = ::game::exe::var::scene::tableTree;
    tree->squares = {};
    return tree;
}
void destroy(HeightTree* tree) {
    tree->table = ::game::exe::var::scene::tableTree;
    tree->squares.destroy();
}
HeightTree* destroyAndFree(HeightTree* tree, u32 how) {
    destroy(tree);
    if (how & 1) release(tree);
    return tree;
}
void growSquares(Array<TreeSquare>* squares, s32 room) { squares->reserve(room); }
void resizeSquares(Array<TreeSquare>* squares, s32 count) {
    if (count > squares->capacity) growSquares(squares, count);
    for (s32 i = squares->count; i < count; ++i)
        if (TreeSquare* square = squares->place(i)) *square = {};
    squares->count = count;
}
void appendSquare(Array<TreeSquare>* squares, const TreeSquare* square) { squares->append(*square); }

// ---- a line through the tree. Numbers along the line are metres from its start
enum Mirror : u32 { kMirrorZ = 2, kMirrorX = 4 };
struct Ray {
    Vec3 start, unusedA, direction, hit;                                  // start and direction are mirrored
    float length;
    u32 mirror;
};
static_assert(offsetof(Ray, direction) == 0x18 && offsetof(Ray, hit) == 0x24 && offsetof(Ray, mirror) == 0x34);
struct Span { float x, z; };                                              // where the line crosses the two sides of a square
enum Walk : s32 { kBeyondEnd = -1, kMissed = 0, kHit = 1 };

bool hitTile(HeightTree* tree, s32 column, s32 row, const Vec3* from, const Vec3* to, Vec3* hit) {
    constexpr double kNothing = 1e-6;
    const HeightField* f = tree->field.get();
    HeightTile* tile = column < f->columns && row < f->rows ? f->tile(column, row) : nullptr;
    if (!tile || lengthSquared(*from - *to) < kNothing) return false;
    return call<bool>(::game::exe::fn::scene::hitTile, tile, {from, to, hit});
}
s32 firstCrossed(float x, float z, s32 ifX, s32 ifZ) { return x <= z ? ifX : ifZ; }

s32 walk(HeightTree* tree, s32 number, float enterX, float enterZ, float leaveX, float leaveZ, Ray* ray) {
    if (leaveX <= 0 || leaveZ <= 0) return kMissed;                       // the square lies behind the start
    const float enter = std::max(std::max(enterX, enterZ), 0.0f), leave = std::min(std::min(leaveX, leaveZ), ray->length);
    if (enter >= leave) return kBeyondEnd;

    Vec3 start = ray->start, direction = ray->direction;                  // not mirrored
    if (ray->mirror & kMirrorX) { direction.x = -direction.x; start.x = static_cast<float>(double{tree->box.high.x} + tree->box.low.x - start.x); }
    if (ray->mirror & kMirrorZ) { direction.z = -direction.z; start.z = static_cast<float>(double{tree->box.high.z} + tree->box.low.z - start.z); }
    const float heightIn = direction.y * enter + start.y, heightOut = direction.y * leave + start.y;
    const TreeSquare square = tree->squares[number];
    if (std::min(heightIn, heightOut) > square.high || square.low > std::max(heightIn, heightOut)) return kMissed;
    if (square.firstChild == -1) {
        const Vec3 from = start + direction * enter, to = start + direction * leave;
        return hitTile(tree, square.column, square.row, &from, &to, &ray->hit) ? kHit : kMissed;
    }

    const Span middle{static_cast<float>((double{enterX} + leaveX) * 0.5), static_cast<float>((double{enterZ} + leaveZ) * 0.5)};
    enum : s32 { kLow = 0, kUpperZ = 2, kUpperX = 4, kUpperBoth = 6, kOut = 8 };
    s32 quarter = kLow;
    if (enterX >= enterZ) { if (enterX > middle.z) quarter = kUpperZ; } else if (enterZ > middle.x) quarter = kUpperX;
    while (quarter < kOut) {
        const bool upperX = quarter & kUpperX, upperZ = quarter & kUpperZ;
        const Span in{upperX ? middle.x : enterX, upperZ ? middle.z : enterZ}, out{upperX ? leaveX : middle.x, upperZ ? leaveZ : middle.z};
        const s32 result = walk(tree, square.firstChild + static_cast<s32>((ray->mirror ^ static_cast<u32>(quarter)) >> 1), in.x, in.z, out.x, out.z, ray);
        if (result != kMissed) return result;
        quarter = firstCrossed(out.x, out.z, upperX ? s32{kOut} : quarter + kUpperX, upperZ ? s32{kOut} : quarter + kUpperZ);
    }
    return kMissed;
}
bool hitFromTo(HeightTree* tree, const Vec3* from, const Vec3* to, Vec3* hit) {                                    // nothing hit: the place means nothing
    const Vec3 way = *to - *from;
    Ray ray{};
    ray.length = length(way);
    ray.start = *from;
    ray.direction = {way.x / ray.length, way.y / ray.length, way.z / ray.length};
    const auto mirror = [&ray](float& start, float& direction, float low, float high, Mirror which) {
        if (direction < 0) { start = static_cast<float>(double{high} + low - start); direction = -direction; ray.mirror |= which; }
        direction = std::max(direction, kLeastSlope);
    };
    const Box& box = tree->box;
    mirror(ray.start.x, ray.direction.x, box.low.x, box.high.x, kMirrorX);
    mirror(ray.start.z, ray.direction.z, box.low.z, box.high.z, kMirrorZ);
    const auto reach = [](float side, float start, float direction) { return static_cast<float>((double{side} - start) / direction); };
    const Span enter{reach(box.low.x, ray.start.x, ray.direction.x), reach(box.low.z, ray.start.z, ray.direction.z)};
    const Span leave{reach(box.high.x, ray.start.x, ray.direction.x), reach(box.high.z, ray.start.z, ray.direction.z)};
    if (!(std::max(enter.x, enter.z) < std::min(leave.x, leave.z))) return false;                                         // also when one is not a number
    const bool isHit = walk(tree, 0, enter.x, enter.z, leave.x, leave.z, &ray) == kHit;
    *hit = ray.hit;
    return isHit;
}

// ---- the same for places in the world
bool hitGround(HeightField* f, const Vec3* from, const Vec3* to, Vec3* hit) {
    const auto toNode = [f] { return call<Matrix*>(::game::exe::fn::physics::matrixToPart, callVirtual<SceneNode*>(f, kNode))->pose(); };   // ADA247 / ADA267: asked again for each point
    const Vec3 start = toNode().toWorld(*from), end = toNode().toWorld(*to), corner{f->startX, 0, f->startZ};
    if (std::fabs(start.x - end.x) < kLeastSlope && std::fabs(start.z - end.z) < kLeastSlope) return callRegisters<bool>(::game::exe::fn::scene::hitUpright, f, from, {to, hit});
    const Vec3 treeStart = start - corner, treeEnd = end - corner;
    Vec3 found;
    if (!hitFromTo(&f->tree, &treeStart, &treeEnd, &found)) return false;
    *hit = worldOf(callVirtual<SceneNode*>(f, kNode)).pose().toWorld(found + corner);    // ADA377: the node is asked again after the hit
    return true;
}

#define ROW(VA, NAME, F) {VA, "scene_terrain_tree", NAME, GAME_MEMBER(F)},
x32::Rep rows[] = {
    ROW(0xAE9B50, "tileRange", tileRange)
    ROW(0xAE9C80, "squareRange", squareRange)
    ROW(0xAEA5F0, "appendQuarters", appendQuarters)
    ROW(0xAEA820, "build", build)
    ROW(0xAEA900, "setPlace", setPlace)
    ROW(0xAEA8C0, "construct", construct)
    ROW(0xAEA8E0, "destroy", destroy)
    ROW(0xAEA9D0, "destroyAndFree", destroyAndFree)
    ROW(0xAE9AC0, "growSquares", growSquares)
    ROW(0xAEA590, "resizeSquares", resizeSquares)
    ROW(0xAEA530, "appendSquare", appendSquare)
    ROW(0xAE9BD0, "hitTile", hitTile)
    {0xAE9A00, "scene_terrain_tree", "firstCrossed", GAME_STDCALL(firstCrossed)},
    ROW(0xAE9D80, "walk", walk)
    ROW(0xAEA2B0, "hitFromTo", hitFromTo)
    ROW(0xADA240, "hitGround", hitGround)
};
extern "C" const x32::Fn k3a_00AEA820 = (GAME_MEMBER(build)); extern "C" void k3_00AEA820(x32::Cpu& c) { k3a_00AEA820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEA8C0 = (GAME_MEMBER(construct)); extern "C" void k3_00AEA8C0(x32::Cpu& c) { k3a_00AEA8C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEA8E0 = (GAME_MEMBER(destroy)); extern "C" void k3_00AEA8E0(x32::Cpu& c) { k3a_00AEA8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEA900 = (GAME_MEMBER(setPlace)); extern "C" void k3_00AEA900(x32::Cpu& c) { k3a_00AEA900(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
