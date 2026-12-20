// heights.cpp - the height generator: small waves are drawn into one picture, then heights around the camera, then slopes; and the copy of the heights for the points of the grid.
#include "../shared/owners.h"
#include "ocean_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ocean {
namespace {
constexpr std::string_view kPassName = "X";

VertexStream* shownStream(HeightGenerator* self) { return self->streams[self->shown].get(); }
Texture* target(HeightGenerator* self, u32 number) { return self->targets[number].get(); }
void setWaveScale(HeightGenerator* self, const Vec3* scale) { self->waveScale = *scale; }
u32 sharp(u32 size) { return global<u32>(::game::exe::var::ocean::sharpness) * size; }
void setViewportSize(HeightGenerator* self, u32 width, u32 height) {
    const Size size{sharp(width), sharp(height)};
    call(::game::exe::fn::render::viewportSize, call(::game::exe::fn::render::viewport, self->heightCamera), {&size});
}

// ---- every frame
void copyField(HeightGenerator* self) {
    const WaveField& field = *self->field.get();
    std::copy_n(field.corners, 4, self->corners);
    self->fineness = field.size;
    float sum = 0;
    for (int i = 0; i < 6; ++i) sum += self->weights[i] = std::pow(field.unknown18, static_cast<float>(i));
    for (float& weight : self->weights) weight /= sum;
}
void lookDown(Camera* camera) {                                           // from very high, so that the picture is flat
    Matrix memory;
    const Vec3 eye{0, 100000, 0}, middle{0, 0, 0};
    call(::game::exe::fn::render::setProjection, camera, {call(::game::exe::fn::cameraInput::perspective, &memory, {1.57079637f, 1.0f, 1000.0f, 100000.0f})});
    call(::game::exe::fn::render::setView, camera, {callRegisters(::game::exe::fn::cameraInput::lookAt, &memory, &eye, {&middle, 0.0f, 0.0f, 1.0f})});
}
void render(HeightGenerator* self, Texture* waves, Camera* eye) {
    self->eye = placeOf(eye);
    copyField(self);
    setTexture(self->heightMaterial.get(), 0, waves);
    setTexture(self->heightMaterial.get(), 1, self->waves.get());
    self->shown = self->filled = 0;
    Camera *wavesCamera = self->wavesCamera.get(), *heightCamera = self->heightCamera.get();
    lookDown(wavesCamera);
    drawScene(self->wavesScene.get(), wavesCamera, self->wavesTargets.get(), kPassName);

    const Matrix toClip{{{2, 0, 0}, 0}, {{0, -2, 0}, 0}, {{0, 0, 1}, 0}, {{-1, 1, 0}, 1}};
    Matrix projection;
    call(::game::exe::fn::ship::multiplied, &self->field->projector, {&projection, &toClip});
    call(::game::exe::fn::render::setProjection, wavesCamera, {&projection});
    setPlace(wavesCamera, placeOf(eye));
    call(::game::exe::fn::render::setProjection, heightCamera, {call(::game::exe::fn::render::projection, eye)});
    call(::game::exe::fn::render::setView, heightCamera, {call(::game::exe::fn::cameraInput::viewOfCamera, eye)});
    drawScene(self->heightScene.get(), heightCamera, self->heightTargets.get(), kPassName);
    call(::game::exe::fn::render::setProjection, heightCamera, {&projection});
    setPlace(heightCamera, placeOf(eye));
    if (self->vertexHeights) {
        setTexture(self->vertexMaterial.get(), 0, self->targets[0].get());
        drawScene(self->vertexScene.get(), self->vertexCamera.get(), self->vertexTargets.get(), kPassName);
    }
    setTexture(self->blurMaterial.get(), 0, self->targets[0].get());
    drawScene(self->blurScene.get(), self->blurCamera.get(), self->blurTargets.get(), kPassName);
}
void readBack(HeightGenerator* self) {                                    // for cards whose vertex shaders cannot read a texture
    constexpr u32 kReadOnly = 0x10;
    call(::game::exe::fn::render::copyTarget, owners::renderer<Ref<Renderer>>().get(), {self->vertexSurface, self->copySurface});
    const LockedPixels from = self->copySurface->lock(kReadOnly);
    VertexStream* stream = shownStream(self);
    void* to = stream->lock(0, 0, 0);
    std::memcpy(to, from.pixels.get(), static_cast<size_t>(self->vertexHeights->height()) * static_cast<size_t>(from.pitch));
    stream->unlock();
    self->copySurface->unlock();
    std::swap(self->filled, self->shown);
}

// ---- life
void createStreams(HeightGenerator* self, u32 width, u32 height) {
    clearAll(self->streams[0], self->streams[1]);
    VertexLayout* format = owners::renderer<Ref<Renderer>>().get()->vertexFormat("oceanheightmap.mvfm");
    for (auto& stream : self->streams) adopt(stream, owners::renderer<Ref<Renderer>>().get()->vertexStream(width * height, 1, format));
    letGo(format);
}
void resize(HeightGenerator* self, u32 width, u32 height) {
    const u32 sharpness = global<u32>(::game::exe::var::ocean::sharpnessToo);
    for (auto& texture : self->targets) call(::game::exe::fn::render::setTextureSize, texture, {sharpness * width, sharpness * height});
    call(::game::exe::fn::render::setTextureSize, self->copy, {width, height});
    call(::game::exe::fn::render::setTextureSize, self->vertexHeights, {width, height});
    createStreams(self, width, height);
    setViewportSize(self, width, height);
}
HeightGenerator* constructBase(HeightGenerator* self, WaveField* field, u32 width, u32 height, const Vec4* look) {
    // 0xBA94F0 empties these and leaves the rest (the blur and vertex passes, the numbers) to fillPasses and the first frame
    for (auto* ref : {&self->wavesScene.address, &self->wavesCamera.address, &self->waves.address, &self->wavesSurface.address, &self->wavesTargets.address,
                      &self->blurScene.address, &self->blurTargets.address, &self->heightScene.address, &self->heightCamera.address, &self->heightModel.address,
                      &self->heightTargets.address, &self->vertexHeights.address, &self->vertexSurface.address, &self->vertexTargets.address, &self->copy.address,
                      &self->copySurface.address, &self->targets[0].address, &self->targets[1].address, &self->targetSurfaces[0].address,
                      &self->targetSurfaces[1].address, &self->streams[0].address, &self->streams[1].address, &self->field.address})
        *ref = 0;
    self->table = ::game::exe::vtable::HeightsBase;
    self->users = 1;
    setRef(self->field, field);
    self->look = *look;
    const Size sharpSize{sharp(width), sharp(height)}, size{width, height};
    Renderer* r = owners::renderer<Ref<Renderer>>().get();
    adopt(self->targets[0], r->texture(sharpSize, 1, kHalf4, kTarget));
    adopt(self->targets[1], r->texture(sharpSize, 1, kColour8, kTarget));
    adopt(self->vertexHeights, r->texture(size, 1, kHalf4, kTarget));
    adopt(self->vertexSurface, self->vertexHeights->surface(0));
    adopt(self->copy, r->texture(size, 1, kHalf4, kDynamic));
    adopt(self->copySurface, self->copy->surface(0));
    for (int i = 0; i < 2; ++i) adopt(self->targetSurfaces[i], self->targets[i]->surface(0));
    adopt(self->waves, r->texture({128, 128}, 1, kColour8, kTarget));
    adopt(self->wavesSurface, self->waves->surface(0));
    createStreams(self, width, height);
    call(::game::exe::fn::ocean::fillPasses, self, {width, height});
    return self;
}
HeightGenerator* construct(HeightGenerator* self, WaveField* field, u32 width, u32 height, const Vec4* look) {
    constructBase(self, field, width, height, look);
    self->table = ::game::exe::vtable::Heights;
    Surface* first = self->targetSurfaces[0].get();
    const u32 high = first->height();                                     // the exe asks the height first
    Surface* depth = owners::renderer<Ref<Renderer>>().get()->depth({first->width(), high}, kDepth24);
    const auto make = [&](Counted<FrameTargets>& place, Surface* colour) {
        place.address = addressOf(newTargets());
        setTargets(place.get(), colour, depth);
    };
    make(self->heightTargets, first);
    make(self->vertexTargets, self->vertexSurface.get());
    make(self->blurTargets, self->targetSurfaces[1].get());
    letGo(depth);
    return self;
}
HeightGenerator* create(WaveField* field, u32 width, u32 height, const Vec4* look) {
    return construct(static_cast<HeightGenerator*>(allocate(sizeof(HeightGenerator))), field, width, height, look);
}
void destruct(HeightGenerator* self) {
    self->table = ::game::exe::vtable::HeightsBase;
    clearAll(self->heightTargets, self->vertexTargets, self->blurTargets, self->wavesTargets);
    releaseNode(self->blurModel);
    self->blurScene.set(nullptr);
    releaseNode(self->blurCamera);
    self->vertexMaterial.set(nullptr);
    releaseNode(self->vertexModel);
    self->vertexScene.set(nullptr);
    releaseNode(self->vertexCamera);
    clearAll(self->blurMaterial, self->heightMaterial);
    clearAll(self->copySurface);
    self->copy.set(nullptr);
    releaseNode(self->heightModel);
    self->heightScene.set(nullptr);
    releaseNode(self->heightCamera);
    clearAll(self->streams[0], self->streams[1]);
    clearAll(self->targetSurfaces[0], self->targetSurfaces[1], self->vertexSurface);
    self->vertexHeights.set(nullptr);
    self->wavesSurface.set(nullptr);
    self->waves.set(nullptr);
    releaseNode(self->wavesCamera);
    self->wavesScene.set(nullptr);
    clearAll(self->targets[0], self->targets[1]);
    call(::game::exe::fn::counted::end, self);
}

x32::Rep rows[] = {
    {0xBA8EE0, "ocean_heights", "render", GAME_MEMBER(render)},
    {0xBB3CE0, "ocean_heights", "readBack", GAME_MEMBER(readBack)},
    {0xBB3DB0, "ocean_heights", "createStreams", GAME_MEMBER(createStreams)},
    {0xBB3EE0, "ocean_heights", "resize", GAME_MEMBER(resize)},
    {0xBA94F0, "ocean_heights", "constructBase", GAME_MEMBER(constructBase)},
    {0xBB3AB0, "ocean_heights", "construct", GAME_MEMBER(construct)},
    {0xBB3C60, "ocean_heights", "create", GAME_REGISTERS(create)},
    {0xBA71C0, "ocean_heights", "destruct", GAME_MEMBER(destruct)},
    {0xBA7080, "ocean_heights", "shownStream", GAME_MEMBER(shownStream)},
    {0xBA7090, "ocean_heights", "target", GAME_MEMBER(target)},
    {0xBA70F0, "ocean_heights", "setWaveScale", GAME_MEMBER(setWaveScale)},
    {0xBA7120, "ocean_heights", "setViewportSize", GAME_MEMBER(setViewportSize)},
};
extern "C" const x32::Fn k3a_00BB3C60 = GAME_REGISTERS(create); extern "C" void k3_00BB3C60(x32::Cpu& c) { k3a_00BB3C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA7080 = GAME_MEMBER(shownStream); extern "C" void k3_00BA7080(x32::Cpu& c) { k3a_00BA7080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA7090 = GAME_MEMBER(target); extern "C" void k3_00BA7090(x32::Cpu& c) { k3a_00BA7090(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace

void renderHeights(HeightGenerator* self, Texture* waves, Camera* eye) { render(self, waves, eye); }
}  // namespace game::ocean
