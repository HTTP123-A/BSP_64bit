
// ==== fault sim REPLAY: real states captured in the game (src/x64/clean/capture_calls.cpp, "CAP1" records) as the start of a case.
// ORA_CAPTURE=file[,file..]: case k of va starts from record k mod n of va: the objects get new guarded heap blocks, words that pointed into a captured
// object are moved with it, registers + 31 stack words + x87 control word as captured. ORA_CAPTURE_DUMP=file: write the made-up start of every case
// in the same format instead (self test of the replay path without a game).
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
static void fs_replay(u32 va, u32 k, Cpu& c) {
    fs_dump(va, c); auto& M = caps(); auto it = M.find(va); if (it == M.end() || it->second.empty()) return; const CapRec& r = it->second[k % it->second.size()];
    std::vector<std::pair<const CapObj*, u32>> at; for (auto& o : r.obj) { const u32 q = x32::gmalloc(o.len, false); if (!q) return; at.push_back({&o, q}); }
    const auto tr = [&](u32 w) { for (auto& a : at) if (w >= a.first->at && w < a.first->at + a.first->len) return a.second + (w - a.first->at); return w; };
    for (auto& a : at) { touch(a.second, a.first->len); for (u32 i = 0; i + 4 <= a.first->len; i += 4) { u32 w; memcpy(&w, &a.first->pre[i], 4); m32(a.second + i) = tr(w); } for (u32 i = a.first->len & ~3u; i < a.first->len; ++i) m8(a.second + i) = a.first->pre[i]; }
    u32* R = &c.eax; for (int i = 0; i < 8; ++i) if (i != 4) R[i] = tr(r.regs[i]);
    touch(c.esp, 128); for (int i = 1; i < 32; ++i) m32(c.esp + 4 * i) = tr(r.st[i]); c.cw = r.cw; ++g_replayed; if (k == 0) if (const char* o = getenv("ORA_FS_OUT")) if (FILE* q = fopen(o, "a")) { fprintf(q, "%08X\t0\tREPLAY\tREPLAY\t%zu records\t\n", va, it->second.size()); fclose(q); } }
