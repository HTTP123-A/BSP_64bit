// flags.cpp - GPU flags (vflag 22/12): module "flags" ([flags] in clean\replace.ini; boot.ini flags_gpu=N appends it, see boot/launcher.cpp).
//
// What the game does (measured in this module, [flags] stats=1, and read from the code):
//   0x737870 frame hook -> 0x8E2560 FlagCloth_ProcessFrame: three shared cloths (globals E19B04/08/0C, 16 x 16 points, springs) are moved
//   every frame by 0x70AA70 (native SSE since hot_flag) and then 0x70A710 writes each cloth's 512 vertices (both sides) through the translated
//   code into its GameGrid buffer under the renderer's lock, which is uploaded again. Every flag of a nation shares one of the three cloths, so
//   all flags of a kind wave in step, toward the same model-space "wind", whatever the ship does. Each FlagModel (0x70BFC0, one per unit with a flag
//   node, size 19Ch) is then an ordinary model: 0x70AC00 FlagModel_Render emits its mesh in every view (main, reflection, under water, shadow
//   picture, shadow map: shaders flag0/1/3/6/sha) = one draw per flag and pass, with a vertex buffer that changes every frame.
//
// [flags] gpu=1 (and a renderer with flagpk::kHostCapFlags): the cloth no longer runs (0x70AA70 and 0x70A710 return at once) and 0x70AC00 emits
// nothing (it is called with its fade argument at 1.0, so it still passes the view mask to its children and returns before drawing). Instead every
// flag the scene walk reaches is sent to the renderer as one record (flag_packet.h): the rest frame of its cloth through the FlagModel's world matrix,
// turned into the relative wind (true wind of [flags] wind / wind_from minus the ship's own velocity), wave amplitude / frequency / droop from that
// wind (flag_wave.h). The renderer draws all of them with one instanced draw per level of detail.
// Read only otherwise: no field of the game is written.
#include "../shared/owners.h"
#include "../shared/game.h"
#include "../../../d3d9/ring.h"
#include "../../../renderer/src/host_dx11/flag_packet.h"
#include "../../../renderer/src/host_dx11/flag_wave.h"
#include "../exe/addresses.h"
#include <windows.h>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace ultra { int IniInt(const char*, const char*, int); }   // bsp_ultra.ini + the player's settings (Options menu)

namespace x32::gfx { struct Lock { Lock(); ~Lock(); }; }   // d3d9/facade.h: every ring call is made under it

