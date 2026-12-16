
// ==== fault sim REPLAY: real states captured in the game (src/x64/clean/capture_calls.cpp, "CAP1" records) as the start of a case.
// ORA_CAPTURE=file[,file..]: case k of va starts from record k mod n of va: the objects get new guarded heap blocks, words that pointed into a captured
// object are moved with it, registers + 31 stack words + x87 control word as captured. ORA_CAPTURE_DUMP=file: write the made-up start of every case
// in the same format instead (self test of the replay path without a game).
static u32 fs_cmp_k(u32 va, u32 k);
static bool fs_addrval(u32 w) { return (w >= ARENA && w < ARENA + ARENAN) || (w >= HEAP && w < HEAP + HEAPN) || (w >= STACK && w < STACK + STACKN) || (w >= DATA && w < IMAGE_END); }   // a value that is a guest address
struct CapObj { u32 at, len; std::vector<u8> pre; };
struct CapRec { u32 regs[8]; u16 cw; u32 st[32]; std::vector<CapObj> obj; };
static std::map<u32, std::vector<CapRec>>& caps() {
    static std::map<u32, std::vector<CapRec>> M; static bool done = false; if (done) return M; done = true; const char* e = getenv("ORA_CAPTURE"); if (!e) return M;
    std::string all = e; size_t a = 0;
    while (a <= all.size()) { size_t b = all.find(',', a); if (b == std::string::npos) b = all.size(); const std::string fn = all.substr(a, b - a); a = b + 1; FILE* f = fopen(fn.c_str(), "rb"); if (!f) continue;
        for (;;) { u32 h[3]; if (fread(h, 4, 3, f) != 3 || h[0] != 0x31504143u) break; CapRec r; u16 n = 0; if (fread(r.regs, 4, 8, f) != 8 || fread(&r.cw, 2, 1, f) != 1 || fread(&n, 2, 1, f) != 1 || fread(r.st, 4, 32, f) != 32) break;
            bool ok = true; for (u16 i = 0; i < n && ok; ++i) { CapObj o; ok = fread(&o.at, 4, 1, f) == 1 && fread(&o.len, 4, 1, f) == 1 && o.len < 0x100000; if (ok) { o.pre.resize(o.len); ok = fread(o.pre.data(), 1, o.len, f) == o.len; } r.obj.push_back(std::move(o)); }
            if (!ok) break; u32 post[3]; if (fread(post, 4, 3, f) == 3 && post[0] == 0x54534F50u) { for (auto& o : r.obj) fseek(f, o.len, SEEK_CUR); } else if (!feof(f)) fseek(f, -12, SEEK_CUR);
            M[h[1]].push_back(std::move(r)); }
        fclose(f); }
    fprintf(stderr, "ORA_CAPTURE: %zu functions\n", M.size()); return M; }
static int g_replayed = 0;
static void fs_dump(u32 va, const Cpu& c) {
    const char* e = getenv("ORA_CAPTURE_DUMP"); if (!e) return; std::vector<std::pair<u32, u32>> L; std::vector<u32> todo = {c.ecx, c.edx, c.eax, c.esi, c.edi, c.ebx}; for (int i = 1; i < 17; ++i) todo.push_back(m32(c.esp + 4 * i));
    for (int lv = 0; lv <= 2; ++lv) { std::vector<u32> nx; for (u32 p : todo) { if (L.size() >= 48 || p < 0x10000 || (p & 3) || (p >= 0x400000 && p < 0x1270000) || !readable(p) || !readable(p + 511)) continue; bool have = false; for (auto& o : L) if (p >= o.first && p < o.first + o.second) have = true; if (have) continue; L.push_back({p, 512}); for (u32 k = 0; k < 512; k += 4) nx.push_back(m32(p + k)); } todo.swap(nx); }
    std::string b; const auto put = [&](const void* q, size_t n) { b.append((const char*)q, n); }; const u32 h[3] = {0x31504143u, va, 1}; put(h, 12); put(&c.eax, 32); const u16 cw = c.cw, n = (u16)L.size(); put(&cw, 2); put(&n, 2);
    for (int i = 0; i < 32; ++i) { const u32 w = m32(c.esp + 4 * i); put(&w, 4); } for (auto& o : L) { put(&o.first, 4); put(&o.second, 4); put((void*)(uintptr_t)o.first, o.second); }
    FILE* f = fopen(e, "ab"); if (!f) return; std::vector<char> vb(b.size() + 4096); setvbuf(f, vb.data(), _IOFBF, vb.size()); fwrite(b.data(), 1, b.size(), f); fclose(f); }          // one write: several workers append to the same file
