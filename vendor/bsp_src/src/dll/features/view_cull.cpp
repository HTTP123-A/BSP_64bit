// view_cull.cpp (DX11 13/12): skips meshes that are too small to see in the SHADOW and WATER REFLECTION views, before the game builds, sorts and submits them.
// User's harbour view (ijn_1_pearl, 13/12 05:03): 50-64 % of 3,600-5,900 draws per frame are shadow + reflection. The host culls too, but only after the game has paid for the draw.
//
// Place: the entry of the mesh builder 0xB72F80 (ecx = builder, 5 args, ret 14h; callers 0xB74AFD, 0xAF7455), in front of the exe body or of the C++ version already hooked there.
//   0xB72F80 itself starts with "outside the view -> return": builder+80h != 0 = it has a local sphere at builder+84h (centre, radius), put into world space with node+F0h
//   (0x7C1180: centre * matrix, radius * longest row) and tested by the camera. We return at the same point, with the same sphere, for one more reason: too small.
//   Nothing is written before that point and 0xB748E0 goes on with the node's children, exactly as after the game's own rejection.
// Views: shadow cascade = square viewport >= 512 (tile size from camera+180h: +10h width, +14h height).
//        (2: a square target >= 512 that isn't an ocean camera; the four cascades are 1024x1024 in the harbour log of 13/12 and their matrix isn't a plain parallel one)
//        reflection     = the camera 0xB9F6D0 submits for the ocean (mirrored camera, +C8h). Every other view (main, refraction, map, GUI, previews) is never touched.
// Sphere (2, 13/12): 97-99 % of the meshes have none of their own (builder+80h = 0). Then the model's, as 0xB748E0 does one step earlier: (node+138h & 3) != 0 -> virtual +48h = 0xB6E8C0 ->
//   world sphere at node+13Ch. That is the sphere the game rejects the whole model with, so all its meshes decide alike.
// Size: diameter in pixels of the target, from the camera's view-projection 0xB70490 (16 floats, row vectors: X = column 0, Y = 1, W = 3; the matrix the game's own cull uses).
// [view_cull] enabled=0 = nothing hooked. count_only=1 = measure, skip nothing. shadow_px / reflect_px = limit in texels / pixels, 0 = that view off.
#include "../ultra.h"
#include <windows.h>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace ultra::viewcull {
namespace {
enum Kind : uint8_t { K_MAIN, K_SHADOW, K_REFLECT, K_REFRACT, K_OCEAN3, K_COUNT };
const char* const kName[K_COUNT] = {"other", "shadow", "reflect", "under-water", "ocean-3"};
constexpr uintptr_t kBuild = 0xB72F80, kModelSphere = 0xB6E8C0, kUpdateWorld = 0xB6DB70, kSubmit = 0xB1F4D0, kViewProj = 0xB70490;
constexpr int kBuckets = 8;   // < 1, 2, 4, 8, 16, 32, 64, more pixels
bool g_countOnly; float g_limit[K_COUNT];
void* volatile g_oceanCam[3];   // 0 reflection, 1 the other branch, 2 the third submission
struct Cam { void* volatile cam; volatile LONG kind, w, h; volatile LONG seen, skipped, noSphere, modelSphere, size[kBuckets]; };
constexpr int kCams = 24; Cam g_cam[kCams];   // counters may lose a tick between two threads: statistics only
volatile LONG g_calls, g_skips, g_lost; LONG g_lastSkips; volatile LONG g_nextLog;

Cam* Slot(void* cam) {
    for (int i = 0; i < kCams; i++) {
        void* c = g_cam[i].cam;
        if (c == cam) return &g_cam[i];
        if (!c && !InterlockedCompareExchangePointer(&g_cam[i].cam, cam, nullptr)) return &g_cam[i];
        if (g_cam[i].cam == cam) return &g_cam[i];
    }
    return nullptr;
}
void Report() {
    const LONG now = static_cast<LONG>(GetTickCount()), due = g_nextLog;
    if (due && now - due < 0) return;
    if (InterlockedCompareExchange(&g_nextLog, (now + 20000) | 1, due) != due || !due) return;
    for (Cam& c : g_cam) {
        if (!c.cam || !c.seen) continue;
        const LONG* s = const_cast<const LONG*>(c.size);
        Log("view_cull: cam %p %s %ldx%ld: meshes %ld, skipped %ld, no sphere %ld, model sphere %ld | by size <1:%ld <2:%ld <4:%ld <8:%ld <16:%ld <32:%ld <64:%ld more:%ld", c.cam, kName[c.kind], c.w, c.h,
            c.seen, c.skipped, c.noSphere, c.modelSphere, s[0], s[1], s[2], s[3], s[4], s[5], s[6], s[7]);
        c.seen = c.skipped = c.noSphere = c.modelSphere = 0; for (volatile LONG& v : c.size) v = 0;
    }
}
// diameter in pixels; a huge number = keep (no safe answer). Written so that a NaN keeps the mesh.
float Pixels(const float* m, const float* world, const float* sph, float w, float h) {
    const float x = sph[0] * world[0] + sph[1] * world[4] + sph[2] * world[8] + world[12];
    const float y = sph[0] * world[1] + sph[1] * world[5] + sph[2] * world[9] + world[13];
    const float z = sph[0] * world[2] + sph[1] * world[6] + sph[2] * world[10] + world[14];
    float r2 = 0;
    for (int i = 0; i < 12; i += 4) { const float l = world[i] * world[i] + world[i + 1] * world[i + 1] + world[i + 2] * world[i + 2]; if (!(l <= r2)) r2 = l; }
    const float r = sph[3] * sqrtf(r2);
    const float depth = x * m[3] + y * m[7] + z * m[11] + m[15] - r * sqrtf(m[3] * m[3] + m[7] * m[7] + m[11] * m[11]);   // W of the nearest point
    if (!(r > 0) || !(depth > 1e-3f)) return 1e9f;   // no size, or the eye is inside / behind
    const float sx = sqrtf(m[0] * m[0] + m[4] * m[4] + m[8] * m[8]) * w, sy = sqrtf(m[1] * m[1] + m[5] * m[5] + m[9] * m[9]) * h;
    const float px = r * (sx > sy ? sx : sy) / depth;   // 2 r * scale * size / 2
    return px >= 0 ? px : 1e9f;
}
const float kIdentity[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
bool Skip(const uint8_t* builder, const uint8_t* ctx, uint8_t* node) {
    uint8_t* cam = *reinterpret_cast<uint8_t* const*>(ctx + 8); if (!cam) return false;
    g_calls = g_calls + 1;
    if (!(g_calls & 4095)) Report();
    Cam* c = Slot(cam); if (!c) { g_lost = g_lost + 1; return false; }
    const float* m = reinterpret_cast<const float*(__thiscall*)(void*)>(kViewProj)(cam);
    const uint8_t* vp = *reinterpret_cast<uint8_t* const*>(cam + 0x180); if (!m || !vp) return false;
    const int w = *reinterpret_cast<const int*>(vp + 0x10), h = *reinterpret_cast<const int*>(vp + 0x14);
    const Kind k = cam == g_oceanCam[0] ? K_REFLECT : cam == g_oceanCam[1] ? K_REFRACT : cam == g_oceanCam[2] ? K_OCEAN3 : w == h && w >= 512 ? K_SHADOW : K_MAIN;
    c->kind = k; c->w = w; c->h = h; c->seen = c->seen + 1;
    if (w < 16 || h < 16 || w > 16384 || h > 16384) return false;
    const float *world, *sphere;
    if (builder[0x80]) {
        if (!(node[0x5C] & 2)) reinterpret_cast<void(__thiscall*)(void*)>(kUpdateWorld)(node);   // 0xB72FB3 does the same
        world = reinterpret_cast<const float*>(node + 0xF0); sphere = reinterpret_cast<const float*>(builder + 0x84);
    } else if ((node[0x138] & 3) && (*reinterpret_cast<const uintptr_t* const*>(node))[0x48 / 4] == kModelSphere) {   // 0xB749D9..0xB749E9
        world = kIdentity; sphere = reinterpret_cast<const float*(__thiscall*)(void*)>(kModelSphere)(node);
        c->modelSphere = c->modelSphere + 1;
    } else { c->noSphere = c->noSphere + 1; return false; }
    const float px = Pixels(m, world, sphere, static_cast<float>(w), static_cast<float>(h));
    int b = 0; for (float lim = 1; b < kBuckets - 1 && !(px < lim); lim *= 2) b++;
    c->size[b] = c->size[b] + 1;
    if (!(px < g_limit[k])) return false;
    c->skipped = c->skipped + 1;
    if (g_countOnly) return false;
    g_skips = g_skips + 1;
    return true;
}
using BuildFn = uint32_t(__thiscall*)(void*, void*, void*, float, float, uint32_t);
uintptr_t g_next;   // what 0xB72F80 ran before us: the C++ version, or the trampoline
uintptr_t g_body = kBuild + 7;
__declspec(naked) void Tramp() { __asm { sub esp, 18h } __asm { mov eax, [esp + 1Ch] } __asm { jmp dword ptr [g_body] } }
uint32_t __fastcall Build(void* builder, void*, void* ctx, void* node, float a, float b, uint32_t inside) {
    if (Skip(static_cast<const uint8_t*>(builder), static_cast<const uint8_t*>(ctx), static_cast<uint8_t*>(node))) return 0;
    return reinterpret_cast<BuildFn>(g_next)(builder, ctx, node, a, b, inside);
}
using SubmitFn = uint32_t(__thiscall*)(void*, void*, void*, void*, uint32_t, uint32_t);   // ret 14h = 5 args
template <int N> uint32_t __fastcall Submit(void* self, void*, void* roots, void* cam, void* target, uint32_t d, uint32_t e) {
    g_oceanCam[N] = cam;
    return reinterpret_cast<SubmitFn>(kSubmit)(self, roots, cam, target, d, e);
}
bool IsCall(uintptr_t at, uintptr_t to) {
    const uint8_t* p = reinterpret_cast<const uint8_t*>(at); int32_t rel; memcpy(&rel, p + 1, 4);
    return p[0] == 0xE8 && at + 5 + rel == to;
}
void PatchCall(uintptr_t at, const void* to) {
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(to) - (at + 5)); DWORD old;
    if (!VirtualProtect(reinterpret_cast<void*>(at), 5, PAGE_EXECUTE_READWRITE, &old)) return;
    memcpy(reinterpret_cast<void*>(at + 1), &rel, 4);
    VirtualProtect(reinterpret_cast<void*>(at), 5, old, &old); FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(at), 5);
}
}  // namespace

