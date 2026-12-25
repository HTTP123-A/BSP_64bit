// fmod_events.h - FMOD's event system on the mixer (sound=1 / 2): the plane engines, sound\events\planes.fev. Included once by imp_fmod.cpp, inside its namespace.
// File format (FEV1, 0x370000) read from the file itself; every rule below (curves, fades, pitch units, one-shots, error numbers) measured against the game's fmod_event.dll 4.18.4 with pure tones:
// tests/imports/ev_ref.cpp + ev_tone.py. Tone banks of all folders: tests/imports/ev_all.py.
enum { E_UNWANTED = 24, E_INFOONLY = 83, E_NOTFOUND = 88 };
enum { M_NODISK = 2, M_INFO = 4 };   // getEvent modes: "error instead of reading the disk", "information only"
struct EPt { float x, y; u32 shape; }; struct EEnv { u32 kind = 0, param = 0; std::string dsp; std::vector<EPt> p; };   // kind & 8 volume, & 16 pitch
struct ESnd { u32 def, linear, loop, autop; float start, len, ref, atmin, fine, vol, fin, fout; u32 tin, tout; };
struct ELay { u32 param; std::vector<ESnd> s; std::vector<EEnv> e; };
struct EPar { std::string name; u32 gname = 0; float vel, lo, hi, seek; u32 flags; std::vector<float> hold; };   // vel: moves by itself, part of the range per second; hold: normalised places where it waits for keyOff
struct EDef { std::string name; u32 gname = 0; float prop[32]; u32 raw[32]; std::vector<ELay> l; std::vector<EPar> p; std::vector<u32> live; int aa = -2; int base = -1; };   // base: SFX_1223 alias "event~tag" = a copy of event `base` whose banks are bank~tag (sound layer)   // aa: family in aa_mix.h (-1 none, -2 not looked up yet)   // prop 0 volume, 1 pitch, 2 random pitch, 3 random volume, 13 one-shot; raw 5 max playbacks; live = instances, oldest first
struct EGrp { std::string name; std::vector<int> g, e; };
struct EWave { std::string bank; u32 index, weight; }; struct ESet { u32 prop; std::vector<EWave> w; };
struct Voice { u32 ch = 0; bool in = false; float vol = 1, pitch = 1; };
struct EInst { int def; bool info, playing = false, paused = false; float vol = 1, pitch = 0, pos[3] = {}, vel[3] = {}; std::vector<float> par; std::vector<u32> held; std::vector<std::vector<Voice>> v; u32 group = 0; float rvol = 1, roct = 0, cut = 0; u32 dsp = 0; double t = 0; bool began = false, sounded = false; int quiet = 0; u32 self = 0, aaLp = 0; float aaCut = 0; bool aaOn = false; bool active() { for (auto& l : v) for (Voice& x : l) if (x.ch) return true; return false; } };
// fix2010 (23.12, review_b2010 item 3/6): e and set are deques. find_event appends an alias ("event~tag", SFX_1223) after the project is loaded, while
// callers hold EDef& / ESet& into them (ev_get, load_banks, the event update); a vector moved its elements on growth (use after free). A deque's
// push_back keeps every element where it is.
struct Project { u32 obj = 0; std::string name, dir; std::vector<EGrp> g; std::vector<int> top; std::deque<EDef> e; std::vector<std::array<float, 15>> prop; std::deque<ESet> set; std::map<std::string, u32> bank; std::map<u32, int> grpObj; } P_;
std::map<u32, EInst> g_ev; u32 g_nev, g_vtProj, g_vtGrp; float g_ear[3];
const u32 EVT = 0xED000000u, PAR = 0xEE000000u;   // instance = EVT + 32 * n, its parameters PAR + 32 * n + index

struct Rd { const std::vector<u8>& d; size_t at = 0; bool bad = false; template <class T> T get() { T v{}; if (at + sizeof v > d.size()) bad = true; else { memcpy(&v, &d[at], sizeof v); at += sizeof v; } return v; } u32 u() { return get<u32>(); } float f() { return get<float>(); } s16 h() { return get<s16>(); }
    std::string s() { const u32 n = u(); if (n > 1000 || at + n > d.size()) { bad = true; return ""; } std::string r((const char*)&d[at], n); at += n; while (!r.empty() && !r.back()) r.pop_back(); return r; } };
