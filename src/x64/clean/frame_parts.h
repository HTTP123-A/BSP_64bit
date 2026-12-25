// frame_parts.h - the functions of the game that begin a part of the frame (runtime/frame_scope.h): one wrap each, put on by replace_install after every row and hook.
// Only functions that are called through the dispatcher everywhere (no K3 direct call, own/shared/k3_direct.cpp), else the wrap would miss calls:
// k3/owners.py takes the wrapped addresses from this file, 0x737A50 0x4CA440 0xB80720 0xB2C2D0, and keeps later batches away from them. The rest of the parts has its Scope at its own place: Lua and the tick lists in frame_audit.h's Timer, Windows calls in runtime/import_parts.h, waits in ring.cpp, jobs.cpp, frame_queue.h.
#pragma once
#include "../runtime/frame_scope.h"
#include "own/exe/addresses.h"
namespace x32 {
namespace frameparts {
struct Begin { u32 va; whose::Part part; const char* name; };
constexpr Begin kBegins[] = {
    {::game::exe::fn::render::Application_RunFrame, whose::Step, "Application_RunFrame"},      // input, the steps of the simulation, the loading of a mission
    {::game::exe::fn::render::BSP_Game_Render, whose::Draw, "Game_Render"},
    {::game::exe::fn::effects::loadResource, whose::Load, "ResourceManager_LoadAndCache"},     // models and what hangs on them
    {::game::exe::fn::effects::TextureManager_LoadFromFile, whose::Load, "TextureManager_LoadFromFile"},
};
constexpr int kCount = sizeof kBegins / sizeof *kBegins;
inline Fn g_next[kCount];
template <int N> void around(Cpu& c) { const whose::Scope in(kBegins[N].part); g_next[N](c); }
}  // namespace frameparts
inline void frame_parts_install() {
    using namespace frameparts;
    static constexpr Fn wraps[kCount] = {around<0>, around<1>, around<2>, around<3>};
    for (int i = 0; i < kCount; ++i) if (Fn f = core_fn(kBegins[i].va) ? wrap_fn(kBegins[i].va, wraps[i]) : nullptr; f && f != wraps[i]) g_next[i] = f;
        else { if (f) wrap_fn(kBegins[i].va, g_next[i]); glog("frame parts: %08X %s cannot be wrapped, its time counts for the part it is called from", kBegins[i].va, kBegins[i].name); }
}
}  // namespace x32
