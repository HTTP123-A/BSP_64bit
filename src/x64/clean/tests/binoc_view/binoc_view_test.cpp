// binoc_view_test.cpp - where the ship cameras put the eye when the binoculars are up: the readable camera steps themselves
// (src/game/camera/camera64/cam_ship.h CaptainStep / SubmarineStep, cam_mover.h ApplyZoom), no game. Driven by tools/checks/binoc_view.py.
// stdin, one class a line:  id kind(c = captain, s = submarine) along aside up eyeHeight height hullLength given
//   given: 1 = the exe side hands ShipCamera.ZoomOffset to this camera's step (src/game/features/camera64_exe_ship.h ReadIn), 0 = it does not
// argv: scale zoomPerOffset zoomMoves(0/1) yawFrom yawTo yawStep(degrees) pitch...(degrees)
// stdout, one line a class, yaw and pitch: id yaw pitch | seat eye xyz | seat forward xyz | eye xyz (binoculars up) | forward xyz (up)
// The ship stands at the origin heading +z (its world = identity), the sea is flat at 0, nothing is hit by the sweeps.
#define _CRT_SECURE_NO_WARNINGS 1
#include <cstdio>
#include <cstdlib>
#include <vector>
#include "../../../../game/camera/camera64/cam_ship.h"

namespace {
struct FlatSea {
    float Water(float, float) { return 0.0f; }
    bool Ground(float, float, float& h) { h = 0.0f; return false; }
    cam64::Hit Sweep(const cam64::Vec3&, const cam64::Vec3&) { return {}; }
    cam64::Obstacle Segment(const cam64::Vec3&, const cam64::Vec3&) { return {}; }
    float Random(float lo, float) { return lo; }
};
constexpr float kDeg = cam64::kPi / 180.0f;

// one pose: the step runs twice (the zoom follows its goal by 20000 m a step), the second one is the steady pose
template <class Cam, class In, class Step> void pose(Cam& c, In& in, float yaw, float pitch, bool up, Step step, cam64::Mat4& seat, cam64::Mat4& eye) {
    FlatSea sea;
    cam64::Published out;
    for (int i = 0; i < 2; ++i) {
        c.yaw = yaw; c.pitch = pitch; c.zoomOn = up ? 1u : 0u;
        step(c, in, sea, out);
    }
    eye = c.aim;
    seat = c.aim;
    seat.SetPos(c.aim.Pos() - cam64::NormalizedFloor(cam64::Vec3{c.aim.m[8], c.aim.m[9] < -0.1f ? -0.1f : c.aim.m[9], c.aim.m[10]}) * c.zoomNow);
}
void print(int id, float yaw, float pitch, const cam64::Mat4& seat, const cam64::Mat4& eye) {
    const auto s = seat.Pos(), f = seat.RowV(2), e = eye.Pos(), g = eye.RowV(2);
    std::printf("%d %.3f %.3f %.5f %.5f %.5f %.7f %.7f %.7f %.5f %.5f %.5f %.7f %.7f %.7f\n", id, yaw, pitch, s.x, s.y, s.z, f.x, f.y, f.z, e.x, e.y, e.z, g.x, g.y, g.z);
}
}

int main(int argc, char** argv) {
    if (argc < 8) { std::fprintf(stderr, "binoc_view_test scale zoomPerOffset zoomMoves yawFrom yawTo yawStep pitch...\n"); return 2; }
    const float scale = float(std::atof(argv[1])), perOffset = float(std::atof(argv[2]));
    const unsigned moves = unsigned(std::atoi(argv[3]));
    const float yaw0 = float(std::atof(argv[4])), yaw1 = float(std::atof(argv[5])), yawStep = float(std::atof(argv[6]));
    std::vector<float> pitches;
    for (int i = 7; i < argc; ++i) pitches.push_back(float(std::atof(argv[i])));
    int id, given; char kind; float along, aside, up, eyeHeight, height, hull;
    while (std::scanf(" %d %c %f %f %f %f %f %f %d", &id, &kind, &along, &aside, &up, &eyeHeight, &height, &hull, &given) == 9) {
        cam64::CameraSeat seat;
        seat.along = along; seat.aside = aside; seat.up = up; seat.eyeHeight = eyeHeight; seat.height = height; seat.hullLength = hull; seat.scale = scale;
        for (float yaw = yaw0; yaw <= yaw1 + 1e-3f; yaw += yawStep)
            for (float pitch : pitches) {
                cam64::Mat4 seatPose, eyePose;
                if (kind == 's') {
                    cam64::SubmarineCam c;
                    c.zoomWant = perOffset * hull;                    // 0x432E60: ZoomOffset x the class length, once, when the camera gets the boat
                    cam64::SubmarineIn in;
                    in.target.id = 1; in.shipLives = 1; in.periscopeDepth = -15.0f; in.seat = seat; in.zoomMoves = moves; in.zoomPerOffset = given ? perOffset : 0.0f;
                    in.dt = 0.02f;
                    pose(c, in, yaw * kDeg, pitch * kDeg, true, [](auto& c, auto& in, auto& w, auto& o) { cam64::SubmarineStep(c, in, w, o); }, seatPose, eyePose);
                } else {
                    cam64::CaptainCam c;
                    cam64::CaptainIn in;
                    c.worldYaw = 1;                                   // yaw is a world heading; the ship heads +z, so it is also the angle from the bow
                    in.target.id = 1; in.shipLives = 1; in.seat = seat; in.zoomPerOffset = given ? perOffset : 0.0f; in.zoomMoves = moves;
                    in.dt = 0.02f;
                    pose(c, in, yaw * kDeg, pitch * kDeg, true, [](auto& c, auto& in, auto& w, auto& o) { cam64::CaptainStep(c, in, w, o); }, seatPose, eyePose);
                }
                print(id, yaw, pitch, seatPose, eyePose);
            }
    }
    return 0;
}
