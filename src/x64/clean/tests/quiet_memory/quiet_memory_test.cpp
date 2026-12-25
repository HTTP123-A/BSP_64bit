// quiet_memory_test.cpp - quiet textures and buffers leave the low 4 GB: d3d9/objects.cpp spreads the moves over frames, the old rule did all of them in one frame.
// The real objects.cpp and runtime/mem.cpp run one story (made, locked, written, released, frames) by the new rule or by the old one; run.py compares what both leave.
//   quiet_memory_test new|old SEED     story: "state" lines (where every byte lies at the end) and "frame" lines (after every 60th frame); exit 1 = a fault
//   quiet_memory_test new|old time     300 MB of small textures and one of 64 MB become quiet at once: the longest frame
#include OBJECTS_CPP                                                       // with its statics
#include <chrono>
#include <cstdarg>
#include <random>
#include <string>
namespace x32 {
void glog(const char* f, ...) { va_list v; va_start(v, f); vprintf(f, v); va_end(v); printf("\n"); }
[[noreturn]] void gstop(Cpu*, const char* f, ...) { va_list v; va_start(v, f); printf("FAULT stop: "); vprintf(f, v); printf("\n"); va_end(v); fflush(stdout); _Exit(1); }
static Cpu g_noCpu; Cpu* cur() { return &g_noCpu; }
namespace ring {
std::atomic<bool> on{false}; bool drop = false; u8* begin(u16, u32, u16) { return nullptr; } u32 new_id() { static u32 n = r4::kFirstId; return n++; } void destroyed(u32) {}
void upload_tex(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, const u8*, u32) {} void upload_buf(u32, u32, const u8*, u32) {}
}
namespace gfx { u32 vtable(Kind) { return 0; } int cfg(const char*, int d) { return d; } void set_slot(Kind, const char*, u32, void (*)(Cpu&), volatile LONG*) {} Dev::~Dev() {} }
}
using namespace x32; using namespace x32::gfx;
namespace {
[[noreturn]] void fault(const char* f, ...) { va_list v; va_start(v, f); printf("FAULT frame %u: ", g_frame); vprintf(f, v); printf("\n"); va_end(v); fflush(stdout); _Exit(1); }
// ---- the rule before 24.12, word for word
void old_cold(Level& l) { if (!l.mem || l.locked) return; l.hi = (u8*)malloc(l.bytes); if (!l.hi) return; memcpy(l.hi, gp(l.mem), l.bytes); gfree(l.mem); l.mem = 0; g_low -= l.bytes; g_high += l.bytes; }
void old_objects_frame() {
    ++g_frame; static const u32 age = (u32)cfg("cold_frames", 120), win = (u32)cfg("buffer_frames", 600); if (g_frame % 60) return; expire();
    if (age) for (Tex* t : g_tex) if (t->pool == D3DPOOL_MANAGED && !(t->usage & D3DUSAGE_DYNAMIC) && g_frame - t->lastLock >= age) for (auto& l : t->lv) old_cold(l);
    if (win) for (Buf* b : g_buf) if (b->mem && b->open.empty() && g_frame - b->lastLock >= win) { b->hi = (u8*)malloc(b->bytes); if (!b->hi) continue; memcpy(b->hi, gp(b->mem), b->bytes); gfree(b->mem); b->mem = 0; g_low -= b->bytes; g_high += b->bytes; }
}
bool g_useOld; long long g_most;                                             // most bytes moved in a frame
void frame() {
    const long long before = g_high; if (g_useOld) old_objects_frame(); else objects_frame();
    g_most = std::max(g_most, (long long)g_high - before);
}
std::mt19937 g_random; u32 below(u32 n) { return g_random() % n; }
u64 hash(u64 h, const void* p, size_t n) { for (size_t i = 0; i < n; ++i) h = (h ^ ((const u8*)p)[i]) * 1099511628211ull; return h; }

// ---- what the game believes: every byte it wrote
struct Held { u32 level, at; int frames; };
struct Known { Tex* t = nullptr; Buf* b = nullptr; u32 name = 0; std::vector<std::vector<u8>> bytes; std::vector<Held> held; std::vector<u32> lowUntil; u32 touched = 0; };
std::vector<Known> g_known; u32 g_names;
void stay_low(Known& k, u32 level) { k.lowUntil.resize(k.bytes.size()); k.lowUntil[level] = g_frame + (k.t ? 120 : 600); }   // a texture counts from its unlock, a buffer from its lock
u32 open(Known& k, u32 level) {                                           // lock all of it; what lies there must be what was written last
    u32 at = 0; k.touched = g_frame;
    if (k.t) lock_level(&k.t->lv[level], k.t->fmt, nullptr, 0, at); else buf_lock(k.b, 0, 0, &at, 0);
    if (memcmp(gp(at), k.bytes[level].data(), k.bytes[level].size())) fault("object %u level %u has other bytes than the game wrote", k.name, level);
    stay_low(k, level); return at;
}
void write(Known& k, u32 level, u32 at) {                                 // through the pointer of the lock, as the game does
    auto& v = k.bytes[level]; const u32 from = below((u32)v.size()), n = std::min<u32>(1 + below(5000), (u32)v.size() - from);
    if ((k.t ? k.t->lv[level].mem : k.b->mem) != at) fault("object %u level %u moved while it was locked", k.name, level);
    for (u32 i = from; i < from + n; ++i) v[i] = gp<u8>(at)[i] = (u8)g_random();
}
void close(Known& k, u32 level) { k.touched = g_frame; if (k.t) stay_low(k, level); if (k.t) unlock_level(k.t, level / k.t->levels, level % k.t->levels, &k.t->lv[level]); else buf_unlock(k.b); }
void make() {
    Known k; k.name = ++g_names;
    if (below(3)) {
        const Kind kind = below(6) ? K_TEX : below(2) ? K_CUBE : K_VOL3; const D3DFORMAT f = below(3) ? (below(2) ? D3DFMT_DXT1 : D3DFMT_DXT5) : D3DFMT_A8R8G8B8;
        const u32 sizes = kind == K_TEX ? 9 : 5, w = 4u << std::max(below(sizes), below(sizes)), h = kind == K_CUBE ? w : 4u << std::max(below(sizes), below(sizes)); const bool is_dynamic = !below(8);
        k.t = new_texture(nullptr, kind, w, h, kind == K_VOL3 ? 4 : 1, below(3) ? 0 : 1, is_dynamic ? D3DUSAGE_DYNAMIC : 0, f, is_dynamic || !below(8) ? D3DPOOL_DEFAULT : D3DPOOL_MANAGED);
        for (auto& l : k.t->lv) k.bytes.emplace_back(l.bytes);
        if (kind == K_TEX && !below(4)) for (u32 i = 0; i < k.t->levels; ++i) {   // a loaded picture: above 4 GB from the start
            { u32 c = g_random(); for (auto& x : k.bytes[i]) x = (u8)((c = c * 1664525u + 1013904223u) >> 24); } u32 n, b; format_size(f, n, b); const u32 row = (k.t->lv[i].w + b - 1) / b * n; if (row == k.t->lv[i].pitch) fill_level(k.t, 0, i, k.bytes[i].data()); else std::fill(k.bytes[i].begin(), k.bytes[i].end(), (u8)0);
        }
    } else {
        const u32 n = below(2) ? 1000 + below(60000) : 65536 + below(900000);
        k.b = new Buf(nullptr, below(2) ? K_VB : K_IB, n, below(5) ? 0 : D3DUSAGE_DYNAMIC, D3DFMT_INDEX16, D3DPOOL_MANAGED); k.bytes.emplace_back(n);
    }
    for (u32 i = 0; i < k.bytes.size(); ++i) if (below(10)) { const u32 at = open(k, i); write(k, i, at); close(k, i); }
    g_known.push_back(std::move(k));
}
u32 pick() {                                                              // often one that has just become quiet: it may wait in the list. A buffer waits only once in 600 frames: those first
    std::vector<u32> v; for (u32 i = 0; i < g_known.size(); ++i) { Buf* b = g_known[i].b; const u32 age = b ? g_frame - g_known[i].touched : 0; if (age >= 600 && age < 675 && b->bytes >= 65536) v.push_back(i); }
    if (!v.empty() && g_frame % 60 < 20) return v[below((u32)v.size())]; v.clear(); for (u32 i = 0; i < g_known.size(); ++i) { const u32 age = g_frame - g_known[i].touched, due = g_known[i].t ? 120 : 600; if (age >= due + (g_known[i].t ? 0 : 20) && age < due + 75 && (g_known[i].t || g_known[i].b->bytes >= 65536)) v.push_back(i); }
    return !below(8) ? below((u32)g_known.size()) : v.empty() ? ~0u : v[below((u32)v.size())];
}
void story_step() {
    if (g_frame % 800 == 100) for (int i = 0; i < 250; ++i) make();         // a mission starts: much becomes quiet at the same time, the list lasts many frames
    if (below(3) == 0) make();
    for (u32 n = g_known.empty() ? 0 : below(3); n; --n) {
        const u32 which = pick(); if (which >= g_known.size()) continue; Known& k = g_known[which]; const u32 level = below((u32)k.bytes.size()); bool is_held = false; for (auto& h : k.held) is_held |= h.level == level || k.b;
        if (is_held) continue; const u32 at = open(k, level); write(k, level, at); if (below(4)) close(k, level); else k.held.push_back({level, at, (int)below(below(4) ? 30 : 900)});
    }
    for (auto& k : g_known) for (size_t i = 0; i < k.held.size();) { auto& h = k.held[i]; if (h.frames-- > 0) { ++i; continue; } write(k, h.level, h.at); close(k, h.level); k.held.erase(k.held.begin() + i); }
    for (u32 n = g_known.empty() ? 0 : g_known.size() > 400 ? 2 : below(2); n && !g_known.empty(); --n) { const u32 which = pick(), i = which < g_known.size() ? which : below((u32)g_known.size()); if (g_known[i].held.empty()) { Known k = std::move(g_known[i]); g_known[i] = std::move(g_known.back()); g_known.pop_back(); release(k.t ? (Obj*)k.t : k.b); } }
}
// ---- checks and what is compared
void check() {
    long long lowBytes = 0, highBytes = 0; const auto add = [&](u32 mem, const u8* hi, u32 n) { if (mem) lowBytes += n; if (hi) highBytes += n; if (mem && hi) fault("bytes kept twice"); };
    for (Tex* t : g_tex) for (auto& l : t->lv) add(l.mem, l.hi, l.bytes);
    for (auto& k : g_known) if (k.b) add(k.b->mem, k.b->hi, k.b->bytes);
    if (lowBytes != g_low || highBytes != g_high) fault("the counters say %lld low %lld high, it is %lld and %lld", (long long)g_low, (long long)g_high, lowBytes, highBytes);
    for (auto& k : g_known) for (size_t i = 0; i < k.lowUntil.size(); ++i) if (g_frame < k.lowUntil[i] && !(k.t ? k.t->lv[i].mem : k.b->mem)) fault("object %u level %zu left low memory too early", k.name, i);
    if (g_useOld) return;
    for (size_t i = g_waitAt; i < g_wait.size(); ++i) if (g_wait[i] && (std::find(g_live.begin(), g_live.end(), g_wait[i]) == g_live.end() || g_wait[i]->waits != i + 1)) fault("place %zu of the list holds a released object", i);
    const size_t waiting = (size_t)std::count_if(g_wait.begin() + g_waitAt, g_wait.end(), [](Obj* o) { return o != nullptr; }); size_t marked = 0; for (Obj* o : g_live) marked += o->waits != 0;
    if (g_copy && !waiting) fault("half a copy is left over");
    if (marked != waiting) fault("%zu objects think they wait, the list has %zu", marked, waiting);
}
u64 places() {                                                            // which bytes lie where
    u64 h = 1469598103934665603ull; const auto add = [&](u32 name, u32 mem, const u8* hi, u32 n) { const u32 v[3] = {name, mem ? 1u : hi ? 2u : 0u, n}; h = hash(h, v, sizeof v); };
    for (auto& k : g_known) { if (k.t) for (auto& l : k.t->lv) add(k.name, l.mem, l.hi, l.bytes); else add(k.name, k.b->mem, k.b->hi, k.b->bytes); } return h;
}
int time_it() {
    std::vector<Tex*> all; for (int i = 0; i < 900; ++i) { Tex* t = new_texture(nullptr, K_TEX, 512, 512, 1, 0, 0, D3DFMT_DXT5, D3DPOOL_MANAGED); for (u32 l = 0; l < t->levels; ++l) { u32 at; lock_level(&t->lv[l], t->fmt, nullptr, 0, at); memset(gp(at), i, t->lv[l].bytes); unlock_level(t, 0, l, &t->lv[l]); } all.push_back(t); }
    { Tex* t = new_texture(nullptr, K_TEX, 4096, 4096, 1, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED); u32 at; lock_level(&t->lv[0], t->fmt, nullptr, 0, at); memset(gp(at), 7, t->lv[0].bytes); unlock_level(t, 0, 0, &t->lv[0]); }   // one large piece
    double most = 0; u32 done = 0; const long long start = g_low;
    for (int i = 0; i < 1200; ++i) { const auto a = std::chrono::steady_clock::now(); frame(); most = std::max(most, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - a).count()); if (!g_low && !done) done = g_frame; }
    printf("time %s: %lld MB left low memory, longest frame %.1f ms, all gone at frame %u\n", g_useOld ? "old" : "new", start >> 20, most, done); return g_low ? 1 : 0;
}
}  // namespace
int main(int n, char** a) {
    g_useOld = n > 1 && !strcmp(a[1], "old"); if (n > 2 && !strcmp(a[2], "time")) return time_it();
    g_random.seed(n > 2 ? (u32)atoi(a[2]) : 1); const bool isShort = getenv("G64_LOW_MB") != nullptr; const u64 h0 = g_high; (void)h0;
    for (int i = 0; i < 1500; ++i) { story_step(); frame(); check(); if (g_frame % 60 == 0) printf("frame %u low %lld high %lld places %016llx\n", g_frame, (long long)g_low, (long long)g_high, (unsigned long long)places()); }
    for (int i = 0; i < 900; ++i) { frame(); check(); }                    // nothing is locked any more: both rules must end alike. Some locks are still open
    u32 piece = 0; for (Obj* o : g_live) { if (o->kind <= K_VOL3) for (auto& l : ((Tex*)o)->lv) piece = std::max(piece, l.bytes); else if (o->kind == K_VB || o->kind == K_IB) piece = std::max(piece, ((Buf*)o)->bytes); }
    if (!g_useOld && !isShort && g_most > (long long)(2u << 20) + std::max(piece, 1u << 20)) fault("%lld bytes moved in one frame", g_most);
    if (g_most < 100000) fault("the story moves next to nothing");
    for (auto& k : g_known) for (u32 i = 0; i < k.bytes.size(); ++i) {
        const u32 mem = k.t ? k.t->lv[i].mem : k.b->mem; const u8* hi = k.t ? k.t->lv[i].hi : k.b->hi; const u8* p = mem ? gp<u8>(mem) : hi;
        if (p && memcmp(p, k.bytes[i].data(), k.bytes[i].size())) fault("object %u level %u has other bytes than the game wrote", k.name, i);
        printf("state %u.%u %s %zu\n", k.name, i, mem ? "low" : hi ? "high" : "none", k.bytes[i].size());
    }
    printf("state bytes low %lld high %lld\nmost %lld\n", (long long)g_low, (long long)g_high, g_most); return 0;
}