void Install() {
    if (!IniInt("view_cull", "enabled", 0)) return;
    g_countOnly = IniInt("view_cull", "count_only", 0) != 0;
    g_limit[K_SHADOW] = IniFloat("view_cull", "shadow_px", 0.f); g_limit[K_REFLECT] = IniFloat("view_cull", "reflect_px", 0.f);
    struct { uintptr_t at, to; const void* fn; } const s[] = {
        {0xB9F6D0, kSubmit, reinterpret_cast<const void*>(&Submit<0>)}, {0xB9F3F9, kSubmit, reinterpret_cast<const void*>(&Submit<1>)},
        {0xB9F836, kSubmit, reinterpret_cast<const void*>(&Submit<2>)}};
    for (const auto& x : s) if (!IsCall(x.at, x.to)) { Log("view_cull: %08X is not the expected call, nothing installed", x.at); return; }
    auto* e = reinterpret_cast<uint8_t*>(kBuild); static const uint8_t orig[7] = {0x83, 0xEC, 0x18, 0x8B, 0x44, 0x24, 0x1C};
    if (!memcmp(e, orig, sizeof orig)) g_next = reinterpret_cast<uintptr_t>(&Tramp);
    else if (e[0] == 0xE9) { int32_t rel; memcpy(&rel, e + 1, 4); g_next = kBuild + 5 + rel; }
    else { Log("view_cull: unknown bytes at %08X, nothing installed", kBuild); return; }
    g_nextLog = static_cast<LONG>(GetTickCount() + 20000) | 1;
    for (const auto& x : s) PatchCall(x.at, x.fn);
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&Build) - (kBuild + 5)); DWORD old;
    if (!VirtualProtect(e, 7, PAGE_EXECUTE_READWRITE, &old)) return;
    const bool fresh = e[0] != 0xE9; e[0] = 0xE9; memcpy(e + 1, &rel, 4); if (fresh) e[5] = e[6] = 0x90;
    VirtualProtect(e, 7, old, &old); FlushInstructionCache(GetCurrentProcess(), e, 7);
    Log("view_cull: in front of %s at %08X", fresh ? "the exe's mesh builder" : "the C++ mesh builder", g_next);
    Log("view_cull: installed, %s, shadow_px=%.1f reflect_px=%.1f", g_countOnly ? "counting only" : "skipping small meshes", g_limit[K_SHADOW], g_limit[K_REFLECT]);
    CompRegister("view_cull", g_countOnly ? "shadow" : "replace", [](CompStats& c) { c.calls = g_calls; c.fallback = g_lost; c.bad = 0; });
}
}  // namespace ultra::viewcull