// ORA_CAPTURE_EDGE=1 (16.12): cases k >= records are the record (k mod n) plus ONE boundary change, so that real states also reach the edges a
// `<` vs `<=`, a dropped guard or a +1 can only show at: a data word (argument or captured object field, never a pointer) is set to another data word
// of the state (equal), that word +-1, its own value +-1, 0, -1 or 1. Deterministic in (va, k). The first n cases stay the pure flight states.
template <class AT> static void fs_edge(u32 va, u32 k, u32 n, Cpu& c, const AT& at) {
    static const bool on = getenv("ORA_CAPTURE_EDGE") != nullptr; if (!on || k < n) return;
    std::vector<u32> W; const auto data = [&](u32 a) { const u32 w = m32(a); if (w >= 0x10000 && readable(w)) return false; for (auto& q : at) if (w >= q.second && w < q.second + q.first->len) return false; return true; };
    for (int i = 1; i <= 8; ++i) if (data(c.esp + 4 * i)) W.push_back(c.esp + 4 * i);
    for (auto& q : at) for (u32 i = 0; i + 4 <= q.first->len && i < 256; i += 4) if (data(q.second + i)) W.push_back(q.second + i);
    if (W.empty()) return; u32 h = va * 2654435761u ^ k * 40503u; h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15;
    const u32 a = W[h % W.size()], b = W[(h >> 8) % W.size()], vb = m32(b), va_ = m32(a);
    switch ((h >> 20) % 8) { case 0: m32(a) = vb; break; case 1: m32(a) = vb + 1; break; case 2: m32(a) = vb - 1; break; case 3: m32(a) = va_ + 1; break;
        case 4: m32(a) = va_ - 1; break; case 5: m32(a) = 0; break; case 6: m32(a) = 0xFFFFFFFFu; break; default: m32(a) = 1; break; } }
// ORA_EDGE (default on, ORA_EDGE=0 off; 16.12): the same boundary change on MADE-UP states, every 4th case (k % 4 == 3): data words are the 8 argument
// words and the first 64 words of each readable object an argument / ecx / edx points to. Random states almost never make a == b, which is the only
// state where `<` and `<=` differ (offby1) or a null guard is taken (dropcheck): measured by mutate.py.
static void fs_edge_madeup(u32 va, u32 k, Cpu& c) {
    static const bool on = !getenv("ORA_EDGE") || atoi(getenv("ORA_EDGE")) != 0; if (!on || (k & 3) != 3 || fs_cmp_k(va, k) != k) return;   // a compare-guided edit is used instead
    std::vector<u32> W, P = {c.ecx, c.edx}; const auto ptr = [](u32 w) { return !(w & 3) && ((w >= ARENA && w + 256 <= ARENA + ARENAN) || (w >= STACK && w + 256 <= STACK + STACKN)) && readable(w) && readable(w + 255); };   // made-up objects (ARENA) / stack only: the judge's own host heap lies below 4 GB too (writing there broke malloc, A/B 16.12); NOT the guest heap: 256 bytes from a block run into the next block's guard header and its sweep then memsets past 0x0F000000 (16.12 evening: 8 rows 'died signal 11', judge_cov too)
    // 16.12 later: a word whose VALUE lies in guest memory is an address even when its object is short (`last` of a range near an object's end): never a data
    // word, else +-1 makes a range that is not a whole number of elements (8 false diffs in shared_library copyRange / moveBackward, A/B o4fs5)
    const auto addr = fs_addrval;
    for (int i = 1; i <= 8; ++i) { const u32 w = m32(c.esp + 4 * i); if (ptr(w)) P.push_back(w); else if (!addr(w)) W.push_back(c.esp + 4 * i); }
    for (u32 p : P) if (ptr(p)) for (u32 i = 0; i < 256; i += 4) if (!ptr(m32(p + i)) && !addr(m32(p + i))) W.push_back(p + i);
    if (W.empty()) return; u32 h = va * 2654435761u ^ (k >> 2) * 40503u; h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15;
    const u32 a = W[h % W.size()], b = W[(h >> 8) % W.size()], vb = m32(b), va_ = m32(a);
    switch ((h >> 20) % 8) { case 0: m32(a) = vb; break; case 1: m32(a) = vb + 1; break; case 2: m32(a) = vb - 1; break; case 3: m32(a) = va_ + 1; break;
        case 4: m32(a) = va_ - 1; break; case 5: m32(a) = 0; break; case 6: m32(a) = 0xFFFFFFFFu; break; default: m32(a) = 1; break; } }
