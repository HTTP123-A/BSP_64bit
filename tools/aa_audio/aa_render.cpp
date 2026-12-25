// aa_render.cpp - AAMIX_1222 offline A/B of an AA barrage through the game's own mixer path (docs/proposals/aa_audio_1222.md).
// Engine: src/x64/imports/audio/au_engine.cpp (miniaudio, nrt), the master limiter (au_limiter.h), the system compressor of
// sound\soundsetup.lua; banks: the game's sound\muzzle\*.fsb (read only); events: sound\events\planes.fev read like fmod_events.h, every
// instance done like ev_get / ev_update (group per instance, max playbacks, level and pitch rules, distance curves); the new mix: aa_mix.h, the
// same calls fmod_events.h makes (AA bus, distance low-pass, pool, beds, ducking). Not the game itself: shots come from a scene table (barrels,
// rates of AA_RATES.md, bursts), positions are fixed (ships do not move), the camera does not move.
//   build: python -B tools/aa_audio/aa_ab.py build      run: aa_render <game> <outdir> <scene> <mix 0|1> [seconds]   check: aa_render <game> --check
//   SFX_1223: AA_SFX_LAYER=<sound_layer folder> renders with the layer's banks and the layer trims (aa_mix.h kLayerTrimDb); AA_SFX_ALIAS=muzzle_50calaa~t96 picks an alias bank
#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS
#include "au_engine.h"
#include "aa_mix.h"
#include <array>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <random>
#include <string>
#include <vector>

using u32 = uint32_t;
// ---------------------------------------------------------------- planes.fev (the subset fmod_events.h reads)
struct EPt { float x, y; u32 shape; }; struct EEnv { u32 kind = 0, param = 0; std::vector<EPt> p; };
struct ESnd { u32 def, loop; float start, len, vol; }; struct ELay { u32 param; std::vector<ESnd> s; std::vector<EEnv> e; };
struct EPar { std::string name; float vel, lo, hi; }; struct EDef { std::string name; float prop[32]; u32 raw[32]; std::vector<ELay> l; std::vector<EPar> p; };
struct EWave { std::string bank; u32 index, weight; }; struct ESet { u32 prop; std::vector<EWave> w; };
struct Fev { std::vector<EDef> e; std::vector<std::array<float, 15>> prop; std::vector<ESet> set; std::map<std::string, int> byName; } F;
struct Rd { const std::vector<uint8_t>& d; size_t at = 0; bool bad = false; template <class T> T get() { T v{}; if (at + sizeof v > d.size()) bad = true; else { memcpy(&v, &d[at], sizeof v); at += sizeof v; } return v; }
    u32 u() { return get<u32>(); } float f() { return get<float>(); } int16_t h() { return get<int16_t>(); }
    std::string s() { const u32 n = u(); if (n > 1000 || at + n > d.size()) { bad = true; return ""; } std::string r((const char*)&d[at], n); at += n; while (!r.empty() && !r.back()) r.pop_back(); return r; } };