namespace fx::flags {
namespace {
using x32::u32;
constexpr u32 kWave = ::game::exe::fn::flagModel::updateWave, kLockVb = ::game::exe::fn::effects::FlagCloth_LockVertexBuffer,
              kRender = ::game::exe::fn::render::FlagModel_Render;   // 70AA70, 70A710, 70AC00: BSP_FlagModel_UpdateWave, BSP_FlagCloth_LockVertexBuffer, BSP_FlagModel_Render
// FlagModel (Node + GeneratedModel): world +F0h (hot_node.h), name String +18Ch {length, characters}, cloth +194h
// FlagCloth: place +08h, columns +3Ch, rows +40h, column gap +5Ch, row gap +60h, uv +64h..+70h
constexpr u32 kWorld = 0xF0, kNameLen = 0x18C, kNameText = 0x190, kCloth = 0x194;

template <class T> T at(u32 address) { T v; memcpy(&v, x32::gp<void>(address), sizeof v); return v; }
bool plausible(u32 address) { return address >= 0x10000u && address < 0xFFFF0000u; }
double now() { static LARGE_INTEGER f{}; if (!f.QuadPart) QueryPerformanceFrequency(&f); LARGE_INTEGER q; QueryPerformanceCounter(&q); return double(q.QuadPart) / double(f.QuadPart); }

struct Config { int gpu = 0, quality = 2, stats = 1; float wind = 6.0f, windFrom = 45.0f; };
Config readConfig() {                                                     // clean\replace.ini [flags] flags_gpu= ...: last value wins (boot.ini flags_gpu appends a section)
    Config c;
    if (FILE* f = _fsopen("clean\\replace.ini", "r", 0x40)) {
        char l[200], name[64]; bool inside = false; int v; float x;
        while (fgets(l, sizeof l, f)) {
            if (sscanf_s(l, " [%63[^]]]", name, 64u) == 1) { inside = !_stricmp(name, "flags"); continue; }
            if (!inside || l[0] == ';') continue;                         // keys flags_*: replace.ini lines are module switches too (rep_rules.h), no short names
            if (sscanf_s(l, " flags_gpu = %d", &v) == 1) c.gpu = v;
            else if (sscanf_s(l, " flags_quality = %d", &v) == 1) c.quality = v < 1 ? 1 : v > 3 ? 3 : v;
            else if (sscanf_s(l, " flags_stats = %d", &v) == 1) c.stats = v;
            else if (sscanf_s(l, " flags_wind_from = %f", &x) == 1) c.windFrom = x;
            else if (sscanf_s(l, " flags_wind = %f", &x) == 1) c.wind = x < 0 ? 0 : x > 40 ? 40 : x;
        }
        fclose(f);
    }
    // B20.8: Options > Graphics "Flags" writes [flags] of the player's settings (bsp_ultra.ini ships flags_gpu=0): GPU when either says so;
    // the menu's quality when the menu turned it on, else replace.ini's (boot.ini flags_gpu / flags_quality)
    const int menuGpu = ultra::IniInt("flags", "flags_gpu", 0), menuQuality = ultra::IniInt("flags", "flags_quality", 2);
    if (menuGpu) { c.gpu = menuGpu; c.quality = menuQuality < 1 ? 1 : menuQuality > 3 ? 3 : menuQuality; }
    return c;
}
const Config& cfg() { static const Config c = readConfig(); return c; }
bool hostTakes() { return (*x32::ring::host_caps() & flagpk::kHostCapFlags) != 0; }
bool gpuOn() { return cfg().gpu && hostTakes(); }

// ---- statistics of both paths (logged every 600 frames of the ring)
struct Stats {
    double waveS = 0, lockS = 0, renderS = 0, sendS = 0;                 // seconds in the game's cloth, its vertex writes, FlagModel_Render, our records
    u32 waves = 0, locks = 0, renders = 0, drawn = 0, sent = 0, refused = 0, frames = 0, lastFrame = ~0u;
    u32 uniqueNow = 0, uniqueMax = 0; std::vector<u32> seen;              // FlagModels reached this frame (dedup over views)
    bool toldGpu = false;
};
Stats& st() { static Stats s; return s; }
void frameTick() {
    Stats& s = st();
    const u32 f = x32::ring::frame();
    if (f == s.lastFrame) return;
    s.lastFrame = f; ++s.frames;
    if (s.uniqueNow > s.uniqueMax) s.uniqueMax = s.uniqueNow;
    s.uniqueNow = 0; s.seen.clear();
    if (cfg().stats && s.frames % 600 == 0) {
        const double n = 600.0;
        x32::glog("flags: %s, per frame: at most %u flag models reached, %.1f FlagModel_Render calls (%.1f drawing), cloth %.3f ms (%.1f waves), vertex writes %.3f ms (%.1f), render calls %.3f ms, records %.3f ms (%.1f sent, %u refused)",
                  gpuOn() ? "gpu" : "game cloth", s.uniqueMax, s.renders / n, s.drawn / n, s.waveS * 1e3 / n, s.waves / n,
                  s.lockS * 1e3 / n, s.locks / n, s.renderS * 1e3 / n, s.sendS * 1e3 / n, s.sent / n, s.refused);
        s.waveS = s.lockS = s.renderS = s.sendS = 0; s.waves = s.locks = s.renders = s.drawn = s.sent = s.refused = 0; s.uniqueMax = 0;
    }
}
bool firstThisFrame(u32 self) {
    Stats& s = st();
    for (u32 v : s.seen) if (v == self) return false;
    s.seen.push_back(self); ++s.uniqueNow; return true;
}

// ---- the cloth's rest frame (in gpu mode the cloth never moves: its points are the grid the game built)
struct ClothRest { flagw::Rest rest; bool ok = false; };
std::unordered_map<u32, ClothRest>& rests() { static std::unordered_map<u32, ClothRest> m; return m; }
bool restOf(u32 cloth, flagw::Rest& out) {
    auto& m = rests();
    auto it = m.find(cloth);
    if (it != m.end()) { out = it->second.rest; return it->second.ok; }
    ClothRest r;
    const u32 place = at<u32>(cloth + 0x08);
    const int w = at<int>(cloth + 0x3C), h = at<int>(cloth + 0x40);
    if (plausible(place) && w >= 2 && h >= 2 && w <= 256 && h <= 256) {
        auto P = [&](int i) { float v[3]; memcpy(v, x32::gp<void>(place + 12u * u32(i)), 12); return flagw::V3{v[0], v[1], v[2]}; };
        const flagw::V3 o = P(0), down = flagw::sub(P((h - 1) * w), o);
        flagw::V3 fly{0, 0, 0};
        for (int row = 0; row < h; ++row) fly = flagw::add(fly, flagw::sub(P(row * w + w - 1), P(row * w)));
        fly = flagw::mul(fly, 1.0f / float(h));
        const float gap = at<float>(cloth + 0x5C), flyLen = gap > 0 && std::isfinite(gap) ? gap * float(w - 1) : flagw::len(fly);
        const flagw::V3 dn = flagw::unit(down), fd = flagw::unit(flagw::sub(fly, flagw::mul(dn, flagw::dot(fly, dn))));
        r.rest.origin = o; r.rest.down = down; r.rest.fly = flagw::mul(fd, flyLen);
        for (int i = 0; i < 4; ++i) r.rest.uv[i] = at<float>(cloth + 0x64 + 4u * u32(i));
        r.ok = flagw::len(down) > 1e-4f && flyLen > 1e-4f && std::isfinite(o.x + o.y + o.z + down.x + down.y + down.z + fd.x + fd.y + fd.z);
        x32::glog("flags: cloth %08X %dx%d, staff (%.3f %.3f %.3f) -> (%.3f %.3f %.3f), fly %.3f along (%.2f %.2f %.2f), uv %.2f %.2f %.2f %.2f%s", cloth, w, h, o.x, o.y, o.z,
                  down.x, down.y, down.z, flyLen, fd.x, fd.y, fd.z, r.rest.uv[0], r.rest.uv[1], r.rest.uv[2], r.rest.uv[3], r.ok ? "" : " - NOT USABLE, flags of this cloth stay away");
    }
    m[cloth] = r; out = r.rest; return r.ok;
}

// ---- textures: the FlagModel's name (Flag_SelectNationTexture: japanflag.tga, usaflag.tga, ...) -> a slot of the renderer's texture array
std::string dataPath(const char* name) {
    static std::string base, overlay; static bool read = false;
    if (!read) {
        read = true;
        if (FILE* f = _fsopen("..\\bin\\boot\\paths.txt", "r", 0x40)) {   // written by the launcher: base=<game folder>, overlay=<package>\user
            char l[600];
            while (fgets(l, sizeof l, f)) {
                std::string s(l); while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
                if (!s.compare(0, 5, "base=")) base = s.substr(5); else if (!s.compare(0, 8, "overlay=")) overlay = s.substr(8);
            }
            fclose(f);
        }
    }
    for (const std::string& root : {overlay, base})
        for (const char* dir : {"\\textures\\models\\", "\\textures\\", "\\models\\"}) {
            if (root.empty()) continue;
            const std::string p = root + dir + name;
            if (GetFileAttributesA(p.c_str()) != INVALID_FILE_ATTRIBUTES) return p;
        }
    return base.empty() ? std::string(name) : base + "\\textures\\models\\" + name;
}
u32 slotOf(u32 model) {
    static std::vector<std::string> names;
    char name[64] = "Zaszlok.tga";
    const int len = at<int>(model + kNameLen); const u32 text = at<u32>(model + kNameText);
    if (len > 0 && len < 63 && plausible(text)) { memcpy(name, x32::gp<void>(text), size_t(len)); name[len] = 0; }
    for (u32 i = 0; i < names.size(); ++i) if (!_stricmp(names[i].c_str(), name)) return i;
    if (names.size() >= flagpk::kMaxSlots) return 0;
    const u32 slot = u32(names.size()); names.emplace_back(name);
    flagpk::Tex t{}; t.slot = slot; strncpy_s(t.path, dataPath(name).c_str(), _TRUNCATE);
    {
        x32::gfx::Lock lock;
        if (unsigned char* p = x32::ring::begin(flagpk::OP_FLAG_TEX, sizeof t, 0)) memcpy(p, &t, sizeof t);
    }
    x32::glog("flags: texture slot %u = %s (%s)", slot, name, t.path);
    return slot;
}

// ---- the ship's own velocity, from the staff's world position over the game clock
struct Track { flagw::V3 p, v; float t; };
std::unordered_map<u32, Track>& tracks() { static std::unordered_map<u32, Track> m; return m; }
flagw::V3 velocityOf(u32 id, flagw::V3 p, float t) {
    auto& m = tracks();
    auto it = m.find(id);
    if (it == m.end()) { m[id] = {p, {0, 0, 0}, t}; return {0, 0, 0}; }
    Track& k = it->second;
    const float dt = t - k.t;
    if (dt > 1e-3f) {
        const flagw::V3 d = flagw::sub(p, k.p);
        if (dt > 1.0f || flagw::len(d) > 60.0f) k.v = {0, 0, 0};          // a jump (respawn, camera cut of a replay): start again
        else { const flagw::V3 v = flagw::mul(d, 1.0f / dt); k.v = flagw::add(k.v, flagw::mul(flagw::sub(v, k.v), dt > 0.25f ? 1.0f : dt * 4.0f)); }
        k.p = p; k.t = t;
    }
    if (m.size() > 4 * flagpk::kMaxInst) m.clear();
    return k.v;
}

void sendInstance(u32 self, float fadeArg) {
    const double t0 = now();
    const u32 cloth = at<u32>(self + kCloth);
    flagw::Rest rest;
    if (!plausible(cloth) || !restOf(cloth, rest)) return;
    flagw::M4 world; memcpy(&world, x32::gp<void>(self + kWorld), sizeof world);
    const float time = at<float>(::game::exe::var::gameTime);
    const flagw::V3 hoist = flagw::point(world, rest.origin);
    if (!std::isfinite(hoist.x + hoist.y + hoist.z)) return;
    const flagw::V3 ship = velocityOf(self, hoist, time);
    const float a = cfg().windFrom * 0.01745329f;                       // wind FROM this bearing: it blows toward the opposite one
    const flagw::V3 trueWind{-std::sin(a) * cfg().wind, 0.0f, -std::cos(a) * cfg().wind};
    const flagw::V3 rel = flagw::sub(trueWind, ship);
    const float fade = fadeArg <= 0.4f ? 1.0f : flagw::clamp01((0.5f - fadeArg) / 0.1f);   // 0x70AC00: alpha = (0.5 - max(arg2, 0.4)) / 0.1
    const flagpk::Inst in = flagw::build(self, slotOf(self), world, rest, rel, time, fade, u32(cfg().quality));
    {
        x32::gfx::Lock lock;
        unsigned char* p = x32::ring::begin(flagpk::OP_FLAG_INST, sizeof in, 0);
        if (!p) { ++st().refused; return; }
        memcpy(p, &in, sizeof in);
    }
    ++st().sent;
    if (!st().toldGpu) {
        st().toldGpu = true;
        x32::glog("flags: first flag sent (gpu): model %08X hoist %.1f %.1f %.1f, fly %.2f m, staff %.2f m, relative wind %.1f m/s -> amp %.2f m, %.2f Hz, droop %.2f",
                  self, hoist.x, hoist.y, hoist.z, std::sqrt(in.fly[0] * in.fly[0] + in.fly[1] * in.fly[1] + in.fly[2] * in.fly[2]),
                  std::sqrt(in.down[0] * in.down[0] + in.down[1] * in.down[1] + in.down[2] * in.down[2]), flagw::len(rel), in.amp, in.freq, in.droop);
    }
    st().sendS += now() - t0;
}

x32::Fn g_waveNext = nullptr, g_lockNext = nullptr, g_renderNext = nullptr;
void waveWrapped(x32::Cpu& c) {                                           // thiscall (cloth, float dt) ret 4
    frameTick();
    if (gpuOn()) { c.esp += 8; return; }
    const double t0 = now(); g_waveNext(c); st().waveS += now() - t0; ++st().waves;
}
void lockWrapped(x32::Cpu& c) {                                           // thiscall (cloth) ret 0
    if (gpuOn()) { c.esp += 4; return; }
    const double t0 = now(); g_lockNext(c); st().lockS += now() - t0; ++st().locks;
}
void renderWrapped(x32::Cpu& c) {                                         // thiscall (model, a1, float fade, a3, a4) ret 10h
    frameTick();
    const u32 self = c.ecx;
    float fadeArg; memcpy(&fadeArg, x32::gp<void>(c.esp + 8), 4);
    ++st().renders;
    const bool draws = !(fadeArg > 0.5f);
    if (draws) ++st().drawn;
    if (gpuOn() && plausible(self)) {
        if (draws && firstThisFrame(self)) sendInstance(self, fadeArg);
        const float hide = 1.0f; memcpy(x32::gp<void>(c.esp + 8), &hide, 4);   // the game passes its view mask on and returns before it draws
        g_renderNext(c);
        return;
    }
    if (plausible(self)) firstThisFrame(self);
    const double t0 = now(); g_renderNext(c); st().renderS += now() - t0;
}
}  // namespace
}  // namespace fx::flags