static void fs_replay(u32 va, u32 k, Cpu& c) {
    fs_dump(va, c); auto& M = caps(); auto it = M.find(va); if (it == M.end() || it->second.empty()) { fs_edge_madeup(va, k, c); return; } const CapRec& r = it->second[k % it->second.size()];
    // 16.12 agent 4: a captured object is CUT at the capture's byte budget (bytes=512/1024: len a multiple of 512): the real object goes on. Its block gets 4 KB of
// slack (filled with EE, the same for both runs) so that a write past the cut is compared exe vs C++ as memory, not reported as an OVERRUN of a block
// that only the replay made too short (16.12 night: 5 unrelated rows overran 'block 0D001B90 (1024 bytes) at +1024', only in C++ because the exe run came first).
    // 16.12 night (agent 5, snapshot replay): an object INSIDE the image data (DATA .. IMAGE_END) is a global of the real world (snap2cap.py writes the
    // globals the row and its callees read): it is written in place (page made hot = restored after the case), never moved. Flight captures hold none.
    std::vector<const CapObj*> gl; for (auto& o : r.obj) if (o.at >= DATA && o.at + o.len <= IMAGE_END) gl.push_back(&o);
    std::vector<std::pair<const CapObj*, u32>> at; for (auto& o : r.obj) { if (o.at >= DATA && o.at + o.len <= IMAGE_END) continue; const u32 slack = (o.len >= 512 && !(o.len & 511)) ? 4096u : 0u; const u32 q = x32::gmalloc(o.len + slack, false); if (!q) return; at.push_back({&o, q});
        if (slack) { touch(q + o.len, slack); for (u32 i = 0; i < slack; ++i) m8(q + o.len + i) = 0xEE; } }
    const auto tr = [&](u32 w) { for (auto& a : at) if (w >= a.first->at && w < a.first->at + a.first->len) return a.second + (w - a.first->at); return w; };
    for (auto& a : at) { touch(a.second, a.first->len); for (u32 i = 0; i + 4 <= a.first->len; i += 4) { u32 w; memcpy(&w, &a.first->pre[i], 4); m32(a.second + i) = tr(w); } for (u32 i = a.first->len & ~3u; i < a.first->len; ++i) m8(a.second + i) = a.first->pre[i]; }
    for (const CapObj* g : gl) { touch(g->at, g->len); for (u32 i = 0; i + 4 <= g->len; i += 4) { u32 w; memcpy(&w, &g->pre[i], 4); m32(g->at + i) = tr(w); } }
    u32* R = &c.eax; for (int i = 0; i < 8; ++i) if (i != 4) R[i] = tr(r.regs[i]);
    touch(c.esp, 128); for (int i = 1; i < 32; ++i) m32(c.esp + 4 * i) = tr(r.st[i]); c.cw = r.cw; ++g_replayed; fs_edge(va, k, (u32)it->second.size(), c, at); if (k == 0) if (const char* o = getenv("ORA_FS_OUT")) if (FILE* q = fopen(o, "a")) { fprintf(q, "%08X\t0\tREPLAY\tREPLAY\t%zu records\t\n", va, it->second.size()); fclose(q); } }

