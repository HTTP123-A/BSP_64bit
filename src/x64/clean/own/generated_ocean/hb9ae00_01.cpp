// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/camera_input/lens.h"
#include "hb9ae00_calls.h"

namespace game::hb9ae00 {
namespace {
// B9AE00
// The grid of the sea is laid out on the screen of a second camera, the projector (the "projected grid" of C. Johanson, 2004):
// the part of the view between the highest and the lowest wave decides which part of that screen the grid has to fill.
enum CameraFunction { kSetPosition = 12 };
constexpr Vec3 kUp{0.0f, 1.0f, 0.0f};

struct Points {
    Vec3 items[32];
    s32 count;

    void add(const Vec3& point) { items[count++] = point; }
};

const Matrix& worldOf(Camera* camera) {
    if ((camera->flags & 2) == 0) exe::Transform_RefreshWorldMatrix(camera);
    return camera->world;
}
Vec3 rowOf(Camera* camera, s32 row) {
    const float* m = worldOf(camera).m[row];
    return {m[0], m[1], m[2]};
}

float alongUp(const Vec3& v) { return v.x * kUp.x + v.y + v.z * kUp.z; }
Vec3 scaled(const Vec3& v, float factor) { return {v.x * factor, v.y * factor, v.z * factor}; }
Vec3 sum(const Vec3& a, const Vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
Vec3 difference(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
Vec3 upTimes(float height) {
    const float side = height * 0.0f;
    return {side, height, side};
}
Vec3 ontoSea(const Vec3& point) { return difference(point, upTimes(alongUp(point))); }
float absolute(float x) { return x > 0.0f ? x : -x; }

Vec3 projected(const Vec3& point, const Matrix& matrix) {
    const Vec4 from{point.x, point.y, point.z, 1.0f};
    Vec4 room{};
    const Vec4 to = *exe::Vector4f_Transform(&from, &room, &matrix);
    return scaled({to.x, to.y, to.z}, 1.0f / to.w);
}

// the 8 corners of the view in the world: 4 on the near plane, 4 on the far one
void findCorners(Camera* camera, float nearPlane, Vec3 (&corners)[8]) {
    Matrix perspective, inverse;
    const Matrix* projection = exe::Matrix_BuildPerspective(&perspective, optics::camera(camera).angle, camera->aspect, nearPlane, optics::camera(camera).farthest);
    exe::Matrix4f_InvertGeneral(&inverse, projection);
    const float longer = optics::camera(camera).farthest / nearPlane;
    for (s32 i = 0; i < 4; ++i) corners[i] = projected({i % 2 ? 1.0f : -1.0f, i >= 2 ? 1.0f : -1.0f, 0.0f}, inverse);
    for (s32 i = 0; i < 4; ++i) corners[4 + i] = scaled(corners[i], longer);
    for (Vec3& corner : corners) {
        Vec3 room{};
        corner = *exe::Vector3f_TransformAffinePoint(&corner, &room, &worldOf(camera));
    }
}

// where the edges of the view cross both planes, and its corners between them
void collectPoints(const Vec3 (&corners)[8], const Plane& lowest, const Plane& highest, Points& points) {
    constexpr u8 kEdges[12][2] = {{0, 1}, {0, 2}, {2, 3}, {1, 3}, {0, 4}, {2, 6}, {3, 7}, {1, 5}, {4, 6}, {4, 5}, {5, 7}, {6, 7}};
    for (const auto& edge : kEdges) {
        Vec3 crossing{};
        for (const Plane* plane : {&lowest, &highest}) {
            if (exe::Plane_IntersectSegmentCrossingHeight(plane, &corners[edge[0]], &corners[edge[1]], &crossing)) points.add(crossing);
        }
    }
    for (const Vec3& corner : corners) {
        const float height = alongUp(corner);
        if ((lowest.distance + height) / (height + highest.distance) < 0.0f) points.add(corner);
    }
}

// a view along the horizon would never meet the sea: it is tilted a little
void avoidHorizon(Vec3& direction) {
    const float steepness = absolute(alongUp(direction));
    if (!(float(std::cos(double(1.553343f))) >= steepness)) return;
    const Vec3 tilted{direction.x + 0.0f, float(direction.y < 0.0f ? direction.y - 0.01f : direction.y + 0.01f), direction.z + 0.0f};
    const float x = tilted.x * tilted.x, y = tilted.y * tilted.y, z = tilted.z * tilted.z;
    const float square = y + x + z;
    const float length = std::sqrt(square);
    const float factor = length > 0.0f ? 1.0f / length : 0.0f;
    direction = scaled(tilted, factor);
}

// the projector stays at least 7 m above the highest wave, also for a camera below the sea
void liftProjector(Vec3& place, float highestWave) {
    const float height = alongUp(place);
    const float needed = highestWave + 7.0f;
    if (needed > height) place = sum(upTimes(needed - (height < 0.0f ? height * 2.0f : height)), place);
}

// the point of the sea in front of the camera; a view away from the sea is mirrored
Vec3 findAim(const Vec3& eye, const Vec3& direction, float upward) {
    const Plane sea{kUp, 0.0f};
    Vec3 way = direction;
    if ((upward <= 0.0f) == (alongUp(eye) <= 0.0f)) {
        const float along = alongUp(direction);
        way = difference(direction, {0.0f * along, 2.0f * along, 0.0f * along});
    }
    Vec3 room = sum(eye, way);
    const Vec3 to = sum(room, {});
    const Vec3 near = *exe::Plane_IntersectSegment(&sea, &room, &eye, &to);
    // against the horizon a point 10 m ahead counts instead
    const float steepness = absolute(upward);
    const Vec3 ahead = ontoSea(sum(scaled(direction, 10.0f), eye));
    const float rest = 1.0f - steepness;
    return sum(scaled(near, steepness), scaled(ahead, rest));
}

Matrix packing(const Points& points) {
    Vec3 least = points.items[0], most = points.items[0];
    for (s32 i = 1; i < points.count; ++i) {
        const Vec3& point = points.items[i];
        if (point.x > most.x) most.x = point.x;
        if (least.x > point.x) least.x = point.x;
        if (point.y > most.y) most.y = point.y;
        if (least.y > point.y) least.y = point.y;
    }
    return {{{most.x - least.x, 0.0f, 0.0f, 0.0f}, {0.0f, most.y - least.y, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {least.x, least.y, 0.0f, 1.0f}}};
}

bool computeMatrices(OceanWaveField* self, Camera* camera) {
    const Plane lowest{kUp, self->highestWave}, highest{kUp, -self->highestWave};
    const float nearPlane = optics::camera(camera).nearest < optics::oceanNear ? optics::oceanNear : optics::camera(camera).nearest;
    Vec3 corners[8];
    findCorners(camera, nearPlane, corners);
    Points points;
    points.count = 0;
    collectPoints(corners, lowest, highest, points);

    worldOf(camera);
    Matrix room, other;
    const Matrix projection = *exe::Matrix_BuildPerspective(&room, optics::camera(camera).angle, camera->aspect, nearPlane, optics::camera(camera).farthest);
    Vec3 projector = rowOf(camera, 3);
    const Vec3 eye = rowOf(camera, 3);
    Vec3 direction = rowOf(camera, 2);
    avoidHorizon(direction);
    liftProjector(projector, self->highestWave);
    const Vec3 toAim = difference(findAim(eye, direction, alongUp(direction)), projector);
    const Vec3 aim = sum(toAim, projector);
    const Matrix view = *exe::Matrix_BuildLookAt(&room, &projector, &aim, kUp.x, kUp.y, kUp.z);

    for (s32 i = 0; i < points.count; ++i) points.items[i] = ontoSea(points.items[i]);
    for (s32 i = 0; i < points.count; ++i) points.items[i] = projected(projected(points.items[i], view), projection);
    if (points.count == 0) return false;

    const Matrix pack = packing(points);
    Matrix inverse;
    const Matrix* toWorld = exe::Matrix4f_InvertGeneral(&inverse, exe::Matrix_Multiply4x4(&view, &room, &projection));
    self->gridToWorld = *exe::Matrix_Multiply4x4(&pack, &other, toWorld);
    self->worldToGrid = *exe::Matrix4f_InvertGeneral(&other, &self->gridToWorld);
    const Matrix* unpack = exe::Matrix_InvertOrthogonalScaledAffine(&other, &pack);
    self->viewToGrid = *exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&view, &room, &projection), &inverse, unpack);
    self->view = view;
    self->projection = projection;
    return true;
}

// false: no sea in the view. The camera looks a little wider and stands above the middle of the world meanwhile
bool OceanWaveField_ComputeProjectorMatrices(OceanWaveField* self, Camera* camera) {
    worldOf(camera);
    const float fieldOfView = optics::camera(camera).angle;
    const Vec3 place{camera->world.m[3][0], camera->world.m[3][1], camera->world.m[3][2]};
    exe::Camera_SetFieldOfView(camera, fieldOfView * 1.2f);
    const Vec3 middle{0.0f, place.y, 0.0f};
    callVirtual(camera, kSetPosition, {&middle});
    const bool isVisible = computeMatrices(self, camera);
    callVirtual(camera, kSetPosition, {&place});
    exe::Camera_SetFieldOfView(camera, fieldOfView);
    return isVisible;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::projector), "auto_ocean", "OceanWaveField_ComputeProjectorMatrices", GAME_MEMBER(OceanWaveField_ComputeProjectorMatrices)},
};
const bool installed = install(rows);
}  // namespace
}
