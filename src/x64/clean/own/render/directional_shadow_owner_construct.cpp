// directional_shadow_owner_construct.cpp - the directional shadow owner is built: the base part, the four viewports (each moved to its
// quarter of the shadow map, sized, its matrix kept) and the five frame targets that share the water renderer's colour and depth.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace render_directional_shadow_owner_construct {
namespace {
using namespace ::game;

struct Viewport;
struct Matrix { float m[4][4]; };
struct Pair { u32 x, y; };
struct Owner {
    u32 vtable;
    u8 unknown04[0xC];
    Ref<Viewport> viewports[4];                                          // 10
    u8 unknown20[0x224];
    Matrix viewportMatrices[4];                                          // 244
    u8 unknown344[0x44];
    u32 width, height;                                                   // 388, 38C
    u8 unknown390[0x160];
    Ref<void> frameTargets[5];                                           // 4F0
};
static_assert(offsetof(Owner, viewports) == 0x10 && offsetof(Owner, viewportMatrices) == 0x244 && offsetof(Owner, width) == 0x388);
static_assert(offsetof(Owner, frameTargets) == 0x4F0 && sizeof(Matrix) == 0x40);

// the exe's frame: the place of the rectangle and of the matrix it builds, as the callees are handed their addresses
constexpr s32 kRectangle = -0x54, kMatrix = -0x4C, kSaved = -0x58, kArgument = 4;

// a viewport takes its origin (0 or half of the map on each axis) and half the map's size, and its matrix is kept in `slot`
void placeViewport(u32 entry, Owner* self, Ref<Viewport> viewport, bool shiftX, bool shiftY, Matrix& slot) {
    Pair& rectangle = frameWord<Pair>(entry, kRectangle);
    rectangle.x = shiftX ? self->width >> 1 : 0;
    rectangle.y = shiftY ? self->height >> 1 : 0;
    call(::game::exe::fn::scene::viewportSetOrigin, viewport, {&rectangle});
    rectangle.x = self->width >> 1;
    rectangle.y = self->height >> 1;
    call(::game::exe::fn::render::viewportSize, viewport, {&rectangle});
    const u32 built = call(::game::exe::fn::render::BSP_ShadowOwner_BuildViewportMatrix, self, {&frameWord<Matrix>(entry, kMatrix), viewport});
    call(::game::exe::fn::other::BSP_Matrix_Copy4x4X87, &slot, {built});
}

// a frame target of 0x40 bytes, started, given the colour of the water renderer and its depth; `holder` is the exe's frame word
// that keeps the new block's address
void makeTarget(Owner* self, Ref<void>& place, u32& holder, u32 colour) {
    const u32 water = global<u32>(::game::exe::var::data::waterRenderer);
    const u32 block = call(::game::exe::fn::crt::newMemory, 0, {0x40});
    holder = block;
    const u32 target = block != 0 ? call(::game::exe::fn::render::startTargets, block) : 0;
    place.address = target;
    call(::game::exe::fn::render::colourTarget, target, {0, colour});
    call(::game::exe::fn::render::depthTarget, place, {call(::game::exe::fn::render::BSP_ShadowTarget_GetField1C, water)});
}

// A8FA30
Owner* construct(Owner* self, u32 argument) {
    const u32 entry = cpu().esp;
    ExeFrame frame(0x68);
    frameWord<u32>(entry, kSaved) = addressOf(self);
    call(::game::exe::fn::render::BSP_DirectionalShadowBase_Construct, self, {argument});
    self->vtable = ::game::exe::var::rdata::rdata_D5B5D8;
    placeViewport(entry, self, self->viewports[0], false, false, self->viewportMatrices[0]);
    placeViewport(entry, self, self->viewports[1], true, false, self->viewportMatrices[1]);
    placeViewport(entry, self, self->viewports[2], false, true, self->viewportMatrices[2]);
    placeViewport(entry, self, self->viewports[3], true, true, self->viewportMatrices[3]);
    const u32 colour = call(::game::exe::fn::render::BSP_ShadowTarget_GetField14, global<u32>(::game::exe::var::data::waterRenderer));
    u32& counter = frameWord<u32>(entry, kArgument);
    counter = 4;
    for (u32 index = 0; index != 4; ++index) {
        makeTarget(self, self->frameTargets[index], frameWord<u32>(entry, kRectangle), colour);
        counter -= 1;
    }
    makeTarget(self, self->frameTargets[4], counter, colour);
    return self;
}

x32::Rep rows[] = {
    {0xA8FA30, "render_directional_shadow_owner_construct", "construct", GAME_MEMBER(construct)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00A8FA30 = GAME_MEMBER(construct); extern "C" void k3_00A8FA30(x32::Cpu& c) { k3a_00A8FA30(c); }   // K3 direct target
}  // namespace
}  // namespace render_directional_shadow_owner_construct