void user_props(Rd& r) { for (u32 n = r.u(); n && !r.bad; --n) { r.s(); if (r.u() == 2) r.s(); else r.u(); } }
void category(Rd& r) { r.s(); for (int i = 0; i < 4; ++i) r.u(); for (u32 n = r.u(); n && !r.bad; --n) category(r); }
int event_def(Rd& r) {
    EDef e; r.u(); e.name = r.s(); for (int i = 0; i < 32; ++i) { e.raw[i] = r.u(); memcpy(&e.prop[i], &e.raw[i], 4); }
    for (u32 nl = r.u(); nl && !r.bad; --nl) {
        ELay l; r.h(); r.h(); l.param = (u32)r.h(); const int ns = r.h(), ne = r.h();
        for (int i = 0; i < ns && !r.bad; ++i) { ESnd s; s.def = (u16)r.h(); s.start = r.f(); s.len = r.f(); s.linear = r.u(); s.loop = r.u(); r.u(); s.autop = r.u(); s.ref = r.f(); s.atmin = r.f(); s.fine = r.f(); s.vol = r.f(); s.fin = r.f(); s.fout = r.f(); s.tin = r.u(); s.tout = r.u(); l.s.push_back(s); }
        for (int i = 0; i < ne && !r.bad; ++i) { EEnv v; r.u(); v.dsp = r.s(); r.u(); v.kind = r.u(); for (u32 n = r.u(); n && !r.bad; --n) { EPt p; p.x = r.f(); p.y = r.f(); p.shape = r.u(); v.p.push_back(p); } v.param = r.u(); r.u(); l.e.push_back(v); }
        e.l.push_back(std::move(l));
    }
    for (u32 n = r.u(); n && !r.bad; --n) { EPar p; p.name = r.s(); p.vel = r.f(); p.lo = r.f(); p.hi = r.f(); p.flags = r.u(); p.seek = r.f(); r.u(); for (u32 k = r.u(); k && !r.bad; --k) p.hold.push_back(r.f()); e.p.push_back(p); }
    user_props(r); for (u32 n = r.u(); n && !r.bad; --n) r.s(); P_.e.push_back(std::move(e)); return (int)P_.e.size() - 1;
}
int group_def(Rd& r) { const int k = (int)P_.g.size(); P_.g.emplace_back(); P_.g[k].name = r.s(); user_props(r); const u32 ng = r.u(), ne = r.u(); for (u32 i = 0; i < ng && !r.bad; ++i) { const int x = group_def(r); P_.g[k].g.push_back(x); } for (u32 i = 0; i < ne && !r.bad; ++i) { const int x = event_def(r); P_.g[k].e.push_back(x); } return k; }
int load_project(const std::vector<u8>& d, const char* file) {
    Rd r{d}; if (r.u() != 0x31564546 || r.u() != 0x370000) return ERR_FORMAT; r.u(); r.u(); P_.name = r.s(); P_.dir = file; { const size_t q = P_.dir.find_last_of("/\\"); P_.dir.resize(q == std::string::npos ? 0 : q + 1); }
    for (u32 n = r.u(); n && !r.bad; --n) { r.u(); r.u(); r.s(); } category(r); for (u32 n = r.u(); n && !r.bad; --n) { const int x = group_def(r); P_.top.push_back(x); }
    for (u32 n = r.u(); n && !r.bad; --n) { std::array<float, 15> a; for (float& x : a) x = r.f(); P_.prop.push_back(a); }
    for (u32 n = r.u(); n && !r.bad; --n) { ESet s; r.s(); s.prop = r.u(); for (u32 k = r.u(); k && !r.bad; --k) { EWave w; if (r.u()) { r.bad = true; break; } w.weight = r.u(); r.s(); w.bank = r.s(); w.index = r.u(); r.u(); s.w.push_back(w); } P_.set.push_back(s); }
    for (auto& e : P_.e) { for (auto& l : e.l) { if (l.param >= e.p.size()) r.bad = true; for (auto& s : l.s) if (s.def >= P_.set.size() || P_.set[s.def].prop >= P_.prop.size()) r.bad = true; for (auto& v : l.e) if (v.param >= e.p.size()) r.bad = true; } for (auto& p : e.p) p.gname = gstr(p.name.c_str()); e.gname = gstr(e.name.c_str()); }
    glog("FMOD events %s: %u events, %u sounds%s", file, (u32)P_.e.size(), (u32)P_.set.size(), r.bad ? ", BROKEN" : ""); return r.bad ? ERR_FORMAT : OK;
}
int find_group(int from, const std::string& n) { for (int k : from < 0 ? P_.top : P_.g[from].g) if (!media::icmp(P_.g[k].name.c_str(), n.c_str())) return k; return -1; }
int find_plain(const char* path) {   // project/group/.../event
    std::string s = path; size_t q = s.find('/'); if (q == s.npos || media::icmp(s.substr(0, q).c_str(), P_.name.c_str())) return -1; int g = -1; s.erase(0, q + 1);
    while ((q = s.find('/')) != s.npos) { g = find_group(g, s.substr(0, q)); if (g < 0) return -1; s.erase(0, q + 1); } if (g < 0) return -1; for (int k : P_.g[g].e) if (!media::icmp(P_.e[k].name.c_str(), s.c_str())) return k; return -1;
}
// SFX_1223: "project/group/.../event~tag" (an Effects row of tools/sfx_layer) = the event with every bank B read as B~tag.fsb from the sound layer
// (imp_fmod.cpp layer_*), made once; when the layer is off or lacks one of those banks: the event itself, as before.
int find_event(const char* path) {
    const char* t = strchr(path, '~'); if (!t) return find_plain(path); const int k = find_plain(std::string(path, t).c_str()); if (k < 0 || !layer_on()) return k;
    std::string tag = t + 1; for (char& ch : tag) ch = (char)tolower((unsigned char)ch); LK; static std::map<std::pair<int, std::string>, int> made; if (auto m = made.find({k, tag}); m != made.end()) return m->second;
    EDef e = P_.e[k]; bool all = true; for (auto& l : e.l) for (auto& s : l.s) for (auto& w : P_.set[s.def].w) all = all && layer_has(w.bank + "~" + tag + ".fsb");
    int r = k; if (all) { for (auto& l : e.l) for (auto& s : l.s) { ESet n = P_.set[s.def]; for (auto& w : n.w) w.bank += "~" + tag; P_.set.push_back(std::move(n)); s.def = (u32)P_.set.size() - 1; }
        e.live.clear(); e.base = k; P_.e.push_back(std::move(e)); r = (int)P_.e.size() - 1; }
    glog("sfx layer: event %s -> %s", path, r == k ? "the game's own (banks not in the layer)" : "its layer banks"); return made[{k, tag}] = r;
}
// wave banks = ordinary sounds of ours, opened through the game's file callbacks. disk = false: only say whether all are there
std::string plain_bank(const std::string& b) { return b.substr(0, b.find('~')); }
bool bed_bank(const std::string& b) { for (const aamix::Family& F : aamix::kFamilies) if (F.kind != aamix::K_BIG && !media::icmp(F.event, b.c_str())) return true; return false; }
// game = true: the game's own bank B under the name B@game (the sound layer on: the AA beds are made from the original waves, as tuned against Midway 1942)
int load_bank(Cpu& c, const std::string& bank, bool game = false) {
    const std::string key = game ? bank + "@game" : bank; u32 h; { LK; if (P_.bank.count(key)) return OK; h = SND + 16 * ++g_ns; g_snd[h].state = OPENSTATE_LOADING; }
    static const bool plant = getenv("G64_PLANT_FMOD_NOBANKS") != nullptr;   // M4 plant: every event bank (.fsb) missing - the mixer must stay silent and the M4 check fail
    const u32 n = gstr((P_.dir + bank + ".fsb").c_str()); const int r = plant ? ERR_FILE_NOTFOUND : from_file(c, n, h, MODE_3D | MODE_LOOP_NORMAL | MODE_SOFTWARE, false, !game); if (r) glog("FMOD event bank %s: error %d", gp<char>(n), r); gfree(n);
    { LK; if (r) { g_snd.erase(h); return r; } g_snd[h].state = OPENSTATE_READY; P_.bank[key] = h; }
    if (!game && layer_on() && bed_bank(plain_bank(bank)) && layer_has(bank + ".fsb")) load_bank(c, plain_bank(bank), true);   // SFX_1223
    return OK;
}
int load_banks(Cpu& c, const EDef& e, bool disk) {
    for (auto& l : e.l) for (auto& s : l.s) for (auto& w : P_.set[s.def].w) { { LK; if (P_.bank.count(w.bank)) continue; } if (!disk) return E_UNWANTED; if (const int r = load_bank(c, w.bank)) return r; }
    return OK;
}
void load_aliases(Cpu& c, int def) {   // SFX_1223: with the group, the layer's B~tag of the event's banks B too, so an alias made later needs no disk
    if (!layer_on()) return; for (auto& l : P_.e[def].l) for (auto& s : l.s) for (auto& w : P_.set[s.def].w) {
        std::string b = w.bank; for (char& ch : b) ch = (char)tolower((unsigned char)ch); b += "~";
        for (auto& [f, rel] : g_sfx.files) if (!f.compare(0, b.size(), b) && f.size() > b.size() + 4 && f.compare(f.size() - 4, 4, ".fsb") == 0) load_bank(c, w.bank + "~" + f.substr(b.size(), f.size() - b.size() - 4));
    }
}
int load_group(Cpu& c, int g) { int r = OK; for (int e : P_.g[g].e) { if (const int x = load_banks(c, P_.e[e], true)) r = x; load_aliases(c, e); } for (int k : P_.g[g].g) if (const int x = load_group(c, k)) r = x; return r; }

