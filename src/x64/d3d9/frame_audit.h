#pragma once
#include "frame_counts.h"
#include "../runtime/frame_scope.h"
#include <chrono>
#include <map>
#include <tuple>
#include <atomic>

namespace frameaudit {
inline std::atomic<bool> enabled;
inline void (*mark)(unsigned,float);
inline const void* tiles[4];
struct TargetSize { const void* eye; unsigned width,height; };
inline thread_local TargetSize target;
inline View camera(const void* id, unsigned kind) {
    if (kind==0) return Main;
    if (kind==1) return Reflection;
    if (kind==2) for (int i=0;i<4;++i) if (tiles[i]==id) return View(Shadow0+i);
    return Other;
}
enum Phase { Step, Lua, Walk, Build, Idle };
inline std::atomic<Count> elapsed[Idle];
using Clock=std::chrono::steady_clock;
inline thread_local Phase phase=Idle;
inline thread_local Clock::time_point since;
inline void change(Phase next) {
    auto now=Clock::now();
    if (phase!=Idle) elapsed[phase]+=std::chrono::duration_cast<std::chrono::nanoseconds>(now-since).count();
    since=now;
    phase=next;
}
struct Timer {
    x32::whose::Scope owner;               // the same places also name the owner of a long frame ("hitch:" line), always on
    Phase previous=Idle;
    bool active;
    explicit Timer(Phase p) : owner(p==Step ? x32::whose::Step : p==Lua ? x32::whose::Script : x32::whose::Draw), active(enabled) {
        if (active) { previous=phase; change(p); }
    }
    ~Timer() { if (active) change(previous); }
};
struct Cost { Count count{}, tris{}; };
struct Scene {
    Row rows[Views];
    std::map<std::tuple<unsigned,std::uintptr_t,std::uintptr_t,std::uintptr_t>,unsigned> groups;
    std::map<std::uintptr_t,Cost> meshes;
    void submit(View v,std::uintptr_t mesh,std::uintptr_t material,std::uintptr_t surface,Count tris,bool first) {
        auto& row=rows[v];
        row.n[Meshes]+=first;
        ++row.n[Sections];
        row.n[Submitted]+=tris;
        if (material && groups[{v,mesh,material,surface}]++) ++row.n[Repeats];
        auto& cost=meshes[mesh];
        cost.count+=first;
        cost.tris+=tris;
    }
};
inline Scene& scene() { static Scene data; return data; }
inline thread_local View current=Other;
struct ViewScope {
    View previous=Other;
    ViewScope() { if (enabled) previous=current; }
    ~ViewScope() { if (enabled) current=previous; }
};
struct Pass {
    Pass() = default;
    ~Pass() { if (enabled) mark(Other,0); }
};
}
