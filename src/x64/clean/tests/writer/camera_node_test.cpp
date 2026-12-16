// camera_node_test.cpp - own/camera_input: the scene's camera against the exe.
#include "effects_model_world.h"
#include "../../own/camera_input/camera_node.h"

namespace effects {
namespace {
using camera_input::CameraNode;
std::string floats(const void* from, int count) { std::string text; for (int i = 0; i < count; ++i) text += about(static_cast<const float*>(from)[i]); return text; }
void note(const char* name, Cpu& c, int words) { notesOfCase += name; notesOfCase += floats(x32::gp<void>(argument(c, 1)), words); leaveStub(c, 1, 0); }
struct CameraWorld {
    CameraNode* camera;
    CameraWorld(Run& run, Random& r) {
        ModelWorld w(run, r);
        camera = fresh<CameraNode>();
        camera->table = noteTable({{11, [](Cpu& c) { note("local ", c, 3); }}, {12, [](Cpu& c) { note("place ", c, 3); }}, {13, [](Cpu& c) { note("matrix ", c, 16); }}, {14, [](Cpu& c) { note("set ", c, 16); }}});
        camera->worldMatrix = w.matrix();
        if (r.chance(15)) { camera->worldMatrix.front.v = {0, r.chance(50) ? 1.0f : -1.0f, 0}; camera->worldMatrix.right.v = {1, 0, 0}; camera->worldMatrix.up.v = cross(camera->worldMatrix.front.v, camera->worldMatrix.right.v); }
        camera->flags = 2;
        camera->fieldOfView = r.number(0.3f, 1.5f); camera->aspect = r.number(1, 2); camera->nearest = r.number(0.1f, 2); camera->farthest = r.number(1000, 9000);
        for (Matrix* m : {&camera->lens, &camera->viewProjection, &camera->inverseViewProjection, &camera->projection}) for (int i = 0; i < 16; ++i) reinterpret_cast<float*>(m)[i] = r.number(-2, 2);
        camera->kept = r.chance(60) ? 0 : r.below(0x400);
        camera->clearFlags = r.below(8); camera->clearDepth = r.number(0, 1); camera->clearColour = r.below(0xFFFFFF); camera->clearStencil = r.below(9); camera->renderMode = r.below(5);
        camera->up = {0.1f, 0.2f, 0.3f}; camera->right = {0.4f, 0.5f, 0.6f}; camera->depthScale.address = r.below(1000);
    }
    std::string text() const {
        return say("flags %X kept %X ", camera->flags, camera->kept) + floats(&camera->lens, 64) + floats(&camera->target, 6) + floats(&camera->fieldOfView, 2) + floats(&camera->up, 6)
            + say("%d %X %d %d %X %X ", camera->clearFlags, camera->clearColour, camera->clearStencil, camera->renderMode, camera->renderMask, camera->depthScale.address) + about(camera->clearDepth) + notesOfCase;
    }
};
void cameras() {
    closeness = 2e-5f;
    const std::pair<u32, const char*> noArguments[] = {{0xB6FCF0, "projectionOf"}, {0xB70490, "viewProjectionOf"}, {0xB70510, "inverseOf"}, {0xB70660, "rememberWay"}, {0xB70EA0, "upOf"}, {0xB70FE0, "rightOf"}, {0xB6FEB0, "depthScaleOf"}, {0xB6FDE0, "viewportOf"}};
    for (const auto& [f, name] : noArguments) {
        closeness = f == 0xB70510 ? 1e-3f : 2e-5f;                        // the inverse of a projection makes rounding larger
        check(name, f, 60, [f = f](Run& run, Random& r) { CameraWorld w(run, r); const u32 answer = run(f, w.camera); return w.text() + (f == 0xB70660 ? std::string() : say(" answer %X", answer)); });
    }
    closeness = 2e-5f;
    check("widthOfView", 0xB6FC30, 10, [](Run& run, Random& r) { CameraWorld w(run, r); run(0xB6FC30, w.camera); return w.text() + about(static_cast<float>(run.number)); });
    for (u32 f : {0xB6FBB0u, 0xB6FBD0u, 0xB6FE20u}) check("set a number", f, 20, [f](Run& run, Random& r) { CameraWorld w(run, r); run(f, w.camera, {r.number(0.1f, 2)}); return w.text(); });
    for (u32 f : {0xB6FDF0u, 0xB6FE10u, 0xB6FE50u, 0xB6FE70u, 0xB6FEC0u}) check("set a word", f, 20, [f](Run& run, Random& r) { CameraWorld w(run, r); run(f, w.camera, {r.below(40)}); return w.text(); });
    check("clearColourOf", 0xB6FE60, 5, [](Run& run, Random& r) { CameraWorld w(run, r); auto* to = fresh<u32>(1); const u32 answer = run(0xB6FE60, w.camera, {to}); return say("%X %d", *to, answer == addressOf(to)); });
    check("clearPicture", 0xB700A0, 10, [](Run& run, Random& r) {
        CameraWorld w(run, r);
        auto* renderer = fresh<u32>(1);
        renderer[0] = noteTable({{2, [](Cpu& c) { notesOfCase += say("clear %d %d %d %X ", argument(c, 1), argument(c, 2), argument(c, 3), x32::m32(argument(c, 4))) + about(floatArgument(c, 5)) + say("%d", argument(c, 6)); leaveStub(c, 6, 0); }}});
        const u32 old = global<u32>(::game::exe::var::mission::renderer);
        global<u32>(::game::exe::var::mission::renderer) = addressOf(renderer);
        run(0xB700A0, w.camera);
        global<u32>(::game::exe::var::mission::renderer) = old;
        return w.text();
    });
    for (u32 f : {0xB700E0u, 0xB70320u}) check(f == 0xB700E0 ? "lookFromTo" : "lookFromAlong", f, 60, [f](Run& run, Random& r) {
        CameraWorld w(run, r);
        auto* v = fresh<Vec3>(2);
        v[0] = {r.number(-50, 50), r.number(-50, 50), r.number(-50, 50)};
        v[1] = r.chance(10) && f == 0xB700E0 ? v[0] + Vec3{0, 5, 0} : Vec3{r.number(-50, 50), r.number(-50, 50), r.number(-50, 50)};
        run(f, w.camera, {v, v + 1});
        return w.text();
    });
    for (u32 f : {0xB6FD60u, 0xB713D0u, 0xB71430u}) check(f == 0xB6FD60 ? "setProjection" : f == 0xB713D0 ? "setLocalPlace" : "setLocalMatrix", f, 30, [f](Run& run, Random& r) {
        CameraWorld w(run, r);
        auto* m = fresh<Matrix>();
        for (int i = 0; i < 16; ++i) reinterpret_cast<float*>(m)[i] = r.number(-2, 2);
        run(f, w.camera, {m});
        return w.text() + floats(&w.camera->local, 32);
    });
    check("setViewport", 0xB71990, 30, [](Run& run, Random& r) {
        CameraWorld w(run, r);
        u32* objects[2];
        for (u32*& o : objects) { o = fresh<u32>(2); o[0] = noteTable({{0, [](Cpu& c) { notesOfCase += say("end %X; ", c.ecx); leaveStub(c, 0, 0); }}}); o[1] = 1 + r.below(2); }
        w.camera->viewport.address = r.chance(70) ? addressOf(objects[0]) : 0;
        run(0xB71990, w.camera, {r.chance(20) ? nullptr : objects[r.below(2)]});
        return say("%X %d %d ", w.camera->viewport.address, objects[0][1], objects[1][1]) + notesOfCase;
    });
}
Group g("camera_node", cameras);
}  // namespace
}  // namespace effects
