// by hand: fix_menu, 15.12.2026; the judge: proven
#include "water_law_calls.h"
#include "flight_motion.h"
#include "airframe.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes_water {
namespace {
struct Flat {
    float x, z;
};

const Matrix& worldOf(Plane* plane) {
    if (!plane->worldIsNew) exe::EntityPose_RefreshWorld(plane);
    return plane->world;
}

Vec3 pointOf(const PlaneFlight* self, float side) {
    const Vec3 own{side, 0.0f, 0.0f};
    Vec3 point{};
    exe::Vector3f_TransformAffinePoint(&own, &point, &worldOf(self->plane.get()));
    return point;
}

float clampPart(float value) { return 0.0f > value ? 0.0f : value > 1.0f ? 1.0f : value; }
float heightOverWater(const Vec3& point) { return float(double(point.y) - exe::GameWorld_SampleWaterHeight(g_E188A8->water, point.x, point.z)); }

// 0 = north, clockwise
float bearingOf(float x, float z) {
    const float angle = float(std::atan2(double(z), double(x)));
    const float bearing = float(double(1.57079637f) - angle);
    return 0.0f > bearing ? float(bearing + double(6.28318548f)) : bearing;
}

// the slope of a wave must not push the plane to the side whose wing is so much higher
void holdWing(Vec3& normal, const Vec3& wing, const Vec3& center, float higher) {
    if (!(higher > 0.0f)) return;
    const Flat slope{normal.x, normal.z};
    const float x = wing.x - center.x, z = wing.z - center.z;
    Flat way{x, z};
    const float one = exe::Vector2f_ReciprocalLength(&way);
    way.x = one * x;
    way.z = one * z;
    const float steep = exe::Vector2f_LengthWithCutoff(&slope);
    const float wingBearing = bearingOf(way.x, way.z);
    const float angle = exe::Math_SubtractWrappedAngle(wingBearing, bearingOf(normal.x, normal.z));
    float same = float(std::cos(double(angle)));
    if (0.0f > same) same = 0.0f;
    const float part = float(double(same) * steep * higher);
    if (!(part > 0.0f)) return;
    normal.x = float(double(normal.x) - double(way.x) * part);
    normal.z = float(double(normal.z) - double(way.z) * part);
}

// the height of the plane over the water, and which way the water pushes
double feelWater(PlaneFlight* self, Vec3& normal) {
    if (self->planeClass->ignoreWings != 0.0f) {
        const Vec3 at = worldOf(self->plane.get()).position;
        Vec3 room{};
        normal = *exe::water_surface_normal(g_E188A8->water, &room, at.x, at.z);
        return double(heightOverWater(at)) - self->planeClass->floatHeight;
    }
    worldOf(self->plane.get());
    const Vec3 center = pointOf(self, 0.0f), right = pointOf(self, 8.0f), left = pointOf(self, -8.0f);
    const float height = heightOverWater(center), rightHeight = heightOverWater(right), leftHeight = heightOverWater(left);
    const float rightHigher = clampPart(float((double(rightHeight) - height) * 4.0)), leftHigher = clampPart(float((double(leftHeight) - height) * 4.0));
    Vec3 room{};
    normal = *exe::water_surface_normal(g_E188A8->water, &room, center.x, center.z);
    holdWing(normal, right, center, rightHigher);
    holdWing(normal, left, center, leftHigher);
    return double(height) - self->planeClass->floatHeight;
}

// under water the lift grows with a power of the depth, above it fades out
float liftOf(const PlaneClass* planeClass, float depth) {
    if (depth > 0.0f) return float(std::pow(double(float(depth + 1.0)), double(g_depthPower)));
    const float fade = planeClass->height * g_liftHeight;
    float lift = float(double(depth) / fade + 1.0);
    if (0.0f > lift) lift = 0.0f;
    return lift * lift;
}

// the rudder in the water
void steerOnWater(PlaneFlight* self, float seconds) {
    auto* plane = self->plane.get();
    Vec3 speed{};
    callVirtual(plane, 13 /* velocity */, {&speed});
    speed.y = 0.0f;
    const float fast = exe::Math_InterpolateClamped(0.0f, 3.0f, 83.3333282f, 16.0f, exe::Vector3_LengthFloatThreshold(&speed));
    plane = self->plane.get();
    const auto& angles = planes::airframeOf(reinterpret_cast<planes::Plane*>(plane)).attitude;
    float straight = float(1.0 - std::fabs(double(angles.pitch)));
    if (0.0f > straight) straight = 0.0f;
    float turn = (angles.roll > 0.0f ? angles.roll : -angles.roll) * 2.0f;
    if (turn > 1.0f) turn = 1.0f;
    const Vec3 down{0.0f, -1.0f, 0.0f}, ahead{0.0f, 0.0f, 1.0f};
    exe::PlaneFlightController_ApplyForceAtPoint(self, &ahead, &down, float(double(turn) * straight * fast), seconds, 1000.0f);
}

// a brake never turns the plane the other way
void brakeTurn(float& turn, float added) {
    const float most = -turn;
    if (added >= 0.0f ? added > most : most > added) added = most;
    turn = float(double(added) + turn);
}

// 7DCDD0
float PlaneFlight_WaterSurfaceLaw(PlaneFlight* self, float seconds, float second) {
    self->law = 2;
    self->unknown_4 = 0;
    self->unknown_5 = 0;
    Vec3 normal{};
    const float depth = float(-feelWater(self, normal));
    const float length = exe::Vector3f_Length(&normal);
    const float one = length > 0.0f ? 1.0f / length : 0.0f;
    normal = {one * normal.x, one * normal.y, one * normal.z};
    const Vec3 up = normal;
    exe::PlaneFlight_CoreLaw(self, seconds, second, depth, &normal);
    game::planes::acceptFlightLaw(self);

    const float angle = self->planeClass->floatAngle;
    float lift = liftOf(self->planeClass.get(), depth);
    const Vec3 ownUp{0.0f, float(std::cos(double(angle))), float(std::sin(double(angle)))};
    Vec3 planeUp{};
    exe::Vector3f_TransformDirectionOptionalNormalize(&planeUp, &ownUp, &worldOf(self->plane.get()), 0);
    const float level = float(double(planeUp.y) * up.y + double(planeUp.x) * up.x + double(planeUp.z) * up.z);
    const float tilt = float(2.0 - level);
    lift = float(double(tilt == 0.0f ? 0.0f : float(std::pow(std::fabs(double(tilt)), double(g_tiltPower)))) * lift);
    if (!(g_mostLift > lift)) lift = g_mostLift;
    exe::PlaneFlightController_ApplyForceAtPoint(self, &ownUp, &normal, self->planeClass->waterForce * lift, seconds, 1000.0f);
    if (self->steersOnWater) steerOnWater(self, seconds);

    self->unknown_8C = 0.0f;
    const float dry = exe::Math_InterpolateClamped(0.0f, 0.0f, self->planeClass->brakeDepth, 1.0f, self->depth);
    if (1.0f > dry && seconds > 0.0f) {
        const float wet = float(1.0 - double(dry) * dry);
        const float brake = -wet * seconds;
        const Vec3 added{self->turnX * brake, self->turnY * brake, self->turnZ * brake};
        brakeTurn(self->turnX, added.x);
        brakeTurn(self->turnY, added.y);
        brakeTurn(self->turnZ, added.z);
        game::planes::acceptFlightLaw(self);
    }
    return depth;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_PlaneFlight_WaterSurfaceLaw), "planes_water", "PlaneFlight_WaterSurfaceLaw", GAME_MEMBER(PlaneFlight_WaterSurfaceLaw)},
};
extern "C" const x32::Fn k3a_007DCDD0 = GAME_MEMBER(PlaneFlight_WaterSurfaceLaw); extern "C" void k3_007DCDD0(x32::Cpu& c) { k3a_007DCDD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
