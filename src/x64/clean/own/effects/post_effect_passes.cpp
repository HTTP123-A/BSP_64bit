// post_effect_passes.cpp - the steps that run most in the full screen effects (glow, blur, bending, old film): draw one triangle or rectangle over the
// whole target, draw the entry of a set of rectangles, and the sample tables of the two blurs. Their neighbours: src/game/effects/effect/cpp/post_effect.h.
#include "own/render/render_types.h"
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects_post_effect_passes {
namespace {
using namespace ::game;
using namespace ::game::render;
namespace exe = ::game::exe;

struct Entry;                                                             // what is drawn: section, model, camera (own/render/entries.h)
struct MaterialEffect { u8 unknown00[0x9C]; Ref<void> drawer; };          // ? draws an entry at once, outside the lists of a scene
AT(MaterialEffect, drawer, 0x9C);
struct Pass { u32 table, references; Ref<FrameTargets> targets; Ref<Camera> camera; Ref<Model> model; Ref<Material> material; };      // the start of both kinds
struct FullscreenPass { Pass pass; Ref<Entry> entry; u32 cornerCount; };                                       // made by 0xB4E470
struct RectanglesPass { Pass pass; Ref<VertexStream> corners; Ref<Entry> entry; u32 triangleCount; };          // made by 0xB4E840
AT(Pass, targets, 0x8); AT(Pass, material, 0x14); AT(FullscreenPass, entry, 0x18); AT(FullscreenPass, cornerCount, 0x1C); static_assert(sizeof(FullscreenPass) == 0x20);
AT(RectanglesPass, corners, 0x18); AT(RectanglesPass, entry, 0x1C); static_assert(sizeof(RectanglesPass) == 0x24);

// ---- drawing over the whole target
namespace slots {
constexpr int kBindTargets = 38, kUseCamera = 40, kUseViewport = 41;      // of the renderer
constexpr int kLockCorners = 4, kUnlockCorners = 5;                       // of a vertex stream
constexpr int kDrawEntry = 2;                                             // of the drawer of a material's effect
}
Surface* colourSurface(const Pass& pass) { return call<Surface*>(exe::fn::render::colourOf, pass.targets, {0}); }
Viewport* viewportOf(const Pass& pass) { return call<Viewport*>(exe::fn::render::viewport, pass.camera); }

// the viewport of the pass gets the size of its target; camera, viewport and target become the current ones
void aimAtTargets(const Pass& pass) {
    Surface* const forHeight = colourSurface(pass);
    Surface* const forWidth = colourSurface(pass);
    Size size;
    size.height = forHeight->height();
    size.width = forWidth->width();
    call(exe::fn::render::viewportSize, viewportOf(pass), {&size});
    callVirtual(owners::renderer<Ref<void>>().get(), slots::kUseCamera, {pass.camera});
    void* const renderer = owners::renderer<Ref<void>>().get();
    callVirtual(renderer, slots::kUseViewport, {viewportOf(pass)});
    callVirtual(owners::renderer<Ref<void>>().get(), slots::kBindTargets, {pass.targets});
}
void drawEntry(const Pass& pass, Ref<Entry> entry) {
    const auto* effect = reinterpret_cast<const MaterialEffect*>(pass.material->effect.get());
    callVirtual(effect->drawer.get(), slots::kDrawEntry, {entry});
}

struct ScreenCorner { float x, y, z, w, u, v, number; };                  // number: which corner it is, for shaders that look up the ray through it
static_assert(sizeof(ScreenCorner) == 0x1C);
constexpr ScreenCorner cornerAt(float x, float y, float number) {         // screen -1..1 upwards, texture 0..1 downwards
    constexpr float kDepth = 0.5f;
    return {x, y, kDepth, 1.0f, (x + 1.0f) / 2.0f, (1.0f - y) / 2.0f, number};
}
constexpr u32 kTriangleCorners = 3;
constexpr ScreenCorner kBigTriangle[] = {cornerAt(-3, -1, 0), cornerAt(-3, 5, 1), cornerAt(3, -1, 2)};         // covers the screen without a seam
constexpr ScreenCorner kRectangle[] = {cornerAt(-1, -1, 0), cornerAt(-1, 1, 1), cornerAt(1, -1, 2), cornerAt(1, 1, 3)};

// B4DCC0
void drawFullscreen(const FullscreenPass* self, u32 /*unused*/) {
    aimAtTargets(self->pass);
    void* const geometry = call<void*>(exe::fn::effects::geometry, self->pass.model, {0});
    void* const stream = call<void*>(exe::fn::effects::vertexStream, geometry, {0});
    auto* const corners = callVirtual<ScreenCorner*>(stream, slots::kLockCorners, {self->cornerCount, 0, 0});
    if (self->cornerCount == kTriangleCorners) std::copy(std::begin(kBigTriangle), std::end(kBigTriangle), corners);
    else std::copy(std::begin(kRectangle), std::end(kRectangle), corners);
    callVirtual(stream, slots::kUnlockCorners);
    drawEntry(self->pass, self->entry);
}
// B4DEF0: the corners were written before (fillVertices)
void drawRectangles(const RectanglesPass* self) {
    aimAtTargets(self->pass);
    drawEntry(self->pass, self->entry);
}

// ---- where a blur reads around a pixel (in parts of the texture) and how much each sample counts
float gaussian(float x, float y, float sigma) {
    constexpr float kFullTurn = 6.28318548f;
    const float exponent = -((x * x + y * y) / ((sigma + sigma) * sigma));
    const float height = 1.0f / std::sqrt(kFullTurn * sigma * sigma);
    return std::exp(exponent) * height;
}
// B4D980: 13 samples, the points of a 5 x 5 square at most 2 steps from its middle; together they weigh as much as the brightness
void offsetsGaussian5x5(u32 width, u32 height, Vec4* offsets, Vec4* weights, float brightness) {
    constexpr int kReach = 2;
    const float texelX = 1.0f / static_cast<float>(width), texelY = 1.0f / static_cast<float>(height);
    int count = 0;
    float sum = 0.0f;
    for (int column = -kReach; column <= kReach; ++column)
        for (int row = -kReach; row <= kReach; ++row) {
            if (std::abs(column) + std::abs(row) > kReach) continue;
            const float x = static_cast<float>(column), y = static_cast<float>(row), weight = gaussian(x, y, 1.0f);
            offsets[count] = {x * texelX, y * texelY, 0.0f, 0.0f};
            weights[count] = {weight, weight, weight, weight};
            sum += weight;
            ++count;
        }
    for (int i = 0; i < count; ++i) {
        const float weight = weights[i].x / sum * brightness;
        weights[i] = {weight, weight, weight, weight};
    }
}
// B4D500: the middle, 7 samples to one side and the same 7 mirrored. The points lie on the diagonal; the caller clears x or y for a pass along one axis
void offsetsBloom15(u32 width, u32 height, Vec4* offsets, Vec4* weights, float sigma, float brightness) {
    constexpr int kSide = 7;
    const float texelX = 1.0f / static_cast<float>(width), texelY = 1.0f / static_cast<float>(height);
    const float middle = callFloat(exe::fn::other::BSP_GaussianDistribution, 0, {0.0f, 0.0f, sigma}) * brightness;
    offsets[0] = {0.0f, 0.0f, 0.0f, 0.0f};
    weights[0] = {middle, middle, middle, 1.0f};
    for (int i = 1; i <= kSide; ++i) {
        const float distance = static_cast<float>(i), weight = gaussian(distance, 0.0f, sigma) * brightness;
        const Vec4 offset{distance * texelX, distance * texelY, 0.0f, 0.0f};
        offsets[i] = offset;
        offsets[kSide + i] = {-offset.x, -offset.y, -offset.z, -offset.w};
        weights[i] = weights[kSide + i] = {weight, weight, weight, 1.0f};
    }
}

// ---- the bending of the picture
struct BendingEffect { u8 unknown00[0x24]; Vec2 size; };
AT(BendingEffect, size, 0x24);
// B4ED30
Vec2* sizeOf(const BendingEffect* self, Vec2* out) {
    *out = self->size;
    return out;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::postEffect::drawFullscreenPrimitive), "effects_post_effect_passes", "drawFullscreen", GAME_MEMBER(drawFullscreen)},
    {EXE_ROW(fn::other::BSP_PostEffect_SubmitCurrentEntry), "effects_post_effect_passes", "drawRectangles", GAME_MEMBER(drawRectangles)},
    {EXE_ROW(fn::other::BSP_PostEffect_SampleOffsetsGaussBlur5x5), "effects_post_effect_passes", "offsetsGaussian5x5", GAME_STDCALL(offsetsGaussian5x5)},
    {EXE_ROW(fn::other::BSP_PostEffect_SampleOffsetsBloom15), "effects_post_effect_passes", "offsetsBloom15", GAME_STDCALL(offsetsBloom15)},
    {EXE_ROW(fn::render::sizeOf), "effects_post_effect_passes", "sizeOf", GAME_MEMBER(sizeOf)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00B4D500 = GAME_STDCALL(offsetsBloom15); extern "C" void k3_00B4D500(x32::Cpu& c) { k3a_00B4D500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4D980 = GAME_STDCALL(offsetsGaussian5x5); extern "C" void k3_00B4D980(x32::Cpu& c) { k3a_00B4D980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4DCC0 = GAME_MEMBER(drawFullscreen); extern "C" void k3_00B4DCC0(x32::Cpu& c) { k3a_00B4DCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4DEF0 = GAME_MEMBER(drawRectangles); extern "C" void k3_00B4DEF0(x32::Cpu& c) { k3a_00B4DEF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4ED30 = GAME_MEMBER(sizeOf); extern "C" void k3_00B4ED30(x32::Cpu& c) { k3a_00B4ED30(c); }   // K3 direct target
}  // namespace
}  // namespace effects_post_effect_passes