float curve(const EEnv& e, float x) {   // the shape belongs to the point on the right: 1 = flat ends, 2 = straight, 4 = logarithmic (60 dB over the piece)
    const auto& p = e.p; if (p.empty()) return 1; if (x <= p[0].x) return p[0].y; for (size_t i = 1; i < p.size(); ++i) if (x < p[i].x) {
        const float t = (x - p[i - 1].x) / (p[i].x - p[i - 1].x), a = p[i - 1].y, b = p[i].y; const u32 s = p[i].shape; if (s == 1) return a + (b - a) * t * t * (3 - 2 * t); if (s != 4) return a + (b - a) * t;
        const auto g = [](float u) { return (exp2f(-10 * u) - 1 / 1024.f) / (1 - 1 / 1024.f); }; return a > b ? b + (a - b) * g(t) : a + (b - a) * g(1 - t); } return p.back().y;
}
float fade(u32 type, float t, bool in) { t = std::clamp(t, 0.f, 1.f); if (type == 7 && in) return (1 - exp2f(-5 * t)) * 32 / 31; return type == 0 || type == 7 ? sqrtf(t) : t; }   // 0 = equal power, 7 = the same going out, logarithmic coming in, 2 = straight
float norm(const EDef& e, const EInst& i, u32 p) { const EPar& k = e.p[p]; return k.hi > k.lo ? (i.par[p] - k.lo) / (k.hi - k.lo) : 0; }
void silence(EInst& i) { for (auto& l : i.v) for (Voice& v : l) { if (v.ch) { q_stop(v.ch); g_chn.erase(v.ch); } v = {}; } }
void aa_end(EInst& i);
void ev_stop(EInst& i) { if (i.info) return; silence(i); i.playing = false; aa_end(i); }
void ev_drop(u32 h) { auto k = g_ev.find(h); if (k == g_ev.end()) return; ev_stop(k->second); if (k->second.group) { q_group({k->second.group, au::GR_RELEASE, 0, 0, 0, 0, {}}); g_grp.erase(k->second.group); } if (!k->second.info) std::erase(P_.e[k->second.def].live, h); if (k->second.dsp) put_dsp(k->second.dsp, au::DS_RELEASE); g_ev.erase(k); }
u32 start_channel(u32 snd, bool paused);

