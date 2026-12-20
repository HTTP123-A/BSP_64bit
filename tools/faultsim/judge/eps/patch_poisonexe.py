# patch_poisonexe.py SRC_DIR (ora_fs30 -> ora_fs31), poison1219 19.12: the fresh-memory poison check (o4fs25..30) judged the C++ against the wrong exe reference.
# Found on the 23 POISON-RDTSC rows of gate1095. They are NOT caused by rdtsc1219: the B10.95 gate judge was linked by big's stale builds/build_judge.sh
# (o4fs27 = no allocation-time poison), the rdtsc1219 judge by the tree's build_judge.sh (o4fs30 = allocation-time poison on). With o4fs30 + ORA_ALLOC_POISON=0
# 22 of the 23 are equal (the 23rd, 5E74B0, has an unrelated diff at case 1075, past the gate's N).
# Two false classes, fixed at the judge root:
# (1) end-state words ('C++ ends with 5A000204 instead of 00000204'): the exe reference was fill_rerun(), the exe with ANOTHER, wider fill (every EE byte of the
#     whole judge heap and 0x2000 of stack). When that exe run does not return (it faults on the wider fill), alt = false and the rule took 'exe ends the same
#     with both fills' for granted: every byte the C++ leaves unwritten was flagged, also padding NEITHER side writes (Lua TString +7 after tt / marked /
#     reserved: newlstr A6FC70 writes bytes +4 +5 +6 only). Now the reference is the exe run with EXACTLY the C++ run P fill (fresh heap above the start's
#     heap top, allocation-time fill of CRT / HeapAlloc / pool blocks, the guest stack below the entry): a byte counts only where the exe ends the same with
#     that fill. If that exe run does not return while the normal exe run did, the exe itself depends on the fresh memory: the case is excused (|exepoison).
# (2) status / result / calls ('C++ status 1 with old memory 0x5A ...'): the C++ runs P and Z were compared with each other only. When the exe reads memory
#     nobody wrote (4C1AC0 FrontEndFrame_GetOrCreate returns block+8 of a 0x164 block; its callers read +160 = 4 bytes past the block end), the C++ that
#     follows it is right. Now the exe runs the same two fills; if its status, result or calls ALSO change, the case is excused (|exepoison N in the verdict).
# Pool blocks (BD1120 exe hook, our shared/memory.cpp take) now get the allocation-time fill too, on both sides (o4fs28 left them out).
# A C++ that drops an init the exe does (writes the word on every path) still differs only on the C++ side and is still reported (planted: test_rules.py
# poison plant, mutation M2). ORA_POISON_EXE=0 = the o4fs30 rule.
import sys
d = sys.argv[1]
def patch(fn, pairs):
    p = d + '/' + fn; t = open(p).read()
    for old, new in pairs:
        assert t.count(old) == 1, (fn, old[:70], t.count(old)); t = t.replace(old, new)
    open(p, 'w').write(t)
