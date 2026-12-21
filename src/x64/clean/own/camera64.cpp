// camera64.cpp - the readable camera steps (modules\camera64: ship, submarine, plane, cockpit, bomb and torpedo views, movie) over the translated steps.
// The x86 DLL changed vtable slots; here the step functions themselves are replaced, and only for the camera classes of the table: another class that shares
// a step or the makers' movie editor run the translation.
#include "dll/features/camera64_table.h"
#include "dll/features/camera64_exe_movie.h"
#include "exe/addresses.h"
#include "camera_input/view_bridge.h"
namespace x32 { Fn core_fn(u32 va); }
namespace {
using camx::Kind; using camx::M; using camx::u32; using camx::u8;
// On the stack of the step: the render callbacks receive pointers into it, and a movie can step its borrowed camera before the movie returns.
struct Work {
    alignas(16) u8 before[cam64::kMaxState], state[cam64::kMaxState], in[cam64::kMaxIn];
    cam64::Published out;
};
thread_local bool inMovie;

// The same three words have a different meaning in each derived camera.
template<class Copy> void poseFields(u32 kind, void* state, camera_input::MoverPose& pose, Copy copy) {
    using namespace cam64;
    auto& base = *static_cast<Mover*>(state);
    copy(base.shake, pose.shake);
    copy(base.shakeBase, pose.minimum);
    auto matrix = [&](Mat4& aim) {
        for (unsigned i = 0; i < pose.aim.size(); ++i) copy(aim.m[i], pose.aim[i]);
    };
    auto angles = [&](float& a, float& b, float& c) {
        copy(a, pose.slide);
        copy(b, pose.distance);
        copy(c, pose.offset);
    };
    switch (kind) {
    case kModePlaneSpawn: break;
    case kModePlaneChase: {
        auto& chase = *static_cast<ChaseCam*>(state);
        matrix(chase.aim);
        angles(chase.slide, chase.lift, chase.back);
        break;
    }
    case kModeCockpit: {
        auto& cockpit = *static_cast<CockpitCam*>(state);
        matrix(cockpit.aim);
        angles(cockpit.pitch.now, cockpit.pitch.slow, cockpit.pitch.quick);
        break;
    }
    case kModeTorpedoView: {
        auto& view = *static_cast<TorpedoView*>(state);
        angles(view.lastTarget.y, view.lastTarget.z, view.goal.x);
        break;
    }
    case kModeBombView:
    case kModeBombViewTick: {
        auto& view = *static_cast<BombView*>(state);
        angles(view.look.y, view.look.z, view.up.x);
        break;
    }
    default: {
        auto& orbit = *static_cast<Orbit*>(state);
        matrix(orbit.aim);
        copy(orbit.zoomWant, pose.distance);
        copy(orbit.zoomNow, pose.offset);
        auto flag = std::bit_cast<u32>(pose.slide) & 255u;
        copy(orbit.zoomOn, flag);
        pose.slide = std::bit_cast<float>((std::bit_cast<u32>(pose.slide) & ~255u) | flag);
    }
    }
}

bool step(const Kind& k, u32 cam, float dt) {                                  // false = this view is not in the library
    Work w;
    auto* camera = x32::gp(cam);
    auto& pose = k.mode == cam64::kModePlaneSpawn ? camera_input::mover(camera) : camera_input::mode(camera);
    // Gather external edits into the live mode. Only the previous image is scratch.
    void* state = w.state;
    size_t size = sizeof w.state;
    auto select = [&](auto& object) { state = &object; size = sizeof object; };
    switch (k.mode) {
    case cam64::kModeOrbit:
    case cam64::kModeFixed: select(pose.state<cam64::Orbit>()); break;
    case cam64::kModeCaptain: select(pose.state<cam64::CaptainCam>()); break;
    case cam64::kModeSubmarine: select(pose.state<cam64::SubmarineCam>()); break;
    case cam64::kModePlaneChase: select(pose.state<cam64::ChaseCam>()); break;
    }
    k.gather(cam, dt, state, w.in);
    poseFields(k.mode, state, pose, [](auto& field, auto& value) { field = value; });
    memcpy(w.before, state, size);
    w.out = {};
    camx::GameWorld world(reinterpret_cast<const cam64::StepIn*>(w.in)->focus.id);
    if (!cam64::Run(k.mode, state, w.in, world, w.out)) return false;
    poseFields(k.mode, state, pose, [](auto& field, auto& value) { value = field; });
    camera_input::publish(camera);
    k.apply(cam, state, w.before, w.out);
    return true;
}
struct MovieRunner {                                                          // one part of a movie step
    template <class State, class In> void operator()(u32 mode, State& s, const In& in, cam64::Published& out) {
        camx::MovieWorld world;
        cam64::Run(mode, &s, &in, world, out);
    }
};
// thiscall(camera, float dt), ret 4
template <class F> void enter(x32::Cpu& c, u32 va, u32 camera, bool mine, F&& f) {
    const u32 sp = c.esp, ecx = c.ecx, edx = c.edx; float dt; memcpy(&dt, x32::gp(sp + 4), 4);
    if (mine) {
        const bool done = f(ecx, dt);
        if (done) { c.esp = sp + 8; c.ecx = ecx; c.edx = edx; return; }
        c.esp = sp; c.ecx = ecx; c.edx = edx;
    }
    // The translation works on the words of the camera itself: it gets the owner's, and the owner takes back what it wrote.
    camera_input::lend(x32::gp(camera));
    x32::core_fn(va)(c);
    camera_input::takeBack(x32::gp(camera));
}
template <size_t I> void cameraStep(x32::Cpu& c) {
    const Kind& k = camx::kKinds[I];
    enter(c, k.step, c.ecx - k.part, M<u32>(c.ecx - k.part) == k.vtable, [&](u32 self, float dt) { return step(k, self - k.part, dt); });
}
void movieStep(x32::Cpu& c) {
    enter(c, ::game::exe::fn::hudMovieCamera::update, c.ecx, !inMovie && M<u32>(c.ecx) == ::game::exe::var::camera64::movieSlot - 0xDC && !M<u8>(c.ecx + 0x568), [](u32 cam, float dt) {
        struct MovieScope {
            MovieScope() { inMovie = true; }
            ~MovieScope() { inMovie = false; }
        } scope;
        MovieRunner run;
        camx::StepMovieCamera(run, cam, dt);
        return true;
    });
}
// rep_own: these count before the older ports of the same steps (camera_input, weapon, physics_port), as in the 32-bit DLL, where [camera64] installs last.
// camera64=0 in replace.ini: the older port, or the translation, runs
bool own(u32 va, x32::Fn f, const char* name) { return x32::rep_own(new x32::Rep(va, "camera64", name, f)); }
template <size_t... I> bool add(std::index_sequence<I...>) { return (own(camx::kKinds[I].step, &cameraStep<I>, camx::kKinds[I].name) & ...) & own(::game::exe::fn::hudMovieCamera::update, &movieStep, "movie"); }
const bool done = add(std::make_index_sequence<camx::kKindCount>{});
}
extern "C" int x64_keep_camera64() { return done; }
