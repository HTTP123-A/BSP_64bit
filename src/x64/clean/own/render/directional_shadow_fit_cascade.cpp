// by hand: fix_scene, 15.12.2026; the judge: proven
#include "own/camera_input/lens.h"
#include "directional_shadow_fit_cascade_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_directional_shadow_fit_cascade {
namespace {
// A8BD20
// Perspective shadow maps (the sample "Practical PSM" of Direct3D 9): the light looks at the scene behind the projection of the
// eye, so that near things get more of the shadow texture.
constexpr float kSunDistance = optics::shadowSunDistance;
constexpr float kFar = 10000000000.0f;
constexpr float kLeast = 0.001f;
constexpr float kOrthoMargin = optics::shadowMargin;
constexpr float kNearShare = 0.6f;

Vec3 sum(const Vec3& a, const Vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
Vec3 difference(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
Vec3 scaled(const Vec3& v, float factor) { return {v.x * factor, v.y * factor, v.z * factor}; }
float absolute(float x) { return x > 0.0f ? x : -x; }
Vec3 unit(const Vec3& v) {
    const float square = v.y * v.y + v.x * v.x + v.z * v.z;
    const float length = std::sqrt(square);
    return scaled(v, length > 0.0f ? 1.0f / length : 0.0f);
}
Vec3 middle(const Vec3 (&points)[8], s32 first) {
    return scaled(sum(sum(sum(points[first], points[first + 1]), points[first + 2]), points[first + 3]), 0.25f);
}

Matrix diagonal(float x, float y, float z, float w) { return {{{x, 0.0f, 0.0f, 0.0f}, {0.0f, y, 0.0f, 0.0f}, {0.0f, 0.0f, z, 0.0f}, {0.0f, 0.0f, 0.0f, w}}}; }
Matrix perspective(float scaleX, float scaleY, float nearPlane, float farPlane) {
    Matrix matrix = diagonal(scaleX, scaleY, farPlane / (farPlane - nearPlane), 0.0f);
    matrix.m[2][3] = 1.0f;
    matrix.m[3][2] = farPlane * nearPlane / (nearPlane - farPlane);
    return matrix;
}
Matrix product(const Matrix& a, const Matrix& b) {
    Matrix room;
    return *exe::Matrix_Multiply4x4(&a, &room, &b);
}
Matrix lookAt(const Vec3& place, const Vec3& aim, const Vec3& up) {
    Matrix room;
    return *exe::Matrix_BuildLookAt(&room, &place, &aim, up.x, up.y, up.z);
}
// any up that is not the direction of the view
Vec3 upFor(const Vec3& direction) {
    return absolute(direction.y) > absolute(direction.x) ? Vec3{0.0f, 0.0f, 1.0f} : Vec3{0.0f, 1.0f, 0.0f};
}

struct Bounds {
    Vec3 low{kFar, kFar, kFar};
    Vec3 high{-kFar, -kFar, -kFar};

    static float lower(float low, float x) { return x > low ? low : x; }
    static float higher(float high, float x) { return high > x ? high : x; }
    void add(const Vec3& point) {
        low = {lower(low.x, point.x), lower(low.y, point.y), lower(low.z, point.z)};
        high = {higher(high.x, point.x), higher(high.y, point.y), higher(high.z, point.z)};
    }
};

Vec3 projected(const Vec3& point, const Matrix& matrix) {
    const Vec4 from{point.x, point.y, point.z, 1.0f};
    Vec4 room{};
    const Vec4 to = *exe::Vector4f_Transform(&from, &room, &matrix);
    return scaled({to.x, to.y, to.z}, 1.0f / to.w);
}

// 4 corners of the view at the near distance, 4 at the far one, as the eye sees them
void findCorners(Camera* eye, float nearPlane, float farPlane, Vec3 (&corners)[8]) {
    const float wide = exe::Math_TangentX87Float(exe::Camera_GetFovAspectProduct(eye) * 0.5f);
    const float high = exe::Math_TangentX87Float(optics::camera(eye).angle * 0.5f);
    s32 count = 0;
    for (const float distance : {nearPlane, farPlane}) {
        const float x = wide * distance, y = high * distance;
        for (const Vec3& corner : {Vec3{-x, -y, distance}, Vec3{x, -y, distance}, Vec3{x, y, distance}, Vec3{-x, y, distance}}) corners[count++] = corner;
    }
}

// a parallel view from the sun gives the depth, from 0 at the nearest corner to 1 at the farthest
void setDepth(DirectionalShadow* self, s32 cascade, const Vec3 (&corners)[8]) {
    Camera* eye = self->eye.get();
    if ((eye->flags & 2) == 0) exe::Transform_RefreshWorldMatrix(eye);
    const Matrix world = eye->world;
    Vec3 places[8], room{};
    for (s32 i = 0; i < 8; ++i) places[i] = *exe::Vector3f_TransformAffinePoint(&corners[i], &room, &world);
    const Vec3 farMiddle = middle(places, 4);
    const Vec3 centre = scaled(sum(middle(places, 0), farMiddle), 0.5f);
    const Vec3 sun = sum(scaled(self->toSun, kSunDistance), centre);
    Matrix view;
    exe::Matrix_BuildLookAt(&view, &sun, &centre, 0.0f, upFor(self->toSun).y, upFor(self->toSun).z);
    Bounds depth;
    for (const Vec3& place : places) {
        exe::Vector3f_TransformAffinePoint(&place, &room, &view);
        depth.add(room);
    }
    Matrix scale = diagonal(1.0f, 1.0f, 1.0f / (depth.high.z - depth.low.z), 1.0f);
    scale.m[3][2] = depth.low.z / (depth.low.z - depth.high.z);
    Matrix toDepth;
    exe::Matrix_Multiply4x4(&view, &toDepth, &scale);
    self->toDepth[cascade] = toDepth;
    self->depthColumns[cascade] = {toDepth.m[0][2], toDepth.m[1][2], toDepth.m[2][2], toDepth.m[3][2]};
    exe::Camera_SetContextDepthScalePointer(self->lights[cascade], &self->depthColumns[cascade]);
}

// the flatter the sun stands to the view, the more the eye is drawn back: this weakens the perspective
float findShift(DirectionalShadow* self, float nearPlane, float farPlane) {
    Camera* eye = self->eye.get();
    const Vec3 fromSun{-self->toSun.x, -self->toSun.y, -self->toSun.z};
    if ((eye->flags & 2) == 0) exe::Transform_RefreshWorldMatrix(eye);
    const float* forward = eye->world.m[2];
    const float cosine = forward[1] * fromSun.y + fromSun.x * forward[0] + forward[2] * fromSun.z;
    const float ratio = self->field_4EC / std::sqrt(1.0f - cosine * cosine);
    const float length = farPlane - nearPlane;
    return ratio >= farPlane / length ? length * ratio - farPlane + 0.0001f : 0.0f;
}

struct LightView {
    Matrix view;
    Matrix projection;
};

// the sun stands level with the projected scene: its rays stay parallel there
LightView parallelLight(const Vec3& direction, bool isBehind, const Vec3 (&corners)[8], const Matrix& toScreen) {
    constexpr Vec3 kMiddle{0.0f, 0.0f, 0.5f};
    const Matrix view = lookAt(direction, kMiddle, upFor(direction));
    Matrix toLight;
    exe::Matrix_Multiply4x4(&toScreen, &toLight, &view);
    Bounds box;
    for (const Vec3& corner : corners) box.add(projected(corner, toLight));
    Matrix room;
    const Matrix ortho = *exe::Matrix_OrthoOffCenterLH(&room, box.low.x, box.high.x, box.low.y, box.high.y, box.low.z - kOrthoMargin, box.high.z + kOrthoMargin);
    return {view, product(ortho, diagonal(isBehind ? 1.0f : -1.0f, 1.0f, 1.0f, 1.0f))};
}

// the sun is a point in the projected scene
LightView pointLight(const Vec3& light, bool isBehind, const Vec3 (&corners)[8], const Vec3 (&shifted)[8], const Matrix& toScreen) {
    Vec3 points[8];
    Bounds box;
    for (s32 i = 0; i < 8; ++i) {
        points[i] = projected(corners[i], toScreen);
        box.add(points[i]);
    }
    const Vec3 aim = scaled(sum(box.high, box.low), 0.5f);
    const Vec3 nearMiddle = middle(shifted, 0);
    const Matrix view = lookAt(light, aim, unit(difference(middle(shifted, 4), nearMiddle)));
    Bounds depth;
    float widest = -kFar, highest = -kFar;
    for (const Vec3& point : points) {
        const Vec3 seen = projected(point, view);
        depth.add(seen);
        widest = Bounds::higher(widest, absolute(seen.x / seen.z));
        highest = Bounds::higher(highest, absolute(seen.y / seen.z));
    }
    // behind the eye the picture is turned over: the planes change places
    const float nearPlane = isBehind ? -Bounds::higher(kLeast, depth.low.z) : Bounds::higher(kLeast, depth.low.z * kNearShare);
    const float farPlane = isBehind ? depth.low.z : depth.high.z;
    const Matrix cone = perspective(1.0f / widest, 1.0f / highest, nearPlane, farPlane);
    return {view, product(cone, diagonal(isBehind ? 1.0f : -1.0f, 1.0f, 1.0f, 1.0f))};
}

Vec3 rotated(const Vec3& v, const Matrix& matrix) {
    const auto& m = matrix.m;
    return {m[1][0] * v.y + m[0][0] * v.x + m[2][0] * v.z, m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z, m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z};
}

void DirectionalShadow_FitCascade(DirectionalShadow* self, float nearPlane, float farPlane, s32 cascade) {
    Vec3 corners[8];
    findCorners(self->eye.get(), nearPlane, farPlane, corners);
    setDepth(self, cascade, corners);

    Matrix shift = diagonal(1.0f, 1.0f, 1.0f, 1.0f);
    shift.m[3][2] = findShift(self, nearPlane, farPlane);
    nearPlane += shift.m[3][2];
    farPlane += shift.m[3][2];
    Vec3 shifted[8];
    for (s32 i = 0; i < 8; ++i) shifted[i] = sum(corners[i], {0.0f, 0.0f, shift.m[3][2]});
    const float size = nearPlane + nearPlane;
    const Matrix lens = perspective(size / (shifted[1].x - shifted[0].x), size / (shifted[2].y - shifted[1].y), nearPlane, farPlane);
    Matrix toScreen;
    exe::Matrix_Multiply4x4(&shift, &toScreen, &lens);

    const Vec3 sun = unit(rotated(self->toSun, *exe::Camera_GetViewMatrix(self->eye)));
    const Vec4 direction{sun.x, sun.y, sun.z, 0.0f};
    Vec4 light{};
    exe::Vector4f_Transform(&direction, &light, &lens);
    const bool isBehind = 0.0f > light.w;
    self->isSunBehind[cascade] = isBehind;
    const Vec3 place = scaled({light.x, light.y, light.z}, 1.0f / light.w);
    const LightView shadow = kLeast >= std::fabs(light.w) ? parallelLight(place, isBehind, corners, toScreen) : pointLight(place, isBehind, corners, shifted, toScreen);

    Matrix rooms[4];
    const Matrix* seen = exe::Matrix_Multiply4x4(exe::Camera_GetViewMatrix(self->eye), &rooms[0], &shift);
    seen = exe::Matrix_Multiply4x4(seen, &rooms[1], &lens);
    seen = exe::Matrix_Multiply4x4(seen, &rooms[2], &shadow.view);
    self->toShadow[cascade] = *exe::Matrix_Multiply4x4(seen, &rooms[3], &shadow.projection);
    Matrix& toTexture = self->toTexture[cascade];
    toTexture = *exe::Matrix_Multiply4x4(&self->toShadow[cascade], &rooms[0], &self->viewports[cascade]);
    const Vec4& depth = self->depthColumns[cascade];
    toTexture.m[0][2] = depth.x;
    toTexture.m[1][2] = depth.y;
    toTexture.m[2][2] = depth.z;
    toTexture.m[3][2] = depth.w;

    exe::Camera_SetViewMatrix(self->lights[cascade], exe::Camera_GetViewMatrix(self->eye));
    const Matrix* projection = exe::Matrix_Multiply4x4(&shift, &rooms[2], &lens);
    projection = exe::Matrix_Multiply4x4(projection, &rooms[3], &shadow.view);
    exe::Camera_SetProjectionMatrix(self->lights[cascade], exe::Matrix_Multiply4x4(projection, &rooms[0], &shadow.projection));
    self->lights[cascade]->farPlane = self->farPlane;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_DirectionalShadow_FitCascade), "render_directional_shadow_fit_cascade", "DirectionalShadow_FitCascade", GAME_MEMBER(DirectionalShadow_FitCascade)},
};
extern "C" const x32::Fn k3a_00A8BD20 = GAME_MEMBER(DirectionalShadow_FitCascade); extern "C" void k3_00A8BD20(x32::Cpu& c) { k3a_00A8BD20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
