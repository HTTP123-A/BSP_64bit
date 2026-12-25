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
// flag the walk of the main view reaches is sent to the renderer as one record (flag_packet.h): the rest frame of its cloth through the FlagModel's world matrix,
// turned into the relative wind (true wind of [flags] wind / wind_from minus the ship's own velocity), wave amplitude / frequency / droop from that
// wind (flag_wave.h). The renderer draws all of them with one instanced draw per level of detail.
// A node's world matrix is made only when somebody asks for it (Node::flags bit 2). For a flag that was the draw we leave out, so the record must ask
// itself (hot::refreshWorld); without it the records of B20.10 - B20.12 stood at the origin of the map and the renderer left them out (flaggpu2 24/12).
// How many flags the game has in its main view goes to the renderer apart from the records (OP_FLAG_VIEW); it compares that with what it draws.
// Read only otherwise: no other field of the game is written.
#include "../shared/owners.h"
#include "../shared/exe_fields.h"
#include "../shared/game.h"
#include "../scene/scene_walk.h"      // the walk's camera, the node's world matrix and bounds
#include "../../../d3d9/ring.h"
#include "../../../renderer/src/host_dx11/flag_packet.h"
#include "../../../renderer/src/host_dx11/flag_wave.h"
#include "../exe/addresses.h"
#include "../weapons/clock.h"   // weapons::gameTime(): the one reader of the mission clock
#include "../mission/worlds_ended.h"
#include <windows.h>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace ultra { int IniInt(const char*, const char*, int); }   // bsp_ultra.ini + the player's settings (Options menu)

namespace x32 { void glog(const char* format, ...); std::wstring path_map(const std::wstring& guest, bool write); uint32_t path_miss(const std::wstring& guest); const std::wstring& game_dir(); }   // runtime/paths.cpp
namespace x32::gfx { struct Lock { Lock(); ~Lock(); }; }   // d3d9/facade.h: every ring call is made under it