void ev_start(EInst& i) {
    ++g_evstarts;
    silence(i); const EDef& e = P_.e[i.def]; i.playing = true; i.began = i.sounded = false; i.quiet = 0; i.held.assign(i.par.size(), 0); i.rvol = 1 - e.prop[3] * (vary() + 1) * 0.5f; const int semi = (int)lroundf(e.prop[2] * 48); i.roct = semi ? ((int)((vary() + 1) * 0.5f * (2 * semi + 1) * 0.9999f) - semi) / 12.f : 0;   // random pitch: whole semitones
    for (size_t k = 0; k < e.p.size(); ++k) if (e.p[k].vel != 0) i.par[k] = e.p[k].lo;
}
EInst* inst(u32 h);
// ---- AAMIX_1222: the AA gunfire mix (audio/aa_mix.h, docs/proposals/aa_audio_1222.md). aa_mix=0: none of this runs (the old mix, bit for bit)
aamix::Mixer g_aa; int g_aaState = 0; u32 g_aaBus = 0, g_aaBusDsp = 0; float g_aaDuck = 1.f; double g_aaT = -1;
int g_aaDef[aamix::kNumFamilies]; u32 g_aaBedSnd[aamix::kNumFamilies];
struct AaBed { u32 ch = 0, grp = 0, lp = 0; float cut = 0, vol = -1, pos[3] = {}; };
std::map<int, AaBed> g_aaBeds;
bool aa_on() {
    if (!g_aaState) {
        g_aa.cfg.Load([](const char* k, int d) { return live(k, d); }); g_aa.cfg.layer = layer_on(); g_aaState = E && g_aa.Active() ? 1 : -1; for (int& d : g_aaDef) d = -1;
        glog("AA mix: aa_mix=%d aa_voices=%d aa_bed=%d distance_eq=%d%s%s", g_aa.cfg.mix, g_aa.cfg.voices, g_aa.cfg.bed, g_aa.cfg.distEq, g_aa.cfg.layer ? " layer_trims" : "", g_aa.cfg.unlimited ? " (PLANT: no cap)" : "");
        if (g_aaState > 0) {   // the AA bus: a group under the master with the shelf / sea echo / duck node
            g_aaBus = GRP + 16 * ++g_ng; g_grp[g_aaBus].parent = GRP; q_group({g_aaBus, au::GR_CREATE, 0, 0, 1.f, 1.f, "aa_bus"});
            g_aaBusDsp = DSP_ + 16 * ++g_nd; put_dsp(g_aaBusDsp, au::DS_CREATE, aamix::kAaBusDsp); put_dsp(g_aaBusDsp, au::DS_ATTACH_GROUP, 0, 0, 0, g_aaBus);
        }
    }
    return g_aaState > 0;
}
int aa_family(EInst& i) { EDef& e = P_.e[i.def]; if (e.aa == -2) e.aa = aamix::Classify(e.name.c_str()); if (e.aa >= 0 && g_aaState >= 0 && aa_on() && g_aaDef[e.aa] < 0) g_aaDef[e.aa] = i.def; return e.aa; }
float ev_dist_gain(const EDef& e, float dist) {   // the event's own level at a distance (volume curves of layer 0, other parameters at their start), as ev_update
    float g = e.prop[0]; if (e.l.empty()) return g; bool curveDist = false;
    for (const EEnv& v : e.l[0].e) if (v.kind & 8) { const EPar& p = e.p[v.param]; float x = 0; if (p.name == "(distance)") { curveDist = true; x = p.hi > p.lo ? (std::clamp(dist, p.lo, p.hi) - p.lo) / (p.hi - p.lo) : 0; } g *= curve(v, x); }
    if (!curveDist && e.prop[7] > 0) g *= e.prop[7] / std::clamp(dist, e.prop[7], std::max(e.prop[8], e.prop[7]));
    return g;
}
bool aa_first(u32 h, EInst& i, double t) {   // first update of an instance. true = not sounded (merged into a voice or the bed)
    if (i.info) return false; const int f = aa_family(i); if (f < 0 || !aa_on()) return false;
    if (i.aaOn) g_aa.OnEnd(h);   // started again without a stop
    std::vector<u32> rel; if (!g_aa.OnFirst(h, f, i.pos, g_ear, t, rel)) { silence(i); i.playing = false; return true; }
    i.aaOn = true;
    if (aamix::kFamilies[f].kind != aamix::K_BIG && g_grp[i.group].parent != g_aaBus) { g_grp[i.group].parent = g_aaBus; q_group({i.group, au::GR_PARENT, g_aaBus, 0, 1.f, 1.f, {}}); }
    if (g_aa.cfg.distEq && !i.dsp && !i.aaLp) { i.aaLp = DSP_ + 16 * ++g_nd; i.aaCut = 0; put_dsp(i.aaLp, au::DS_CREATE, 19); put_dsp(i.aaLp, au::DS_ATTACH_GROUP, 0, 0, 0, i.group); }
    return false;
}
float aa_gain(u32 h, EInst& i) {   // per update: the pool's gain (fades), the distance low-pass
    if (i.aaLp) { const float x = i.pos[0] - g_ear[0], y = i.pos[1] - g_ear[1], z = i.pos[2] - g_ear[2], cut = aamix::DistCutoff(sqrtf(x * x + y * y + z * z)); if (fabsf(cut - i.aaCut) > 0.03f * cut) put_dsp(i.aaLp, au::DS_PARAM, 0, 0, i.aaCut = cut); }
    g_aa.EventVol(h, i.vol); return g_aa.Gain(h);
}
void aa_end(EInst& i) { if (!i.aaOn) return; i.aaOn = false; g_aa.OnEnd(i.self); if (i.aaLp) { put_dsp(i.aaLp, au::DS_RELEASE); i.aaLp = 0; } }
u32 aa_bed_sound(int f) {   // the bed wave of a family, made once from the family's own waves (on the sound thread, where the decoded waves are)
    if (g_aaBedSnd[f] || g_aaDef[f] < 0) return g_aaBedSnd[f];
    const EDef& e = P_.e[g_aaDef[f]]; u32 bank = 0; std::array<u32, 6> idx{}; u32 n = 0;
    for (auto& l : e.l) for (auto& s : l.s) if (aamix::kFamilies[f].kind != aamix::K_LOOP || (s.loop & 1)) for (auto& w : P_.set[s.def].w) { auto k = P_.bank.find(plain_bank(w.bank) + "@game"); if (k == P_.bank.end()) k = P_.bank.find(w.bank); if (k == P_.bank.end()) continue;   /* SFX_1223: the original waves when the layer replaced them */ if (!bank) bank = k->second; if (k->second == bank && n < idx.size() && std::find(idx.begin(), idx.begin() + n, w.index) == idx.begin() + n) idx[n++] = w.index; }
    if (!bank || !n) return 0;
    const u32 sid = SND + 16 * ++g_ns; g_aaBedSnd[f] = sid;
    const bool rain = g_aa.cfg.plantRain, cont = g_aa.cfg.plantContinuous; post([sid, bank, idx, n, f, rain, cont] {
        auto k = E->sounds.find(bank); std::vector<aamix::Src> src;
        if (k != E->sounds.end()) for (u32 j = 0; j < n; ++j) if (idx[j] < k->second->subs.size()) { const au::SubSound& s = k->second->subs[idx[j]]; if (s.pcm && s.frames) src.push_back({s.pcm->data(), s.frames, s.channels, s.rate}); }
        if (src.empty()) return; const aamix::Family& F = aamix::kFamilies[f];
        E->AddPcmSound(sid, rain ? aamix::SynthBedRain(src, 48000, 6.f, 16.f, 2000.f, 0xAA00u + f) : aamix::SynthBed(src, 48000, 12.f, F, 0xAA00u + f, cont), 2, 48000, "aa_bed");
    });
    return sid;
}
void aa_tick(double t) {   // once per update, after the instances: fades that ended, ducking, the beds
    if (g_aaState <= 0) return; const double dt = g_aaT < 0 ? 0 : std::min(0.25, t - g_aaT); g_aaT = t;
    std::vector<u32> done; g_aa.Tick(t, dt, g_ear, done);
    for (u32 k : done) if (EInst* x = inst(k)) ev_stop(*x); else g_aa.OnEnd(k);
    if (fabsf(g_aa.duck - g_aaDuck) > 1e-3f) { g_aaDuck = g_aa.duck; put_dsp(g_aaBusDsp, au::DS_PARAM, 0, 6, g_aaDuck); }
    for (size_t c = 0; c < g_aa.cl.size(); ++c) {
        aamix::Cluster& K = g_aa.cl[c]; auto b = g_aaBeds.find((int)c); const bool want = g_aa.cfg.bed && K.alive && K.bed > 1e-4f && g_aaDef[K.fam] >= 0;
        if (!want) { if (b != g_aaBeds.end()) { q_stop(b->second.ch); put_dsp(b->second.lp, au::DS_RELEASE); q_group({b->second.grp, au::GR_RELEASE, 0, 0, 0, 0, {}}); g_grp.erase(b->second.grp); g_aaBeds.erase(b); } K.bedCh = 0; continue; }
        const float x = K.c[0] - g_ear[0], y = K.c[1] - g_ear[1], z = K.c[2] - g_ear[2], d = sqrtf(x * x + y * y + z * z), vol = K.bed * K.vol * ev_dist_gain(P_.e[g_aaDef[K.fam]], d) * aamix::DistMakeup(d), cut = aamix::DistCutoff(d);
        if (b == g_aaBeds.end()) {
            const u32 sid = aa_bed_sound(K.fam); if (!sid) continue;
            AaBed B; B.grp = GRP + 16 * ++g_ng; g_grp[B.grp].parent = g_aaBus; q_group({B.grp, au::GR_CREATE, 0, 0, 1.f, 1.f, "aa_bed"}); q_group({B.grp, au::GR_PARENT, g_aaBus, 0, 1.f, 1.f, {}});
            B.lp = DSP_ + 16 * ++g_nd; put_dsp(B.lp, au::DS_CREATE, 19); put_dsp(B.lp, au::DS_ATTACH_GROUP, 0, 0, 0, B.grp);
            B.ch = CHN + 8 * (++g_nc % 0x1FFFFF); K.bedCh = B.ch; q_play({B.ch, sid, 0, B.grp, 1, 0});
            au::AuChan s{}; s.chId = B.ch; s.volume = 0; s.frequency = 48000.f; s.mode = MODE_3D | MODE_LOOP_NORMAL; s.groupId = B.grp; s.loopCount = -1; s.minDist = 1e9f; s.maxDist = 2e9f; s.panLevel = 1.f; for (float& m : s.mix) m = 1.f;
            memcpy(s.pos, K.c, 12); s.paused = 0; s.dirty = au::CH_VOLUME | au::CH_FREQ | au::CH_MODE | au::CH_GROUP | au::CH_LOOPCOUNT | au::CH_MINMAX | au::CH_PANLEVEL | au::CH_3D | au::CH_PAUSED; post([s] { E->OnChan(s); });
            b = g_aaBeds.emplace((int)c, B).first;
        }
        AaBed& B = b->second; u32 dirty = 0; au::AuChan s{}; s.chId = B.ch; s.volume = vol; s.frequency = 48000.f; memcpy(s.pos, K.c, 12); s.groupId = B.grp; s.mode = MODE_3D | MODE_LOOP_NORMAL;
        if (fabsf(vol - B.vol) > 0.002f) { dirty |= au::CH_VOLUME; B.vol = vol; } if (memcmp(B.pos, K.c, 12)) { dirty |= au::CH_3D; memcpy(B.pos, K.c, 12); }
        if (dirty) { s.dirty = dirty | au::CH_3D; memcpy(s.pos, K.c, 12); post([s] { E->OnChan(s); }); }
        if (fabsf(cut - B.cut) > 0.03f * cut) put_dsp(B.lp, au::DS_PARAM, 0, 0, B.cut = cut);
    }
}
void ev_update() {   // lock held, once per EventSystem::update, before the mixer's own update
    const double now = media::now();
    for (auto& [h, i] : g_ev) {
        const double dt = i.began ? now - i.t : 0; i.t = now; if (!i.playing || i.paused) continue; const EDef& e = P_.e[i.def]; const bool first = !i.began; i.began = true;
        if (first && aa_first(h, i, now)) continue;   // AAMIX_1222: merged into another voice or the bed: no sound of its own
        for (size_t k = 0; k < e.p.size(); ++k) if (const EPar& p = e.p[k]; p.vel != 0) {   // parameters that move by themselves
            float x = i.par[k] + (float)(p.vel * dt) * (p.hi - p.lo); if (i.held[k] < p.hold.size()) x = std::min(x, p.lo + p.hold[i.held[k]] * (p.hi - p.lo)); if (x >= p.hi) { if (p.flags & 2) x = p.hi; else x = p.lo + fmodf(x - p.lo, p.hi - p.lo); } i.par[k] = x;
        }
 const float dx = i.pos[0] - g_ear[0], dy = i.pos[1] - g_ear[1], dz = i.pos[2] - g_ear[2];
        for (size_t k = 0; k < e.p.size(); ++k) if (e.p[k].name == "(distance)") i.par[k] = std::clamp(sqrtf(dx * dx + dy * dy + dz * dz), e.p[k].lo, e.p[k].hi);
        for (size_t a = 0; a < e.l.size(); ++a) {
            const ELay& l = e.l[a]; const float x = norm(e, i, l.param); float vol = e.prop[0] * i.vol * i.rvol * (i.aaOn ? aa_gain(h, i) : 1.f), dist = sqrtf(dx * dx + dy * dy + dz * dz), oct = 4 * (e.prop[1] + i.pitch) + i.roct, env = 0;
            if (!l.s.empty() && l.s[0].linear && e.prop[8] > e.prop[7]) vol *= 1 - std::clamp((dist - e.prop[7]) / (e.prop[8] - e.prop[7]), 0.f, 1.f);   // the machine gun hits: straight from the least to the greatest distance (the mark in the sound is found by comparison, not from a description)
            else if (e.prop[7] > 0 && std::none_of(e.p.begin(), e.p.end(), [](const EPar& p) { return p.name == "(distance)"; })) vol *= e.prop[7] / std::clamp(dist, e.prop[7], std::max(e.prop[8], e.prop[7]));   // a least distance: level falls with 1 / distance beyond it, unless the event has its own distance curves
            for (const EEnv& v : l.e) { const float y = curve(v, norm(e, i, v.param)); if (v.kind & 8) vol *= y; else if (v.kind & 16) env += 8 * (y - 0.5f); else if (i.dsp) { const float hz = 10 * powf(2200, std::clamp(y, 0.f, 1.f)); if (fabsf(hz - i.cut) > 0.5f) put_dsp(i.dsp, au::DS_PARAM, 0, 0, i.cut = hz); } else ONCE_LOG("FMOD event %s: curve for \"%s\" not done", e.name.c_str(), v.dsp.c_str()); }
            for (size_t b = 0; b < l.s.size(); ++b) {
                const ESnd& s = l.s[b]; Voice& v = i.v[a][b]; const bool once = s.loop & 1, in = x >= s.start && x <= s.start + s.len; if (v.ch && !chn(v.ch)) v.ch = 0;
                if (in && !v.in) {   // the parameter comes into the range: (again) from the start
                    const ESet& q = P_.set[s.def]; const auto& pr = P_.prop[q.prop]; if (v.ch) { q_stop(v.ch); g_chn.erase(v.ch); v.ch = 0; }
                    u32 sum = 0; for (auto& w : q.w) sum += w.weight; u32 at = u32((vary() + 1) * 0.5f * sum), k = 0; while (k + 1 < q.w.size() && at >= q.w[k].weight) at -= q.w[k++].weight;
                    const auto bk = q.w.empty() ? P_.bank.end() : P_.bank.find(q.w[k].bank); const Snd* bs = bk == P_.bank.end() ? nullptr : snd(bk->second);
                    if (bs && q.w[k].index < bs->subs.size()) {
                        v.ch = start_channel(bs->subs[q.w[k].index], true); v.vol = pr[4] * (pr[8] + (1 - pr[8]) * (vary() + 1) * 0.5f); v.pitch = exp2f(4 * pr[13] * vary()); Chn& c = g_chn[v.ch]; c.group = i.group; c.st.groupId = i.group; c.mode = c.st.mode = MODE_3D | (once ? MODE_LOOP_OFF : MODE_LOOP_NORMAL);
                        c.st.minDist = 1e9f; c.st.maxDist = 2e9f; c.st.loopCount = once ? 0 : -1; put_chan(c, au::CH_GROUP | au::CH_MODE | au::CH_MINMAX | au::CH_LOOPCOUNT);   // distance is a curve of the event, so none here; direction stays
                    }
                } else if (!in && v.in && !once && v.ch) { q_stop(v.ch); g_chn.erase(v.ch); v.ch = 0; }
                v.in = in; if (!v.ch) continue; Chn& c = g_chn[v.ch]; const float at = s.len > 0 ? (x - s.start) / s.len : 0; float g = vol * s.vol * v.vol;
                if (s.fin > 0 && at < s.fin) g *= fade(s.tin, at / s.fin, true); if (s.fout > 0 && at > 1 - s.fout) g *= fade(s.tout, (1 - at) / s.fout, false);   // both are lengths, as parts of the sound's own length
                const Snd* m = snd(c.snd); float f = (m ? (float)m->rate : 44100.f) * v.pitch * exp2f(env); if (s.autop && s.ref > 0) f *= s.atmin + (1 - s.atmin) * x / s.ref; f = (f + s.fine) * exp2f(oct);   // fine: Hz, after the curves, before the pitch of the event
                c.st.volume = g; c.freq = c.st.frequency = std::max(f, 1.f); memcpy(c.st.pos, i.pos, 12); memset(c.st.vel, 0, 12);   /* the original gives events no Doppler */ const bool first = c.st.paused; c.paused = false; c.st.paused = 0; put_chan(c, au::CH_VOLUME | au::CH_FREQ | au::CH_3D | (first ? au::CH_PAUSED : 0));
                if (first && (sound_log() & 1)) {   // GUNSOUND 24.12
                    const char* wb = "?"; if (m) for (const auto& w : P_.set[s.def].w) if (const auto bk = P_.bank.find(w.bank); bk != P_.bank.end() && bk->second == m->parent) wb = w.bank.c_str();
                    float gv = 1; u32 gh = i.group; for (int n = 0; n < 8; ++n) { const auto it = g_grp.find(gh); if (it == g_grp.end()) break; gv *= it->second.vol; if (gh == GRP) break; gh = it->second.parent; }
                    glog("snd ev: %s bank %s idx %d d %.0f gain %.4f grp %.4f dB %.1f loop %d", e.name.c_str(), wb, m ? m->sub : -1, dist, g, gv, 20 * log10f(std::max(g * gv, 1e-6f)), once ? 0 : 1);
                }
            }
        }
        if (i.active()) { i.sounded = true; i.quiet = 0; } else if (i.sounded && ++i.quiet > 2) ev_stop(i);   // over when its last sound is; a parameter at its end does not end it
    }
    aa_tick(now);
}
int ev_get(Cpu& c, int def, u32 mode, u32* out) {
    *out = 0; if (def < 0) return E_NOTFOUND; EDef& e = P_.e[def]; if (!(mode & M_INFO)) if (const int r = load_banks(c, e, !(mode & M_NODISK) || (e.base >= 0 && !load_banks(c, P_.e[e.base], false)))) return r;   // an alias: its layer banks when its event's are there
    LK; const u32 h = EVT + 32 * (++g_nev % 0x7FFFF);
    if (!(mode & M_INFO)) {   // at most "max playbacks" at a time: first the ones that have ended go, then the farthest one; about as far (within 10 % or 10 m) = the oldest, whose tail has died down
        // (one AA mount fills the 30 Bofors playbacks by itself: 4-15 shots/s x 3.6 s; its barrels are a few metres apart, so "farthest" alone cut a fresh shot)
        while (e.live.size() >= std::max(1u, e.raw[5])) { u32 worst = 0; float most = -1; for (u32 k : e.live) { const EInst& i = g_ev[k]; const float x = i.pos[0] - g_ear[0], y = i.pos[1] - g_ear[1], z = i.pos[2] - g_ear[2], d = i.playing ? x * x + y * y + z * z : 1e30f; if (worst == 0 || d > most * 1.21f + 100.f) { most = d; worst = k; } } ev_drop(worst); }
        e.live.push_back(h);
    }
    EInst& i = g_ev[h]; i.def = def; i.self = h; i.info = (mode & M_INFO) != 0; for (auto& p : e.p) i.par.push_back(p.lo);
    if (!i.info) { for (auto& l : e.l) i.v.emplace_back(l.s.size()); i.group = GRP + 16 * ++g_ng; g_grp[i.group].parent = GRP; q_group({i.group, au::GR_CREATE, 0, 0, 1.f, 1.f, "event"}); for (auto& l : e.l) for (auto& v : l.e) if (!i.dsp && v.dsp == "FMOD Lowpass Simple") { i.dsp = DSP_ + 16 * ++g_nd; put_dsp(i.dsp, au::DS_CREATE, 19); put_dsp(i.dsp, au::DS_ATTACH_GROUP, 0, 0, 0, i.group); } }   // all layers of such an event carry the same curve
    else { static std::deque<u32> old; old.push_back(h); if (old.size() > 4096) { ev_drop(old.front()); old.pop_front(); } }
    *out = h; return OK;
}
EInst* inst(u32 h) { auto k = g_ev.find(h); return k == g_ev.end() ? nullptr : &k->second; }
EInst* par(u32 h, u32& i) { i = h & 31; if (h < PAR || h >= PAR + 0x1000000) return nullptr; EInst* e = inst(h - PAR + EVT - i); return e && i < e->par.size() ? e : nullptr; }