void user_props(Rd& r) { for (u32 n = r.u(); n && !r.bad; --n) { r.s(); if (r.u() == 2) r.s(); else r.u(); } }
void category(Rd& r) { r.s(); for (int i = 0; i < 4; ++i) r.u(); for (u32 n = r.u(); n && !r.bad; --n) category(r); }
void event_def(Rd& r) {
    EDef e; r.u(); e.name = r.s(); for (int i = 0; i < 32; ++i) { e.raw[i] = r.u(); memcpy(&e.prop[i], &e.raw[i], 4); }
    for (u32 nl = r.u(); nl && !r.bad; --nl) {
        ELay l; r.h(); r.h(); l.param = (u32)r.h(); const int ns = r.h(), ne = r.h();
        for (int i = 0; i < ns && !r.bad; ++i) { ESnd s; s.def = (uint16_t)r.h(); s.start = r.f(); s.len = r.f(); r.u(); s.loop = r.u(); r.u(); r.u(); r.f(); r.f(); r.f(); s.vol = r.f(); r.f(); r.f(); r.u(); r.u(); l.s.push_back(s); }
        for (int i = 0; i < ne && !r.bad; ++i) { EEnv v; r.u(); r.s(); r.u(); v.kind = r.u(); for (u32 n = r.u(); n && !r.bad; --n) { EPt p; p.x = r.f(); p.y = r.f(); p.shape = r.u(); v.p.push_back(p); } v.param = r.u(); r.u(); l.e.push_back(v); }
        e.l.push_back(std::move(l));
    }
    for (u32 n = r.u(); n && !r.bad; --n) { EPar p; p.name = r.s(); p.vel = r.f(); p.lo = r.f(); p.hi = r.f(); r.u(); r.f(); r.u(); for (u32 k = r.u(); k && !r.bad; --k) r.f(); e.p.push_back(p); }
    user_props(r); for (u32 n = r.u(); n && !r.bad; --n) r.s(); F.byName[e.name] = (int)F.e.size(); F.e.push_back(std::move(e));
}
void group_def(Rd& r) { r.s(); user_props(r); const u32 ng = r.u(), ne = r.u(); for (u32 i = 0; i < ng && !r.bad; ++i) group_def(r); for (u32 i = 0; i < ne && !r.bad; ++i) event_def(r); }
bool load_fev(const std::string& path) {
    std::ifstream in(path, std::ios::binary); std::vector<uint8_t> d((std::istreambuf_iterator<char>(in)), {}); Rd r{d};
    if (r.u() != 0x31564546 || r.u() != 0x370000) return false; r.u(); r.u(); r.s();
    for (u32 n = r.u(); n && !r.bad; --n) { r.u(); r.u(); r.s(); } category(r); for (u32 n = r.u(); n && !r.bad; --n) group_def(r);
    for (u32 n = r.u(); n && !r.bad; --n) { std::array<float, 15> a; for (float& x : a) x = r.f(); F.prop.push_back(a); }
    for (u32 n = r.u(); n && !r.bad; --n) { ESet s; r.s(); s.prop = r.u(); for (u32 k = r.u(); k && !r.bad; --k) { EWave w; r.u(); w.weight = r.u(); r.s(); w.bank = r.s(); w.index = r.u(); r.u(); s.w.push_back(w); } F.set.push_back(s); }
    return !r.bad;
}
float curve(const EEnv& e, float x) {   // fmod_events.h curve()
    const auto& p = e.p; if (p.empty()) return 1; if (x <= p[0].x) return p[0].y; for (size_t i = 1; i < p.size(); ++i) if (x < p[i].x) {
        const float t = (x - p[i - 1].x) / (p[i].x - p[i - 1].x), a = p[i - 1].y, b = p[i].y; const u32 s = p[i].shape; if (s == 1) return a + (b - a) * t * t * (3 - 2 * t); if (s != 4) return a + (b - a) * t;
        const auto g = [](float u) { return (exp2f(-10 * u) - 1 / 1024.f) / (1 - 1 / 1024.f); }; return a > b ? b + (a - b) * g(t) : a + (b - a) * g(1 - t); } return p.back().y;
}
float dist_gain(const EDef& e, float dist) {   // fmod_events.h ev_dist_gain = the volume part of ev_update with the parameters at their start
    float g = e.prop[0]; if (e.l.empty()) return g; bool cd = false;
    for (const EEnv& v : e.l[0].e) if (v.kind & 8) { const EPar& p = e.p[v.param]; float x = 0; if (p.name == "(distance)") { cd = true; x = p.hi > p.lo ? (std::clamp(dist, p.lo, p.hi) - p.lo) / (p.hi - p.lo) : 0; } g *= curve(v, x); }
    if (!cd && e.prop[7] > 0) g *= e.prop[7] / std::clamp(dist, e.prop[7], std::max(e.prop[8], e.prop[7]));
    return g;
}
// ---------------------------------------------------------------- the mixer path
au::Engine* EP = new au::Engine();
#define E (*EP)
std::map<std::string, u32> g_bank, g_bankGame; u32 g_id = 100;   // g_bankGame: SFX_1223, the game's own banks the layer replaced (the beds are made from them, as fmod_events.h)
u32 bed_bank(const std::string& b) { auto k = g_bankGame.find(b); return k != g_bankGame.end() ? k->second : g_bank[b]; }
std::mt19937 g_rng(1234); float vary() { return std::uniform_real_distribution<float>(-1.f, 1.f)(g_rng); }
const u32 MODE_3D = 0x10, LOOP_OFF = 1, LOOP_NORMAL = 2;
void group(u32 id, u32 op, u32 parent = 0) { au::AuGroup g{}; g.groupId = id; g.op = op; g.parentId = parent; g.volume = 1; g.pitch = 1; E.OnGroup(g); }
void dsp(u32 id, u32 op, u32 type = 0, u32 index = 0, float v = 0, u32 target = 0) { E.OnDsp({id, op, type, index, v, target}); }
void chan(u32 ch, u32 grp, float vol, float freq, const float pos[3], bool loop, u32 dirty, bool paused = false) {
    au::AuChan s{}; s.chId = ch; s.dirty = dirty; s.volume = vol; s.frequency = freq; s.paused = paused; s.mode = MODE_3D | (loop ? LOOP_NORMAL : LOOP_OFF); s.groupId = grp; s.loopCount = loop ? -1 : 0;
    s.minDist = 1e9f; s.maxDist = 2e9f; s.panLevel = 1; memcpy(s.pos, pos, 12); for (float& m : s.mix) m = 1; E.OnChan(s);
}
const u32 ALL = au::CH_VOLUME | au::CH_FREQ | au::CH_MODE | au::CH_GROUP | au::CH_LOOPCOUNT | au::CH_MINMAX | au::CH_PANLEVEL | au::CH_3D | au::CH_PAUSED;
float g_ear[3];
aamix::Mixer M; bool g_new = false; u32 g_bus = 0, g_busDsp = 0; float g_duck = 1;

struct Voice { u32 ch = 0; float vol = 1, pitch = 1, rate = 44100; bool once = true; float svol = 1; };
struct Inst { u32 id = 0, grp = 0, lp = 0; int def = -1, fam = -1; float pos[3] = {}, rvol = 1, roct = 0, cut = 0; bool playing = false, began = false, aaOn = false, stopReq = false, tail = false; double t0 = 0; Voice v[2]; };
std::map<u32, Inst> g_inst; std::map<int, std::vector<u32>> g_live;   // per def: instances, oldest first (ev_get's e.live)
int g_starts = 0, g_drops = 0;