namespace fx::flags {
namespace {
using x32::u32;
namespace fn = ::game::exe::fn;           // flagModel::updateWave 70AA70, effects::FlagCloth_LockVertexBuffer 70A710, render::FlagModel_Render 70AC00
// FlagModel (Node + GeneratedModel): world +F0h (hot_node.h), name String +18Ch {length, characters}, cloth +194h
// FlagCloth: place +08h, columns +3Ch, rows +40h, column gap +5Ch, row gap +60h, uv +64h..+70h
constexpr u32 kWorld = offsetof(exe_fields::Node, world), kNameLen = offsetof(exe_fields::FlagModel, name.length),
              kNameText = offsetof(exe_fields::FlagModel, name.characters), kCloth = offsetof(exe_fields::FlagModel, cloth);
constexpr u32 kPoints = offsetof(exe_fields::FlagCloth, points), kColumns = offsetof(exe_fields::FlagCloth, columns), kRows = offsetof(exe_fields::FlagCloth, rows),
              kCorners = offsetof(exe_fields::FlagCloth, textureCorners);

template <class T> T at(u32 address) { T v; memcpy(&v, x32::gp<void>(address), sizeof v); return v; }
using exe_fields::plausible;
double now() { static LARGE_INTEGER f{}; if (!f.QuadPart) QueryPerformanceFrequency(&f); LARGE_INTEGER q; QueryPerformanceCounter(&q); return double(q.QuadPart) / double(f.QuadPart); }

struct Config { int gpu = 0, quality = 2, stats = 1, plant = 0; float wind = 6.0f, windFrom = 45.0f; };
Config readConfig() {                                                     // clean\replace.ini [flags] flags_gpu= ...: last value wins (boot.ini flags_gpu appends a section)
    Config c;
    if (FILE* f = _fsopen("clean\\replace.ini", "r", _SH_DENYNO)) {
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
    c.plant = ultra::IniInt("flags", "flags_plant", 0);                  // a planted fault for the check of flags drawn / flags in view: 1 = three of four records are lost, 2 = the matrix a node has before anybody asks for its world place (the fault of B20.10)
    return c;
}
const Config& cfg() { static const Config c = readConfig(); return c; }
bool hostTakes() { return (*x32::ring::host_caps() & flagpk::kHostCapFlags) != 0; }
bool gpuOn() { return cfg().gpu && hostTakes(); }

// ---- statistics of both paths (logged every 600 frames of the ring)
struct Stats {
    double waveS = 0, lockS = 0, renderS = 0, sendS = 0;                 // seconds in the game's cloth, its vertex writes, FlagModel_Render, our records
    u32 waves = 0, locks = 0, renders = 0, drawn = 0, sent = 0, refused = 0, frames = 0, lastFrame = ~0u;
    u32 viewTotal = 0, sentTotal = 0, viewTold = 0;                       // running: flags in the main view, records written; what the renderer was told
    u32 uniqueNow = 0, uniqueMax = 0; std::vector<u32> seen;              // FlagModels reached this frame (dedup over views)
    bool toldGpu = false;
};
Stats& st() { static Stats s; return s; }
void frameTick() {
    Stats& s = st();
    const u32 f = x32::ring::frame();
    if (f == s.lastFrame) return;
    s.lastFrame = f; ++s.frames;
    if (s.viewTotal != s.viewTold && gpuOn()) {
        const flagpk::View v{s.viewTotal, s.sentTotal};
        x32::gfx::Lock lock;
        if (unsigned char* p = x32::ring::begin(flagpk::OP_FLAG_VIEW, sizeof v, 0)) { memcpy(p, &v, sizeof v); s.viewTold = s.viewTotal; }
    }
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
    const u32 place = at<u32>(cloth + kPoints);
    const int w = at<int>(cloth + kColumns), h = at<int>(cloth + kRows);
    if (plausible(place) && w >= 2 && h >= 2 && w <= 256 && h <= 256) {
        auto P = [&](int i) { float v[3]; memcpy(v, x32::gp<void>(place + 12u * u32(i)), 12); return flagw::V3{v[0], v[1], v[2]}; };
        const flagw::V3 o = P(0), down = flagw::sub(P((h - 1) * w), o);
        flagw::V3 fly{0, 0, 0};
        for (int row = 0; row < h; ++row) fly = flagw::add(fly, flagw::sub(P(row * w + w - 1), P(row * w)));
        fly = flagw::mul(fly, 1.0f / float(h));
        const float gap = at<float>(cloth + 0x5C), flyLen = gap > 0 && std::isfinite(gap) ? gap * float(w - 1) : flagw::len(fly);
        const flagw::V3 dn = flagw::unit(down), fd = flagw::unit(flagw::sub(fly, flagw::mul(dn, flagw::dot(fly, dn))));
        r.rest.origin = o; r.rest.down = down; r.rest.fly = flagw::mul(fd, flyLen);
        for (int i = 0; i < 4; ++i) r.rest.uv[i] = at<float>(cloth + kCorners + 4u * u32(i));
        r.ok = flagw::len(down) > 1e-4f && flyLen > 1e-4f && std::isfinite(o.x + o.y + o.z + down.x + down.y + down.z + fd.x + fd.y + fd.z);
        x32::glog("flags: cloth %08X %dx%d, staff (%.3f %.3f %.3f) -> (%.3f %.3f %.3f), fly %.3f along (%.2f %.2f %.2f), uv %.2f %.2f %.2f %.2f%s", cloth, w, h, o.x, o.y, o.z,
                  down.x, down.y, down.z, flyLen, fd.x, fd.y, fd.z, r.rest.uv[0], r.rest.uv[1], r.rest.uv[2], r.rest.uv[3], r.ok ? "" : " - NOT USABLE, flags of this cloth stay away");
    }
    m[cloth] = r; out = r.rest; return r.ok;
}

// ---- textures: the FlagModel's name (Flag_SelectNationTexture: japanflag.tga, usaflag.tga, ...) -> a slot of the renderer's texture array
// the game's own file rules (runtime/paths.cpp: player's folder first, then the game folder, any case on Linux). models\textures is where the game's flags are
std::string dataPath(const char* name) {
    const std::wstring file(name, name + strlen(name));
    for (const wchar_t* dir : {L"\\models\\textures\\", L"\\textures\\models\\", L"\\textures\\", L"\\models\\"}) {
        const std::wstring guest = x32::game_dir() + dir + file;
        if (x32::path_miss(guest)) continue;
        const std::wstring real = x32::path_map(guest, false);
        std::string out;
#ifdef _WIN32
        if (GetFileAttributesW(real.c_str()) == INVALID_FILE_ATTRIBUTES) continue;   // path_miss only knows the names it has listed
        const int n = WideCharToMultiByte(CP_UTF8, 0, real.c_str(), int(real.size()), nullptr, 0, nullptr, nullptr);
        out.resize(size_t(n)); WideCharToMultiByte(CP_UTF8, 0, real.c_str(), int(real.size()), out.data(), n, nullptr, nullptr);
#else
        for (const wchar_t ch : real) out += char(ch);                    // a host path: UTF-8 bytes, one in each wchar_t
#endif
        return out;
    }
    return name;                                                          // the renderer says BSPCHECK flags_texture FAIL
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
    const flagw::V3 velocity = k.v;  // clear destroys the node containing k
    if (m.size() > 4 * flagpk::kMaxInst) m.clear();
    return velocity;
}

// a cloth of the next mission at an old one's address would be drawn in the old one's frame (place on the staff, size, corners of the picture)
// both tables are kept by address: another flag of the next mission may lie there (its clock is behind ours: it would keep the old ship's speed)
std::unordered_map<u32, u32>& flagTimes() { static std::unordered_map<u32, u32> times; return times; }
void forgetOldWorld() {
    static u32 known = 0;
    const u32 ended = ::mission_end::worldsEnded.load();
    if (known == ended) return;
    known = ended;
    rests().clear(); tracks().clear(); flagTimes().clear();
}
void sendInstance(u32 self, float fadeArg, float opacity, bool seen) {
    const double t0 = now();
    const u32 cloth = at<u32>(self + kCloth);
    forgetOldWorld();
    flagw::Rest rest;
    if (!plausible(cloth) || !restOf(cloth, rest)) return;
    hot::refreshWorld(*x32::gp<hot::Node>(self));                         // nobody else asks for it while the game does not draw the flag
    flagw::M4 world; memcpy(&world, x32::gp<void>(self + kWorld), sizeof world);
    if (cfg().plant == 2) { world = {}; for (int i = 0; i < 4; ++i) world.r[i][i] = 1.0f; }
    const float time = ::weapons::gameTime();
    const flagw::V3 hoist = flagw::point(world, rest.origin);
    if (!std::isfinite(hoist.x + hoist.y + hoist.z)) return;
    const flagw::V3 ship = velocityOf(self, hoist, time);
    const float a = cfg().windFrom * 0.01745329f;                       // wind FROM this bearing: it blows toward the opposite one
    const flagw::V3 trueWind{-std::sin(a) * cfg().wind, 0.0f, -std::cos(a) * cfg().wind};
    const flagw::V3 rel = flagw::sub(trueWind, ship);
    const float fade = fadeArg <= 0.4f ? 1.0f : flagw::clamp01((0.5f - fadeArg) / 0.1f);   // 0x70AC00: alpha = (0.5 - max(arg2, 0.4)) / 0.1 * arg3
    flagpk::Inst in = flagw::build(self, slotOf(self), world, rest, rel, time, fade * opacity, u32(cfg().quality));
    in.seen = seen;
    if (cfg().plant == 1) { static u32 k; if (++k % 4) return; }
    {
        x32::gfx::Lock lock;
        unsigned char* p = x32::ring::begin(flagpk::OP_FLAG_INST, sizeof in, 0);
        if (!p) { ++st().refused; return; }
        memcpy(p, &in, sizeof in);
    }
    ++st().sent; ++st().sentTotal;
    if (!st().toldGpu) {
        st().toldGpu = true;
        x32::glog("flags: first flag sent (gpu): model %08X hoist %.1f %.1f %.1f, fly %.2f m, staff %.2f m, relative wind %.1f m/s -> amp %.2f m, %.2f Hz, droop %.2f",
                  self, hoist.x, hoist.y, hoist.z, std::sqrt(in.fly[0] * in.fly[0] + in.fly[1] * in.fly[1] + in.fly[2] * in.fly[2]),
                  std::sqrt(in.down[0] * in.down[0] + in.down[1] * in.down[1] + in.down[2] * in.down[2]), flagw::len(rel), in.amp, in.freq, in.droop);
    }
    if (cfg().stats) {                                                    // each flag once, at its 60th record (its ship's speed is known then): where it stands, a close-up can be compared with it
        auto& times = flagTimes();
        if (times.size() < 64 || times.count(self))
            if (++times[self] == 60)
                x32::glog("flags: flag %u model %08X slot %u at %.1f %.1f %.1f, fly %.2f m toward (%.2f %.2f %.2f), staff %.2f m, ship %.1f m/s (%.1f %.1f), relative wind %.1f m/s (%.1f %.1f), amp %.2f m, %.2f Hz, phase %.2f, fade %.2f, %s", u32(times.size()), self, in.slot,
                          hoist.x, hoist.y, hoist.z, flagw::len({in.fly[0], in.fly[1], in.fly[2]}), in.fly[0], in.fly[1], in.fly[2], flagw::len({in.down[0], in.down[1], in.down[2]}), flagw::len(ship), ship.x, ship.z,
                          flagw::len(rel), rel.x, rel.z, in.amp, in.freq, in.phase, in.fade, seen ? "in view" : "out of view");
    }
    st().sendS += now() - t0;
}

// is the middle of this flag in the main view: the test the game's own draw makes (0xB748E0: the node's bounds against the planes of the view), for the
// centre alone, and near enough for the quality. (The whole sphere touches the view while the flag stands just outside the picture: 240 frames of one
// camera cut counted as not drawn.) Asked of the game's node, not of our record: that is what makes the count a check of the records
bool inMainView(x32::Cpu& c, const hot::Walk& walk, u32 self, float opacity) {
    constexpr float kFaintest = 0.03f;                                    // scene_walk.cpp kInvisible
    hot::Node& node = *x32::gp<hot::Node>(self);
    hot::Camera& camera = *walk.camera.get();
    if (!(opacity * node.opacity > kFaintest)) return false;
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    const hot::Sphere bounds = hot::boundsOf(c, node);
    bool inside = hot::sidesOf(c, camera, hot::boundsOf(c, node)) != hot::kOutside;   // makes the planes of the view when they are not there yet
    if (inside && (camera.state & hot::kPlanesReady)) inside = hot::classify(camera.planes, hot::Sphere{bounds.centre, 0.0f}) != hot::kOutside;
    c.eax = eax; c.ecx = ecx; c.edx = edx;
    if (!inside) return false;
    hot::refreshWorld(camera);
    const flagw::V3 d{bounds.centre.x - camera.place().x, bounds.centre.y - camera.place().y, bounds.centre.z - camera.place().z};
    return flagw::len(d) < flagw::qualityOf(u32(cfg().quality)).cullM;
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
        const u32 walkAt = at<u32>(c.esp + 4);
        const hot::Walk* walk = plausible(walkAt) ? x32::gp<hot::Walk>(walkAt) : nullptr;
        constexpr u32 kMainView = 0;                                      // Camera::kind of the game camera (camera.cpp setKind); the renderer draws no flags in the others
        if (draws && walk && walk->camera && walk->camera->kind == kMainView && firstThisFrame(self)) {
            const float opacity = at<float>(c.esp + 12);
            const bool seen = inMainView(c, *walk, self, opacity);
            if (seen) ++st().viewTotal;
            sendInstance(self, fadeArg, opacity * x32::gp<hot::Node>(self)->opacity, seen);
        }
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
    const Fn w = wrap_fn(fn::flagModel::updateWave, &waveWrapped);
    if (!w || w == &waveWrapped) { glog("flags: no function at %08X (or wrapped twice), off", fn::flagModel::updateWave); return; }
    g_waveNext = w;
    const Fn l = wrap_fn(fn::effects::FlagCloth_LockVertexBuffer, &lockWrapped);
    if (l && l != &lockWrapped) g_lockNext = l;
    const Fn r = g_lockNext ? wrap_fn(fn::render::FlagModel_Render, &renderWrapped) : nullptr;
    if (r && r != &renderWrapped) g_renderNext = r;
    if (!g_lockNext || !g_renderNext) {                                   // put back what is there: the game's flags stay
        if (g_lockNext) wrap_fn(fn::effects::FlagCloth_LockVertexBuffer, g_lockNext);
        wrap_fn(fn::flagModel::updateWave, g_waveNext);
        g_waveNext = g_lockNext = g_renderNext = nullptr;
        glog("flags: no function at %08X / %08X: the game's cloth flags stay", fn::effects::FlagCloth_LockVertexBuffer, fn::render::FlagModel_Render);
        return;
    }
    if (c.plant) glog("flags: PLANT %d (a test: the check of flags drawn / flags in view must say FAIL)", c.plant);
    glog("flags: on, gpu=%d quality=%d stats=%d wind %.1f m/s from %.0f deg (gpu path only with a renderer that takes flag records, bit %u)",
         c.gpu, c.quality, c.stats, c.wind, c.windFrom, flagpk::kHostCapFlags);
}
}  // namespace x32
extern "C" int x64_keep_flags() { return 1; }
