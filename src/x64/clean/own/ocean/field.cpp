// field.cpp - the sea of every frame: the waves at this moment, where the picture's corners meet the water, rings of splashes, the numbers the shaders read.
#include "ocean_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"

namespace game::ocean {
namespace {
enum SpectrumFunction { kAdvance = 2, kFrameEnds = 3, kRefreshPictures = 6 };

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
    const Size screen = renderer()->screen();
    const float x = 1 / static_cast<float>(screen.width), y = 1 / static_cast<float>(screen.height);
    for (int i = 0; i < 9; ++i) self->pixelSteps[i] = {static_cast<float>(i % 3 - 1) * x, static_cast<float>(i / 3 - 1) * y, 0, 0};
}
void computeProjections(WaveField* self) {                                // from the world into the pictures of what is above and below
    constexpr int kReflectionSize = 5;
    const auto toPicture = [](Camera* camera, u32 width, u32 height) {
        const Matrix half{{{0.5f, 0, 0}, 0}, {{0, -0.5f, 0}, 0}, {{0, 0, 1}, 0}, {{0.5f + 0.5f / static_cast<float>(width), 0.5f + 0.5f / static_cast<float>(height), 0}, 1}};
        Matrix result;
        call(::game::exe::fn::ship::multiplied, call(::game::exe::fn::planes::viewOfCamera, camera), {&result, &half});
        return result;
    };
    Size room;
    const Size reflection = *callVirtual<const Size*>(self, kReflectionSize, {&room}), screen = renderer()->screen();
    self->reflectionToPicture = toPicture(self->reflectionCamera.get(), reflection.width, reflection.width);
    self->refractionToPicture = toPicture(self->refractionCamera.get(), screen.width, screen.height);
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
    const float flat = self->heightScale * spectrum->smallHeight;
    self->waveScale = {flat, self->heightScale, flat};
    self->generator->waveScale = self->waveScale;
    renderHeights(self->generator.get(), self->heights.get(), camera);
    call(::game::exe::fn::ocean::reflections, self, {camera});
    self->sampleScale = self->waveScale.y;
    std::swap(self->heights.address, self->lastHeights.address);
    computeProjections(self);
    call(::game::exe::fn::ocean::useSmallPicture, global<Ref<void>>(::game::exe::var::ship::updateSubmarine), {self->isUnderWater});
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
void writeRing(const Ring& ring, RingPoint* points) {
    const float far = ring.radius / 0.5f, side = std::sqrt(far * far - ring.radius * ring.radius);       // a triangle with equal sides around the circle
    const Vec3 corners[3] = {{0, 0, far}, {side, 0, -ring.radius}, {-side, 0, -ring.radius}};
    const float strength = ring.left / ring.life * ring.strength;
    for (int i = 0; i < 3; ++i) points[i] = {ring.place + corners[i], ring.place, ring.radius, ring.bornAt, strength, ring.speed};
}

x32::Rep rows[] = {
    {0xBA0090, "ocean_field", "update", GAME_MEMBER(update)},
    {0xB9AB60, "ocean_field", "computeProjections", GAME_MEMBER(computeProjections)},
    {0xB9CA00, "ocean_field", "computeCorners", GAME_MEMBER(computeCorners)},
    {0xB9CB80, "ocean_field", "updateRings", GAME_MEMBER(updateRings)},
    {0xB9E3F0, "ocean_field", "addRing", GAME_MEMBER(addRing)},
    {0xB9E4A0, "ocean_field", "removeRing", GAME_MEMBER(removeRing)},
    {0x78C890, "ocean_field", "sampleHeight", GAME_MEMBER(sampleHeight)},
};
extern "C" const x32::Fn k3a_0078C890 = GAME_MEMBER(sampleHeight); extern "C" void k3_0078C890(x32::Cpu& c) { k3a_0078C890(c); }   // K3 direct target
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
    VertexStream* stream = model->geometry->streams[0].get();
    auto* points = static_cast<RingPoint*>(stream->lock(3 * count, 0, 0));
    for (const Ref<Ring>& ring : self->rings) {
        writeRing(*ring.get(), points);
        points += 3;
    }
    stream->unlock();
    Section* section = sectionOf(model);
    section->primitiveCount = count;
    section->vertexCount = 3 * count;
}
}  // namespace game::ocean