// ---- compare-guided boundary cases (16.12, ORA_CMP_EDGE, default on; needs the coverage copies instrumented by judge/covcmp.py): the exe run of case k
// (k even) records every compare (address of a memory operand or 0, the value compared, the other operand, size); case k + 1 (every odd case, 16.12 evening: was every 4th) then starts from the SAME
// made-up state as case k and sets one recorded place to the other operand, +1 or -1 (deterministic in va, k). Falls back to fs_edge_madeup without a record.
// 16.12 evening (agent 3): the first version kept only operands in the guest HEAP: made-up objects live in ARENA, arguments on STACK, globals in DATA, so
// almost nothing was kept (mutation round 4 unchanged). Now: any place the next case restores (tracked: DATA, TEB, STACK at or above the entry esp, HEAP,
// ARENA), records are unique per (place, other), and a compare of a REGISTER (covcmp addr 0: the value came from memory earlier) is matched by value to a
// data word of the start state (argument words, first 64 words of objects that ecx / edx / arguments point to). ORA_CMP_DEBUG=1: one stderr line per case.
struct FsCmp { u32 addr, value, other; int bytes; bool operator<(const FsCmp& o) const { return addr != o.addr ? addr < o.addr : value != o.value ? value < o.value : other != o.other ? other < o.other : bytes < o.bytes; } };
static std::vector<FsCmp> g_cmp_log, g_cmp_prev; static std::set<FsCmp> g_cmp_seen; static bool g_cmp_rec = false; static u32 g_cmp_va = 0, g_cmp_kk = ~0u, g_cmp_esp = 0, g_cmp_calls = 0;
static bool fs_cmp_dbg() { static const bool on = getenv("ORA_CMP_DEBUG") != nullptr; return on; }
extern "C" void fs_cmp(unsigned addr, unsigned value, unsigned other, int bytes) {
    if (!g_cmp_rec) return; ++g_cmp_calls; if (g_cmp_log.size() >= 4096) return;
    if (addr) { if (!tracked(addr) || !tracked(addr + (u32)bytes - 1) || (addr >= STACK && addr < STACK + STACKN && addr < g_cmp_esp)) return; }   // locals below the entry esp: set by the code itself
    const FsCmp e{addr, addr ? 0u : value, other, bytes}; if (g_cmp_seen.insert(e).second) g_cmp_log.push_back(e); }
static bool fs_cmp_on() { static const bool on = !getenv("ORA_CMP_EDGE") || atoi(getenv("ORA_CMP_EDGE")) != 0; return on; }
static bool fs_cmp_ans() { static const bool on = getenv("ORA_CMP_ANS") && atoi(getenv("ORA_CMP_ANS")) != 0; return on; }   // 16.12 night: OFF by default (o4fs15; no mutation gain, k40f/k40g); ORA_CMP_ANS=1 on
static void fs_cmp_begin(u32 esp) { g_cmp_log.clear(); g_cmp_seen.clear(); g_cmp_calls = 0; g_cmp_esp = esp; g_cmp_rec = fs_cmp_on(); g_ans_log.clear(); g_cmp_rec_ans = g_cmp_rec && fs_cmp_ans(); }
static void fs_cmp_end(u32 va, u32 k) { g_cmp_rec = false; g_cmp_rec_ans = false; if (!(k & 1)) g_ans_prev.swap(g_ans_log);
    if (fs_cmp_dbg()) { u32 nm = 0; for (auto& e : g_cmp_log) nm += e.addr != 0; fprintf(stderr, "cmpdbg %08X case %u: %u calls, %zu unique kept (%u memory, %zu register)\n", va, k, g_cmp_calls, g_cmp_log.size(), nm, g_cmp_log.size() - nm); }
    if (!(k & 1)) { g_cmp_prev.swap(g_cmp_log); g_cmp_va = va; g_cmp_kk = k; std::stable_sort(g_cmp_prev.begin(), g_cmp_prev.end(), [](const FsCmp& a, const FsCmp& b) { return (a.addr != 0) > (b.addr != 0); }); } }
