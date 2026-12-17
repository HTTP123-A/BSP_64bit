// field_life.cpp - making and ending the sea: its grid of points, cameras and pictures; the copy of the heights in the graphics card.
#include "ocean_types.h"
#include "../exe/addresses.h"
#include "../shared/retired_watch.h"

namespace game::ocean {
namespace {

// ---- step 2 pilot: the one piece of state only the making of the sea keeps. The wave field itself stays in the exe's memory while other
// parts of the game (14 generated functions, the height generator) still read and write it, so it cannot move yet.
s32 askedQuality = 0;                                                     // the quality last asked for: was the exe's global E130BC, which nothing ever read
const bool retiredQuality = retire(::game::exe::var::ocean::quality, 4, "ocean::quality");

// ---- the grid: places 0 ... 1 of the screen, one strip that runs to and fro
void writePoints(Vec2* point, Size size) {
    const float stepX = 1 / static_cast<float>(size.width - 1), stepY = 1 / static_cast<float>(size.height - 1);
    float y = 0;
    for (u32 row = 0; row < size.height; ++row, y += stepY) {
        float x = 0;
        for (u32 column = 0; column < size.width; ++column, x += stepX) *point++ = {x, y};
    }
}
u32 writeStrip(u16* index, Size size) {                                   // answers the number of points in it
    const u16* const first = index;
    const s32 width = static_cast<s32>(size.width);
    s32 step = 1;
    for (u32 row = 1; row < size.height; ++row, step = -step) {
        const s32 upper = static_cast<s32>(row - 1) * width, lower = upper + width;
        s32 column = step > 0 ? 0 : width - 1;
        for (; column >= 0 && column < width; column += step) {
            *index++ = static_cast<u16>(upper + column);
            *index++ = static_cast<u16>(lower + column);
        }
        *index++ = static_cast<u16>(upper + column - step);               // once more, so that the strip turns without a visible triangle
    }
    return static_cast<u32>(index - first);
}
void build(WaveField* self) { buildGrid(self); }
void setQuality(WaveField* self, s32 quality) {
    constexpr int kResize = 3;
    askedQuality = quality;
    self->gridSize = self->isSimple ? Size{32, 32} : Size{128, 256};
    callVirtual(self->generator.get(), kResize, {self->gridSize.width, self->gridSize.height});
    build(self);
}

// ---- the heights as a texture with four small floats per point: shift x, depth, shift z, depth
// BA5030 as the exe: height asked before width; the walk scales the row by the height and wraps row and column at the two sizes
// (the same as a plain walk for the square texture the game makes); the column runs on from row to row; each value goes straight to the pixels.
void uploadHeights(WaveField* self) {
    struct SmallFloats { u16 value[4]; };
    u32 height = self->heights->height(), width = self->heights->width();
    for (u32 level = 0; level < self->heights->levels; ++level, height >>= 1, width >>= 1) {
        const LockedPixels locked = self->heights->lock(level);
        auto* out = reinterpret_cast<SmallFloats*>(locked.pixels.get());
        const Cell* cell = self->levels[static_cast<s32>(level)].cells.get();
        u32 column = 0;
        for (u32 row = 0, rows = height; rows != 0; --rows, row = (row + 1) & (width - 1)) {
            for (u32 columns = width; columns != 0; --columns, ++cell, column = (column + 1) & (height - 1)) {
                const float values[4] = {cell->shiftX, cell->depth, cell->shiftZ, cell->depth};
                call(::game::exe::fn::effects::toHalf, 0, {&out[row * height + column], values, 4});
            }
        }
        self->heights->unlock(level);
    }
}
Vec2* sampleSlopeOf(WaveField* self, Vec2* out, float x, float z) { *out = sampleSlope(*self, x, z); return out; }
s32 nothing(void*, u32, u32, u32) { return 0; }

// ---- life
void targetsFor(FrameTargets* targets, Texture* picture, Surface* depth) {
    Surface* colour = picture->surface(0);
    setTargets(targets, colour, depth);
    letGo(colour);
}
void makeShadowCamera(WaveField* self) {
    constexpr u32 kAll = 7;
    adopt(self->shadow, renderer()->texture({1024, 1024}, 1, kColour8, kTarget));
    setRef(self->shadowCamera, newCamera("OceanShadowRenderCamera"));
    call(::game::exe::fn::render::clearFlags, self->shadowCamera, {kAll});
    call(::game::exe::fn::render::clearColour, self->shadowCamera, {0});
    Viewport* viewport = newViewport();
    call(::game::exe::fn::render::setViewport, self->shadowCamera, {viewport});
    const Size size{self->shadow->width(), self->shadow->height()};
    call(::game::exe::fn::render::viewportSize, viewport, {&size});
    letGo(viewport);
    Surface* depth = renderer()->depth(size, kDepth24);
    self->shadowTargets.address = addressOf(newTargets());
    targetsFor(self->shadowTargets.get(), self->shadow.get(), depth);
    letGo(depth);
}
WaveField* construct(WaveField* self, Scene* scene, bool isSimple) {
    call(::game::exe::fn::ocean::fieldBase, self, {scene});
    self->isSimple = isSimple;
    self->table = ::game::exe::vtable::FieldLife;
    self->watched.table = ::game::exe::vtable::FieldLifeWatched;
    const Size size{512, 512};
    call(::game::exe::fn::ocean::createPictures, self, {global<u8>(::game::exe::var::ocean::hasHalfFloats) != 0 ? kHalf4 : kColour8, &size});
    call(::game::exe::fn::ocean::fieldPictures, self);
    makeShadowCamera(self);
    targetsFor(self->reflectionTargets.get(), self->reflection.get(), self->depth.get());
    targetsFor(self->refractionTargets.get(), self->refraction.get(), self->depth.get());
    return self;
}
WaveField* create(Scene* scene, bool isSimple) { return construct(static_cast<WaveField*>(allocate(sizeof(WaveField))), scene, isSimple); }
void destruct(WaveField* self) {
    self->table = ::game::exe::vtable::FieldLifeBase;
    self->watched.table = ::game::exe::vtable::FieldLifeBaseWatched;
    self->unknown610.set(nullptr);
    self->spectrum.set(nullptr);
    releaseNodes(self->unknown600, self->ringModel, self->heightModel);
    clearAll(self->unknown4E8, self->unknown4F0);
    clearAll(self->reflectionTargets, self->refractionTargets, self->shadowTargets);
    releaseNode(self->shadowCamera);
    self->unknownF0.set(nullptr);
    releaseNodes(self->grid, self->foamModel);
    self->refractionScene.set(nullptr);
    call(::game::exe::fn::menu::setOwner, self->aboveMaterial, {0, 0});
    call(::game::exe::fn::menu::setOwner, self->underMaterial, {0, 0});
    clearAll(self->aboveMaterial, self->underMaterial);
    self->gridPoints.set(nullptr);
    self->gridLayout.set(nullptr);
    clearAll(self->heights, self->lastHeights);
    releaseNodes(self->reflectionCamera, self->refractionCamera);
    self->reflectionScene.set(nullptr);
    self->underWaterFog.set(nullptr);
    self->generator.set(nullptr);
    self->depth.set(nullptr);
    clearAll(self->shadow, self->reflection, self->refraction);
    self->scene.set(nullptr);
    self->coverage.destroy();
    self->floating.destroy();
    self->terrains.destroy();
    self->rings.destroy();
    self->levels.destroy();
    self->unknown27C.destroy();
    self->foam.secondTexture.destroy();
    self->foam.texture.destroy();
    call(::game::exe::fn::render::endLinked, &self->watched);
}

x32::Rep rows[] = {
    {0xBA5240, "ocean_life", "buildGrid", GAME_MEMBER(build)},
    {0xBA6BD0, "ocean_life", "setQuality", GAME_MEMBER(setQuality)},
    {0xBA5030, "ocean_life", "uploadHeights", GAME_MEMBER(uploadHeights)},
    {0xBA2B50, "ocean_life", "sampleSlope", GAME_MEMBER(sampleSlopeOf)},
    {0xBA2470, "ocean_life", "nothing", GAME_MEMBER(nothing)},
    {0xBA6C40, "ocean_life", "construct", GAME_MEMBER(construct)},
    {0xBA6FB0, "ocean_life", "create", GAME_REGISTERS(create)},
    {0xBA24B0, "ocean_life", "destruct", GAME_MEMBER(destruct)},
    {0xB9A330, "ocean_life", "forgetQuality", GAME_STDCALL(forgetQuality)},
};
const bool installed = install(rows);
}  // namespace

void forgetQuality() { askedQuality = 0; }

void buildGrid(WaveField* self) {
    Geometry* geometry = self->grid->geometry.get();
    call(::game::exe::fn::mesh::forgetSections, geometry);
    call(::game::exe::fn::menu::setNumbers, geometry, {0});
    self->gridPoints.set(nullptr);
    const Size size = self->gridSize;
    const u32 count = size.width * size.height;

    VertexLayout* format = renderer()->vertexFormat("projocean.mvfm");
    adopt(self->gridPoints, renderer()->vertexStream(count, 1, format));
    letGo(format);
    writePoints(static_cast<Vec2*>(self->gridPoints->lock(count, 0, 0)), size);   // straight into the buffer: for odd sizes the exe writes past it, too
    self->gridPoints->unlock();
    IndexStream* strip = renderer()->indexStream(2 * count, 1, kIndex16);
    const u32 length = writeStrip(strip->lock(), size);
    strip->unlock();
    call(::game::exe::fn::menu::setNumbers, geometry, {strip});
    Section* section = newSection();
    section->primitive = kTriangleStrip;
    section->baseVertex = section->firstIndex = 0;
    section->vertexCount = count;
    section->primitiveCount = length - 2;
    call(::game::exe::fn::section::setMaterial, section, {self->aboveMaterial});
    call(::game::exe::fn::render::addStream, section, {self->gridPoints});
    call(::game::exe::fn::render::addStream, section, {self->generator->streams[self->generator->shown]});
    call(::game::exe::fn::render::setLayout, section, {self->gridLayout});
    call(::game::exe::fn::menu::appendSection, geometry, {section});
    letGo(section);
    letGo(strip);
}
}  // namespace game::ocean
extern "C" const x32::Fn k3a_00BA5240 = GAME_MEMBER((game::ocean::build)); extern "C" void k3_00BA5240(x32::Cpu& c) { k3a_00BA5240(c); }   // K3 direct target (17/12 lane B: lost in the b1067 merge of laneE7 6d8c4d9bc - both sides had removed the other's copy)
