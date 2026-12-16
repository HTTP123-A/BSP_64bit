// camera64.cpp - the readable camera steps (modules\camera64: ship, submarine, plane, cockpit, bomb and torpedo views, movie) over the translated steps.
// The x86 DLL changed vtable slots; here the step functions themselves are replaced, and only for the camera classes of the table: another class that shares
// a step or the makers' movie editor run the translation.
#include "dll/features/camera64_table.h"
#include "dll/features/camera64_exe_movie.h"
#include "exe/addresses.h"
namespace x32 { Fn core_fn(u32 va); }
namespace {
using camx::Kind; using camx::M; using camx::u32; using camx::u8;
struct Work { alignas(16) u8 before[cam64::kMaxState], state[cam64::kMaxState], in[cam64::kMaxIn]; cam64::Published out; };
thread_local Work* t_work; thread_local bool t_busy;
Work& work() { if (!t_work) t_work = (Work*)x32::gmalloc(sizeof(Work)); return *t_work; }      // guest memory: the game's functions get pointers into it

bool step(const Kind& k, u32 cam, float dt) {                                  // false = this view is not in the library
    Work& w = work();
    k.gather(cam, dt, w.before, w.in);
    memcpy(w.state, w.before, sizeof w.state);
    w.out = {};
    camx::GameWorld world(reinterpret_cast<const cam64::StepIn*>(w.in)->focus.id);
    if (!cam64::Run(k.mode, w.state, w.in, world, w.out)) return false;
    k.apply(cam, w.state, w.before, w.out);
    return true;
}
struct MovieRunner {                                                          // one part of a movie step
    template <class State, class In> void operator()(u32 mode, State& s, const In& in, cam64::Published& out) {
        camx::MovieWorld world;
        cam64::Run(mode, &s, &in, world, out);
    }
};
// thiscall(camera, float dt), ret 4
template <class F> void enter(x32::Cpu& c, u32 va, bool mine, F&& f) {
    const u32 sp = c.esp, ecx = c.ecx, edx = c.edx; float dt; memcpy(&dt, x32::gp(sp + 4), 4);
    if (mine && !t_busy) {
        t_busy = true; const bool done = f(ecx, dt); t_busy = false;
        if (done) { c.esp = sp + 8; c.ecx = ecx; c.edx = edx; return; }
        c.esp = sp; c.ecx = ecx; c.edx = edx;
    }
    x32::core_fn(va)(c);
}
template <size_t I> void cameraStep(x32::Cpu& c) {
    const Kind& k = camx::kKinds[I];
    enter(c, k.step, M<u32>(c.ecx - k.part) == k.vtable, [&](u32 self, float dt) { return step(k, self - k.part, dt); });
}
void movieStep(x32::Cpu& c) {
    enter(c, ::game::exe::fn::hudMovieCamera::update, M<u32>(c.ecx) == ::game::exe::var::camera64::movieSlot - 0xDC && !M<u8>(c.ecx + 0x568), [](u32 cam, float dt) {
        MovieRunner run; camx::StepMovieCamera(run, cam, dt); return true;
    });
}
// rep_own: these count before the older ports of the same steps (camera_input, weapon, physics_port), as in the 32-bit DLL, where [camera64] installs last.
// camera64=0 in replace.ini: the older port, or the translation, runs
bool own(u32 va, x32::Fn f, const char* name) { return x32::rep_own(new x32::Rep(va, "camera64", name, f)); }
template <size_t... I> bool add(std::index_sequence<I...>) { return (own(camx::kKinds[I].step, &cameraStep<I>, camx::kKinds[I].name) & ...) & own(::game::exe::fn::hudMovieCamera::update, &movieStep, "movie"); }
const bool done = add(std::make_index_sequence<camx::kKindCount>{});
}
extern "C" int x64_keep_camera64() { return done; }
