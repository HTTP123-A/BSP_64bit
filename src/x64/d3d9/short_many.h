// short_many.h - part of short.cpp: the draws of one batch on several cores.
// Nearly all the time of a draw goes into reading the game's data (material, mesh, node, lights). That part is done for all entries of the batch at once, by helpers (clean/jobs.h): they write only
// their own memory, nothing of the game. Then the game's thread records the draws in the order of the batch, as before.
// A piece of the batch starts without knowing what the renderer has set, so its first draw sets everything. An entry that needs the game (skins, new materials, other classes) is drawn the long way,
// and the piece goes on behind it, again without knowing anything.
// No wait without an end: a helper that is not ready after jobs::WAIT_MS is left behind (one line in the log), the game's thread reads those pieces itself, and it works alone until the helper is back.
// short_many_late=N: for tests, every Nth piece of a helper takes half a second.
// [d3d9] short_many=N helpers (0 = off), needs short_path=1. short_many_check=1: draws the old way and compares the whole state of the device at every draw and the notes of the renderer behind every batch.
#pragma once
#include "../clean/jobs.h"
#include "../clean/late_fault.h"
#include <vector>
#include <memory>
namespace x32::gfx {
namespace {
using sp::W; using sp::kUnknown; namespace lay = sp::lay;
constexpr int kPiece = 48, kFewest = 24, kStages = 20;
constexpr u32 kHole = 0x7FA5C3E1;                                  // a constant nobody has written in this piece: taken from the renderer's copy when the draw is recorded
struct Known {                                                     // what the piece has set
    alignas(64) unsigned char r[lay::kRendererBytes]; alignas(64) u32 vs[1024], ps[1024]; W last;
    void forget(const unsigned char* real) {
        memcpy(r, real, sizeof r); memset(r + lay::rRSValid, 0, lay::rRSValue - lay::rRSValid); memset(r + lay::cRSBlock, 0, lay::cPSCBytes + 4 - lay::cRSBlock);
        for (int s = 0; s < kStages; ++s) { memset(r + lay::rSSValid + s * lay::rSSBank, 0, 14); put(lay::rTex + s * lay::rTexStride, kUnknown); }
        for (int s = 0; s < 4; ++s) { put(lay::rStream + 16 * s, kUnknown); put(lay::rStream + 16 * s + 12, kUnknown); }
        for (W f : {lay::rRSBlock, lay::rSSBlock, lay::rPS, lay::rVS, lay::rLayout, lay::rIndex, lay::rBase, lay::rClipCount}) put(f, kUnknown);
        __stosd((DWORD*)vs, kHole, 1024); __stosd((DWORD*)ps, kHole, 1024); last = kUnknown;
    }
    void put(W at, W v) { memcpy(r + at, &v, 4); }
    W get(W at) const { W v; memcpy(&v, r + at, 4); return v; }
};
struct Kept { W node; bool inverse; float m[16]; };                // a matrix of a node that the game had not made yet: the game's thread gives it to the node
struct Item { W entry; int from, to, known; };                     // known >= 0: ops from..to; -1: the long way
struct Piece {
    std::vector<sp::Op> ops; std::vector<float> consts; std::vector<Item> items; std::vector<std::unique_ptr<Known>> known; int used; std::vector<Kept> kept;
    Known* fresh(const unsigned char* real) { if (used == (int)known.size()) known.push_back(std::make_unique<Known>()); Known* k = known[used++].get(); k->forget(real); return k; }
};
std::vector<Piece> g_pieces, g_own; std::vector<Piece*> g_use;    // pieces of the helpers; of the game's thread; which of them count for this batch
 std::unique_ptr<std::atomic<u8>[]> g_state; int g_states;      // of a piece: 0 nobody has it, 1 somebody reads it, 2 read
struct Scratch { sp::Packet now{}; sp::Ctx c; sp::Program prog; };
Scratch& scratch() { thread_local std::unique_ptr<Scratch> s; if (!s) { s = std::make_unique<Scratch>(); s->c.check = false; s->c.free = true; s->c.prog = &s->prog; s->c.node = nullptr; } return *s; }
// is the light of the kind the pass choice asks for: one answer for each class, learned on the game's thread
struct LightKind { std::atomic<W> table; bool yes; }; LightKind g_kinds[16];
int light_kind(W light) { const W t = sp::G(light); for (auto& k : g_kinds) { const W x = k.table.load(std::memory_order_acquire); if (x == t) return k.yes; if (!x) break; } return -1; }
void learn_light(W entry) {
    const W root = sp::G(sp::G(entry + lay::eNode) + lay::nLightRoot); if (!root || !sp::G(root + 0x20)) return; const W head = sp::G(root + lay::lrHead), it = sp::G(head); if (it == head) return;
    const W light = sp::G(it + lay::itLight); if (light_kind(light) >= 0) return;
    for (auto& k : g_kinds) if (!k.table.load()) { const W a = m32(0x109019C); k.yes = (invoke(m32(m32(light) + 12), light, &a, 1) & 0xFF) != 0; k.table.store(m32(light), std::memory_order_release); return; }
}
// 00B45360: which pass draws this entry, and how many times. -1 = ask the game
int choose(W entry, W& pass) {
    using sp::G; using sp::B8; const W shader = G(G(G(entry + lay::eSection) + lay::sMaterial) + lay::maEffect), view = G(entry + lay::eView), node = G(entry + lay::eNode), mode = G(view + lay::vMode);
    if (G(G(shader) + 0x14) != 0xB45360) return -1;
    if (mode == 2 && G(shader + lay::oSpecialPass)) { pass = G(shader + lay::oSpecialPass); return 1; }
    const bool faded = sp::F(0xD7A24C) > sp::F(entry + lay::eScalar); if (B8(G(shader + lay::oBudget) + 0x16) && faded && mode == 6) return 0;
    if (B8(shader + 8) && mode == 0) return -1;
    pass = faded && mode == 0 ? G(shader + 0x100) : G(shader + 0xC8 + 4 * mode); const W root = G(node + lay::nLightRoot); if (!root) return pass ? 1 : 0;
    const W n = G(root + 0x20); if (!n) return 0; const W head = G(root + lay::lrHead), it = G(head); if (it == head || n > 8) return -1;
    const int kind = light_kind(G(it + lay::itLight)); return kind < 0 ? -1 : kind && pass ? (int)n : 0;
}
const sp::Packet* packet(W pass, W section) {                      // Find() without making one
    W h = pass * 0x9E3779B1u ^ section * 0x85EBCA77u; h ^= h >> 15;
    for (int i = 0; i < sp::kProbe; ++i) { const sp::Packet& p = sp::g_pk[h + i & sp::kPackets - 1]; if (!p.pass) return nullptr; if (p.pass == pass && p.section == section) return p.gen == sp::g_gen && !p.reason ? &p : nullptr; }
    return nullptr;
}
bool fresh_packet(const sp::Packet& p) { for (u32 i = 0; i < p.snapN; ++i) { const sp::Snap& s = sp::g_snap[p.snapOff + i]; if (sp::G(s.addr) != s.value) return false; } return true; }
bool has_hole(const float* f, int n) { const __m128i h = _mm_set1_epi32((int)kHole); __m128i any = _mm_setzero_si128(); for (int i = 0; i < n; i += 4) any = _mm_or_si128(any, _mm_cmpeq_epi32(_mm_loadu_si128((const __m128i*)(f + i)), h)); return _mm_movemask_epi8(any) != 0; }
std::atomic<u32> g_why[sp::R_COUNT + 1];                          // reasons of the long way; [R_COUNT] another class or an unknown light
bool predict(Scratch& s, Piece& p, W pass, W entry) {
    const sp::Packet* k = packet(pass, sp::G(entry + lay::eSection)); if (!k || !fresh_packet(*k)) {                // a mesh made for this frame, or a changed one: read it now, for this draw only
        sp::Build(s.now, pass, sp::G(entry + lay::eSection), false); k = &s.now; if (k->reason) { ++g_why[k->reason]; return false; }
    }
    s.c.abort = s.c.nRef = s.c.nNode = 0; bool special = false; if (const int r = sp::Predict(s.c, pass, entry, *k, special); r != sp::R_FAST || special && !sp::g_set.fastSpecial) { ++g_why[r]; return false; }
    const size_t base = p.consts.size(); p.consts.insert(p.consts.end(), s.prog.consts, s.prog.consts + s.prog.nConsts);
    for (int i = 0; i < s.prog.n; ++i) {
        sp::Op o = s.prog.op[i]; if (o.kind == sp::OK_ENGINE_DRAW) continue;
        if (o.kind == sp::OK_VSC || o.kind == sp::OK_PSC) { const float* f = (const float*)o.p; o.pad0 = has_hole(f, o.b * 4); o.p = (const void*)(base + (f - s.prog.consts)); }   // an index: the memory may still move
        p.ops.push_back(o);
    }
    return true;
}
void use(Scratch& s, Known* k) { s.c.R = k->r; s.c.vsm = (unsigned char*)k->vs; s.c.psm = (unsigned char*)k->ps; s.c.last = (unsigned char*)&k->last; }
std::atomic<bool> g_leave;                                         // the helpers stop at the next entry: nobody waits for them any more
thread_local bool t_mine;                                          // this is the game's thread
void read_piece(Piece& p, const W* entries, int n, const unsigned char* real) {
    Scratch& s = scratch(); p.kept.clear(); s.c.keepTo = &p.kept; s.c.keep = [](void* to, W node, bool inverse, const float* m) { Kept& k = static_cast<std::vector<Kept>*>(to)->emplace_back(); k.node = node; k.inverse = inverse; memcpy(k.m, m, 64); };
    p.ops.clear(); p.consts.clear(); p.items.clear(); p.used = 0; use(s, p.fresh(real));
    for (int i = 0; i < n; ++i) {
        if (!t_mine && g_leave.load(std::memory_order_relaxed)) return;
        const W entry = entries[i]; W pass = 0; int times = choose(entry, pass); const int from = (int)p.ops.size(); const size_t consts = p.consts.size(); s.c.nUndo = 0;
        if (times < 0) ++g_why[sp::R_COUNT]; bool ok = times >= 0; for (; ok && times > 0; --times) ok = predict(s, p, pass, entry);
        if (ok) { if ((int)p.ops.size() > from) p.items.push_back({entry, from, (int)p.ops.size(), p.used - 1}); continue; }
        sp::UndoAll(s.c); p.ops.resize(from); p.consts.resize(consts); p.items.push_back({entry, i, 0, -1}); if (i + 1 < n) use(s, p.fresh(real));
    }
}
// ---- the game's thread
void give_back(Piece& p) {                                         // the matrix before its flag: helpers may read both
    for (const Kept& k : p.kept) { const W bit = k.inverse ? 8 : 2; if (m32(k.node + lay::nFlags) & bit) continue; memcpy(gp<u8>(k.node + (k.inverse ? lay::nInv : lay::nWorld)), k.m, 64); _ReadWriteBarrier(); m32(k.node + lay::nFlags) |= bit; }
    p.kept.clear();
}
void fill(float* f, int n, const float* real) { for (int i = 0; i < n; ++i) if (*(const u32*)(f + i) == kHole) f[i] = real[i]; }
void settle(const Known& k, unsigned char* R, unsigned char* vs, unsigned char* ps, W* last, bool refs) {   // the renderer's notes as the piece leaves them
    const auto get = [&](W at) { W v; memcpy(&v, R + at, 4); return v; }; const auto set = [&](W at, W v) { memcpy(R + at, &v, 4); };
    const auto hold = [&](W at) { const W v = k.get(at), old = get(at); if (v == kUnknown || v == old) return; set(at, v); if (refs) { if (v) sp::AddRefObj(v); if (old) sp::ReleaseObj(old); } };
    for (W i = 0; i < (lay::rRSValue - lay::rRSValid); ++i) if (k.r[lay::rRSValid + i]) { R[lay::rRSValid + i] = 1; set(lay::rRSValue + 4 * i, k.get(lay::rRSValue + 4 * i)); }
    for (W s = 0; s < kStages; ++s) { const W b = s * lay::rSSBank; for (W i = 0; i < 14; ++i) if (k.r[lay::rSSValid + b + i]) { R[lay::rSSValid + b + i] = 1; set(lay::rSSValue + b + 4 * i, k.get(lay::rSSValue + b + 4 * i)); } hold(lay::rTex + s * lay::rTexStride); }
    for (W s = 0; s < 4; ++s) { const W e = lay::rStream + 16 * s; if (k.get(e) != kUnknown) { set(e + 4, k.get(e + 4)); set(e + 8, k.get(e + 8)); hold(e); } if (k.get(e + 12) != kUnknown) set(e + 12, k.get(e + 12)); }
    for (W f : {lay::rLayout, lay::rIndex, lay::rRSBlock, lay::rSSBlock}) hold(f);
    for (W f : {lay::rPS, lay::rVS, lay::rBase, lay::rClipCount}) if (k.get(f) != kUnknown) set(f, k.get(f));
    for (W f = lay::cRSBlock; f <= lay::cPSCBytes; f += 4) set(f, get(f) + k.get(f));
    const __m128i h = _mm_set1_epi32((int)kHole);
    for (auto [to, from] : {std::pair{vs, k.vs}, std::pair{ps, k.ps}}) for (int i = 0; i < 1024; i += 4) { const __m128i v = _mm_load_si128((const __m128i*)(from + i)), m = _mm_cmpeq_epi32(v, h), o = _mm_loadu_si128((const __m128i*)(to + 4 * i)); _mm_storeu_si128((__m128i*)(to + 4 * i), _mm_or_si128(_mm_and_si128(m, o), _mm_andnot_si128(m, v))); }
    if (k.last != kUnknown) *last = k.last;
}
void ready(Piece& p, sp::Op& o, const unsigned char* vs, const unsigned char* ps) {   // the constants of one op: index -> address, holes filled
    if (o.kind != sp::OK_VSC && o.kind != sp::OK_PSC) return; float* f = p.consts.data() + (size_t)o.p; if (o.pad0) fill(f, o.b * 4, (const float*)(o.kind == sp::OK_VSC ? vs : ps) + o.a * 4); o.p = f;
}
void long_entry(W entry) { learn_light(entry); const W shader = m32(m32(m32(entry + 4) + 0x20) + 0x7C); invoke(m32(m32(shader) + 0x14), shader, &entry, 1); }
u64 g_batches, g_entries, g_longEntries, g_readTicks, g_recordTicks, g_longEntryTicks;
template <class F> void record_piece(F&& all_read, Piece& p, Dev* d, unsigned char* R, unsigned char* vs, unsigned char* ps, W* last) {
    for (size_t i = 0; i < p.items.size();) {
        const Item& it = p.items[i]; if (it.known < 0) { all_read(); const u64 t = __rdtsc(); long_entry(it.entry); ++g_longEntries; g_longEntryTicks += __rdtsc() - t; ++i; continue; }
        const int known = it.known;
        { Lock l; for (; i < p.items.size() && p.items[i].known == known; ++i) for (int k = p.items[i].from; k < p.items[i].to; ++k) { sp::Op& o = p.ops[k]; ready(p, o, vs, ps); carry_out(d, o); } }
        settle(*p.known[known], R, vs, ps, last, true);
    }
}
// ---- the comparison
struct Device { u32 rs[256], ss[kStages][16], vb[16][3], freq[16]; u64 tex[kStages], buf[16], decl, ib, vs, ps; float vc[256][4], pc[256][4]; };
std::vector<sp::Op> g_tape; std::vector<float> g_tapeConsts; bool g_taping; std::unique_ptr<Device> g_old, g_new; u64 g_checked, g_wrong;
int stage(u32 a) { return a < 16 ? (int)a : a >= 257 && a < 261 ? (int)a - 241 : kStages - 1; }
void apply(Device& d, const sp::Op& o, const float* c) {
    switch (o.kind) {
    case sp::OK_RS: d.rs[o.a & 255] = o.b; break; case sp::OK_SS: d.ss[stage(o.a)][o.b & 15] = o.c; break; case sp::OK_TEX: d.tex[stage(o.a)] = (u64)o.p; break;
    case sp::OK_STREAM: d.buf[o.a & 15] = (u64)o.p; d.vb[o.a & 15][0] = o.b; d.vb[o.a & 15][1] = o.c; break; case sp::OK_FREQ: d.freq[o.a & 15] = o.b; break;
    case sp::OK_DECL: d.decl = (u64)o.p; break; case sp::OK_INDICES: d.ib = (u64)o.p; break; case sp::OK_VS: d.vs = (u64)o.p; break; case sp::OK_PS: d.ps = (u64)o.p; break;
    case sp::OK_VSC: case sp::OK_PSC: if (o.a + o.b <= 256) memcpy((o.kind == sp::OK_VSC ? d.vc : d.pc)[o.a], c, o.b * 16); break; default: break;
    }
}
void tape(const sp::Op& o, const void* c, u32 floats) {            // every device call of the old way, always while comparing
    if (!g_taping) { apply(*g_old, o, (const float*)c); return; }
    g_tape.push_back(o); if (floats) { g_tape.back().p = (const void*)g_tapeConsts.size(); g_tapeConsts.insert(g_tapeConsts.end(), (const float*)c, (const float*)c + floats); }
}
void wrong(const char* what, W entry, u32 a = 0, u32 b = 0, u32 c = 0) { if (++g_wrong <= 60) glog("short_many: DIFFERENT %s, entry %08X mode %u: %08X old %08X new %08X", what, entry, m32(m32(entry + 0x10) + 0x198), a, b, c); }
void compare(W entry, const sp::Op& x, const sp::Op& y) {
    ++g_checked; const Device &a = *g_old, &b = *g_new; if (x.kind != y.kind || x.a != y.a || x.b != y.b || x.c != y.c || x.d != y.d || x.e != y.e || x.g != y.g) wrong("draw", entry, x.kind, x.g, y.g);
    if (!memcmp(&a, &b, sizeof a)) return;
    const auto words = [&](const char* n, const void* p, const void* q, size_t bytes) { for (size_t i = 0; i < bytes / 4; ++i) if (((const u32*)p)[i] != ((const u32*)q)[i]) { wrong(n, entry, (u32)i, ((const u32*)p)[i], ((const u32*)q)[i]); return; } };
    words("render state", a.rs, b.rs, sizeof a.rs); words("sampler", a.ss, b.ss, sizeof a.ss); words("stream", a.vb, b.vb, sizeof a.vb); words("freq", a.freq, b.freq, sizeof a.freq); words("texture", a.tex, b.tex, sizeof a.tex); words("buffer", a.buf, b.buf, sizeof a.buf);
    words("declaration, indices, shaders", &a.decl, &b.decl, 32); words("vertex constant", a.vc, b.vc, sizeof a.vc); words("pixel constant", a.pc, b.pc, sizeof a.pc); *g_new = *g_old;
}
bool is_draw(const sp::Op& o) { return o.kind == sp::OK_DRAW || o.kind == sp::OK_DRAW_IDX; }
void check_batch(const W* entries, int count, int pieces, unsigned char* R) {
    static unsigned char r[lay::kRendererBytes]; static float vs[1024], ps[1024]; W last = m32(lay::kLastMaterial); memcpy(r, R, sizeof r); memcpy(vs, gp<u8>(lay::kVsMirror), sizeof vs); memcpy(ps, gp<u8>(lay::kPsMirror), sizeof ps);
    std::vector<size_t> at(count + 1); g_tape.clear(); g_tapeConsts.clear(); g_taping = true; for (int i = 0; i < count; ++i) { at[i] = g_tape.size(); long_entry(entries[i]); } at[count] = g_tape.size(); g_taping = false;
    *g_new = *g_old; const auto old_op = [&](size_t k) { apply(*g_old, g_tape[k], g_tapeConsts.data() + (size_t)g_tape[k].p); };
    for (int n = 0; n < pieces; ++n) {
        Piece& p = *g_use[n]; size_t i = 0; const int first = n * kPiece, end = std::min(count, first + kPiece); int known = -1;
        for (int e = first; e < end; ++e) {
            const bool mine = i < p.items.size() && p.items[i].entry == entries[e] && (p.items[i].known >= 0 || p.items[i].from == e - first); size_t k = at[e]; if (!mine) { for (; k < at[e + 1]; ++k) { if (is_draw(g_tape[k])) wrong("draw missing", entries[e]); old_op(k); } continue; }
            const Item& it = p.items[i++];
            if (it.known != known && known >= 0) settle(*p.known[known], r, (unsigned char*)vs, (unsigned char*)ps, &last, false);
            known = it.known;
            if (known < 0) {                                       // the long way: both sides the same calls; its notes: from the renderer itself, they are complete only behind the batch
                for (; k < at[e + 1]; ++k) { old_op(k); apply(*g_new, g_tape[k], g_tapeConsts.data() + (size_t)g_tape[k].p); const sp::Op& o = g_tape[k]; if (o.kind == sp::OK_VSC) memcpy(vs + o.a * 4, g_tapeConsts.data() + (size_t)o.p, o.b * 16); if (o.kind == sp::OK_PSC) memcpy(ps + o.a * 4, g_tapeConsts.data() + (size_t)o.p, o.b * 16); }
                continue;
            }
            for (int j = it.from; j < it.to; ++j) { sp::Op& o = p.ops[j]; ready(p, o, (unsigned char*)vs, (unsigned char*)ps); apply(*g_new, o, (const float*)o.p); if (!is_draw(o)) continue; while (k < at[e + 1] && !is_draw(g_tape[k])) old_op(k++); if (k == at[e + 1]) wrong("one draw too many", entries[e]); else compare(entries[e], g_tape[k++], o); }
            for (; k < at[e + 1]; ++k) { if (is_draw(g_tape[k])) wrong("draw missing", entries[e]); old_op(k); }
        }
        if (known >= 0) settle(*p.known[known], r, (unsigned char*)vs, (unsigned char*)ps, &last, false);
    }
    bool anyLong = false; for (int n = 0; n < pieces; ++n) for (const Item& it : g_use[n]->items) anyLong |= it.known < 0;
    if (!anyLong) {                                                // the notes behind the batch, without the list at +1AACh (place, length, room): other threads of the game fill and empty it
        for (W f = 0; f < lay::cRSBlock; f += 4) if ((f < 0x1AAC || f > 0x1AB4) && memcmp(r + f, R + f, 4)) { wrong("note of the renderer", entries[0], f, m32(m32(lay::kRenderer) + f), *(u32*)(r + f)); break; }
        if (memcmp(vs, gp<u8>(lay::kVsMirror), sizeof vs)) wrong("vertex constants kept", entries[0]); if (memcmp(ps, gp<u8>(lay::kPsMirror), sizeof ps)) wrong("pixel constants kept", entries[0]); if (last != m32(lay::kLastMaterial)) wrong("last material", entries[0], 0, m32(lay::kLastMaterial), last);
    }
}
int g_many; bool g_check; alignas(64) unsigned char g_before[lay::kRendererBytes];   // the renderer's notes before the batch: the helpers read them while the game's thread goes on
// What a helper may still touch when nobody waits for it: g_work, g_before, g_state, g_pieces. They are left alone until it has gone; the game's thread has g_own meanwhile.
struct Work { const W* entries; int count; } g_work; bool g_lateNow; u32 g_lateTimes; int g_testLate; std::atomic<u32> g_helperPieces;
#ifdef _WIN32
int fault_of(const EXCEPTION_POINTERS*) { return g_leave.load() ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH; }   // late: the game may have given the memory back
#endif
#ifdef _WIN32
void help_one(int i) { __try { read_piece(g_pieces[i], g_work.entries + i * kPiece, std::min(kPiece, g_work.count - i * kPiece), g_before); } __except (fault_of(GetExceptionInformation())) {} }
#else
void help_one(int i) { late_fault::run([] { return g_leave.load(); }, [i] { read_piece(g_pieces[i], g_work.entries + i * kPiece, std::min(kPiece, g_work.count - i * kPiece), g_before); }); }   // the same for Linux
#endif
void help(void*, int from, int to) {
    for (int i = from; i < to; ++i) { u8 nobody = 0; if (g_leave.load() || !g_state[i].compare_exchange_strong(nobody, 1)) continue; if (g_testLate && ++g_helperPieces % g_testLate == 0) Sleep(500); help_one(i); if (!g_leave.load()) g_state[i].store(2, std::memory_order_release); }
}
void late() { g_lateNow = true; g_leave = true; if (++g_lateTimes <= 20) glog("short_many: a helper is not ready after %d ms, the game's thread does the rest itself (time %u)", jobs::WAIT_MS, g_lateTimes); }
bool draw_many(u32 list, int count) {                              // for hot_draw.cpp: the entries of one batch; false = not now
    if (count < kFewest || thread() != sp::g_mainTid || sp::g_frameMode != 1 && !g_check || sp::B8(lay::kWorker) || sp::B8(m32(lay::kManager) + lay::mgStats) || ring::drop || !ring::on) return false;
    bool unsure; if (sp::Classify(gp<W>(list)[0], unsure) == sp::GR_UNKNOWN) return false;   // the interface: its meshes are deleted without counting, nothing of them may be kept
    const W* entries = gp<W>(list); unsigned char* R = gp<u8>(m32(lay::kRenderer)); const int pieces = (count + kPiece - 1) / kPiece; const auto length = [&](int i) { return std::min(kPiece, count - i * kPiece); };
    t_mine = true; u64 reading = 0; const u64 t0 = __rdtsc(); bool helped = false; memcpy(g_before, R, sizeof g_before);
    if (pieces > 1 && (!g_lateNow || jobs::open(0, 1, help, nullptr) && (jobs::close_in_time(), true))) {   // after a late helper: its memory is ours again only when it has left
        if (g_lateNow) { g_lateNow = false; g_leave = false; glog("short_many: the helper is back"); }
        if ((int)g_pieces.size() < pieces) g_pieces.resize(pieces); if (g_states < pieces) { g_states = pieces * 2; g_state = std::make_unique<std::atomic<u8>[]>(g_states); } for (int i = 0; i < pieces; ++i) g_state[i].store(0, std::memory_order_relaxed);
        g_work = {entries, count}; helped = jobs::open(pieces, 1, help, nullptr);
    }
    if ((int)g_own.size() < pieces) g_own.resize(pieces); if ((int)g_use.size() < pieces) g_use.resize(pieces);
    // the game's own way may change matrices and the table of packets: nobody reads any more when it begins
    int done = 0; const auto read_up_to = [&](int n) {
        const u64 t = __rdtsc();
        for (; done < n; ++done) {
            u8 nobody = 0; Piece* p = nullptr;
            if (helped && !g_state[done].compare_exchange_strong(nobody, 1)) {   // a helper has it
                if (!g_lateNow) for (const u64 from = GetTickCount64(); g_state[done].load(std::memory_order_acquire) != 2; _mm_pause()) if (GetTickCount64() - from > jobs::WAIT_MS) { late(); break; }
                if (g_state[done].load(std::memory_order_acquire) == 2) p = &g_pieces[done];
            }
            if (!p) { p = &g_own[done]; read_piece(*p, entries + done * kPiece, length(done), g_before); }
            give_back(*p); g_use[done] = p;
        }
        reading += __rdtsc() - t;
    };
    Dev* const d = device_at(m32(m32(lay::kRenderer) + lay::rDevice));
    for (int i = 0; i < pieces; ++i) {
        read_up_to(i + 1);
        if (!g_check) record_piece([&] { read_up_to(pieces); }, *g_use[i], d, R, gp<u8>(lay::kVsMirror), gp<u8>(lay::kPsMirror), gp<W>(lay::kLastMaterial));
    }
    if (helped && !jobs::close_in_time() && !g_lateNow) late(); if (g_check) check_batch(entries, count, pieces, R); const u64 t1 = t0 + reading;
    ++g_batches; g_entries += count; g_readTicks += t1 - t0; g_recordTicks += __rdtsc() - t1; return true;
}
void many_start() {
    g_many = cfg("short_many", 0); if (g_many <= 0) return; jobs::start(std::min(g_many, 12)); g_check = cfg("short_many_check", 0) != 0; g_testLate = cfg("short_many_late", 0);
    if (g_check) { g_old = std::make_unique<Device>(); g_new = std::make_unique<Device>(); static sp::Program dummy; g_captureThread = 0; g_capture = &dummy; } x32::draw_many = draw_many; glog("short_many: %d helpers%s", jobs::helpers(), g_check ? ", comparing" : "");
}
void many_say(double us, double frames) {
    if (!g_batches) return; glog("short_many: a frame: %.1f batches, %.0f entries, %.0f of them the long way (%.2f ms); reading %.2f ms, recording with the long ones %.2f ms%s", g_batches / frames, g_entries / frames, g_longEntries / frames, g_longEntryTicks / us / 1000 / frames, g_readTicks / us / 1000 / frames, g_recordTicks / us / 1000 / frames, g_check ? "" : ".");
    char why[300] = ""; int n = 0; for (int i = 0; i <= sp::R_COUNT; ++i) if (const u32 k = g_why[i].exchange(0); k && n < 250) n += sprintf_s(why + n, sizeof why - n, " %s=%u", i < sp::R_COUNT ? sp::kReasonName[i] : "other_class", k);
    if (n) glog("short_many: long because of:%s", why);
    if (g_check) glog("short_many: %llu draws compared, %llu differences", g_checked, g_wrong); g_batches = g_entries = g_longEntries = g_readTicks = g_recordTicks = g_longEntryTicks = 0;
}
}
}
