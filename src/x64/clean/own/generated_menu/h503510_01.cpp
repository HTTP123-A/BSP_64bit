// by hand: fix_rest, 15.12.2026; the judge: weak
#include "own/camera_input/lens.h"
#include "h503510_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h503510 {
namespace {
// 503510
// the place on a circle around the preview, at this distance and height; the circle turns once in 6 pi seconds
Vec3 cameraPlace(float distance, float height) {
    const float seconds = g_E188A8->seconds / 3.0f;
    const float angle = -seconds;
    Matrix built{};
    Matrix rotation{};
    exe::Matrix_Copy4x4X87(&rotation, exe::Matrix_BuildRotationY(&built, &angle));
    const Point4 start{distance, height, 0.0f, 1.0f};
    Point4 turned{};
    const Point4 end = *exe::Vector4f_Transform(&start, &turned, &rotation);
    const float scale = 1.0f / end.w;
    return {end.x * scale, end.y * scale, scale * end.z};
}

// where a point of the model lies on the screen
Point4 onScreen(FrontEndPreview* self, PointHolder* holder) {
    auto* transform = holder->transform_4C.get();
    auto* camera = self->field_4DC->field_F0->camera_18.get();
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    const Point4 place{transform->place.x, transform->place.y, transform->place.z, 1.0f};
    Point4 result{};
    exe::Vector4f_Transform(&place, &result, exe::Camera_GetViewProjectionMatrix(camera));
    result.x /= result.w;
    result.y /= result.w;
    return result;
}

void setCamera(FrontEndPreview* self, const Matrix* view) { exe::Camera_SetViewMatrix(self->camera_10, view); }

void turnRotors(FrontEndPreview* self) {
    for (u32 i = 0; self->rotors && i < u32(self->rotorsEnd - s32(self->rotors.address) >> 2); ++i) {
        checked::checkIndex<4>(advance(self, 1060), i);
        auto& rotor = self->rotors.get()[s32(i)];
        exe::function_4254B0(kText_Rotor_d_0x_x, i, rotor);
        Vec3 place{};
        checked::checkIndex<4>(advance(self, 1060), i);
        exe::Node_CopyLocalPosition(self->rotors.get()[s32(i)], &place);
        checked::checkIndex<4>(advance(self, 1060), i);
        auto* node = self->rotors.get()[s32(i)].get();
        const float seconds = g_E188A8->seconds;
        const float angle = -(seconds + seconds);
        const Matrix moved{{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, place.x, place.y, place.z, 1}};
        Matrix built{};
        const Matrix rotation = *exe::Matrix_BuildRotationZ(&built, &angle);
        Matrix product{};
        callVirtual(node, 14, {exe::Matrix_Multiply4x4(&rotation, &product, &moved)});
    }
}

void setRemapTexture(s32 (*set)(Word, Word)) {
    String name{};
    name.construct(pointer<char>(kText_ColourRemap_tga));
    set(g_F8D39C, &name);
    name.destroy();
}

// the size of the screen has changed: make the light and colour settings again
void renewEnvironment(FrontEndPreview* self) {
    auto* environment = self->environment_4B8.get();
    if (environment) {
        callVirtual(environment, 1, {1});
        self->environment_4B8.address = 0;
    }
    exe::TacticalLibraryPreview_SetupEnvironment(self);
    const HdrParams params{{0.5f, 2.0f, 0.3f, 0.05f, 0.1f, 0.1f, 10.0f, 2.0f, 10.0f}, 0, {}, 1.0f};
    exe::SceneRenderer_SetHdrParams(g_F8D39C, &params);
    setRemapTexture(exe::RenderResources_SetRemapTexture0);
    setRemapTexture(exe::RenderResources_SetRemapTexture1);
    setRemapTexture(exe::RenderResources_SetRemapTexture2);
    setRemapTexture(exe::RenderResources_SetRemapTexture3);
}

bool sameSize(FrontEndPreview* self) {
    const ScreenSize screen = g_109CF04->size;
    if (screen.width != exe::Viewport_GetSize(exe::Camera_GetViewport(self->camera_10))->width) return false;
    return screen.height == exe::Viewport_GetSize(exe::Camera_GetViewport(self->camera_10))->height;
}

// 503510
void FrontEndPreview_Draw(FrontEndPreview* self) {
    self->distance = g_E084F8;
    if (self->field_90 == 0) return;
    const float base = self->raised ? 50.0f : 0.0f;
    const float distance = self->distance;
    const float height = distance * 0.3333333f + base;
    const Vec3 target{0.0f, base + 0.0f, 0.0f};
    Matrix look{};
    Vec3 eye = cameraPlace(distance, height);
    setCamera(self, exe::Matrix_BuildLookAt(&look, &eye, &target, 0, 1.0f, 0));
    exe::Camera_SetFieldOfView(self->camera_10, s32(floatBits(0.7853982f)));
    exe::Camera_SetNearPlane(self->camera_10, optics::initialNear);
    exe::Camera_SetFarPlane(self->camera_10, optics::menuFar);

    // moves the picture so that the middle of the two points is the middle of the screen
    const Point4 first = onScreen(self, self->firstPoint.get());
    const Point4 second = onScreen(self, self->secondPoint.get());
    const float middleX = (second.x + first.x) * 0.5f;
    const float middleY = (second.y + first.y) * 0.5f;
    const Point4 center{target.x, target.y, target.z, 1.0f};
    Point4 centerOnScreen{};
    exe::Vector4f_Transform(&center, &centerOnScreen, exe::Camera_GetViewProjectionMatrix(self->camera_10));
    const Point4 middle{middleX, middleY, centerOnScreen.z / centerOnScreen.w, 1.0f};
    Matrix inverse{};
    Point4 shift{};
    exe::Vector4f_Transform(&middle, &shift, exe::Matrix4f_InvertGeneral(&inverse, exe::Camera_GetProjectionMatrix(self->camera_10)));
    const Matrix moved{{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, shift.x / shift.w, shift.y / shift.w, 0, 1}};
    eye = cameraPlace(distance, height);
    Matrix lookAgain{};
    Matrix view{};
    exe::Matrix_Multiply4x4(exe::Matrix_BuildLookAt(&lookAgain, &eye, &target, 0, 1.0f, 0), &view, &moved);
    setCamera(self, &view);

    turnRotors(self);
    if (!sameSize(self)) renewEnvironment(self);
    exe::Camera_SetAspectRatio(self->camera_10, g_109CF04->aspectRatio);
    const ScreenSize screen = g_109CF04->size;
    exe::Viewport_SetDimensions(exe::Camera_GetViewport(self->camera_10), &screen);
    auto* head = exe::Scene_GetLightingOwner(self->scene_C)->field_1C.get();
    auto* light = head->get();
    checked::checkIterator(addressOf(light) != addressOf(head));
    auto* camera = self->camera_10.get();
    exe::ShadowMap_UpdateViewFromCamera(exe::Light_GetShadowMapOwner(light->light_8), camera);
    if (self->environment_4B8) exe::Environment_ApplyToCamera(self->environment_4B8, self->camera_10, g_E188A8->seconds);
    exe::SceneRenderer_SubmitSceneRender(g_F8D39C, self->scene_C, self->camera_10);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_FrontEndPreview_Draw), "auto_menu", "FrontEndPreview_Draw", GAME_MEMBER(FrontEndPreview_Draw)},
};
extern "C" const x32::Fn k3a_00503510 = GAME_MEMBER(FrontEndPreview_Draw); extern "C" void k3_00503510(x32::Cpu& c) { k3a_00503510(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