patch('rt.cpp', [
 ('static void pool_take(Cpu& c) { const u32 n = m32(c.esp + 4); if (n >= 0x96) { x32::core_fn(0xBD1120)(c); if (g_note_blocks) block_made(c.eax, n); return; } g_pool.push_back(n | 0x80000000u); x32::core_fn(0xBD1120)(c);',
  'static void pool_take(Cpu& c) { const u32 n = m32(c.esp + 4); if (n >= 0x96) { x32::core_fn(0xBD1120)(c); if (g_note_blocks) block_made(c.eax, n); return; } g_pool.push_back(n | 0x80000000u); x32::core_fn(0xBD1120)(c); if (fs_alloc_fill >= 0 && c.eax && n) memset(&m8(c.eax), fs_alloc_fill, n);   /* fs31: pool blocks get the allocation-time fill too (both sides) */'),
 ('extern "C" void ora_block(void* p, unsigned n, int made) { if (fs_pool_self) return;',
  'extern "C" void ora_block(void* p, unsigned n, int made) { if (fs_pool_self) return; if (made && p && n && n < 0x96 && fs_alloc_fill >= 0) memset(p, fs_alloc_fill, n);   /* fs31: our pool take, same fill as the exe pool take */'),
])
patch('cmp.cpp', [
 ('static std::string poison_check(Fn body, const End& A, int s2) {',
  'static u32 g_exepoison = 0;   /* fs31: cases excused because the exe changes with the fill too */\n'
  'static const bool fs_poison_exe_ = !getenv("ORA_POISON_EXE") || atoi(getenv("ORA_POISON_EXE")) != 0;\n'
  'struct ExeFill_ { int st = -1; u32 eax = 0; std::vector<Call> log; std::vector<std::pair<u32, std::vector<u8>>> pages; Blocks blocks; u32 fault = 0; };\n'
  'static ExeFill_ exe_fill_(u8 v) {   // fs31: the exe from the start with the fill of C++ run P (v = 0x5A) or Z (v = 0): fresh heap, allocation-time blocks, its stack below the entry\n'
  '    ExeFill_ r; if (!g_fill_fn) return r; fresh_fill_(v, -1); for (u32 a = g_entry - 0x8000; a < g_entry + 0x600; ++a) if (readable(a) && m8(a) == 0xEE) m8(a) = v;\n'
  '    Cpu c = g_c0; { int ee = 0; for (int i = 0; i < 32; i += 8) ee += (g_c0.eax >> i & 255) == 0xEE; if (ee >= 2) c.eax = v ? 0x5A5A5A5Au : 0; }\n'
  '    g_ref = nullptr; g_now.clear(); g_note_blocks = true; fsg::side = 0; r.st = run(g_fill_fn, c, BUDGET * 4); g_note_blocks = false; r.blocks = g_now; r.fault = g_fault; r.eax = c.eax; r.log = g_log; fsg::finds[0].clear(); fsg::ranges[0].clear();\n'
  '    for (auto& h : g_hot) r.pages.push_back({h.va, std::vector<u8>(&m8(h.va), &m8(h.va) + 4096)}); fs_alloc_fill = -1; return r; }\n'
  'static std::string poison_check(Fn body, const End& A, int s2) {'),
 # the exe run P, right after the C++ end state is kept (fresh_fill_ restores the start itself)
 ('    std::string why; g_note_blocks = false; fsg::side = 0;\n    fresh_fill_(0x5A, 0x5A);',
  '    std::string why; g_note_blocks = false; fsg::side = 0;\n'
  '    ExeFill_ xp; if (fs_poison_exe_) xp = exe_fill_(0x5A);   /* fs31: the exe reference with the same fill as run P */\n'
  '    bool xmiss_ = false; const bool xbad = fs_poison_exe_ && g_fill_fn && xp.st != OK;   /* the exe does not return with that fill: it depends on fresh memory itself */\n'
  '    fresh_fill_(0x5A, 0x5A);'),
 ('Cpu b = g_c0; g_ref = &A.log; const int s3 = run(body, b, BUDGET * 4); g_ref = nullptr;',
  'Cpu b = g_c0; g_ref = &A.log; g_now.clear(); g_note_blocks = fs_poison_exe_; const int s3 = run(body, b, BUDGET * 4); g_note_blocks = false; const Blocks cpb_ = g_now; g_ref = nullptr;   /* fs31: the blocks of run P */'),
 ('            u32 e1 = word(1, pg + o), e2 = e1; if (alt) for (auto& p : g_fill_alt) if (p.first == pg) { memcpy(&e2, p.second.data() + o, 4); break; }',
  '            u32 e1 = word(1, pg + o), e2 = e1; if (fs_poison_exe_ && g_fill_fn) { if (xbad) { e2 = ~e1; } else for (auto& p : xp.pages) if (p.first == pg) { memcpy(&e2, p.second.data() + o, 4); break; } }   /* fs31: like for like */\n'
  '            else if (alt) for (auto& p : g_fill_alt) if (p.first == pg) { memcpy(&e2, p.second.data() + o, 4); break; }'),
 # the block pair in the message (triage: which objects the two sides put at that address)
 ('            if (pg + o >= HEAP + 16 && pg + o < HEAP + HEAPN) { const Block *bx_ = in(g_exe, pg + o, nullptr), *by_ = in(g_cpp, pg + o, nullptr); if (!bx_ || !by_ || bx_->old || by_->old) continue; }',
  '            u32 xb_ = 0, yb_ = 0, xn_ = 0, yn_ = 0; if (pg + o >= HEAP + 16 && pg + o < HEAP + HEAPN) { const Block *bx_ = in(g_exe, pg + o, &xb_), *by_ = in(g_cpp, pg + o, &yb_); if (!bx_ || !by_ || bx_->old || by_->old || xb_ != yb_ || bx_->n != by_->n) continue; xn_ = bx_->n; yn_ = by_->n;\n'
  '                if (fs_poison_exe_ && g_fill_fn && !xbad) { u32 pb_ = 0, qb_ = 0; const Block *px_ = in(xp.blocks, pg + o, &pb_), *py_ = in(cpb_, pg + o, &qb_); if (!py_ || qb_ != xb_ || py_->n != xn_) continue; if (!px_ || pb_ != xb_ || px_->n != xn_) { xmiss_ = true; continue; } } }   /* fs31: the SAME allocation on both sides (base and size), not two objects that share an address */'),
 ('            bool byte_ = false; for (int b_ = 0; b_ < 32; b_ += 8) if (((v1 ^ v3) >> b_ & 255) && !((e1 ^ e2) >> b_ & 255)) byte_ = true;',
  '            bool byte_ = false; for (int b_ = 0; b_ < 32; b_ += 8) if (((v1 ^ v3) >> b_ & 255) && !((e1 ^ e2) >> b_ & 255) && (!xn_ || (pg + o + b_ / 8 >= xb_ && pg + o + b_ / 8 < xb_ + xn_))) byte_ = true;   /* fs31: only bytes inside that block */'),
 ('the exe ends the same with both fills", v3, v1, where(pg + o).c_str()); break; }',
  'the exe ends the same with %s (exe block %s n %X, C++ block %s n %X)", v3, v1, where(pg + o).c_str(), fs_poison_exe_ && g_fill_fn ? "the same fill" : "both fills", where(xb_).c_str(), xn_, where(yb_).c_str(), yn_);\n'
  '                if (getenv("ORA_POISON_SHOW")) { const u32 a0 = (xn_ ? xb_ : pg + o - 32) & ~3u, a1 = xn_ ? std::min(xb_ + xn_, a0 + 256) : pg + o + 32; fprintf(stderr, "poison %08X case word %s: address  C++normal C++fill5A exe-normal exe-fill5A\\n", g_va, where(pg + o).c_str());   /* fs31 triage */\n'
  '                    for (u32 a = a0; a < a1; a += 4) { const u32 pa = a & ~4095u, oa = a & 4095; u32 c1v = m32(a), e1v = word(1, a), e2v = e1v; for (auto& q : c1) if (q.first == pa) { memcpy(&c1v, q.second.data() + oa, 4); break; } for (auto& q : xp.pages) if (q.first == pa) { memcpy(&e2v, q.second.data() + oa, 4); break; } fprintf(stderr, "  %s%s %08X %08X %08X %08X\\n", where(a).c_str(), a == pg + o ? "*" : " ", c1v, m32(a), e1v, e2v); } }\n'
  '                break; }'),
 ('        if (!same_beh_(s4, z.eax, g_log, s3, eax3, log3, why, "old memory 0x5A in fresh blocks / on its stack")) why += " (the C++ reads memory nobody wrote: the exe gets zeroed blocks from a clean heap, our allocator gives old words)"; }\n',
  '        if (!same_beh_(s4, z.eax, g_log, s3, eax3, log3, why, "old memory 0x5A in fresh blocks / on its stack")) why += " (the C++ reads memory nobody wrote: the exe gets zeroed blocks from a clean heap, our allocator gives old words)"; }\n'
  '    if (!why.empty() && fs_poison_exe_ && g_fill_fn && why.compare(0, 11, "C++ ends wi") != 0) {   /* fs31: does the exe change between the same two fills? */\n'
  '        std::string w_ = "the exe does not return with 0x5A"; bool ex_ = xbad; if (!xbad) { const ExeFill_ xz = exe_fill_(0x00); ex_ = !same_beh_(xz.st, xz.eax, xz.log, xp.st, xp.eax, xp.log, w_, "0x5A"); }\n'
  '        if (ex_) { if (getenv("ORA_POISON_SHOW")) fprintf(stderr, "poison %08X excused: C++: %s | exe status %d fault %X with 0x5A: %s\\n", g_va, why.c_str(), xp.st, xp.fault, w_.c_str()); if (!xbad) ++g_exepoison; why.clear(); } }\n'),
 ('    fs_low_fill = -1; fs_alloc_fill = -1; restore_start();\n    for (size_t i = 0; i < c1.size(); ++i)',
  '    if (xbad || (xmiss_ && why.empty())) { ++g_exepoison; if (getenv("ORA_POISON_SHOW")) fprintf(stderr, "poison %08X exe reference: %s (exe status %d fault %X)\\n", g_va, xbad ? "the exe does not return with the run P fill" : "the exe makes other blocks with the run P fill", xp.st, xp.fault); }   /* fs31: the exe does not return with the run P fill, or makes other blocks with it */\n    fs_low_fill = -1; fs_alloc_fill = -1; restore_start();\n    for (size_t i = 0; i < c1.size(); ++i)'),
 ('if (g_capgap) v.detail += fmt(" |capgap %u", g_capgap); g_capgap = 0;',
  'if (g_capgap) v.detail += fmt(" |capgap %u", g_capgap); g_capgap = 0; if (g_exepoison) v.detail += fmt(" |exepoison %u", g_exepoison); g_exepoison = 0;'),
])
print('patched poison exe', d)