u32 start_voice(Inst& i, u32 set, bool loop) {
    const ESet& q = F.set[set]; const auto& pr = F.prop[q.prop]; u32 sum = 0; for (auto& w : q.w) sum += w.weight;
    u32 at = u32((vary() + 1) * 0.5f * sum), k = 0; while (k + 1 < q.w.size() && at >= q.w[k].weight) at -= q.w[k++].weight;
    const u32 bank = g_bank[q.w[k].bank], ch = ++g_id; E.Play({ch, bank, q.w[k].index, i.grp, 1, 0});
    Voice& v = i.v[loop ? 0 : 1]; v.ch = ch; v.vol = pr[4] * (pr[8] + (1 - pr[8]) * (vary() + 1) * 0.5f); v.pitch = exp2f(4 * pr[13] * vary()); v.once = !loop;
    auto s = E.sounds.find(bank); v.rate = s != E.sounds.end() && q.w[k].index < s->second->subs.size() ? (float)s->second->subs[q.w[k].index].rate : 44100.f;
    return ch;
}
void stop_inst(Inst& i) {   // ev_stop
    for (Voice& v : i.v) if (v.ch) { E.Stop(v.ch); v.ch = 0; } i.playing = false;
    if (i.aaOn) { i.aaOn = false; M.OnEnd(i.id); if (i.lp) { dsp(i.lp, au::DS_RELEASE); i.lp = 0; } }
}
void drop_inst(u32 h) { auto k = g_inst.find(h); if (k == g_inst.end()) return; stop_inst(k->second); group(k->second.grp, au::GR_RELEASE); auto& l = g_live[k->second.def]; l.erase(std::remove(l.begin(), l.end(), h), l.end()); g_inst.erase(k); }
u32 new_inst(int def, const float pos[3], double t) {   // ev_get + set3DAttributes + start
    const EDef& e = F.e[def]; auto& live = g_live[def];
    while (live.size() >= std::max(1u, e.raw[5])) { u32 worst = 0; float most = -1; for (u32 k : live) { const Inst& i = g_inst[k]; const float x = i.pos[0] - g_ear[0], y = i.pos[1] - g_ear[1], z = i.pos[2] - g_ear[2], d = i.playing ? x * x + y * y + z * z : 1e30f; if (worst == 0 || d > most * 1.21f + 100.f) { most = d; worst = k; } } drop_inst(worst); ++g_drops; }
    const u32 h = ++g_id; live.push_back(h); Inst& i = g_inst[h]; i.id = h; i.def = def; i.grp = ++g_id; group(i.grp, au::GR_CREATE); memcpy(i.pos, pos, 12); i.t0 = t; i.playing = true; ++g_starts;
    i.rvol = 1 - e.prop[3] * (vary() + 1) * 0.5f; const int semi = (int)lroundf(e.prop[2] * 48); i.roct = semi ? ((int)((vary() + 1) * 0.5f * (2 * semi + 1) * 0.9999f) - semi) / 12.f : 0;
    if (g_new) { i.fam = aamix::Classify(e.name.c_str()); }
    return h;
}
// the event layout of the muzzle families: one-shot = layer 0 sound 0 (once); loop families (Oerlikon): the looping sound plays while the
// gun fires, the once-sound (the end / tail) when it stops (the parameter passes the sustain point)
void update_inst(Inst& i, double t) {
    const EDef& e = F.e[i.def]; const bool first = !i.began; i.began = true;
    if (first && g_new && i.fam >= 0) {   // fmod_events.h aa_first
        std::vector<u32> rel; if (!M.OnFirst(i.id, i.fam, i.pos, g_ear, t, rel)) { stop_inst(i); return; }
        i.aaOn = true; if (aamix::kFamilies[i.fam].kind != aamix::K_BIG) group(i.grp, au::GR_PARENT, g_bus);
        if (M.cfg.distEq) { i.lp = ++g_id; dsp(i.lp, au::DS_CREATE, 19); dsp(i.lp, au::DS_ATTACH_GROUP, 0, 0, 0, i.grp); }
    }
    if (first) {
        const ELay& l = e.l[0]; bool loopFam = false; for (auto& s : l.s) if (!(s.loop & 1)) loopFam = true;
        for (auto& s : l.s) if (loopFam ? !(s.loop & 1) : true) { start_voice(i, s.def, !(s.loop & 1)); if (loopFam) i.v[0].svol = s.vol; else i.v[1].svol = s.vol; }
    }
    if (i.stopReq && !i.tail) {   // loop family: the loop goes, the end plays once
        i.tail = true; if (i.v[0].ch) { E.Stop(i.v[0].ch); i.v[0].ch = 0; } for (auto& s : e.l[0].s) if (s.loop & 1) { start_voice(i, s.def, false); i.v[1].svol = s.vol; }
    }
    const float dx = i.pos[0] - g_ear[0], dy = i.pos[1] - g_ear[1], dz = i.pos[2] - g_ear[2], dist = sqrtf(dx * dx + dy * dy + dz * dz);
    float g = dist_gain(e, dist) * i.rvol * (i.aaOn ? M.Gain(i.id) : 1.f);
    if (i.aaOn && i.lp) { const float cut = aamix::DistCutoff(dist); if (fabsf(cut - i.cut) > 0.03f * cut) dsp(i.lp, au::DS_PARAM, 0, 0, i.cut = cut); }
    const float oct = 4 * (e.prop[1]) + i.roct;
    bool any = false;
    for (Voice& v : i.v) if (v.ch) {
        auto c = E.chans.find(v.ch); if (c == E.chans.end() || c->second->ended) { v.ch = 0; continue; } any = true;
        chan(v.ch, i.grp, g * v.svol * v.vol, std::max(v.rate * v.pitch * exp2f(oct), 1.f), i.pos, !v.once, first || c->second->paused ? ALL : (au::CH_VOLUME | au::CH_FREQ | au::CH_3D));
    }
    if (!any && !first) i.playing = false;
}
struct Bed { u32 ch = 0, grp = 0, lp = 0; float cut = 0; };
std::map<int, Bed> g_beds; std::map<int, u32> g_bedSnd;
void tick(double t, double dt) {   // fmod_events.h aa_tick
    if (!g_new) return; std::vector<u32> done; M.Tick(t, dt, g_ear, done);
    for (u32 k : done) { auto x = g_inst.find(k); if (x != g_inst.end()) stop_inst(x->second); else M.OnEnd(k); }
    if (fabsf(M.duck - g_duck) > 1e-3f) { g_duck = M.duck; dsp(g_busDsp, au::DS_PARAM, 0, 6, g_duck); }
    for (size_t c = 0; c < M.cl.size(); ++c) {
        aamix::Cluster& K = M.cl[c]; auto b = g_beds.find((int)c); const bool want = M.cfg.bed && K.alive && K.bed > 1e-4f;
        if (!want) { if (b != g_beds.end()) { E.Stop(b->second.ch); dsp(b->second.lp, au::DS_RELEASE); group(b->second.grp, au::GR_RELEASE); g_beds.erase(b); } K.bedCh = 0; continue; }
        const aamix::Family& Fm = aamix::kFamilies[K.fam]; const int def = F.byName[Fm.event];
        const float x = K.c[0] - g_ear[0], y = K.c[1] - g_ear[1], z = K.c[2] - g_ear[2], d = sqrtf(x * x + y * y + z * z), vol = K.bed * K.vol * dist_gain(F.e[def], d) * aamix::DistMakeup(d), cut = aamix::DistCutoff(d);
        if (b == g_beds.end()) {
            u32& sid = g_bedSnd[K.fam];
            if (!sid) {   // aa_bed_sound
                sid = ++g_id; std::vector<aamix::Src> src; const EDef& e = F.e[def]; std::vector<std::pair<u32, u32>> seen;
                for (auto& l : e.l) for (auto& s : l.s) if (Fm.kind != aamix::K_LOOP || (s.loop & 1)) for (auto& w : F.set[s.def].w) { const u32 bk = bed_bank(w.bank); if (std::find(seen.begin(), seen.end(), std::make_pair(bk, w.index)) != seen.end()) continue; seen.push_back({bk, w.index});
                    const au::SubSound& ss = E.sounds[bk]->subs[w.index]; if (ss.pcm && ss.frames) src.push_back({ss.pcm->data(), ss.frames, ss.channels, ss.rate}); }
                E.AddPcmSound(sid, M.cfg.plantRain ? aamix::SynthBedRain(src, 48000, 6.f, 16.f, 2000.f, 0xAA00u + K.fam) : aamix::SynthBed(src, 48000, 12.f, Fm, 0xAA00u + K.fam, M.cfg.plantContinuous), 2, 48000, "aa_bed");
            }
            Bed B; B.grp = ++g_id; group(B.grp, au::GR_CREATE); group(B.grp, au::GR_PARENT, g_bus); B.lp = ++g_id; dsp(B.lp, au::DS_CREATE, 19); dsp(B.lp, au::DS_ATTACH_GROUP, 0, 0, 0, B.grp);
            B.ch = ++g_id; K.bedCh = B.ch; E.Play({B.ch, sid, 0, B.grp, 1, 0}); chan(B.ch, B.grp, 0, 48000, K.c, true, ALL); b = g_beds.emplace((int)c, B).first;
        }
        chan(b->second.ch, b->second.grp, vol, 48000, K.c, true, au::CH_VOLUME | au::CH_3D);
        if (getenv("AA_DEBUG") && int(t * 60) % 120 == 0) { auto cc = E.chans.find(b->second.ch); printf("t %.1f bed %zu fam %d guns %.1f level %.3f vol %.4f d %.0f chan %s\n", t, c, K.fam, K.guns, K.bed, vol, d, cc == E.chans.end() ? "missing" : cc->second->ended ? "ended" : "playing"); }
        if (fabsf(cut - b->second.cut) > 0.03f * cut) dsp(b->second.lp, au::DS_PARAM, 0, 0, b->second.cut = cut);
    }
}
// ---------------------------------------------------------------- scenes
// a gun mount: family event, position (x right, y up, z forward; metres), barrels, shots a second per barrel (one-shots) or bursts (loops)
struct Gun { const char* ev; float x, y, z; int barrels; float rate; int ship = 0; };
std::vector<Gun> scene(const std::string& name) {
    std::vector<Gun> g; std::mt19937 r(7); std::uniform_real_distribution<float> u(-1, 1);
    int shipNo = 0; auto ship = [&](float cx, float cz, float len, int aaLoops, int bofors, int big, int oneshot25) { const size_t first = g.size(); ++shipNo;
        for (int k = 0; k < aaLoops; ++k) g.push_back({"muzzle_oerlikon", cx + 12 * u(r), 12 + 4 * u(r), cz + len * 0.45f * u(r), 3, 0});
        for (int k = 0; k < bofors; ++k) g.push_back({"muzzle_bofors", cx + 8 * u(r), 10, cz + len * 0.4f * u(r), 2, 1.5f});
        for (int k = 0; k < oneshot25; ++k) g.push_back({"muzzle_50calAA", cx + 10 * u(r), 10, cz + len * 0.4f * u(r), 2, 2.0f});
        for (int k = 0; k < big; ++k) g.push_back({"muzzle_5_inch", cx + 4 * u(r), 14, cz + len * 0.35f * u(r), 2, 1.f / 4.f});
        for (size_t k = first; k < g.size(); ++k) g[k].ship = shipNo;
    };
    if (name == "tengo") {   // Yamato, Ten-Go: ~24 triple Type 96 mounts (Oerlikon loop event), 6 twin 12.7 cm HA (5-inch event); 4 escorts 400-1100 m
        ship(0, 0, 260, 24, 0, 6, 0); ship(-420, 300, 118, 5, 0, 3, 0); ship(500, -200, 118, 5, 0, 3, 0); ship(-800, -600, 118, 5, 0, 3, 0); ship(900, 700, 160, 8, 0, 4, 0);
    } else if (name == "fletcher") {   // Fletcher: 5 twin Bofors, 7 Oerlikons, 5 x 5"/38; two more destroyers at 600 m and 1.1 km; a land 25 mm battery at 1.5 km
        ship(0, 0, 115, 7, 5, 5, 0); ship(450, 400, 115, 7, 5, 5, 0); ship(-700, 850, 115, 7, 5, 5, 0); ship(1200, -900, 40, 0, 0, 0, 6);
    } else if (name == "distant") {   // background fire only (owner 22.12: "rain shower"): four ships 450-950 m away (the events fall silent at 1 km), 20 mm / 25 mm loops and Bofors, no big guns
        ship(-450, 400, 115, 7, 4, 0, 0); ship(600, 550, 160, 10, 0, 0, 0); ship(-800, -350, 115, 7, 4, 0, 0); ship(900, -200, 115, 6, 0, 0, 0);
    } else if (name == "bofors") {   // the worst one-shot case: an Essex-like ship, 17 quad Bofors (4 barrels) close by
        ship(0, 0, 250, 0, 17, 0, 0); for (auto& x : g) if (!strcmp(x.ev, "muzzle_bofors")) x.barrels = 4;
    }
    else if (name.rfind("one:", 0) == 0) {   // GUNSND_1224: "one:<event>:<metres>" one destroyer's guns of one family (5 twin 40 mm / 7 x 20 mm / a salvo of 5 x 5", one voice as in the game) at that distance from the ear, alone
        const size_t k = name.find(':', 4); const std::string ev = name.substr(4, k - 4); const float z = (float)atof(name.c_str() + k + 1) - 170.f;
        ship(0, z, 115, ev == "muzzle_oerlikon" ? 7 : 0, ev == "muzzle_bofors" ? 5 : 0, ev == "muzzle_5_inch" ? 1 : 0, 0); if (ev == "muzzle_5_inch") g.back().barrels = 5;
    }
    if (const char* only = getenv("AA_ONLY")) g.erase(std::remove_if(g.begin(), g.end(), [&](const Gun& x) { return !strstr(only, x.ev); }), g.end());   // diagnosis: only these families
    return g;
}
// ---------------------------------------------------------------- metrics
struct Biquad { double b0, b1, b2, a1, a2, z1 = 0, z2 = 0; double run(double x) { const double y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return y; } };
double lufs(const std::vector<float>& s, u32 ch, u32 sr, double* momMax) {   // ITU-R BS.1770-4, 48 kHz coefficients
    std::vector<Biquad> f1(ch, {1.53512485958697, -2.69169618940638, 1.19839281085285, -1.69065929318241, 0.73248077421585}), f2(ch, {1, -2, 1, -1.99004745483398, 0.99007225036621});
    const size_t n = s.size() / ch; std::vector<double> sq(n, 0);
    for (size_t i = 0; i < n; ++i) for (u32 c = 0; c < ch; ++c) { const double y = f2[c].run(f1[c].run(s[i * ch + c])); sq[i] += y * y; }
    const size_t blk = sr * 4 / 10, hop = sr / 10; std::vector<double> z; std::vector<double> pre(n + 1, 0); for (size_t i = 0; i < n; ++i) pre[i + 1] = pre[i] + sq[i];
    for (size_t a = 0; a + blk <= n; a += hop) z.push_back((pre[a + blk] - pre[a]) / blk);
    auto L = [](double x) { return -0.691 + 10 * log10(std::max(x, 1e-20)); };
    *momMax = -200; for (double x : z) *momMax = std::max(*momMax, L(x));
    double m = 0; int k = 0; for (double x : z) if (L(x) > -70) { m += x; ++k; } if (!k) return -200; const double rel = L(m / k) - 10;
    m = 0; k = 0; for (double x : z) if (L(x) > -70 && L(x) > rel) { m += x; ++k; } return k ? L(m / k) : -200;
}
void write_wav16(const std::string& p, const std::vector<float>& s, u32 ch, u32 sr) {
    FILE* f = fopen(p.c_str(), "wb"); if (!f) return; const u32 data = (u32)s.size() * 2, riff = 36 + data, fmt = 16, br = sr * ch * 2; const uint16_t pcm = 1, c16 = (uint16_t)ch, ba = (uint16_t)(ch * 2), bits = 16;
    fwrite("RIFF", 1, 4, f); fwrite(&riff, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f); fwrite(&fmt, 4, 1, f); fwrite(&pcm, 2, 1, f); fwrite(&c16, 2, 1, f); fwrite(&sr, 4, 1, f); fwrite(&br, 4, 1, f); fwrite(&ba, 2, 1, f); fwrite(&bits, 2, 1, f);
    fwrite("data", 1, 4, f); fwrite(&data, 4, 1, f); for (float x : s) { const int16_t q = (int16_t)lrintf(std::clamp(x, -1.f, 1.f) * 32767.f); fwrite(&q, 2, 1, f); } fclose(f);
}
struct Result { double silence, gapP90, burstMed; double lufsI, momMax, peakIn, peakOut, crest, grPct, hardPct, grMean, grMax, overPct; int maxAudible, starts, drops, merged, absorbed, released; };
struct Result;
void bursts(const std::vector<float>& st, Result& R);
Result render(const std::string& game, const std::string& sceneName, int mix, double seconds, const std::string& wav) {
    EP->Shutdown(); delete EP; EP = new au::Engine(); g_inst.clear(); g_live.clear(); g_bank.clear(); g_bankGame.clear(); g_beds.clear(); g_bedSnd.clear(); g_rng.seed(1234); g_starts = g_drops = 0; g_duck = 1;
    au::EngineOpts o; o.output = 2; o.sampleRate = 48000; o.channels = 2; if (!E.Start(o)) { printf("engine: %s\n", E.lastError.c_str()); exit(2); }
    E.OnInit({0, 2, 512, 1, 1.f, 1.f, 1.f, 0.f});
    dsp(900, au::DS_CREATE, 17); dsp(900, au::DS_PARAM, 0, 0, -2); dsp(900, au::DS_PARAM, 0, 1, 15); dsp(900, au::DS_PARAM, 0, 2, 100); dsp(900, au::DS_PARAM, 0, 3, 0); dsp(900, au::DS_ATTACH_SYSTEM);   // soundsetup.lua System
    for (const char* b : {"muzzle_oerlikon", "muzzle_bofors", "muzzle_50calAA", "muzzle_5_inch"}) {
        std::string file = game + "/sound/muzzle/" + b + ".fsb";
        if (const char* L = getenv("AA_SFX_LAYER"); L && *L) {   // SFX_1223: the sound layer's bank (B, or B~tag of AA_SFX_ALIAS "B~tag,..."), as imp_fmod.cpp layer_read
            std::string lb = b; for (char& ch : lb) ch = (char)tolower((unsigned char)ch); std::string name = lb;
            if (const char* A = getenv("AA_SFX_ALIAS")) for (std::string a = A; !a.empty();) { const size_t k = a.find(','); const std::string one = a.substr(0, k); a = k == a.npos ? "" : a.substr(k + 1); std::string o = one; for (char& ch : o) ch = (char)tolower((unsigned char)ch); if (!o.compare(0, lb.size() + 1, lb + "~")) name = o; }
            const std::string lf = std::string(L) + "/muzzle/" + name + ".fsb"; if (std::ifstream(lf).good()) file = lf;
        }
        for (int pass = 0; pass < (file == game + "/sound/muzzle/" + b + ".fsb" ? 1 : 2); ++pass) {   // the layer's bank: the game's own as well, for the bed
            std::ifstream in(pass ? game + "/sound/muzzle/" + b + ".fsb" : file, std::ios::binary); std::vector<uint8_t> d((std::istreambuf_iterator<char>(in)), {});
            const u32 id = ++g_id; (pass ? g_bankGame : g_bank)[b] = id; if (!E.LoadSoundBytes(id, MODE_3D | LOOP_NORMAL | 0x40, false, d.data(), d.size(), b)) { printf("bank %s: not loaded\n", b); exit(2); }
        }
    }
    M = aamix::Mixer{}; M.cfg.Load([](const char*, int d) { return d; }); M.cfg.mix = mix; M.cfg.layer = getenv("AA_SFX_LAYER") && *getenv("AA_SFX_LAYER"); g_new = mix != 0;
    if (g_new) { g_bus = ++g_id; group(g_bus, au::GR_CREATE); g_busDsp = ++g_id; dsp(g_busDsp, au::DS_CREATE, aamix::kAaBusDsp); dsp(g_busDsp, au::DS_ATTACH_GROUP, 0, 0, 0, g_bus); }
    const float ear[3] = {0, 45, -170}; memcpy(g_ear, ear, 12); au::AuListener L{0, 0, {ear[0], ear[1], ear[2]}, {0, 0, 0}, {0, -0.2f, 1}, {0, 1, 0}}; E.Listener(L);
    // the game's shots. v3: the light AA of a ship fires in ENGAGEMENT WINDOWS (a plane's run: 2-5 s, the ship's mounts open up within
    // 0.3 s of each other, 85 % of them take part, they stop within 0.25 s of the end), with 1-3.5 s quiet between runs - as the game's guns
    // fire only while a target is in range and arc. One-shot mounts: each barrel at its rate on the 0.05 s logic step; loop mounts: the
    // loop event from window start to end. 5-inch guns fire on their own (barrage) all the time.
    std::vector<Gun> guns = scene(sceneName); std::mt19937 r(99); std::uniform_real_distribution<float> u(0, 1);
    struct St { double next; u32 inst = 0; bool on = false, in = false; double go = 0, stop = 0; }; std::vector<St> st(guns.size());
    struct Win { double a = 0, b = -1; }; std::map<int, Win> win;
    for (size_t k = 0; k < guns.size(); ++k) st[k].next = 3.0 * u(r);
    const double step = 1.0 / 60; const u32 fr = 800; std::vector<float> out; out.reserve(size_t(seconds * 48000 * 2)); std::vector<float> buf(fr * 2);
    for (double t = 0; t < seconds; t += step) {
        for (size_t k = 0; k < guns.size(); ++k) {
            const Gun& gn = guns[k]; St& s = st[k]; const int def = F.byName[gn.ev]; const float pos[3] = {gn.x, gn.y, gn.z};
            const bool light = strcmp(gn.ev, "muzzle_5_inch") != 0;
            if (light) {   // the ship's window: a new run when the last one is over
                Win& w = win[gn.ship]; if (t > w.b + 0.0 && w.b < 0) { w.a = 0.2 + 2.0 * u(r); w.b = w.a + 2.0 + 3.0 * u(r); }
                if (t > w.b) { w.a = w.b + 1.0 + 2.5 * u(r); w.b = w.a + 2.0 + 3.0 * u(r); }
                if (s.go != w.a) { s.go = w.a; s.in = u(r) < 0.85f; s.next = w.a + 0.3 * u(r); s.stop = w.b - 0.25 * u(r); }
                const bool now = s.in && t >= s.next - 1e-9 && t < s.stop;
                if (gn.rate > 0) { if (now) while (s.next <= t) { for (int b = 0; b < gn.barrels; ++b) { float p[3] = {pos[0] + b * 0.8f, pos[1], pos[2]}; new_inst(def, p, t); } s.next += (1.0 / gn.rate) * (0.85 + 0.3 * u(r)); s.next = ceil(s.next / 0.05) * 0.05; } }
                else if (now && !s.on) { s.inst = new_inst(def, pos, t); s.on = true; }
                else if (!now && s.on) { auto i = g_inst.find(s.inst); if (i != g_inst.end()) i->second.stopReq = true; s.on = false; }
                continue;
            }
            if (gn.rate > 0) { while (s.next <= t) { for (int b = 0; b < gn.barrels; ++b) { float p[3] = {pos[0] + b * 0.8f, pos[1], pos[2]}; new_inst(def, p, t); } s.next += (1.0 / gn.rate) * (0.85 + 0.3 * u(r)); s.next = ceil(s.next / 0.05) * 0.05; } }
            else if (s.next <= t) {
                if (!s.on) { s.inst = new_inst(def, pos, t); s.on = true; s.next = t + 2.5 + 3.0 * u(r); }
                else { auto i = g_inst.find(s.inst); if (i != g_inst.end()) i->second.stopReq = true; s.on = false; s.next = t + 1.0 + 2.5 * u(r); }
            }
        }
        for (auto& [h, i] : g_inst) if (i.playing) update_inst(i, t);
        tick(t, step);
        for (auto it = g_inst.begin(); it != g_inst.end();) { if (!it->second.playing && it->second.began) { const u32 h = it->first; ++it; drop_inst(h); } else ++it; }
        ma_uint64 got = 0; { std::lock_guard lk(E.mu); ma_engine_read_pcm_frames(&E.eng, buf.data(), fr, &got); } E.Update(nullptr);
        out.insert(out.end(), buf.begin(), buf.begin() + got * 2);
    }
    Result R{}; double sq = 0; float pk = 0; size_t full = 0; for (float x : out) { sq += double(x) * x; pk = std::max(pk, fabsf(x)); if (fabsf(x) >= 0.9999f) ++full; }
    const size_t n = out.size() / 2; R.lufsI = lufs(out, 2, 48000, &R.momMax); R.peakOut = pk; R.peakIn = E.lim.inPeak; R.crest = 20 * log10(pk / std::sqrt(sq / out.size()));
    R.grPct = 100.0 * E.lim.reduced / std::max<size_t>(1, n); R.hardPct = 100.0 * E.lim.hard / std::max<size_t>(1, n); R.grMean = E.lim.reduced ? E.lim.grDbSum / E.lim.reduced : 0; R.grMax = E.lim.grDbMax; R.overPct = 100.0 * E.lim.hits / std::max<size_t>(1, n);
    R.maxAudible = M.st.maxAudible; R.starts = g_starts; R.drops = g_drops; R.merged = M.st.merged; R.absorbed = M.st.absorbed; R.released = M.st.released;
    bursts(out, R);
    if (!wav.empty()) write_wav16(wav, out, 2, 48000);
    return R;
}
// burst / gap structure (tools/aa_audio/ref_compare.py bursts()): 5 ms RMS envelope in dB, 30 ms smoothing, "firing" above the 20th
// percentile + 45 % of the way to the 95th; gaps < 120 ms belong to the burst. silence = share of time in gaps >= 0.3 s
void bursts(const std::vector<float>& st, Result& R) {
    const size_t hop = 240, m = st.size() / 2 / hop; std::vector<double> e(m), s(m);
    for (size_t i = 0; i < m; ++i) { double q = 0; for (size_t k = 0; k < hop; ++k) { const double x = 0.5 * (st[(i * hop + k) * 2] + st[(i * hop + k) * 2 + 1]); q += x * x; } e[i] = 20 * log10(sqrt(q / hop) + 1e-9); }
    for (size_t i = 0; i < m; ++i) { double a = 0; int c = 0; for (int k = -3; k <= 2; ++k) if (i + k < m) { a += e[i + k]; ++c; } s[i] = a / c; }
    std::vector<double> o(s); std::sort(o.begin(), o.end()); const double lo = o[m / 5], hi = o[m * 95 / 100], th = lo + 0.45 * (hi - lo);
    std::vector<std::pair<bool, int>> runs; for (size_t i = 0; i < m; ++i) { const bool v = s[i] > th; if (!runs.empty() && runs.back().first == v) ++runs.back().second; else runs.push_back({v, 1}); }
    std::vector<std::pair<bool, int>> mg; for (auto [v, n] : runs) { if (!v && n * 0.005 < 0.12 && !mg.empty()) { mg.back().second += n; continue; } if (!mg.empty() && mg.back().first == v) mg.back().second += n; else mg.push_back({v, n}); }
    std::vector<double> b, g; for (size_t i = 1; i + 1 < mg.size(); ++i) (mg[i].first ? b : g).push_back(mg[i].second * 0.005);
    double sil = 0; for (double x : g) if (x >= 0.3) sil += x; R.silence = sil / (m * 0.005);
    std::sort(g.begin(), g.end()); std::sort(b.begin(), b.end()); R.gapP90 = g.empty() ? 0 : g[std::min(g.size() - 1, g.size() * 9 / 10)]; R.burstMed = b.empty() ? 0 : b[b.size() / 2];
}
void print(const char* tag, const Result& R) {
    printf("%-22s LUFS-I %6.1f  max momentary %6.1f  peak before limiter %5.2f (%+5.1f dBFS)  after %5.3f  crest %4.1f dB  limiter: reducing %5.1f %% of the time (> 1 dB %5.1f %%), mean %4.1f dB, max %4.1f dB  | event starts %d, max-playback drops %d, pool: max audible/cluster %d, merged %d, absorbed %d, handed over %d\n",
           tag, R.lufsI, R.momMax, R.peakIn, 20 * log10(std::max(1e-9, R.peakIn)), R.peakOut, R.crest, R.grPct, R.hardPct, R.grMean, R.grMax, R.starts, R.drops, R.maxAudible, R.merged, R.absorbed, R.released);
    printf("%-22s bursts: silence (gaps >= 0.3 s) %4.1f %% of the time, gap p90 %.2f s, burst median %.2f s\n", "", 100 * R.silence, R.gapP90, R.burstMed);
    fflush(stdout);
}
std::vector<float> make_bed(int fam, bool rain, bool oneMount = false) {   // the bed wave of a family from the loaded banks (as tick() makes it)
    const aamix::Family& Fm = aamix::kFamilies[fam]; const EDef& e = F.e[F.byName[Fm.event]]; std::vector<aamix::Src> src; std::vector<std::pair<u32, u32>> seen;
    for (auto& l : e.l) for (auto& s : l.s) if (Fm.kind != aamix::K_LOOP || (s.loop & 1)) for (auto& w : F.set[s.def].w) { const u32 bk = bed_bank(w.bank); if (!bk || std::find(seen.begin(), seen.end(), std::make_pair(bk, w.index)) != seen.end()) continue; seen.push_back({bk, w.index});
        const au::SubSound& ss = E.sounds[bk]->subs[w.index]; if (ss.pcm && ss.frames) src.push_back({ss.pcm->data(), ss.frames, ss.channels, ss.rate}); }
    aamix::Family one = Fm; if (oneMount) one.cad.guns = 1;   // the cadence check listens to one mount: several mounts at slightly different rates blur the sum
    return rain ? aamix::SynthBedRain(src, 48000, 6.f, 16.f, 2000.f, 0xAA00u + fam) : aamix::SynthBed(src, 48000, 12.f, one, 0xAA00u + fam);
}
int main(int argc, char** argv) {
    if (argc < 3) { printf("aa_render <game> <outdir> <scene> <mix> [seconds] | aa_render <game> --check\n"); return 2; }
    const std::string game = argv[1]; if (!load_fev(game + "/sound/events/planes.fev")) { printf("planes.fev: not read\n"); return 2; }
    if (std::string(argv[2]) != "--check") { const Result R = render(game, argv[3], atoi(argv[4]), argc > 5 ? atof(argv[5]) : 30.0, std::string(argv[2]) + "/" + argv[3] + (atoi(argv[4]) ? "_new.wav" : "_old.wav")); print((std::string(argv[3]) + (atoi(argv[4]) ? " new" : " old")).c_str(), R); return 0; }
    // ---- checks (each with its plant: a check that does not catch its plant fails)
    int bad = 0; auto plant = [](const char* p) { if (p) _putenv_s("G64_AA_PLANT", p); else _putenv_s("G64_AA_PLANT", ""); };
    const int cap = 4;
    for (const char* sc : {"fletcher", "bofors", "tengo"}) {
        plant(nullptr); const Result a = render(game, sc, 1, 20, ""); print((std::string(sc) + " new").c_str(), a);
        const bool capOk = a.maxAudible <= cap; printf("  voice cap %d per family per ship: max audible %d -> %s\n", cap, a.maxAudible, capOk ? "PASS" : "FAIL"); bad += !capOk;
        const bool grOk = a.hardPct < 1.0 && a.grMax < 3.0; printf("  limiter in the barrage: more than 1 dB down %.2f %% of the time (< 1 %%), max %.1f dB (< 3 dB) -> %s\n", a.hardPct, a.grMax, grOk ? "PASS" : "FAIL"); bad += !grOk;
        const bool clipOk = a.peakOut <= 1.0f && a.overPct < 0.1; printf("  clipping: peak after %.4f (<= 1), frames over full scale before the limiter %.3f %% (< 0.1 %%) -> %s\n", a.peakOut, a.overPct, clipOk ? "PASS" : "FAIL"); bad += !clipOk;
    }
    plant("unlimited"); { const Result p = render(game, "bofors", 1, 12, ""); const bool caught = p.maxAudible > cap; printf("plant unlimited (no cap): max audible %d -> %s\n", p.maxAudible, caught ? "CAUGHT" : "NOT CAUGHT"); bad += !caught; }
    plant("hot"); { const Result p = render(game, "fletcher", 1, 12, ""); const bool caught = !(p.hardPct < 1.0 && p.grMax < 3.0); printf("plant hot (+12 dB): limiter more than 1 dB down %.2f %%, max %.1f dB -> %s\n", p.hardPct, p.grMax, caught ? "CAUGHT" : "NOT CAUGHT"); bad += !caught; }
    // bed level monotonic with the number of guns: the function, then the mixer fed N loop guns of one ship for 3 s
    auto bedRun = [](int guns) { aamix::Mixer m; m.cfg.Load([](const char*, int d) { return d; }); const float ear[3] = {0, 0, 0}; std::vector<u32> rel, done; double t = 0;
        for (int k = 0; k < guns; ++k) { const float p[3] = {float(k), 0, 100}; m.OnFirst(1000 + k, aamix::Classify("muzzle_oerlikon"), p, ear, 0, rel); }
        for (; t < 3; t += 1.0 / 60) m.Tick(t, 1.0 / 60, ear, done); return m.cl.empty() ? 0.f : m.cl[0].bed; };
    for (int pass = 0; pass < 2; ++pass) {
        plant(pass ? "bed" : nullptr); bool mono = true; float last = -1; std::string row;
        for (int n : {0, 1, 2, 4, 8, 16, 32}) { const float b = bedRun(n); row += " " + std::to_string(n) + ":" + std::to_string(b).substr(0, 5); if (b < last - 1e-6f) mono = false; last = b; }
        for (float x = 0; x < 64; x += 0.25f) if (aamix::BedLevel(x + 0.25f) < aamix::BedLevel(x)) mono = false;
        if (!pass) { printf("bed level against guns firing:%s -> %s\n", row.c_str(), mono ? "PASS (monotonic)" : "FAIL"); bad += !mono; }
        else { printf("plant bed (falls with guns):%s -> %s\n", row.c_str(), !mono ? "CAUGHT" : "NOT CAUGHT"); bad += mono; }
    }
    // burst / silence structure against the Midway 1942 references (ref_compare.py: silence 3 / 9 / 18 / 24 %, gap p90 0.26-0.72 s; the check
    // takes the middle of that range, 7-30 %): background fire
    // must stop and start like real fire. Plant "continuous" = the v2 bed (no shared runs, slow release): must fail
    for (int pass = 0; pass < 2; ++pass) for (const char* sc : {"distant", "fletcher"}) {
        plant(pass ? "continuous" : nullptr); const Result a = render(game, sc, 1, 20, ""); const bool ok = a.silence >= 0.07 && a.silence <= 0.30 && a.gapP90 >= 0.25 && a.gapP90 <= 1.2;
        printf("%s %-9s silence %.1f %% (7-30 %%), gap p90 %.2f s (0.25-1.2 s), burst median %.2f s -> %s\n", pass ? "plant continuous:" : "bursts", sc, 100 * a.silence, a.gapP90, a.burstMed, pass ? (ok ? "NOT CAUGHT" : "CAUGHT") : (ok ? "PASS" : "FAIL"));
        if (!pass) bad += !ok; else if (!strcmp(sc, "distant")) bad += ok;   // the plant must be caught where background fire is all there is
    }
    // GUNSND_1224: the ladder holds for whole batteries too, not only gun against gun: with the layer on a destroyer's 5" salvo stands over the barrage of its
    // 40 mm and 20 mm at the same distance (highest 400 ms). Plant "bedloud" = the bed without the layer's trim, as flown on 24.12
    if (M.cfg.layer) for (int pass = 0; pass < 2; ++pass) { plant(pass ? "bedloud" : nullptr); bool ok = true;
        for (const char* d : {"150", "400"}) { double v[3]; int i = 0; for (const char* ev : {"muzzle_5_inch", "muzzle_bofors", "muzzle_oerlikon"}) v[i++] = render(game, std::string("one:") + ev + ":" + d, 1, 20, "").momMax;
            const bool o = v[0] >= v[1] + 3 && v[0] >= v[2] + 3; ok = ok && o; printf("%s at %s m: 5\" salvo %.1f, 40 mm barrage %.1f, 20 mm barrage %.1f LUFS (5\" >= 3 dB over both) -> %s\n", pass ? "plant bedloud:" : "battery ladder", d, v[0], v[1], v[2], o ? "PASS" : pass ? "over" : "FAIL"); }
        if (pass) printf("plant bedloud -> %s\n", ok ? "NOT CAUGHT" : "CAUGHT"); bad += pass ? ok : !ok; }
    // cadence: the bed of each AA family has its gun's rhythm (envelope autocorrelation peak at the mount's period); plant "rain" = the first bed
    plant(nullptr); render(game, "fletcher", 1, 1, "");   // loads the banks
    for (int pass = 0; pass < 2; ++pass) for (const char* ev : {"muzzle_bofors", "muzzle_oerlikon", "muzzle_50calAA"}) {
        const int f = aamix::Classify(ev); const aamix::Cadence& c = aamix::kFamilies[f].cad; const float rate = c.rof * std::max(1, c.barrels); float best = 0;
        const float at = aamix::CadencePeak(make_bed(f, pass == 1, true), 2, 48000, rate, &best); const bool rhythmic = at > 0.12f && at >= 0.75f * best;   // one mount: the strongest repetition is the gun's own period (or twice it)
        printf("%s %-16s cadence %.1f/s: autocorrelation at the period %.2f (best %.2f) -> %s\n", pass ? "plant rain:" : "bed", ev, rate, at, best, pass ? (rhythmic ? "NOT CAUGHT" : "CAUGHT") : (rhythmic ? "PASS" : "FAIL"));
        bad += pass ? rhythmic : !rhythmic;
    }
    if (const char* d = getenv("AA_SRC_DUMP")) for (auto& [name, id] : g_bank) { auto& S = E.sounds[id]; for (size_t k = 0; k < S->subs.size(); ++k) { const auto& ss = S->subs[k]; if (!ss.pcm) continue;
        std::vector<float> st(size_t(ss.frames) * 2); for (size_t i = 0; i < ss.frames; ++i) { float v = 0; for (u32 c = 0; c < ss.channels; ++c) v += (*ss.pcm)[i * ss.channels + c]; st[i * 2] = st[i * 2 + 1] = v / ss.channels; }
        write_wav16(std::string(d) + "/src_" + name + "_" + std::to_string(k) + "_" + std::to_string(ss.rate) + ".wav", st, 2, ss.rate); } }
    if (const char* d = getenv("AA_BED_DUMP")) for (const char* ev : {"muzzle_bofors", "muzzle_oerlikon", "muzzle_50calAA"}) for (int rain = 0; rain < 2; ++rain) {   // the bed waves alone, for listening
        std::vector<float> b = make_bed(aamix::Classify(ev), rain); for (float& x : b) x *= 3.f; write_wav16(std::string(d) + "/bed_" + ev + (rain ? "_v1_rain.wav" : "_v2.wav"), b, 2, 48000); }
    plant(nullptr); printf("AAMIX CHECK %s\n", bad ? "FAIL" : "PASS"); return bad != 0;
}
