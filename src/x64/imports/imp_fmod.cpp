// imp_fmod.cpp - FMOD Ex 4.18 without a sound card: what the real one does with its "no sound" output. Banks and streams load (lengths, formats, subsounds are right),
// channels run on the clock and end in time, nothing is heard. No driver is reported. The event system exists, but has no project (load / getEvent fail).
// boot\live.ini sound=1: the 64-bit mixer of BSP.exe (E, live_engine.cpp) gets every call as well, as src/audio64/fmod/inproc/src/au_inproc.cpp does it, and answers for position and end of
// a channel; sound=2: the same without a sound card. Engine ids = our handles (master group 1). Error numbers, vtable and headers: fmod_abi.h / fsb.h, copies from BSP_Source src/audio64.
#include "imp.h"
#include "../runtime/quit.h"
#include "../runtime/frame_scope.h"
#include "live.h"
#define AU_FSB_MP3
#include "audio/au_engine.h"
#include "audio/media_os.h"
#include "audio/aa_mix.h"
#include <array>
#include <cctype>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <map>
#include <mutex>
#include <vector>
#include "fmod_abi.h"
#include "fsb.h"
using namespace x32; using namespace fm;
namespace {
const u32 SND = 0xE8000000u, CHN = 0xE9000000u, GRP = 0xEA000000u, DSP_ = 0xEB000000u, SYS = 0xEC000000u, EVENTS = 0;   // handles: never memory, the exe does not look inside
struct Snd { u32 parent = 0; int sub = -1; std::vector<u32> subs; u32 mode = 0, frames = 0, rate = 44100, ch = 1, fmt = SOUND_FORMAT_PCM16, type = SOUND_TYPE_FSB, loop0 = 0, loop1 = 0; float vol = 1, pan = 0; int pri = 128, state = OPENSTATE_READY; float min = 1, max = 10000, vfreq = 0, vvol = 0; };
struct View { std::atomic<bool> ended = false; std::atomic<double> pos = 0, at = 0; std::atomic<float> aud = 0; };   // what the sound thread last saw of a channel
struct Chn { u32 snd, mode, group, loop0, loop1; double pos, t0; float freq; bool paused; int loops; au::AuChan st{}; std::shared_ptr<View> view; double moved = 0; };   // moved: when the game last set the position
struct Grp { u32 parent; float vol = 1, pitch = 1; };
std::recursive_mutex g_mx; std::map<u32, Snd> g_snd; std::map<u32, Chn> g_chn; std::map<u32, Grp> g_grp; std::map<u32, int> g_dsp;
u32 g_ns, g_nc, g_ng, g_nd; std::atomic<u32> g_evstarts; u32 g_evs, g_speaker = 1, g_open, g_close, g_read;
#define LK std::lock_guard lk(g_mx)
// ---- the mixer. Order of the locks: g_mx, then E->mu (EL). LoadSoundBytes takes E->mu itself
au::Engine* E; int g_out; FILE* g_wav; double g_last;   // g_last: seconds, mixed up to there (sound=2)
#define EL std::lock_guard el(E->mu)
std::atomic<bool> g_stop{false}; std::thread* g_th[2];   // g_th: the sound thread, the mixing thread of sound=2 (never freed: no join at exit when nobody called sound_stop)
// sound=2 meter (plan M4: sound on without a sound card): every 5 s of mixed sound its rms, peak and a hash of the samples (16 bit), the event
// starts and channels so far, the peak before the master limiter (au_limiter.h) and its limited frames. m4_check.py reads it. (The buffer here is after the limiter.)
void meter(const float* b, size_t n) {
    static double sq, peak; static u64 frames, hash = 1469598103934665603ull; static u32 lines;
    for (size_t i = 0; i < n; ++i) { const float v = b[i]; sq += double(v) * v; if (fabs(v) > peak) peak = fabs(v); const s16 q = (s16)std::lround(std::clamp(v, -1.f, 1.f) * 32767); hash = (hash ^ (u16)q) * 1099511628211ull; }
    frames += n / std::max(1u, E->opts.channels); if (frames < 5ull * E->opts.sampleRate) return;
    glog("sound meter: %.1f s mixed, rms %.5f, peak %.4f, hash %016llx, %u event starts, %u channels started, before the limiter peak %.4f, limited frames %llu (limiter %s) (line %u)", double(frames) / E->opts.sampleRate, sqrt(sq / std::max<double>(1, double(frames) * E->opts.channels)), peak, (unsigned long long)hash, (u32)g_evstarts, g_nc, (double)E->lim.inPeak, (unsigned long long)E->lim.hits, E->lim.on ? "on" : "OFF", ++lines);
    E->lim.inPeak = 0;
    sq = peak = 0; frames = 0; hash = 1469598103934665603ull;
}
// GUNSOUND 24.12, proof of the sound levels: live.ini sound_log= or G64_SOUND_LOG. 1 = a line "snd ev" for each voice an event starts (fmod_events.h),
// 2 = the mix of sound=2 in sound_mix.wav beside guest64.log (16 bit, 11.5 MB a minute; PRIVATE, it holds pack audio), 3 = both. 0 (default) = off.
int sound_log() { static const int v = [] { const char* e = getenv("G64_SOUND_LOG"); return e && *e ? atoi(e) : live("sound_log", 0); }(); return v; }
void mix_wav(const float* b, size_t n) {   // the mixing thread only
    static FILE* f; static bool tried; static u32 bytes, shown; const u32 ch = E->opts.channels, sr = E->opts.sampleRate;
    if (!tried) { tried = true; f = media::open_wb("sound_mix.wav"); glog("snd wav: sound_mix.wav %s, %u Hz, %u channels", f ? "open" : "NOT writable", sr, ch); }
    if (!f || bytes > 2000000000u) return;
    const auto head = [&] { const u32 h[11] = {0x46464952u, 36 + bytes, 0x45564157u, 0x20746D66u, 16, 1 | ch << 16, sr, sr * ch * 2, ch * 2 | 16u << 16, 0x61746164u, bytes}; fwrite(h, 1, 44, f); };
    if (!bytes) head();
    static std::vector<s16> q; q.resize(n); for (size_t i = 0; i < n; ++i) q[i] = (s16)std::lround(std::clamp(b[i], -1.f, 1.f) * 32767); fwrite(q.data(), 2, n, f); bytes += u32(n * 2);
    if (bytes - shown >= sr * ch * 2) { shown = bytes; fseek(f, 0, SEEK_SET); head(); fseek(f, 0, SEEK_END); fflush(f); }   // the sizes, each second: a run may end at any moment
}
void no_card() {   // sound=2: mixes on a thread of its own in real time, as the thread of a sound card would; like that one without E->mu. Never enters guest code
    std::vector<float> b(480 * E->opts.channels); media::raise_priority();
    while (!g_stop) { const double t = media::now(), due = (t - g_last) * E->opts.sampleRate; if (due > E->opts.sampleRate) { g_last = t; continue; }   // more than a second behind: go on from now
        if (due < 480) { media::sleep_ms(5); continue; } ma_uint64 got = 0; ma_engine_read_pcm_frames(&E->eng, b.data(), 480, &got); g_last += 480.0 / E->opts.sampleRate;
        meter(b.data(), (size_t)got * E->opts.channels); if (sound_log() & 2) mix_wav(b.data(), (size_t)got * E->opts.channels); }
}
// The game's thread never touches the mixer: every call becomes a record in g_q, the sound thread carries them out in the same order once per update (or every 10 ms while nothing updates) and leaves in View what the
// game may ask for. sound=3 (tests): at once, on the same thread.
double now();
std::mutex g_qm; std::vector<u64> g_q; std::vector<std::pair<u32, std::shared_ptr<View>>> g_newv; media::Event g_qe;
struct Cmd { void (*run)(void*); u64 words; };
void views(std::unordered_map<u32, std::shared_ptr<View>>& v) {   // E->mu held
    for (auto i = v.begin(); i != v.end();) { auto k = E->chans.find(i->first); View& w = *i->second; if (k == E->chans.end() || k->second->ended) { w.ended = true; i = v.erase(i); continue; }
        ma_uint64 p = 0; if (k->second->inited) ma_sound_get_cursor_in_pcm_frames(&k->second->snd, &p); w.pos = (double)p; w.at = now(); w.aud = E->Audibility(*k->second); ++i; }
}
void sound_thread() {
    std::vector<u64> q; std::vector<std::pair<u32, std::shared_ptr<View>>> nv; std::unordered_map<u32, std::shared_ptr<View>> v;
    while (!g_stop) { g_qe.wait(10); { std::lock_guard l(g_qm); q.swap(g_q); nv.swap(g_newv); } for (auto& x : nv) v[x.first] = std::move(x.second); nv.clear(); if (q.empty()) continue;
        EL; for (size_t at = 0; at < q.size();) { Cmd& c = *(Cmd*)&q[at]; c.run(&c + 1); at += c.words; } q.clear(); views(v); }
}
template <class F> void post(const F& f) {
    static_assert(std::is_trivially_copyable_v<F> && alignof(F) <= 8); if (!E) return; if (g_out == 2) { EL; const_cast<F&>(f)(); return; }
    const size_t n = (sizeof(Cmd) + sizeof(F) + 7) / 8; std::lock_guard l(g_qm); const size_t at = g_q.size(); g_q.resize(at + n); *(Cmd*)&g_q[at] = {[](void* p) { (*(F*)p)(); }, n}; memcpy(&g_q[at] + sizeof(Cmd) / 8, &f, sizeof f);
}
void q_stop(u32 h) { post([h] { E->Stop(h); }); } void q_release(u32 h) { post([h] { E->ReleaseSound(h); }); } void q_play(au::AuPlay r) { post([r] { E->Play(r); }); } void q_group(au::AuGroup r) { post([r] { E->OnGroup(r); }); }
void engine_start() {
    const int s = live("sound", 0); if (E || !s) return; au::EngineOpts o; o.output = s >= 2 ? 1 : 0; if (!o.output) o.context = media::audio_context(); g_out = s == 1 ? 0 : s == 2 ? 1 : 2; auto* e = new au::Engine();
    if (!e->Start(o)) { glog("sound: the mixer did not start (%s): silent", e->lastError.c_str()); delete e; return; }
    e->OnInit({0, 2, 512, 1, 1.f, 1.f, 1.f, 0.f}); g_last = media::now(); E = e; if (g_out != 2) g_th[0] = new std::thread(sound_thread); if (g_out == 1) g_th[1] = new std::thread(no_card);
    glog("sound: mixer on, %s, %u Hz, %u channels", g_out ? "no sound card" : e->eng.pDevice ? ma_get_backend_name(e->eng.pDevice->pContext->backend) : "sound card", e->opts.sampleRate, e->opts.channels);
}
void init_rec(void (*f)(au::AuInit&, const float*), const float* v) { if (!E) return; struct { bool has; float v[3]; } a{v != nullptr, {}}; if (v) memcpy(a.v, v, 12); post([f, a] { au::AuInit i = E->init; f(i, a.has ? a.v : nullptr); E->OnInit(i); }); }
void put_chan(Chn& c, u32 dirty) { if (E) { c.st.dirty = dirty; const au::AuChan r = c.st; post([r] { E->OnChan(r); }); } }
double now() { return media::now(); }
Snd* snd(u32 h) { auto i = g_snd.find(h); return i == g_snd.end() ? nullptr : &i->second; }
const Snd& smp(const Snd& s) { return s.parent || s.subs.empty() ? s : g_snd[s.subs[0]]; }          // a bank played as a whole = its first sample
double pos(const Chn& c) {
    if (E && g_out == 2) { EL; auto i = E->chans.find(c.st.chId); ma_uint64 p = 0; if (i != E->chans.end() && i->second->inited) ma_sound_get_cursor_in_pcm_frames(&i->second->snd, &p); return (double)p; }
    if (E && c.view) if (const double at = c.view->at; at > c.moved && at > 0) return c.view->pos + (c.paused ? 0 : (now() - at) * c.freq);
    return c.paused ? c.pos : c.pos + (now() - c.t0) * c.freq; }
void rebase(Chn& c) { c.pos = pos(c); c.t0 = now(); }
bool ended(const Chn& c) {
    if (E && g_out == 2) { EL; auto i = E->chans.find(c.st.chId); return i == E->chans.end() || i->second->ended; } if (E) return c.view && c.view->ended;
    const Snd* s = snd(c.snd); if (!s) return true; const Snd& m = smp(*s); if (!(c.mode & (MODE_LOOP_NORMAL | MODE_LOOP_BIDI))) return pos(c) >= m.frames; if (c.loops < 0) return false;
    const u32 e = c.loop1 ? c.loop1 + 1 : m.frames; return pos(c) >= double(m.frames) + double(c.loops) * (e > c.loop0 ? e - c.loop0 : 0);
}
Chn* chn(u32 h) { auto i = g_chn.find(h); if (i == g_chn.end()) return nullptr; if (ended(i->second)) { g_chn.erase(i); return nullptr; } return &i->second; }
u32 pcm(u32 v, u32 unit, const Snd& m) { return unit == TIMEUNIT_MS ? u32(u64(v) * m.rate / 1000) : unit == TIMEUNIT_PCMBYTES ? v / (2 * std::max(1u, m.ch)) : v; }
u32 unpcm(u64 f, u32 unit, const Snd& m) { return unit == TIMEUNIT_MS ? u32(f * 1000 / std::max(1u, m.rate)) : unit == TIMEUNIT_PCMBYTES ? u32(f * 2 * m.ch) : u32(f); }
// data = the first `have` bytes, size = whole length
int setup(u32 h, const u8* d, u32 have, u32 size, u32 mode, bool stream, const char* name) {
    fsb::Bank b; std::vector<u8> all; if (have < size) { all.assign(d, d + have); all.resize(size); d = all.data(); }
    if (E && !E->LoadSoundBytes(h, mode, stream, d, size, name)) { EL; glog("sound: %s", E->lastError.c_str()); return ERR_FORMAT; }
    LK; if (!snd(h)) { q_release(h); return OK; } /* released while loading */ Snd& s = g_snd[h]; s.mode = mode;
    if (fsb::Parse(d, size, b) && !b.samples.empty()) {
        for (size_t i = 0; i < b.samples.size(); ++i) {
            const fsb::Sample& m = b.samples[i]; const u32 k = SND + 16 * ++g_ns; Snd& o = g_snd[k]; o.parent = h; o.sub = (int)i; o.mode = mode; o.frames = m.frames; o.rate = m.freq ? m.freq : 44100; o.ch = m.channels;
            o.fmt = m.codec == fsb::C_MPEG ? SOUND_FORMAT_MPEG : m.codec == fsb::C_IMA ? SOUND_FORMAT_IMAADPCM : SOUND_FORMAT_PCM16; o.vol = m.vol / 255.f; o.pan = (m.pan - 128) / 128.f; o.pri = m.pri; o.min = m.minDist > 0 ? m.minDist : 1.f; o.max = m.maxDist > 0 ? m.maxDist : 10000.f; s.subs.push_back(k);
        }
        const Snd f = g_snd[s.subs[0]]; s.frames = f.frames; s.rate = f.rate; s.ch = f.ch; s.fmt = f.fmt; s.vol = f.vol; s.pan = f.pan; s.pri = f.pri; s.min = f.min; s.max = f.max; return OK;
    }
    u32 rate = 44100, ch = 2; if (!fsb::MpegInfo(d, size, rate, ch)) return ERR_FORMAT;
    s.type = SOUND_TYPE_MPEG; s.fmt = SOUND_FORMAT_MPEG; s.rate = rate; s.ch = ch;
    for (u32 p = 0; p + 4 < have; ++p) if (const u32 n = fsb::MpegFrameLen(d + p, size - p)) { s.frames = u32(u64(size - p) / n * (rate >= 32000 ? 1152 : 576)); break; }   // constant bit rate assumed
    return OK;
}
// ---- SFX_1223 sound layer (tools/sfx_layer/sfx_layer.py, docs/proposals/sfx_layer_1223.md): replacement wave banks in <game>\sound_layer\, FSB4 PCM16 with the
// original's subsounds in the same order (planes.fev plays bank + index), listed in sound_layer\layer.tsv ("bank.fsb<TAB>path below sound_layer", lower case).
// A bank opened by any path whose file name is listed is read from the layer instead; no game file is touched. Off: only the switch is read, every bank is the game's.
// "bank~tag.fsb" = a bank of the layer only, for an event alias "event~tag" of an Effects row (fmod_events.h find_event).
// boot\live.ini sfx_layer=1 (default) | 0; environment G64_SFX_LAYER wins. One log line when it is first asked.
struct SfxLayer { std::map<std::string, std::string> files; } g_sfx;   // file name -> path below sound_layer; filled once, read only after
std::string low_name(const char* p) { std::string s = p ? p : ""; const size_t k = s.find_last_of("/\\"); if (k != s.npos) s.erase(0, k + 1); for (char& ch : s) ch = (char)tolower((unsigned char)ch); return s; }
std::wstring layer_real(const std::string& rel) { std::wstring w = game_dir() + L"\\sound_layer\\"; for (char ch : rel) w += ch == '/' ? L'\\' : (wchar_t)(unsigned char)ch; return path_map(w, false); }
bool layer_init() {   // once, on whichever thread asks first (static below)
    const char* e = getenv("G64_SFX_LAYER"); const int want = e && *e ? atoi(e) : live("sfx_layer", 1); std::vector<u8> t;
    if (want && media::read_real(layer_real("layer.tsv"), t)) { std::string s(t.begin(), t.end()); for (size_t a = 0; a < s.size();) { size_t b = s.find('\n', a); if (b == s.npos) b = s.size(); std::string l = s.substr(a, b - a); a = b + 1;
        while (!l.empty() && (l.back() == '\r' || l.back() == ' ')) l.pop_back(); const size_t k = l.find('\t'); if (l.empty() || l[0] == '#' || k == l.npos) continue; g_sfx.files[low_name(l.substr(0, k).c_str())] = l.substr(k + 1); } }
    const bool on = want && !g_sfx.files.empty();
    glog("sfx layer: sfx_layer=%d%s, %u banks%s", want, e && *e ? " (G64_SFX_LAYER)" : "", (u32)g_sfx.files.size(), on ? " from sound_layer\\layer.tsv: on" : want ? " (no sound_layer\\layer.tsv): off" : ": off");
    return on;
}
bool layer_on() { static const bool on = layer_init(); return on; }
bool layer_has(const std::string& file) { return layer_on() && g_sfx.files.count(low_name(file.c_str())) != 0; }
bool layer_read(const char* name, std::vector<u8>& out) {
    if (!layer_on()) return false; auto k = g_sfx.files.find(low_name(name)); if (k == g_sfx.files.end()) return false;
    if (media::read_real(layer_real(k->second), out) && out.size() >= 48) return true; glog("sfx layer: %s not readable, the game's bank instead", k->second.c_str()); out.clear(); return false;
}
int read_guest(Cpu& c, u32 name, std::vector<u8>& out, u32 most, u32* full) {   // a file through the game's own callbacks, like FMOD; at most `most` bytes, full = its whole length
    if (!name || !g_open || !g_read) return ERR_FILE_NOTFOUND; int r = ERR_FILE_NOTFOUND;
    const u32 b = gmalloc(16, true); if (!gcall(c, g_open, {name, 0, b, b + 4, b + 8}) && m32(b + 4)) {
        const u32 size = m32(b), want = std::min(size, most), buf = gmalloc(want ? want : 1); u32 got = 0; if (full) *full = size;
        while (got < want) { m32(b + 12) = 0; const u32 e = gcall(c, g_read, {m32(b + 4), buf + got, want - got, b + 12, m32(b + 8)}); got += m32(b + 12); if (e || !m32(b + 12)) break; }
        if (g_close) gcall(c, g_close, {m32(b + 4), m32(b + 8)}); if (got) { out.assign(gp<u8>(buf), gp<u8>(buf) + got); r = OK; } gfree(buf);
    } gfree(b); return r;
}
int from_file(Cpu& c, u32 name, u32 h, u32 mode, bool stream, bool layer = true) {   // layer = false: the game's own file even with the sound layer on
    std::vector<u8> d; u32 full = 0; if (layer && layer_read(gp<char>(name), d)) return setup(h, d.data(), (u32)d.size(), (u32)d.size(), mode, stream, gp<char>(name));
    const int r = read_guest(c, name, d, E ? 0xFFFFFFFFu : 0x40000u, &full); return r ? r : setup(h, d.data(), (u32)d.size(), E ? (u32)d.size() : full, mode, stream, gp<char>(name));
}
// streams opened with NONBLOCKING: read on an own guest thread, like FMOD's loader thread
struct Job { u32 h, name, mode; }; std::deque<Job> g_jobs; std::condition_variable_any g_cv; bool g_loader;
unsigned long long loader_(void*) {
    Cpu* c = attach("sound loader");
    for (;;) { Job j; for (bool got = false; !got;) { quit_point(); std::unique_lock l(g_mx); if (g_cv.wait_for(l, std::chrono::milliseconds(200), [] { return !g_jobs.empty(); })) { j = g_jobs.front(); g_jobs.pop_front(); got = true; } }   // awake 5 times a second, so it can park when the run ends
        const int r = from_file(*c, j.name, j.h, j.mode, true); if (r) glog("FMOD stream %s: error %d", gp<char>(j.name), r); gfree(j.name); LK; if (Snd* s = snd(j.h)) s->state = r ? OPENSTATE_ERROR : OPENSTATE_READY; }
}
int create(Cpu& c, bool stream) {   // (system, name_or_data, mode, exinfo, out)
    const u32 mode = A(2); u32* out = AP(u32, 4); if (!out) return ERR_INVALID_PARAM; *out = 0; u32 h; { LK; h = SND + 16 * ++g_ns; g_snd[h].state = OPENSTATE_LOADING; } int r;
    if (mode & MODE_OPENMEMORY) { if (!A(1) || !A(3)) return ERR_INVALID_PARAM; const u32 n = AP(u32, 3)[1]; r = setup(h, AP(u8, 1), n, n, mode, stream, "<memory>"); }
    else if (E && stream && (mode & MODE_NONBLOCKING) && A(1)) { LK; if (!g_loader) { g_loader = true; if (!media::low_thread(0x400000, loader_)) gstop(nullptr, "no memory for the host stack of the sound loader"); } g_jobs.push_back({h, gstr(AP(char, 1)), mode}); g_cv.notify_one(); *out = h; return OK; }
    else {
        r = from_file(c, A(1), h, mode, stream);
        if (r && stream && (mode & MODE_NONBLOCKING)) { glog("FMOD stream %s: error %d", A(1) ? AP(char, 1) : "", r); LK; g_snd[h].state = OPENSTATE_ERROR; *out = h; return OK; }   // told later by getOpenState
    }
    LK; if (r) { glog("FMOD sound %s: error %d", mode & MODE_OPENMEMORY ? "<memory>" : A(1) ? AP(char, 1) : "", r); g_snd.erase(h); return r; } g_snd[h].state = OPENSTATE_READY; *out = h; return OK;
}
u32 gid(u32 h) { return h == GRP || !g_grp.count(h) ? au::kMasterGroup : h; }
void put_group(u32 h) { if (E) { const Grp& g = g_grp[h]; q_group({gid(h), au::GR_SET, 0, 0, g.vol, g.pitch, {}}); } }
void put_dsp(u32 h, u32 op, u32 type = 0, u32 index = 0, float v = 0, u32 target = 0) { const au::AuDsp r{h, op, type, index, v, target}; post([r] { E->OnDsp(r); }); }
void put_snd(const Snd& s, u32 h, u32 mask) { if (E) { au::AuSoundProps p{}; p.soundId = s.parent ? s.parent : h; p.sub = s.parent ? (u32)s.sub : 0xFFFFFFFFu; p.mask = mask; p.mode = s.mode; p.minDist = s.min; p.maxDist = s.max; p.loopStart = s.loop0; p.loopEnd = s.loop1; post([p] { E->SoundProps(p); }); } }
float vary() { static u32 r = 0x12345678; r = r * 1664525u + 1013904223u; return float(s32(r >> 8) - (1 << 23)) / float(1 << 23); }   // own numbers, never the game's
#include "fmod_events.h"
void tick() {   // once per EventSystem::update
    if (!E) return; static unsigned long long next = media::ms() + 20000; if (g_out == 0 && media::ms() > next) {   // sound card: level and drop-outs of the last 20 s
        next += 20000; const double n = (double)E->outSamples, q = E->outSumSq; static double n0, q0; static u32 late0; u32 n_live = 0; for (auto& x : g_chn) n_live += !x.second.paused; glog("sound: last 20 s rms %.4f, highest so far %.3f, late callbacks %u (all %u), longest gap %.1f ms, %u channels", n > n0 ? sqrt((q - q0) / (n - n0)) : 0., (double)E->outPeak, E->lateCallbacks - late0, (u32)E->lateCallbacks, (double)E->maxGapMs, n_live); n0 = n; q0 = q; late0 = E->lateCallbacks; }
    static double spent, worst; static u32 ticks; const double t0 = now(); struct End { double t0; ~End() { const double d = (now() - t0) * 1000; spent += d; worst = std::max(worst, d); if (++ticks == 600) { glog("sound: %.3f ms an update on the game's thread, worst %.2f", spent / ticks, worst); spent = worst = 0; ticks = 0; } } } end{t0};
    { LK; ev_update(); } post([] { E->Update(nullptr); }); g_qe.signal();
    if (g_out == 2) {   // sound=3, tests: 1024 frames per update, kept for sound_record
        std::vector<float> b(1024 * E->opts.channels); ma_uint64 got = 0; { EL; ma_engine_read_pcm_frames(&E->eng, b.data(), 1024, &got); } if (g_wav) fwrite(b.data(), 4 * E->opts.channels, got, g_wav);
    }
    LK; static u32 n; if (!(++n % 1024)) for (auto i = g_chn.begin(); i != g_chn.end();) if (ended(i->second)) i = g_chn.erase(i); else ++i;
}
void put(u32 a, u32 v) { if (a) m32(a) = v; } void putf(u32 a, float v) { if (a) mf(a) = v; }
u32 start_channel(u32 sh, bool paused) {   // lock held
    Snd* s = snd(sh);
    const Snd& m = smp(*s); const u32 h = CHN + 8 * (++g_nc % 0x1FFFFF); g_chn[h] = {sh, s->mode, GRP, s->loop0, s->loop1, 0, now(), (float)m.rate, paused, -1};
    if (E) {   // started paused, set up, then let go: the mixer never plays it with other settings
        au::AuChan& t = g_chn[h].st; t.chId = h; t.volume = std::max(0.f, m.vol + (s->vvol > 0 ? vary() * s->vvol : 0.f)); t.frequency = float(m.rate) + (s->vfreq > 0 ? vary() * s->vfreq : 0.f); t.paused = paused; t.mode = s->mode;
        t.groupId = au::kMasterGroup; t.loopCount = -1; t.minDist = s->min; t.maxDist = s->max; t.panLevel = 1.f; for (float& x : t.mix) x = 1.f;
        if (g_out != 2) { g_chn[h].view = std::make_shared<View>(); std::lock_guard l(g_qm); g_newv.emplace_back(h, g_chn[h].view); } q_play({h, s->parent ? s->parent : sh, s->parent ? (u32)s->sub : 0xFFFFFFFFu, au::kMasterGroup, 1, 0}); put_chan(g_chn[h], au::CH_VOLUME | au::CH_FREQ | au::CH_MODE | au::CH_LOOPCOUNT | au::CH_MINMAX | au::CH_PANLEVEL | au::CH_PAUSED);
    }
    return h;
}
// ---- event system object: words per slot (with this) from `ret N` of fmod_event.dll 4.18.4 (fmod_abi.h kEvSysArgs)
template <int S> void evs(Cpu& c) {
    const whose::Scope in(whose::Sound);                                  // a method of an object, no import: import_parts.h does not see it
    u32 r = OK;
    switch (S) {
        case EVS_GETSYSTEM: put(A(1), SYS); break;
        // without the mixer (sound=0) as real FMOD with FMOD_OUTPUTTYPE_NOSOUND: the project, its groups and events are made and answer OK, nothing is heard.
        // (until 22.12 sound=0 refused the project: the exe then read EventProject 0 in SoundSample_LoadEventGroup 0xA83850 and faulted at 8.) G64_PLANT_FMOD_NOPROJECT=1: that old refusal, for the check's plant
        case EVS_LOAD: { put(A(3), 0); static const bool plant = getenv("G64_PLANT_FMOD_NOPROJECT") != nullptr; if (plant && !E) { ONCE_LOG("FMOD event project %s: not loaded (plant)", A(1) ? AP(char, 1) : ""); r = ERR_FILE_NOTFOUND; break; } r = ev_load(c, A(1), A(3)); break; }
        case EVS_GETEVENT: put(A(3), 0); r = E_NOTFOUND; if (A(1) && A(3)) r = ev_get(c, find_event(AP(char, 1)), A(2), AP(u32, 3)); break;
        case EVS_INIT: break; case EVS_UPDATE: tick(); break; case EVS_RELEASE: g_stop = true; if (E && !g_out) ma_engine_stop(&E->eng); break;
        case EVS_LISTENER: if (E && !A(1)) { static au::AuListener l{0, 0, {0, 0, 0}, {0, 0, 0}, {0, 0, 1}, {0, 1, 0}}; float* const d[4] = {l.pos, l.vel, l.fwd, l.up}; for (int i = 0; i < 4; ++i) if (A(2 + i)) memcpy(d[i], AP(void, 2 + i), 12); memcpy(g_ear, l.pos, 12); const au::AuListener r = l; post([r] { E->Listener(r); }); } break;
        default: gstop(&c, "FMOD event system method %d: not written", S);
    }
    c.eax = r; c.esp += 4 + 4 * (1 + kEvSysArgs[S]);
}
template <int... I> void fill(u32 v, std::integer_sequence<int, I...>) { const Fn f[] = {evs<I>...}; for (int i = 0; i < kEvSysSlots; ++i) gp<u32>(v)[i] = host_fn("FMOD::EventSystem", f[i]); }
}
static void shut() {   // films (they play through the mixer), sound thread, mixer, device
    films_stop(); g_stop = true; g_qe.signal(); for (std::thread* t : g_th) if (t && t->joinable()) t->join(); if (E) E->Shutdown();
}
bool x32::sound_stop(u32 ms) {   // on a thread of its own: a lock held by the thread that leaves can only cost the time, never hang the exit
    static std::atomic<bool> once; if (once.exchange(true)) return true; const auto done = std::make_shared<media::Event>();
    try { std::thread([done] { shut(); done->signal(); }).detach(); } catch (...) { return false; } const bool ok = done->wait(ms); glog("sound and films: %s", ok ? "closed in order" : "NOT closed in time"); return ok;
}
float x32::sound_peak() { return E ? (float)E->outPeak : 0.f; }
ma_engine* x32::sound_engine() { return E ? &E->eng : nullptr; }   // films
bool x32::sound_record(const char* f) { if (g_wav) { fclose(g_wav); g_wav = nullptr; } return f && (g_wav = media::open_wb(f)) != nullptr; }   // tests: raw float stereo
// ---- event DLL
IMPN(fmod_event, create, "_FMOD_EventSystem_Create@4", 1) { if (!A(0)) RET32(ERR_INVALID_PARAM); if (!g_evs) { const u32 v = gmalloc(4 * kEvSysSlots); fill(v, std::make_integer_sequence<int, kEvSysSlots>{}); g_evs = gmalloc(16, true); m32(g_evs) = v; engine_start(); if (!E) glog("FMOD: silent, no driver"); } *AP(u32, 0) = g_evs; RET32(OK); }
// real DLL: 37 for this == NULL (always so without the mixer). I = the instance, p = index of the parameter
#define EV(tag, name, n, ...) IMPN(fmod_event, tag, name, n) { if (!A(0)) RET32(ERR_INVALID_PARAM); LK; EInst* i = inst(A(0)); if (!i) RET32(ERR_INVALID_HANDLE); EInst& I = *i; (void)I; __VA_ARGS__ RET32(OK); }
#define EP(tag, name, n, ...) IMPN(fmod_event, tag, name, n) { if (!A(0)) RET32(ERR_INVALID_PARAM); LK; u32 p; EInst* i = par(A(0), p); if (!i) RET32(ERR_INVALID_HANDLE); EInst& I = *i; const EPar& D = P_.e[I.def].p[p]; (void)D; __VA_ARGS__ RET32(OK); }
#define LIVE_ if (I.info) RET32(E_INFOONLY);
EV(e1, "?getState@Event@FMOD@@QAG?AW4FMOD_RESULT@@PAI@Z", 2, put(A(1), I.info ? EVENT_STATE_INFOONLY : !I.playing ? EVENT_STATE_READY : I.sounded && !I.active() ? EVENT_STATE_PLAYING | EVENT_STATE_READY : EVENT_STATE_PLAYING | EVENT_STATE_CHANNELSACTIVE);)
EV(e2, "?getChannelGroup@Event@FMOD@@QAG?AW4FMOD_RESULT@@PAPAVChannelGroup@2@@Z", 2, LIVE_ put(A(1), I.group);)
EV(e3, "?set3DAttributes@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@00@Z", 4, if (A(1)) memcpy(I.pos, AP(void, 1), 12); if (A(2)) memcpy(I.vel, AP(void, 2), 12);)
EV(e4, "?setPitch@Event@FMOD@@QAG?AW4FMOD_RESULT@@MW4FMOD_EVENT_PITCHUNITS@@@Z", 3, if (A(2)) ONCE_LOG("Event::setPitch in unit %u: taken as raw", A(2)); I.pitch = AF(1);)    // raw: 1 = four octaves; the exe uses only this
EV(e5, "?setVolume@Event@FMOD@@QAG?AW4FMOD_RESULT@@M@Z", 2, I.vol = std::clamp(AF(1), 0.f, 1.f);)
EV(e7, "?start@Event@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1, LIVE_ ev_start(I);)
EV(e8, "?setPaused@Event@FMOD@@QAG?AW4FMOD_RESULT@@_N@Z", 2, LIVE_ const bool on = (A(1) & 0xFF) != 0; if (on != I.paused) { I.paused = on; if (on) for (auto& l : I.v) for (auto& v : l) if (v.ch) if (Chn* k = chn(v.ch)) { k->paused = true; k->st.paused = 1; put_chan(*k, au::CH_PAUSED); } })   // let go again by ev_update
EV(e9, "?getParameter@Event@FMOD@@QAG?AW4FMOD_RESULT@@PBDPAPAVEventParameter@2@@Z", 3, const EDef& e = P_.e[I.def]; put(A(2), 0); for (u32 k = 0; k < e.p.size(); ++k) if (A(1) && !media::icmp(e.p[k].name.c_str(), AP(char, 1))) { put(A(2), A(0) - EVT + PAR + k); RET32(OK); } RET32(E_NOTFOUND);)
EV(e11, "?stop@Event@FMOD@@QAG?AW4FMOD_RESULT@@_N@Z", 2, LIVE_ ev_stop(I);)
EV(e12, "?getNumParameters@Event@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z", 2, put(A(1), (u32)I.par.size());)
EV(e13, "?getParameterByIndex@Event@FMOD@@QAG?AW4FMOD_RESULT@@HPAPAVEventParameter@2@@Z", 3, put(A(2), 0); if (A(1) >= I.par.size()) RET32(ERR_INVALID_PARAM); put(A(2), A(0) - EVT + PAR + A(1));)
EV(e16, "?getInfo@Event@FMOD@@QAG?AW4FMOD_RESULT@@PAHPAPADPAUFMOD_EVENT_INFO@@@Z", 4, put(A(1), 0); put(A(2), P_.e[I.def].gname); if (A(3)) gstop(&c, "Event::getInfo with the info block: not written");)
EP(e6, "?setValue@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@M@Z", 2, I.par[p] = std::clamp(AF(1), D.lo, D.hi);)
EP(e10, "?keyOff@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1, if (I.held.size() <= p) I.held.resize(I.par.size()); if (I.held[p] < D.hold.size()) ++I.held[p];)   // past the next waiting place
EP(e14, "?getRange@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@PAM0@Z", 3, putf(A(1), D.lo); putf(A(2), D.hi);)
EP(e15, "?getInfo@EventParameter@FMOD@@QAG?AW4FMOD_RESULT@@PAHPAPAD@Z", 3, put(A(1), p); put(A(2), D.gname);)
// ---- System
#define FX(tag, name, n) IMPN(fmodex, tag, name, n)
IMP(fmodex, FMOD_Memory_GetStats, 2) { put(A(0), 0); put(A(1), 0); RET32(OK); }              // stdcall like the rest (ret 8 in fmodex.dll)
FX(s1, "?setOutput@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_OUTPUTTYPE@@@Z", 2) { RET32(OK); }
FX(s2, "?setSpeakerMode@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_SPEAKERMODE@@@Z", 2) { g_speaker = A(1); init_rec([](au::AuInit& i, const float*) { i.speakerMode = g_speaker; }, nullptr); RET32(OK); }
FX(s3, "?getSpeakerMode@System@FMOD@@QAG?AW4FMOD_RESULT@@PAW4FMOD_SPEAKERMODE@@@Z", 2) { put(A(1), g_speaker); RET32(OK); }
FX(s4, "?getDriverCaps@System@FMOD@@QAG?AW4FMOD_RESULT@@HPAIPAH1PAW4FMOD_SPEAKERMODE@@@Z", 6) { if (E && !A(1)) { put(A(2), 0); put(A(3), 100); put(A(4), 200000); put(A(5), 2); RET32(OK); } RET32(ERR_INVALID_PARAM); }
FX(s5, "?getNumDrivers@System@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z", 2) { put(A(1), E ? 1 : 0); RET32(OK); }
FX(s6, "?getDriver@System@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z", 2) { put(A(1), 0); RET32(OK); }
FX(s7, "?getOutput@System@FMOD@@QAG?AW4FMOD_RESULT@@PAW4FMOD_OUTPUTTYPE@@@Z", 2) { put(A(1), E ? 6 : 2); RET32(OK); }      // FMOD_OUTPUTTYPE_DSOUND / NOSOUND
FX(s8, "?setFileSystem@System@FMOD@@QAG?AW4FMOD_RESULT@@P6G?AW43@PBDHPAIPAPAX2@ZP6G?AW43@PAX4@ZP6G?AW43@44I14@ZP6G?AW43@4I4@ZH@Z", 6) { LK; g_open = A(1); g_close = A(2); g_read = A(3); RET32(OK); }
FX(s9, "?set3DSettings@System@FMOD@@QAG?AW4FMOD_RESULT@@MMM@Z", 4) { init_rec([](au::AuInit& i, const float* v) { i.doppler = v[0]; i.distanceFactor = v[1]; i.rolloffScale = v[2]; }, AP(float, 0) ? &AF(1) : nullptr); RET32(OK); }
FX(s10, "?createStream@System@FMOD@@QAG?AW4FMOD_RESULT@@PBDIPAUFMOD_CREATESOUNDEXINFO@@PAPAVSound@2@@Z", 5) { RET32(create(c, true)); }
FX(s11, "?createSound@System@FMOD@@QAG?AW4FMOD_RESULT@@PBDIPAUFMOD_CREATESOUNDEXINFO@@PAPAVSound@2@@Z", 5) { RET32(create(c, (A(2) & MODE_CREATESTREAM) != 0)); }
FX(s12, "?getMasterChannelGroup@System@FMOD@@QAG?AW4FMOD_RESULT@@PAPAVChannelGroup@2@@Z", 2) { LK; g_grp[GRP]; put(A(1), GRP); RET32(OK); }
FX(s13, "?getAdvancedSettings@System@FMOD@@QAG?AW4FMOD_RESULT@@PAUFMOD_ADVANCEDSETTINGS@@@Z", 2) { if (A(1) && m32(A(1)) > 4 && m32(A(1)) < 256) memset(gp(A(1) + 4), 0, m32(A(1)) - 4); RET32(OK); }
FX(s14, "?setAdvancedSettings@System@FMOD@@QAG?AW4FMOD_RESULT@@PAUFMOD_ADVANCEDSETTINGS@@@Z", 2) { RET32(OK); }
FX(s15, "?addDSP@System@FMOD@@QAG?AW4FMOD_RESULT@@PAVDSP@2@PAPAVDSPConnection@2@@Z", 3) { put(A(2), 0); LK; if (!g_dsp.count(A(1))) RET32(ERR_INVALID_HANDLE); put_dsp(A(1), au::DS_ATTACH_SYSTEM); RET32(OK); }
FX(s16, "?createChannelGroup@System@FMOD@@QAG?AW4FMOD_RESULT@@PBDPAPAVChannelGroup@2@@Z", 3) { LK; const u32 h = GRP + 16 * ++g_ng; g_grp[h].parent = GRP; if (E) { au::AuGroup r{h, au::GR_CREATE, 0, 0, 1.f, 1.f, {}}; if (A(1)) cpy(r.name, sizeof r.name, AP(char, 1)); q_group(r); } put(A(2), h); RET32(OK); }
FX(s17, "?createDSPByType@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_DSP_TYPE@@PAPAVDSP@2@@Z", 3) { LK; const u32 h = DSP_ + 16 * ++g_nd; g_dsp[h] = (int)A(1); put_dsp(h, au::DS_CREATE, A(1)); put(A(2), h); RET32(OK); }
FX(s18, "?getCPUUsage@System@FMOD@@QAG?AW4FMOD_RESULT@@PAM000@Z", 5) { for (int i = 1; i < 5; ++i) putf(A(i), 0); RET32(OK); }
FX(s19, "?getChannelsPlaying@System@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z", 2) { LK; for (auto i = g_chn.begin(); i != g_chn.end();) if (ended(i->second)) i = g_chn.erase(i); else ++i; put(A(1), (u32)g_chn.size()); RET32(OK); }
FX(s20, "?close@System@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1) { LK; for (auto& x : g_chn) q_stop(x.first); g_chn.clear(); RET32(OK); }
FX(s21, "?playSound@System@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_CHANNELINDEX@@PAVSound@2@_NPAPAVChannel@2@@Z", 5) {   // bool argument: low byte
    LK; const Snd* s = snd(A(2)); if (!s) RET32(ERR_INVALID_HANDLE); const Snd& par = s->parent && snd(s->parent) ? g_snd[s->parent] : *s; if (par.state != OPENSTATE_READY) RET32(ERR_FILE_BAD);
    if ((s32)A(1) == CHANNEL_REUSE && A(4)) { q_stop(m32(A(4))); g_chn.erase(m32(A(4))); }
    put(A(4), start_channel(A(2), (A(3) & 0xFF) != 0)); RET32(OK);
}
// ---- ChannelGroup, DSP
#define GP_ LK; auto i_ = g_grp.find(A(0)); if (i_ == g_grp.end()) RET32(ERR_INVALID_HANDLE); Grp& g = i_->second; (void)g;
FX(g1, "?getChannel@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@HPAPAVChannel@2@@Z", 3) { GP_ int k = (int)A(1); for (auto& x : g_chn) if (x.second.group == A(0) && !k--) { put(A(2), x.first); RET32(OK); } put(A(2), 0); RET32(ERR_INVALID_PARAM); }
FX(g2, "?getNumChannels@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z", 2) { GP_ u32 n = 0; for (auto& x : g_chn) n += x.second.group == A(0); put(A(1), n); RET32(OK); }
FX(g3, "?getGroup@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@HPAPAV12@@Z", 3) { GP_ int k = (int)A(1); for (auto& x : g_grp) if (x.first != GRP && x.second.parent == A(0) && !k--) { put(A(2), x.first); RET32(OK); } put(A(2), 0); RET32(ERR_INVALID_PARAM); }
FX(g4, "?getNumGroups@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z", 2) { GP_ u32 n = 0; for (auto& x : g_grp) n += x.first != GRP && x.second.parent == A(0); put(A(1), n); RET32(OK); }
FX(g5, "?addGroup@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@PAV12@@Z", 2) { GP_ auto k = g_grp.find(A(1)); if (k == g_grp.end()) RET32(ERR_INVALID_HANDLE); k->second.parent = A(0); q_group({gid(A(1)), au::GR_PARENT, gid(A(0)), 0, k->second.vol, k->second.pitch, {}}); RET32(OK); }
FX(g6, "?setVolume@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@M@Z", 2) { GP_ g.vol = AF(1); put_group(A(0)); RET32(OK); }
FX(g7, "?setPitch@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@M@Z", 2) { GP_ g.pitch = AF(1); put_group(A(0)); RET32(OK); }
FX(g8, "?addDSP@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@PAVDSP@2@PAPAVDSPConnection@2@@Z", 3) { GP_ put(A(2), 0); if (g_dsp.count(A(1))) put_dsp(A(1), au::DS_ATTACH_GROUP, 0, 0, 0, gid(A(0))); RET32(OK); }
FX(g9, "?release@ChannelGroup@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1) { GP_ if (A(0) == GRP) RET32(ERR_INVALID_PARAM); q_group({A(0), au::GR_RELEASE, 0, 0, 0, 0, {}}); for (auto& x : g_chn) if (x.second.group == A(0)) { x.second.group = GRP; x.second.st.groupId = au::kMasterGroup; } for (auto& x : g_grp) if (x.second.parent == A(0)) x.second.parent = GRP; g_grp.erase(i_); RET32(OK); }
FX(d1, "?setParameter@DSP@FMOD@@QAG?AW4FMOD_RESULT@@HM@Z", 3) { LK; if (!g_dsp.count(A(0))) RET32(ERR_INVALID_HANDLE); if ((s32)A(1) >= 0) put_dsp(A(0), au::DS_PARAM, 0, A(1), AF(2)); RET32(OK); }
FX(d2, "?remove@DSP@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1) { LK; if (!g_dsp.count(A(0))) RET32(ERR_INVALID_HANDLE); put_dsp(A(0), au::DS_REMOVE); RET32(OK); }
FX(d3, "?release@DSP@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1) { LK; if (!g_dsp.erase(A(0))) RET32(ERR_INVALID_HANDLE); put_dsp(A(0), au::DS_RELEASE); RET32(OK); }
// ---- Channel: an ended one answers "invalid handle", which the exe takes as finished
#define CH_ LK; Chn* k = chn(A(0)); if (!k) RET32(ERR_INVALID_HANDLE);
#define CV(tag, name, n, dirty, ...) FX(tag, name, n) { CH_ au::AuChan& t = k->st; (void)t; __VA_ARGS__; put_chan(*k, dirty); RET32(OK); }
CV(c1, "?set3DAttributes@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PBUFMOD_VECTOR@@0@Z", 3, au::CH_3D, if (A(1)) memcpy(t.pos, AP(void, 1), 12); if (A(2)) memcpy(t.vel, AP(void, 2), 12))
CV(c2, "?set3DMinMaxDistance@Channel@FMOD@@QAG?AW4FMOD_RESULT@@MM@Z", 3, au::CH_MINMAX, t.minDist = AF(1); t.maxDist = AF(2)) CV(c3, "?setPriority@Channel@FMOD@@QAG?AW4FMOD_RESULT@@H@Z", 2, au::CH_PRIORITY, t.priority = A(1))
FX(c4, "?setSpeakerLevels@Channel@FMOD@@QAG?AW4FMOD_RESULT@@W4FMOD_SPEAKER@@PAMH@Z", 4) { CH_ if (E) { if (A(1) >= 8 || (s32)A(3) < 0 || !A(2)) RET32(ERR_INVALID_PARAM); au::AuChanLevels l{A(0), A(1), std::min(A(3), 8u), 0, {}}; memcpy(l.levels, AP(void, 2), 4 * l.count); post([l] { E->OnLevels(l); }); } RET32(OK); }
CV(c5, "?setVolume@Channel@FMOD@@QAG?AW4FMOD_RESULT@@M@Z", 2, au::CH_VOLUME, t.volume = AF(1)) CV(c6, "?set3DPanLevel@Channel@FMOD@@QAG?AW4FMOD_RESULT@@M@Z", 2, au::CH_PANLEVEL, t.panLevel = AF(1))
CV(c7, "?setSpeakerMix@Channel@FMOD@@QAG?AW4FMOD_RESULT@@MMMMMMMM@Z", 9, au::CH_MIX, for (int i = 0; i < 8; ++i) t.mix[i] = AF(1 + i))
FX(c8, "?setChannelGroup@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAVChannelGroup@2@@Z", 2) { CH_ k->group = g_grp.count(A(1)) ? A(1) : GRP; k->st.groupId = gid(A(1)); put_chan(*k, au::CH_GROUP); RET32(OK); }
FX(c9, "?setMode@Channel@FMOD@@QAG?AW4FMOD_RESULT@@I@Z", 2) { CH_ k->mode = k->st.mode = A(1); put_chan(*k, au::CH_MODE); RET32(OK); }
FX(c10, "?getMode@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAI@Z", 2) { CH_ put(A(1), k->mode); RET32(OK); }
FX(c11, "?setPosition@Channel@FMOD@@QAG?AW4FMOD_RESULT@@II@Z", 3) { CH_ rebase(*k); k->pos = k->st.positionPcm = pcm(A(1), A(2), smp(g_snd[k->snd])); k->moved = now(); put_chan(*k, au::CH_POSITION); RET32(OK); }
FX(c12, "?getPosition@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAII@Z", 3) { CH_ const Snd& m = smp(g_snd[k->snd]); u64 f = (u64)pos(*k); if (m.frames && f >= m.frames) f = k->loop0 + (f - k->loop0) % std::max(1u, (k->loop1 ? k->loop1 + 1 : m.frames) - k->loop0); put(A(1), unpcm(f, A(2), m)); RET32(OK); }
FX(c13, "?setFrequency@Channel@FMOD@@QAG?AW4FMOD_RESULT@@M@Z", 2) { CH_ rebase(*k); k->freq = k->st.frequency = AF(1); put_chan(*k, au::CH_FREQ); RET32(OK); }
FX(c14, "?setPaused@Channel@FMOD@@QAG?AW4FMOD_RESULT@@_N@Z", 2) { CH_ rebase(*k); k->paused = k->st.paused = (A(1) & 0xFF) != 0; put_chan(*k, au::CH_PAUSED); RET32(OK); }
FX(c15, "?getAudibility@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAM@Z", 2) { CH_ float v = 0; if (k->view) v = k->view->aud; else if (E) { EL; auto i = E->chans.find(A(0)); if (i != E->chans.end()) v = E->Audibility(*i->second); } putf(A(1), v); RET32(OK); }
FX(c16, "?isVirtual@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PA_N@Z", 2) { CH_ if (A(1)) m8(A(1)) = 0; RET32(OK); }
FX(c17, "?stop@Channel@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1) { CH_ q_stop(A(0)); g_chn.erase(A(0)); RET32(OK); }
FX(c18, "?setLoopPoints@Channel@FMOD@@QAG?AW4FMOD_RESULT@@IIII@Z", 5) { CH_ const Snd& m = smp(g_snd[k->snd]); k->loop0 = pcm(A(1), A(2), m); k->loop1 = pcm(A(3), A(4), m); k->st.loopStart = k->loop0; k->st.loopEnd = k->loop1; put_chan(*k, au::CH_LOOPPTS); RET32(OK); }
FX(c19, "?setLoopCount@Channel@FMOD@@QAG?AW4FMOD_RESULT@@H@Z", 2) { CH_ k->loops = k->st.loopCount = (int)A(1); put_chan(*k, au::CH_LOOPCOUNT); RET32(OK); }
FX(c20, "?isPlaying@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PA_N@Z", 2) { LK; Chn* k = chn(A(0)); if (A(1)) m8(A(1)) = k != nullptr; RET32(k ? OK : ERR_INVALID_HANDLE); }
// ---- Sound
#define SN_ LK; Snd* s = snd(A(0)); if (!s) RET32(ERR_INVALID_HANDLE);
FX(n1, "?getFormat@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PAW4FMOD_SOUND_TYPE@@PAW4FMOD_SOUND_FORMAT@@PAH2@Z", 5) { SN_ const Snd& m = smp(*s); put(A(1), s->type); put(A(2), m.fmt); put(A(3), m.ch); put(A(4), 16); RET32(OK); }
FX(n2, "?getOpenState@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PAW4FMOD_OPENSTATE@@PAIPA_N@Z", 4) { SN_ const int st = s->parent && snd(s->parent) ? g_snd[s->parent].state : s->state; put(A(1), st); put(A(2), st == OPENSTATE_READY ? 100 : 0); if (A(3)) m8(A(3)) = 0; RET32(st == OPENSTATE_ERROR ? ERR_FILE_NOTFOUND : OK); }
FX(n3, "?getDefaults@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PAM00PAH@Z", 5) { SN_ const Snd& m = smp(*s); putf(A(1), (float)m.rate); putf(A(2), m.vol); putf(A(3), m.pan); put(A(4), m.pri); RET32(OK); }
FX(n4, "?release@Sound@FMOD@@QAG?AW4FMOD_RESULT@@XZ", 1) { SN_ if (s->parent) RET32(OK); q_release(A(0)); const auto subs = s->subs; for (u32 x : subs) g_snd.erase(x); g_snd.erase(A(0)); RET32(OK); }   // a subsound goes with its bank; its channels end (ended(): no sound)
FX(n5, "?set3DMinMaxDistance@Sound@FMOD@@QAG?AW4FMOD_RESULT@@MM@Z", 3) { SN_ s->min = AF(1); s->max = AF(2); put_snd(*s, A(0), au::SP_MINMAX); RET32(OK); }
FX(n6, "?getNumSubSounds@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z", 2) { SN_ put(A(1), (u32)s->subs.size()); RET32(OK); }
FX(n7, "?getSubSound@Sound@FMOD@@QAG?AW4FMOD_RESULT@@HPAPAV12@@Z", 3) { SN_ if (A(1) >= s->subs.size()) RET32(ERR_INVALID_PARAM); put(A(2), s->subs[A(1)]); RET32(OK); }
FX(n8, "?getMode@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PAI@Z", 2) { SN_ put(A(1), s->mode); RET32(OK); }
FX(n9, "?setVariations@Sound@FMOD@@QAG?AW4FMOD_RESULT@@MMM@Z", 4) { SN_ s->vfreq = AF(1); s->vvol = AF(2); RET32(OK); }
FX(n10, "?setLoopPoints@Sound@FMOD@@QAG?AW4FMOD_RESULT@@IIII@Z", 5) { SN_ const Snd& m = smp(*s); s->loop0 = pcm(A(1), A(2), m); s->loop1 = pcm(A(3), A(4), m); put_snd(*s, A(0), au::SP_LOOP); RET32(OK); }
FX(n11, "?setMode@Sound@FMOD@@QAG?AW4FMOD_RESULT@@I@Z", 2) { SN_ s->mode = A(1); put_snd(*s, A(0), au::SP_MODE); RET32(OK); }
FX(n12, "?getLength@Sound@FMOD@@QAG?AW4FMOD_RESULT@@PAII@Z", 3) { SN_ const Snd& m = smp(*s); put(A(1), unpcm(m.frames, A(2), m)); RET32(OK); }
