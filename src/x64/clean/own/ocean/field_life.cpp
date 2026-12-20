// field_life.cpp - OceanLife: making and ending the sea (its grid of points, its shadow camera and pictures), and the copy of the heights in the graphics card.
// Native 64-bit code (ocean_life.h): no address of the exe, no call by address, no pointer field of 32 bits; tools/checks/native64_done.tsv keeps it so.
#include "../shared/owners.h"
#include "ocean_life.h"

namespace game::ocean {
namespace {
// the last word of the owner about an object of the game: its place is empty before the object hears of it, as in the game's Counted::set
template <class T> void endUse(T*& held) {
    T* last = held;
    held = nullptr;
    letGo(last);
}
void targetsFor(FrameTargets* targets, Texture* picture, Surface* depth) {
    Surface* colour = picture->surface(0);
    setTargets(targets, colour, depth);
    letGo(colour);
}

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
}  // namespace

void OceanLife::buildGrid() {
    Geometry* geometry = shell->grid->geometry.get();
    bridge::forgetSections(geometry);
    bridge::setNumbers(geometry, nullptr);
    endUse(gridPoints);
    const Size size = shell->gridSize;
    const u32 count = size.width * size.height;

    VertexLayout* format = owners::renderer<Ref<Renderer>>().get()->vertexFormat("projocean.mvfm");
    gridPoints = owners::renderer<Ref<Renderer>>().get()->vertexStream(count, 1, format);
    letGo(format);
    writePoints(static_cast<Vec2*>(gridPoints->lock(count, 0, 0)), size);   // straight into the buffer: for odd sizes the exe writes past it, too
    gridPoints->unlock();
    IndexStream* strip = owners::renderer<Ref<Renderer>>().get()->indexStream(2 * count, 1, kIndex16);
    const u32 length = writeStrip(strip->lock(), size);
    strip->unlock();
    bridge::setNumbers(geometry, strip);
    Section* section = newSection();
    section->primitive = kTriangleStrip;
    section->baseVertex = section->firstIndex = 0;
    section->vertexCount = count;
    section->primitiveCount = length - 2;
    bridge::setMaterial(section, shell->aboveMaterial.get());
    bridge::addStream(section, gridPoints);
    bridge::addStream(section, shell->generator->streams[shell->generator->shown].get());
    bridge::setLayout(section, shell->gridLayout.get());
    bridge::appendSection(geometry, section);
    letGo(section);
    letGo(strip);
}

void OceanLife::setQuality(s32 quality) {
    settings().askedQuality = quality;
    shell->gridSize = shell->isSimple ? Size{32, 32} : Size{128, 256};
    bridge::resizeGenerator(shell->generator.get(), shell->gridSize);
    buildGrid();
}

// ---- the heights as a texture with four small floats per point: shift x, depth, shift z, depth
// BA5030 as the exe: height asked before width; the walk scales the row by the height and wraps row and column at the two sizes
// (the same as a plain walk for the square texture the game makes); the column runs on from row to row; each value goes straight to the pixels.
void OceanLife::uploadHeights() {
    struct SmallFloats { u16 value[4]; };
    u32 height = shell->heights->height(), width = shell->heights->width();
    for (u32 level = 0; level < shell->heights->levels; ++level, height >>= 1, width >>= 1) {
        const LockedPixels locked = shell->heights->lock(level);
        auto* out = reinterpret_cast<SmallFloats*>(locked.pixels.get());
        const Cell* cell = shell->levels[static_cast<s32>(level)].cells.get();
        u32 column = 0;
        for (u32 row = 0, rows = height; rows != 0; --rows, row = (row + 1) & (width - 1)) {
            for (u32 columns = width; columns != 0; --columns, ++cell, column = (column + 1) & (height - 1)) {
                const float values[4] = {cell->shiftX, cell->depth, cell->shiftZ, cell->depth};
                bridge::toHalf(out[row * height + column].value, values, 4);
            }
        }
        shell->heights->unlock(level);
    }
}

// ---- life
void OceanLife::makeShadowCamera() {
    constexpr u32 kAll = 7;
    shadow = owners::renderer<Ref<Renderer>>().get()->texture({1024, 1024}, 1, kColour8, kTarget);
    shadowCamera = newCamera("OceanShadowRenderCamera");
    bridge::clearFlags(shadowCamera, kAll);
    bridge::clearColour(shadowCamera, 0);
    Viewport* viewport = newViewport();
    bridge::setViewport(shadowCamera, viewport);
    const Size size{shadow->width(), shadow->height()};
    bridge::viewportSize(viewport, size);
    letGo(viewport);
    Surface* depth = owners::renderer<Ref<Renderer>>().get()->depth(size, kDepth24);
    shadowTargets = newTargets();
    targetsFor(shadowTargets, shadow, depth);
    letGo(depth);
}
void OceanLife::construct(Scene* scene, bool isSimple) {
    bridge::constructBase(shell, scene);
    shell->isSimple = isSimple;
    bridge::setTables(shell, bridge::Tables::kLife);
    bridge::takeSettings();
    bridge::createPictures(shell, settings().hasHalfFloats != 0 ? kHalf4 : kColour8, {512, 512});
    bridge::createMaterials(shell);
    makeShadowCamera();
    targetsFor(shell->reflectionTargets.get(), shell->reflection.get(), shell->depth.get());
    targetsFor(shell->refractionTargets.get(), shell->refraction.get(), shell->depth.get());
}
void OceanLife::end() {
    bridge::setTables(shell, bridge::Tables::kBase);
    shell->unknown610.set(nullptr);
    shell->spectrum.set(nullptr);
    releaseNodes(shell->unknown600, shell->ringModel, shell->heightModel);
    clearAll(shell->unknown4E8, shell->unknown4F0);
    clearAll(shell->reflectionTargets, shell->refractionTargets);
    endUse(shadowTargets);
    if (shadowCamera) bridge::endNode(shadowCamera);
    shadowCamera = nullptr;
    shell->unknownF0.set(nullptr);
    releaseNodes(shell->grid, shell->foamModel);
    shell->refractionScene.set(nullptr);
    bridge::forgetOwner(shell->aboveMaterial.get(), shell->underMaterial.get());
    clearAll(shell->aboveMaterial, shell->underMaterial);
    endUse(gridPoints);
    shell->gridLayout.set(nullptr);
    clearAll(shell->heights, shell->lastHeights);
    releaseNodes(shell->reflectionCamera, shell->refractionCamera);
    shell->reflectionScene.set(nullptr);
    shell->underWaterFog.set(nullptr);
    shell->generator.set(nullptr);
    shell->depth.set(nullptr);
    endUse(shadow);
    clearAll(shell->reflection, shell->refraction);
    shell->scene.set(nullptr);
    shell->coverage.destroy();
    shell->floating.destroy();
    shell->terrains.destroy();
    shell->rings.destroy();
    shell->levels.destroy();
    shell->unknown27C.destroy();
    shell->foam.secondTexture.destroy();
    shell->foam.texture.destroy();
    bridge::endWatched(shell);
}
}  // namespace game::ocean