// ---- EventProject / EventGroup objects: words with this, from the real tables. Used by the exe: project 0 release, 2 getGroup; group 1 loadEventData, 3 getGroup; the walk 0xA82100 is never called
constexpr int PROJ_N[11] = {1, 3, 4, 4, 2, 4, 4, 2, 2, 2, 2}, GRPV_N[18] = {3, 3, 3, 4, 4, 2, 2, 2, 4, 4, 2, 3, 3, 2, 2, 2, 2, 1};
u32 group_obj(int k) { for (auto& x : P_.grpObj) if (x.second == k) return x.first; const u32 o = gmalloc(16, true); m32(o) = g_vtGrp; P_.grpObj[o] = k; return o; }
int sub_group(int from, u32 name, u32 out) { if (!out) return ERR_INVALID_PARAM; m32(out) = 0; if (!name) return ERR_INVALID_PARAM; int g = from; std::string s = gp<char>(name); for (size_t q; !s.empty(); s.erase(0, q == s.npos ? q : q + 1)) { q = s.find('/'); g = find_group(g, s.substr(0, q)); if (g < 0) return E_NOTFOUND; } if (g < 0) return E_NOTFOUND; m32(out) = group_obj(g); return OK; }
template <int S> void projv(Cpu& c) { u32 r = OK; if (S == 2) { LK; r = sub_group(-1, A(1), A(3)); } else if (S != 0) gstop(&c, "FMOD event project method %d: not written", S); c.eax = r; c.esp += 4 + 4 * PROJ_N[S]; }
template <int S> void grpv(Cpu& c) {
    u32 r = OK; int g = -1; { LK; auto k = P_.grpObj.find(A(0)); if (k != P_.grpObj.end()) g = k->second; }
    if (g < 0) r = ERR_INVALID_HANDLE; else if (S == 1) { r = load_group(c, g); static u32 n; glog("FMOD event group %s: loadEventData %s (%u loaded%s)", P_.g[g].name.c_str(), r ? "error" : "ok", r ? n : ++n, E ? "" : ", silent"); } else if (S == 2) r = OK /* freeEventData: the banks stay, 2.7 MB in all */; else if (S == 3) { LK; r = sub_group(g, A(1), A(3)); } else gstop(&c, "FMOD event group method %d: not written", S);
    c.eax = r; c.esp += 4 + 4 * GRPV_N[S];
}
template <int... I> u32 make_proj(std::integer_sequence<int, I...>) { const Fn f[] = {projv<I>...}; const u32 v = gmalloc(44); for (int i = 0; i < 11; ++i) gp<u32>(v)[i] = host_fn("FMOD::EventProject", f[i]); return v; }
template <int... I> u32 make_grp(std::integer_sequence<int, I...>) { const Fn f[] = {grpv<I>...}; const u32 v = gmalloc(72); for (int i = 0; i < 18; ++i) gp<u32>(v)[i] = host_fn("FMOD::EventGroup", f[i]); return v; }
int ev_load(Cpu& c, u32 name, u32 out) {
    if (!name) return ERR_INVALID_PARAM; if (!P_.obj) { std::vector<u8> d; int r = read_guest(c, name, d, 0xFFFFFFFFu, nullptr); if (!r) r = load_project(d, gp<char>(name)); if (r) { glog("FMOD event project %s: error %d", gp<char>(name), r); P_ = {}; return r; }
        g_vtProj = make_proj(std::make_integer_sequence<int, 11>{}); g_vtGrp = make_grp(std::make_integer_sequence<int, 18>{}); P_.obj = gmalloc(16, true); m32(P_.obj) = g_vtProj; }   // one project (the game has one); released = stays loaded
    if (out) m32(out) = P_.obj; return OK;
}
