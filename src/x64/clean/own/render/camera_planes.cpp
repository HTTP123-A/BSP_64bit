// camera_planes.cpp - a camera comes to the graphics card: the planes around what it sees, those of them the card clips at, and the colour of its fog.
#include "own/camera_input/lens.h"
#include "card.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
namespace exe = ::game::exe;
constexpr u32 kClipPlaneEnable = 152, kFogColour = 34;                    // states of Direct3D
enum PlaneKind : u32 { kClips = 2, kSideOfView = 4 };                     // ? bits of hot::Plane::kind; the sides of a view need no clipping: nothing outside of them is drawn
struct Fog { u8 unknown00[8]; Vec4 colour; };

// B25080
// takes away what was added to the planes of the camera since (B25040 adds one)
void useCameraClipPlanes(Device* self) {
    setCardState(self, kClipPlaneEnable, (1u << (self->cameraClipPlanes & 31)) - 1);
    self->clipPlanesOn = self->cameraClipPlanes;
}

Matrix transposed(const Matrix& m) {
    const auto from = std::bit_cast<hot::Matrix>(m);
    hot::Matrix to;
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) to.row[i][j] = from.row[j][i];
    return std::bit_cast<Matrix>(to);
}
// from the picture back into the world, with rows and columns changed: planes go the other way from points
Matrix worldPlanesToPicture(Camera* camera) {
    Matrix toWorld, fromPicture;
    callRegistersVia(k3_00B63B30, exe::fn::cameraInput::inverseOfPose, &toWorld, callVia(k3_00B6FCB0, exe::fn::cameraInput::viewOfCamera, camera));
    callRegistersVia(k3_00B632D0, exe::fn::cameraInput::inverse, &fromPicture, callVia(k3_00B6FCF0, exe::fn::render::projection, camera));
    return transposed(fromPicture.times(toWorld));
}
void clipAtPlanes(Device* self, Camera* camera) {
    const hot::PlaneSet& planes = self->known.viewPlanes;
    Matrix toPicture;
    bool isKnown = false;
    for (u32 i = 0; i < static_cast<u32>(planes.count); ++i) {
        const hot::Plane& plane = planes.planes[i];
        if ((plane.kind & kSideOfView) || !(plane.kind & kClips)) continue;
        if (!isKnown) toPicture = worldPlanesToPicture(camera);
        isKnown = true;
        const Matrix inPicture = Matrix{{plane.normal, plane.distance}, {}, {}, {}}.times(toPicture);
        callVia(k3_00B23E50, exe::fn::render::BSP_Renderer_SetClipPlane, self, {self->cameraClipPlanes, &inPicture.right});
        ++self->cameraClipPlanes;
    }
    useCameraClipPlanes(self);
}

// B285A0
void prepareCamera(Device* self, Camera* camera) {
    setCardState(self, kClipPlaneEnable, 0);
    callVia(k3_00B70510, exe::fn::camera::BSP_Camera_GetInverseViewProjection, camera);   // brings it up to date: the numbers for the shaders are taken from the camera later
    self->known.viewPlanes = *callVia<const hot::PlaneSet*>(k3_00B70710, exe::fn::scene::cameraPlanes, camera);
    self->clipPlanesOn = self->cameraClipPlanes = 0;
    if (self->hasClipPlanes) clipAtPlanes(self, camera);
    if (const auto* fog = static_cast<const Fog*>(optics::camera(camera).fog)) {
        u32 packed;
        setCardState(self, kFogColour, *callVia<const u32*>(k3_004FB850, exe::fn::ocean::packColour, &packed, {&fog->colour}));
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::Renderer_PrepareCamera), "render_camera_planes", "prepareCamera", GAME_MEMBER(prepareCamera)},
    {EXE_ROW(fn::planes::Renderer_RestorePendingClipPlanes), "render_camera_planes", "useCameraClipPlanes", GAME_MEMBER(useCameraClipPlanes)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
