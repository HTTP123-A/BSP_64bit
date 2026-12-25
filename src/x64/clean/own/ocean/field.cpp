// field.cpp - the sea of every frame: the waves at this moment, where the picture's corners meet the water, rings of splashes, the numbers the shaders read.
#include "own/shared/mission_end.h"
#include "../shared/owners.h"
#include "ocean_types.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"
#include "sea_state.h"
#include <chrono>
#include <cstdint>
namespace x32 { void glog(const char* format, ...); }

namespace ultra { int IniInt(const char*, const char*, int); void Log(const char*, ...); }

namespace game::ocean {
namespace {
enum SpectrumFunction { kAdvance = 2, kFrameEnds = 3, kRefreshPictures = 6 };

// ---- [ocean] sea_match=1 (F2, docs/proposals/sea_state_f2.md step 3; needs [heel] sea=1): the picture is pulled towards F1's Hs within 0.5..2 of
// its own look, and the ships move by the Hs it then shows (sea_state.h feltOf).
// The spread of the 64 x 64 heights is averaged over about 256 frames (the sea of a fixed seed breathes by about 15 %); the match scales the
// field's waveScale, which is the same as the spectrum amplitude times its square, for the picture and for the heights ships and planes read.
struct PictureMatch { float spread = 0.0f, heightScale = 0.0f, hs = 0.0f; int frames = 0; float scale = 1.0f; };
PictureMatch match;
const ::game::mission_end::Registered kSeaEnd("sea state", nullptr, +[] {
    match = {};
    sea_state::isKnown.store(false);
    sea_state::shipsHs.store(0.0f);
    sea_state::tellShownSea(0.0f);
});
bool isMatchOn() { static const bool on = ::ultra::IniInt("ocean", "sea_match", 0) != 0; return on; }
float matchedScale(PictureMatch& m, const Spectrum* spectrum, float heightScale) {
    const float hs = sea_state::shipsHs.load(std::memory_order_relaxed);
    if (heightScale != m.heightScale || hs != m.hs) { m = {0.0f, heightScale, hs, 0, m.scale}; sea_state::tellShownSea(0.0f); }   // a new sea: count again
    const float spread = sea_state::spreadOf(&spectrum->height.begin()->real, std::min(spectrum->height.size(), kCells), 2);
    if (!(spread > 0.0f) || !(hs > 0.0f)) return m.scale;
    const bool isFirstFull = m.frames == 255;                              // told once per sea, when the average is full
    m.frames = std::min(m.frames + 1, 256);
    m.spread += (spread - m.spread) / static_cast<float>(m.frames);
    const float seen = sea_state::hsSeenOf(m.spread, heightScale), scale = sea_state::pictureMatch(seen, hs);
    sea_state::tellShownSea(seen * scale);                                 // the ships feel what the picture shows (heel.cpp feltOf)
    if (isFirstFull) ::ultra::Log("ocean: sea_match Hs seen %.2f m, Hs of F1 %.2f m, picture x %.2f shows (and the ships feel) %.2f m", seen, hs, scale, seen * scale);
    m.scale = scale;
    return scale;
}

// ---- the grid is drawn a second time, into the height picture: same points, other material
void shareGrid(const Model* grid, Model* heightModel) {
    Section *from = sectionOf(const_cast<Model*>(grid)), *to = sectionOf(heightModel);
    call(::game::exe::fn::render::clearStreams, to);
    call(::game::exe::fn::render::setLayout, to, {from->layout});
    for (u32 i = 0; i < from->streamCount; ++i) {
        call(::game::exe::fn::menu::setCorners, heightModel->geometry, {i, from->streams[i]});
        call(::game::exe::fn::render::addStream, to, {from->streams[i]});
    }
    call(::game::exe::fn::menu::setNumbers, heightModel->geometry, {grid->geometry->indexes});
    to->primitive = from->primitive;
    to->baseVertex = from->baseVertex;
    to->vertexCount = from->vertexCount;
    to->firstIndex = from->firstIndex;
    to->primitiveCount = from->primitiveCount;
}
void tellShaders(WaveField* self) {
    Material* heights = sectionOf(self->heightModel.get())->material.get();
    constexpr std::string_view kCorners[4] = {"cCorner0", "cCorner1", "cCorner2", "cCorner3"};
    for (int i = 0; i < 4; ++i) setValues(heights, kCorners[i], &self->corners[i]);
    if (!self->foamModel) return;
    Material* foam = sectionOf(self->foamModel.get())->material.get();
    setValue(foam, "cWaveScale", self->waveScale);
    setValues(foam, "cFoamData", &self->foamData);
    setValues(foam, "cFoamData1", &self->foamData1);
    setValue(foam, "cFunnyMatrix", self->projector);
    setTexture(foam, 2, self->generator->targets[0].get());
}
void moveSmallWaves(WaveField* self) {
    const float now = global<float>(::game::exe::var::ocean::now);
    const float speeds[3] = {self->layerSpeed.x, self->layerSpeed.y, self->layerSpeed.z}, scales[3] = {self->layerScale.x, self->layerScale.y, self->layerScale.z};
    for (int i = 0; i < 3; ++i) self->scroll[i] = {speeds[i] * self->wind.x * now * scales[i], speeds[i] * self->wind.y * now * scales[i]};
}
void computePixelSteps(WaveField* self) {                                 // the eight neighbours of a pixel and itself
    const Size screen = owners::renderer<Ref<Renderer>>().get()->screen();
    const float x = 1 / static_cast<float>(screen.width), y = 1 / static_cast<float>(screen.height);
    for (int i = 0; i < 9; ++i) self->pixelSteps[i] = {static_cast<float>(i % 3 - 1) * x, static_cast<float>(i / 3 - 1) * y, 0, 0};
}
// B9AB60: the exe's frame is 152 bytes of locals and the saved esi. The size asked of the field (entry - 152), the matrix that moves the
// clip space into the picture (entry - 144) and its product with the camera's view (entry - 64) lie in it, where the callees get them
constexpr u32 kProjectionsFrame = 156;
constexpr s32 kFieldSize = -152, kHalfMatrix = -144, kScreenHeightSize = -80, kPictureMatrix = -64;
void computeProjections(WaveField* self) {                                // from the world into the pictures of what is above and below
    constexpr int kReflectionSize = 5, kScreenSize = 32;
    const u32 entry = cpu().esp;
    ExeFrame frame(kProjectionsFrame);
    const auto toPicture = [entry](Camera* camera, u32 width, u32 height) {
        Matrix& half = frameWord<Matrix>(entry, kHalfMatrix);
        half = Matrix{{{0.5f, 0, 0}, 0}, {{0, -0.5f, 0}, 0}, {{0, 0, 1}, 0}, {{0.5f + 0.5f / static_cast<float>(width), 0.5f + 0.5f / static_cast<float>(height), 0}, 1}};
        Matrix& result = frameWord<Matrix>(entry, kPictureMatrix);
        call(::game::exe::fn::ship::multiplied, call(::game::exe::fn::planes::viewOfCamera, camera), {&result, &half});
        return result;
    };
    const Size reflection = *callVirtual<const Size*>(self, kReflectionSize, {&frameWord<Size>(entry, kFieldSize)});
    self->reflectionToPicture = toPicture(self->reflectionCamera.get(), reflection.width, reflection.width);
    const u32 width = callVirtual<const Size*>(owners::renderer<Ref<Renderer>>().get(), kScreenSize, {&frameWord<Size>(entry, kFieldSize)})->width;   // the exe asks twice: the width, then the height
    const u32 height = callVirtual<const Size*>(owners::renderer<Ref<Renderer>>().get(), kScreenSize, {&frameWord<Size>(entry, kScreenHeightSize)})->height;
    self->refractionToPicture = toPicture(self->refractionCamera.get(), width, height);
    const FoamLook& foam = self->foam;
    self->look = {self->unknown40C, self->unknown40C, self->unknown40C, 1};
    self->foamData = {1 / foam.sizeX, foam.unknown94, 1 / foam.sizeZ, 1};
    self->foamData1 = {foam.unknown88, foam.unknown90, self->windAngle, 1 / foam.unknown8C};
    self->lightning = global<float>(::game::exe::var::ocean::lightning);
}

void update(WaveField* self, Camera* camera, float time) {
    global<float>(::game::exe::var::ocean::now) = 10 * time;
    Spectrum* spectrum = self->spectrum.get();
    callVirtual(spectrum, kAdvance, {time * self->speed});
    callVirtual(spectrum, kRefreshPictures);
    shareGrid(self->grid.get(), self->heightModel.get());
    tellShaders(self);
    call(::game::exe::fn::render::farCorners, 0, {camera, self->farCorners});
    moveSmallWaves(self);
    computePixelSteps(self);
    for (const Floating& f : self->floating) callVirtual(f.node.get(), 13, {&worldOf(f.owner.get())});
    call(::game::exe::fn::ocean::projector, self, {camera});
    computeCorners(self);
    updateRings(self);
    const float heightScale = isMatchOn() && spectrum->height.size() >= kCells ? self->heightScale * matchedScale(match, spectrum, self->heightScale) : self->heightScale;
    const float flat = heightScale * spectrum->smallHeight;
    self->waveScale = {flat, heightScale, flat};
    self->generator->waveScale = self->waveScale;
    renderHeights(self->generator.get(), self->heights.get(), camera);
    call(::game::exe::fn::ocean::reflections, self, {camera});
    self->sampleScale = self->waveScale.y;
    std::swap(self->heights.address, self->lastHeights.address);
    computeProjections(self);
    call(::game::exe::fn::ocean::useSmallPicture, owners::renderService<Ref<void>>(), {self->isUnderWater});
    callVirtual(spectrum, kFrameEnds, {time});
}

// ---- rings: one large triangle each, the shader draws the wave inside
struct RingPoint { Vec3 place, centre; float radius, bornAt, strength, speed; };
static_assert(sizeof(RingPoint) == 0x28);
Ring* addRing(WaveField* self, const Vec3* place, float radius, float strength, float speed) {
    constexpr u32 kMostRings = 1024;                                      // the points are made for so many
    constexpr float kWaveLength = 6.28318548f;
    if (static_cast<u32>(self->rings.count) >= kMostRings) return nullptr;
    auto* ring = static_cast<Ring*>(allocate(sizeof(Ring)));
    const float life = (radius - kWaveLength) / speed;
    *ring = {*place, radius, strength, speed, global<float>(::game::exe::var::ocean::now), life, life};
    self->rings.append({addressOf(ring)});
    return ring;
}
void removeRing(WaveField* self, Ring* ring) {
    for (s32 i = 0; i < self->rings.count; ++i)
        if (self->rings[i].get() == ring) { self->rings.removeUnordered(i); break; }
    release(ring);
}
void writeRings(const Array<Ref<Ring>>& rings, RingPoint* points) {
    for (s32 i = 0; i < rings.count; i += 4) {
        const s32 n = std::min(4, rings.count - i);
        const Ring* batch[4];
        for (s32 j = 0; j < 4; ++j) batch[j] = rings[i + (j < n ? j : 0)].get();
        const auto load = [&](float Ring::*field) {
            return _mm_set_ps(batch[3]->*field, batch[2]->*field, batch[1]->*field, batch[0]->*field);
        };
        const __m128 radius = load(&Ring::radius), far = _mm_add_ps(radius, radius);
        float sides[4], strengths[4];
        _mm_storeu_ps(sides, _mm_sqrt_ps(_mm_sub_ps(_mm_mul_ps(far, far), _mm_mul_ps(radius, radius))));
        _mm_storeu_ps(strengths, _mm_mul_ps(_mm_div_ps(load(&Ring::left), load(&Ring::life)), load(&Ring::strength)));
        for (s32 j = 0; j < n; ++j) {
            const Ring& ring = *batch[j];
            const Vec3 centre = ring.place;
            const float back = centre.z + -ring.radius;                        // as place + corner in the exe: the same bits for -0 and NaN
            const auto emit = [&](float x, float z) {
                *points++ = {{x, centre.y + 0.0f, z}, centre, ring.radius, ring.bornAt, strengths[j], ring.speed};
            };
            emit(centre.x + 0.0f, centre.z + ring.radius * 2);
            emit(centre.x + sides[j], back);
            emit(centre.x + -sides[j], back);
        }
    }
}

// what the rings cost: one line every 3600 frames with rings (guest64.log "ocean rings:"), for [perf] A/B flights (mt2 4b79d2305: the counter
// only; its parallel fill never ran and stays out)
struct RingCost { std::uint64_t frames, rings, most; double fill, whole; };
RingCost ringCost;
double ringClock() { return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
void countRings(u32 count, double fill, double whole) {
    RingCost& c = ringCost;
    ++c.frames; c.rings += count; c.most = std::max<std::uint64_t>(c.most, count); c.fill += fill; c.whole += whole;
    if (c.frames % 3600) return;
    x32::glog("ocean rings: %llu frames, %.1f rings a frame (most %llu), fill %.1f us, update %.1f us a frame",
              c.frames, c.rings / double(c.frames), c.most, c.fill / c.frames, c.whole / c.frames);
    c = {};
}

// ---- where a line meets the waves (a shell or a depth charge that falls in): the line is halved until its piece is at most 1 m long.
// The two ends come by value; the exe works on them where they lie on the stack. The heights are asked at (x, y) of the middle, not
// (x, z): kept as the exe does it.
struct WaterOfWorld { u8 unknown00[0xA8]; Ref<WaveField> field; };
static_assert(offsetof(WaterOfWorld, field) == 0xA8);
// 78D1B0
Vec3* meetWave(WaterOfWorld* self, Vec3* out, float, float, float, float, float, float) {
    const u32 ends = ::game::cpu().esp + 8;
    Vec3& from = global<Vec3>(ends);
    Vec3& to = global<Vec3>(ends + sizeof(Vec3));
    Vec3 middle = (from + to) * 0.5f;
    const float rise = to.y - from.y;
    if (std::fabs(rise) > 0.01) {
        Vec3 line{to.x - from.x, rise, to.z - from.z};
        float length = callFloat(::game::exe::fn::math::length, &line);
        if (length > 1.0f) {
            bool aboveLast = false;
            do {
                const double height = callFloat(::game::exe::fn::ocean::BSP_OceanWaveField_SampleHeight, self->field, {middle.x, middle.y});
                const double damping = callFloat(::game::exe::fn::ocean::BSP_OceanWaveField_CoverageMask, self->field, {middle.x, middle.y});
                const float wave = static_cast<float>(damping * height);
                aboveLast = middle.y > wave;
                (aboveLast ? from : to) = middle;
                middle = (from + to) * 0.5f;
                length = static_cast<float>(0.5 * length);
            } while (length > 1.0f);
            if (aboveLast) { *out = to; return out; }
        }
    }
    *out = middle;
    return out;
}

x32::Rep rows[] = {
    {0xBA0090, "ocean_field", "update", GAME_MEMBER(update)},
    {0xB9AB60, "ocean_field", "computeProjections", GAME_MEMBER(computeProjections)},
    {0xB9CA00, "ocean_field", "computeCorners", GAME_MEMBER(computeCorners)},
    {0xB9CB80, "ocean_field", "updateRings", GAME_MEMBER(updateRings)},
    {0xB9E3F0, "ocean_field", "addRing", GAME_MEMBER(addRing)},
    {0xB9E4A0, "ocean_field", "removeRing", GAME_MEMBER(removeRing)},
    {0x78C890, "ocean_field", "sampleHeight", GAME_MEMBER(sampleHeight)},
    {0x78D1B0, "ocean_field", "meetWave", GAME_MEMBER(meetWave)},
};
extern "C" const x32::Fn k3a_0078C890 = GAME_MEMBER(sampleHeight); extern "C" void k3_0078C890(x32::Cpu& c) { k3a_0078C890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078D1B0 = GAME_MEMBER(meetWave); extern "C" void k3_0078D1B0(x32::Cpu& c) { k3a_0078D1B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace

void computeCorners(WaveField* self) {
    for (int i = 0; i < 4; ++i) {
        Vec4 corner;
        call(::game::exe::fn::ocean::rayToSea, 0, {&corner, static_cast<float>(i & 1), static_cast<float>(i >> 1), &self->clipToWorld});
        self->corners[i] = {corner.x, 0, corner.z, corner.w};
    }
}
void updateRings(WaveField* self) {
    Model* model = self->ringModel.get();
    const u32 count = static_cast<u32>(self->rings.count);
    if (count == 0) { show(model, false); return; }
    const Sphere everywhere{{0, 0, 0}, 1.0e10f};
    call(::game::exe::fn::render::modelBounds, model, {&everywhere});
    setScene(model, self->generator->heightScene.get());
    setPlace(model, Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}}));
    show(model, true);
    const double start = ringClock();
    VertexStream* stream = model->geometry->streams[0].get();
    auto* points = static_cast<RingPoint*>(stream->lock(3 * count, 0, 0));
    const double filling = ringClock();
    writeRings(self->rings, points);
    const double filled = ringClock();
    stream->unlock();
    Section* section = sectionOf(model);
    section->primitiveCount = count;
    section->vertexCount = 3 * count;
    countRings(count, filled - filling, ringClock() - start);
}
}  // namespace game::ocean