static u32 fs_cmp_k(u32 va, u32 k) { return fs_cmp_on() && (k & 1) && g_cmp_va == va && g_cmp_kk + 1 == k && !g_cmp_prev.empty() ? k - 1 : k; }
static void fs_cmp_put(u32 a, int bytes, u32 v) { if (bytes == 1) m8(a) = (u8)v; else if (bytes == 2) { m8(a) = (u8)v; m8(a + 1) = (u8)(v >> 8); } else m32(a) = v; }
static void fs_cmp_apply(u32 va, u32 k, Cpu& c) {
    g_force_t = ~0u; if (fs_cmp_k(va, k) == k) return; u32 h = va * 2654435761u ^ k * 40503u; h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15;
    for (u32 t = 0; t < 8; ++t, h = h * 1664525u + 1013904223u) {     // a register record whose value no start word holds: try another record
        // in order, not by hash (16.12 evening): edge j = k / 4 takes record j mod n with the other operand itself first, then -1, then +1, so that
        // 80 cases reach every recorded compare exactly; memory operands first, value-matched registers after (a null guard needs the field = 0 exactly; by hash that was a 1 in 3n draw per edge)
        const u32 j = (k >> 1) + t, n = (u32)g_cmp_prev.size(); const FsCmp& e = g_cmp_prev[j % n]; static const int dl[3] = {0, -1, 1}; const u32 v = e.other + (fs_addrval(e.other) ? 0u : (u32)dl[(j / n) % 3]);   // an address compared (loop end, range end): the address itself only, never +-1
        u32 a = e.addr;
        if (!a) {   // register compare: a data word of the start state that holds the compared value
            const u32 mask = e.bytes == 1 ? 0xFFu : e.bytes == 2 ? 0xFFFFu : 0xFFFFFFFFu; std::vector<u32> W, P = {c.ecx, c.edx, c.esi, c.edi, c.ebx};
            const auto ptr = [](u32 w) { return !(w & 3) && ((w >= ARENA && w + 256 <= ARENA + ARENAN) || (w >= STACK && w + 256 <= STACK + STACKN)) && tracked(w) && tracked(w + 255); };   // as fs_edge_madeup: never the guest heap's block headers
            for (int i = 1; i <= 8; ++i) { const u32 w = m32(c.esp + 4 * i); if (ptr(w)) P.push_back(w); if ((w & mask) == (e.value & mask)) W.push_back(c.esp + 4 * i); }
            // two levels deep (16.12 evening): a guarded pointer often comes out of an object the argument's object points to (or a callee reads it there)
            const size_t n0 = P.size(); for (size_t pi = 0; pi < P.size() && pi < 64; ++pi) { const u32 p = P[pi]; if (!ptr(p)) continue; for (u32 i = 0; i < 256; i += 4) { const u32 w = m32(p + i); if ((w & mask) == (e.value & mask)) W.push_back(p + i); if (pi < n0 && ptr(w) && P.size() < 64 && std::find(P.begin(), P.end(), w) == P.end()) P.push_back(w); } }   // pointers too: a null guard tests one
            if (W.empty() || (h & 0x100)) for (auto& z : g_ans_prev) if ((z[2] & mask) == (e.value & mask) && (z[2] & mask) > 1) {   // also when a start word matches (a register value matches words by chance: half the edits go to the answer); never by 0/1 alone   // the value came out of an answered callee: force that answer
                g_force_t = z[0]; g_force_o = z[1]; g_force_v = (z[2] & ~mask) | (v & mask);
                if (fs_cmp_dbg()) fprintf(stderr, "cmpdbg %08X case %u: answer of %08X #%u forced to %08X (other %08X)\n", va, k, z[0], z[1], g_force_v, e.other);
                return; }
            if (W.empty() && e.value >= 0x10000) {   // 16.12 later: anywhere in the made-up world (ARENA): a pointer a callee reads out of a far object (dropcheck misses)
                for (u32 pg = ARENA; pg < ARENA + ARENAN && W.size() < 64; pg += 4096) if (readable(pg)) for (u32 i = 0; i < 4096; i += 4) if (m32(pg + i) == e.value) W.push_back(pg + i); }
            if (W.empty()) continue; a = W[(h >> 8) % W.size()];
        }
        if (!readable(a)) continue; fs_cmp_put(a, e.bytes, v);
        if (fs_cmp_dbg()) fprintf(stderr, "cmpdbg %08X case %u: set %08X (%s, %d bytes) to %08X (other %08X), %zu records\n", va, k, a, e.addr ? "memory" : "register", e.bytes, v, e.other, g_cmp_prev.size());
        return; } }
