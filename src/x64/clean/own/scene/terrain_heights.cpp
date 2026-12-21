// terrain_heights.cpp - height and slope of the ground at a place, the blocks of heights of the tiles, and the layer that craters and buildings raise.
//
// Places: "world" = metres in the world, "grid" = in samples from the corner of the first tile, "sample" = whole numbers of that.
#include "terrain.h"
#include "../shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include <emmintrin.h>

namespace game {
const Matrix& worldOf(SceneNode* node) {
    if (!(node->state & kPlaceKnown)) call(::game::exe::fn::node::refreshWorld, node);
    return node->worldPlace;
}
namespace {
constexpr float kRaisedMetres = 60.0f, kRaisedValues = 255.0f;            // the raised layer: one byte for 0 ... 60 m

s32 cut(double v) { return _mm_cvttsd_si32(_mm_set_sd(v)); }              // towards 0, as the game; too large: 0x80000000
Vec3 toWorld(const Matrix& m, Vec3 p) { return m.pose().toWorld(p); }

// ---- world to grid
struct GridPlace { float x, z; };
float samplesPerMetre(const HeightField* f) { return 1.0f / f->spacing; }
GridPlace gridPlace(const HeightField* f, float x, float z) {
    const Vec3 corner = worldOf(f->node.get()).place.v;
    const double scale = samplesPerMetre(f);
    return {static_cast<float>((double{x} - corner.x - f->startX) * scale), static_cast<float>((double{z} - corner.z - f->startZ) * scale)};
}
GridPlace localGridPlace(const HeightField* f, float x, float z) {        // x, z relative to the node
    const double scale = samplesPerMetre(f);
    return {static_cast<float>((double{x} - f->startX) * scale), static_cast<float>((double{z} - f->startZ) * scale)};
}
s32* worldToSample(HeightField* f, s32* out, float x, float z) {
    const Vec3 corner = worldOf(f->node.get()).place.v;
    const double scale = samplesPerMetre(f);
    out[0] = cut((double{x} - corner.x - f->startX) * scale);
    out[1] = cut((double{z} - corner.z - f->startZ) * scale);
    return out;
}
float* gridToWorld(HeightField* f, float* out, float x, float z) {
    const Vec3 p = toWorld(worldOf(f->node.get()), {x * f->spacing + f->startX, 0, z * f->spacing + f->startZ});
    out[0] = p.x;
    out[1] = p.z;
    return out;
}
float* worldBounds(HeightField* f, float* out) {                          // the game leaves startX and startZ out of the far corner
    const Vec3 corner = worldOf(f->node.get()).place.v;
    const float v[] = {f->startX + corner.x, kNoGround, f->startZ + corner.z, corner.x + f->tileSize * static_cast<float>(f->columns), f->high, corner.z + f->tileSize * static_cast<float>(f->rows)};
    std::copy(std::begin(v), std::end(v), out);
    return out;
}

// ---- one sample
void splitSample(HeightField* f, s32* column, s32* row, s32* x, s32* z, s32 sampleX, s32 sampleZ) {
    const auto split = [](s32 sample, s32 tiles, s32& tile, s32& inside) {
        tile = sample >> kTileShift;
        inside = sample - tile * kCellsPerTile;
        if (tile >= tiles) { --tile; inside = kCellsPerTile; }            // the far edge belongs to the last tile
    };
    split(sampleX, f->columns, *column, *x);
    split(sampleZ, f->rows, *row, *z);
}
struct Sample { HeightTile* tile; s32 x, z; };
Sample findSample(HeightField* f, s32 x, s32 z) {                         // tile = none outside of the ground
    const u32 stack = cpu().esp;
    ExeFrame frame(20);
    if (x < 0 || x >= callVirtual<s32>(f, kWide)) return {};
    ExeFrame savedIndex(4);
    if (z < 0 || z >= callVirtual<s32>(f, kDeep)) return {};
    // The splitter writes the row over the first argument.
    auto& column = frameWord<s32>(stack, -12);
    auto& row = frameWord<s32>(stack, 4);
    auto& inX = frameWord<s32>(stack, -4);
    auto& inZ = frameWord<s32>(stack, -8);
    callVirtual(f, kSplit, {&column, &row, &inX, &inZ, x, z});
    return {f->tile(column, row), inX, inZ};
}
float heightOfSample(HeightField* f, s32 x, s32 z) {
    const Sample s = findSample(f, x, z);
    if (!s.tile) return kNoGround;
    float height = 0;
    callVirtual(s.tile->heights.get(), kSample, {&height, s.x, s.z});
    return worldOf(f->node.get()).place.v.y + height;
}
s32 inLayer(s32 v) { return std::clamp(v, 0, kCellsPerTile + 1); }        // one too many, as in the game
u32 layerValue(const ByteLayer* layer, s32 x, s32 z) { return layer->at(inLayer(x), inLayer(z)); }
float raisedBySample(HeightField* f, s32 x, s32 z) {
    const Sample s = findSample(f, x, z);
    return s.tile ? static_cast<float>(layerValue(reinterpret_cast<const ByteLayer*>(s.tile->heights.get()), s.x, s.z) / double{kRaisedValues} * kRaisedMetres) : 0.0f;
}
void raiseLayer(ByteLayer* layer, s32 x, s32 z, u32 value) {              // never lower
    u8& old = layer->at(std::min(std::max(x, 0), layer->width - 1), std::min(std::max(z, 0), layer->depth - 1));
    old = std::max(old, static_cast<u8>(value));
}
void raiseAt(HeightField* f, float x, float z, float metres) {            // x, z count from the corner of the first tile. The place of the node is left out, as in the game
    const u32 stack = cpu().esp;
    ExeFrame frame(20);
    const float scale = samplesPerMetre(f);
    const s32 wantedX = cut(x * scale), wantedZ = cut(z * scale);
    frameWord<float>(stack, -8) = scale;
    frameWord<float>(stack, 4) = z * scale;
    const s32 sampleX = std::min(std::max(wantedX, 0), callVirtual<s32>(f, kWide)), sampleZ = std::min(std::max(wantedZ, 0), callVirtual<s32>(f, kDeep));
    auto& column = frameWord<s32>(stack, -4);
    auto& row = frameWord<s32>(stack, -8);
    auto& inX = frameWord<s32>(stack, 8);
    auto& inZ = frameWord<s32>(stack, 4);
    callVirtual(f, kSplit, {&column, &row, &inX, &inZ, sampleX, sampleZ});
    const HeightTile* tile = f->tile(column, row);
    if (!tile) return;
    auto* layer = reinterpret_cast<ByteLayer*>(tile->heights.get());
    const u32 value = static_cast<u32>(cut(std::min(static_cast<float>(double{std::max(metres, 0.0f)} / kRaisedMetres * kRaisedValues), kRaisedValues)));
    for (const auto [dx, dz] : {std::pair{0, 0}, {1, 0}, {1, 1}, {0, 1}}) raiseLayer(layer, inX + dx, inZ + dz, value);
}

// ---- between the samples
template <int OF_SAMPLE> float between(HeightField* f, float x, float z) {
    const s32 column = cut(x), row = cut(z);
    const float partX = static_cast<float>(double{x} - column), partZ = static_cast<float>(double{z} - row);
    const auto sample = [f](s32 c, s32 r) { return double{callVirtualFloat(f, OF_SAMPLE, {c, r})}; };
    const double far1 = sample(column + 1, row + 1), far0 = sample(column, row + 1), near1 = sample(column + 1, row), near0 = sample(column, row);
    const float nearSide = static_cast<float>(near0 + (near1 - near0) * partX), farSide = static_cast<float>(far0 + (far1 - far0) * partX);
    return static_cast<float>(nearSide + (double{farSide} - nearSide) * partZ);
}
float heightAt(HeightField* f, float x, float z) {
    const GridPlace p = gridPlace(f, x, z);
    return callVirtualFloat(f, kHeightBetween, {p.x, p.z});
}
float raisedHeightAt(HeightField* f, float x, float z) {                  // with what stands on the ground
    const GridPlace p = gridPlace(f, x, z);
    const float raised = callVirtualFloat(f, kRaisedBetween, {p.x, p.z});
    return callVirtualFloat(f, kHeightBetween, {p.x, p.z}) + raised;
}
float localHeightAt(HeightField* f, float x, float z) {
    const GridPlace p = localGridPlace(f, x, z);
    return callVirtualFloat(f, kHeightBetween, {p.x, p.z});
}

// ---- slope
Vec3* normalOfSample(HeightField* f, Vec3* out, s32 x, s32 z) {           // samples and metres are mixed as in the game, which is right because only differences count
    const Vec3 at{static_cast<float>(x), callVirtualFloat(f, kHeightOfSample, {x, z}), static_cast<float>(z)};
    const Vec3 right{at.x + f->spacing, callVirtualFloat(f, kHeightOfSample, {x + 1, z}), at.z};
    const Vec3 ahead{at.x, callVirtualFloat(f, kHeightOfSample, {x, z + 1}), at.z + f->spacing};
    const Vec3 up = cross(ahead - at, right - at);
    const float size = length(up);
    *out = up * (size > 0 ? 1.0f / size : 0.0f);
    return out;
}
template <GridPlace (*PLACE)(const HeightField*, float, float)> Vec3* normalAt(HeightField* f, Vec3* out, float x, float z) {
    const GridPlace p = PLACE(f, x, z);
    callVirtual(f, kNormalOfSample, {out, cut(p.x), cut(p.z)});
    return out;
}

// ---- the whole ground
s32 tilesWide(HeightField* f) { return f->columns; }
s32 tilesDeep(HeightField* f) { return f->rows; }
s32 samplesWide(HeightField* f) { return f->columns ? f->columns * kCellsPerTile + 1 : 0; }
s32 samplesDeep(HeightField* f) { return f->rows ? f->rows * kCellsPerTile + 1 : 0; }
struct Limits { float low, high; };
constexpr Limits kBlockStart{100000.0f, -100000.0f}, kLandscapeStart{1e10f, kNoGround};
template <const Limits& START> void findRange(HeightField* f) {
    f->low = START.low;
    f->high = START.high;
    for (s32 i = 0; i < f->columns * f->rows; ++i) if (const HeightTile* tile = f->tiles.get()[i].get()) {
        f->low = std::min(f->low, tile->low);
        f->high = std::max(f->high, tile->high);
    }
}
void showTile(HeightTile* tile, u32 value) {
    constexpr int kShow = 20;
    callVirtual(tile->model.get(), kShow, {value, 1});
}
void showTiles(HeightField* f, u32 value) {                               // a missing tile is passed over, the game would crash
    for (s32 row = 0; row < f->rows; ++row) for (s32 column = 0; column < f->columns; ++column) if (HeightTile* tile = f->tile(column, row)) showTile(tile, value);
}

// ---- packed heights of a tile. The largest value means: no ground here
template <class V> constexpr V kNoValue = static_cast<V>(~V{});
template <class V> V& valueOf(const HeightBlock* b, s32 x, s32 z) { return x32::gp<V>(b->values)[b->columns * z + x]; }
template <class V> void blockSet(HeightBlock* b, float height, s32 x, s32 z) {
    valueOf<V>(b, x, z) = height <= kNoGround ? kNoValue<V> : static_cast<V>(cut((double{height} - b->base) * b->valuesPerMetre));
}
template <class V> float* blockSample(HeightBlock* b, float* out, s32 x, s32 z) {
    const V v = valueOf<V>(b, x, z);
    *out = v == kNoValue<V> ? kNoGround : static_cast<float>(v * double{b->step} + b->base);
    return out;
}
template <class V> void blockRead(HeightBlock* b, void* file) {
    b->base = callFloat(::game::exe::fn::scene::fileReadFloat, file);
    b->valuesPerMetre = callFloat(::game::exe::fn::scene::fileReadFloat, file);
    b->step = 1.0f / b->valuesPerMetre;
    for (s32 z = 0; z < b->rows; ++z) for (s32 x = 0; x < b->columns; ++x) {
        V v = 0;
        call(::game::exe::fn::scene::readBytes, file, {&v, sizeof v});
        valueOf<V>(b, x, z) = v;
    }
}
void blockRange(HeightBlock* b, float* low, float* high) {
    float first = 0;
    callVirtual(b, kSample, {&first, 0, 0});
    Limits limits{first, first};
    for (s32 x = 0; x < b->width; ++x) for (s32 z = 0; z < b->depth; ++z) {
        float v = 0;
        callVirtual(b, kSample, {&v, x, z});
        limits = {std::min(limits.low, v), std::max(limits.high, v)};
    }
    if (low) *low = limits.low;
    if (high) *high = limits.high;
}
void findTileRange(HeightTile* tile) {
    Limits limits{};
    callVirtual(tile->heights.get(), kRange, {&limits.low, &limits.high});
    tile->low = limits.low;
    tile->high = limits.high;
}

#define ROW(VA, NAME, ...) {VA, "scene_terrain", NAME, GAME_MEMBER((__VA_ARGS__))},
x32::Rep rows[] = {
    ROW(0xADA810, "worldToSample", worldToSample)
    ROW(0xADA0D0, "gridToWorld", gridToWorld)
    ROW(0xADA720, "worldBounds", worldBounds)
    ROW(0xADA890, "splitSample", splitSample)
    ROW(0xADB3A0, "heightOfSample", heightOfSample)
    ROW(0xADB1D0, "layerValue", layerValue)
    ROW(0xADB550, "raisedBySample", raisedBySample)
    ROW(0xADB160, "raiseLayer", raiseLayer)
    ROW(0xADB6F0, "raiseAt", raiseAt)
    ROW(0xADB480, "heightBetween", between<kHeightOfSample>)
    ROW(0xADB620, "raisedBetween", between<kRaisedBySample>)
    ROW(0xADA900, "heightAt", heightAt)
    ROW(0xADA990, "raisedHeightAt", raisedHeightAt)
    ROW(0xADA160, "localHeightAt", localHeightAt)
    ROW(0xADAA40, "normalOfSample", normalOfSample)
    ROW(0xADABA0, "normalAt", normalAt<gridPlace>)
    ROW(0xADA1C0, "localNormalAt", normalAt<localGridPlace>)
    ROW(0xADAC30, "tilesWide", tilesWide)
    ROW(0xADAC40, "tilesDeep", tilesDeep)
    ROW(0xADAC50, "samplesWide", samplesWide)
    ROW(0xADAC70, "samplesDeep", samplesDeep)
    ROW(0xADB280, "findRange", findRange<kBlockStart>)
    ROW(0xADBD00, "findRange", findRange<kLandscapeStart>)
    ROW(0xADEAD0, "showTile", showTile)
    ROW(0xADB230, "showTiles", showTiles)
    ROW(0xADC580, "blockSet", blockSet<u16>)
    ROW(0xADFA90, "blockSet", blockSet<u8>)
    ROW(0xADC5F0, "blockSample", blockSample<u16>)
    ROW(0xADFB80, "blockSample", blockSample<u8>)
    ROW(0xADC6C0, "blockRead", blockRead<u16>)
    ROW(0xADFBD0, "blockRead", blockRead<u8>)
    ROW(0xAED020, "blockRange", blockRange)
    ROW(0xADEB00, "findTileRange", findTileRange)
};
extern "C" const x32::Fn k3a_00ADAC30 = (GAME_MEMBER((tilesWide))); extern "C" void k3_00ADAC30(x32::Cpu& c) { k3a_00ADAC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADAC40 = (GAME_MEMBER((tilesDeep))); extern "C" void k3_00ADAC40(x32::Cpu& c) { k3a_00ADAC40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