namespace x32 {
// replace_install() calls it after the last row is in the table
void flags_install() {
    using namespace fx::flags;
    const Config& c = cfg();
    if (!c.gpu && !c.stats) { glog("flags: off ([flags] flags_gpu=0 flags_stats=0)"); return; }
    const Fn w = wrap_fn(kWave, &waveWrapped);
    if (!w || w == &waveWrapped) { glog("flags: no function at %08X (or wrapped twice), off", kWave); return; }
    g_waveNext = w;
    const Fn l = wrap_fn(kLockVb, &lockWrapped);
    if (l && l != &lockWrapped) g_lockNext = l;
    const Fn r = g_lockNext ? wrap_fn(kRender, &renderWrapped) : nullptr;
    if (r && r != &renderWrapped) g_renderNext = r;
    if (!g_lockNext || !g_renderNext) {                                   // put back what is there: the game's flags stay
        if (g_lockNext) wrap_fn(kLockVb, g_lockNext);
        wrap_fn(kWave, g_waveNext);
        g_waveNext = g_lockNext = g_renderNext = nullptr;
        glog("flags: no function at %08X / %08X: the game's cloth flags stay", kLockVb, kRender);
        return;
    }
    glog("flags: on, gpu=%d quality=%d stats=%d wind %.1f m/s from %.0f deg (gpu path only with a renderer that takes flag records, bit %u)",
         c.gpu, c.quality, c.stats, c.wind, c.windFrom, flagpk::kHostCapFlags);
}
}  // namespace x32
extern "C" int x64_keep_flags() { return 1; }
