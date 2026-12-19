# patch_reads.py SRC_DIR (ora_fs19): replay of the file reads of a captured call (faultsim 17.12).
# capture_calls.cpp writes "RDF1" after a record's POST: va, count, then per read: handle, offset lo, offset hi, asked, got, kept, kept bytes.
# A case started from such a record answers the guest's ReadFile from them in call order (both sides from the first read); past the last one: 0 bytes (end of file).
import sys
d = sys.argv[1]
def patch(fn, pairs):
    p = d + '/' + fn; t = open(p).read()
    for old, new in pairs:
        assert t.count(old) == 1, (fn, old[:70], t.count(old)); t = t.replace(old, new)
    open(p, 'w').write(t)
patch('cmp.cpp', [
 ('struct CapRec { u32 regs[8]; u16 cw; u32 st[32]; std::vector<CapObj> obj; };',
  'struct CapRead { u32 handle, asked, got; u64 off; std::vector<u8> bytes; };   // fs19: a file read of the captured call (RDF1)\n'
  'struct CapRec { u32 regs[8]; u16 cw; u32 st[32]; std::vector<CapObj> obj; std::vector<CapRead> reads; };\n'
  'static const std::vector<CapRead>* g_cur_reads = nullptr; static size_t g_read_at = 0; static u32 g_read_past = 0;\n'
  'void fs_read_reset() { g_read_at = 0; } void fs_read_none() { g_cur_reads = nullptr; }\n'
  'bool fs_read_serve(u32 buf, u32 n, u32 pgot) {   // ReadFile of the case: the next recorded read (false: no recorded reads, the import is answered as before)\n'
  '    if (!g_cur_reads || g_cur_reads->empty()) return false; u32 k = 0;\n'
  '    if (g_read_at < g_cur_reads->size()) { const CapRead& r = (*g_cur_reads)[g_read_at++]; k = std::min<u32>(n, (u32)r.bytes.size()); if (k && buf) { touch(buf, k); memcpy(&m8(buf), r.bytes.data(), k); } } else ++g_read_past;\n'
  '    if (pgot) { touch(pgot, 4); m32(pgot) = k; } return true; }'),
 ('if (!ok) break; u32 post[3]; if (fread(post, 4, 3, f) == 3 && post[0] == 0x54534F50u) { for (auto& o : r.obj) fseek(f, o.len, SEEK_CUR); } else if (!feof(f)) fseek(f, -12, SEEK_CUR);',
  'if (!ok) break; u32 post[3]; if (fread(post, 4, 3, f) == 3 && post[0] == 0x54534F50u) { for (auto& o : r.obj) fseek(f, o.len, SEEK_CUR); } else if (!feof(f)) fseek(f, -12, SEEK_CUR);\n'
  '            { const long at = ftell(f); u32 rh[3]; if (fread(rh, 4, 3, f) == 3 && rh[0] == 0x31464452u) { for (u32 i = 0; i < rh[2] && ok; ++i) { u32 e[6]; ok = fread(e, 4, 6, f) == 6 && e[5] < 0x4000000; if (!ok) break; CapRead q{e[0], e[3], e[4], (u64)e[1] | (u64)e[2] << 32, std::vector<u8>(e[5])}; ok = fread(q.bytes.data(), 1, e[5], f) == e[5]; r.reads.push_back(std::move(q)); } if (!ok) break; } else fseek(f, at, SEEK_SET); }   // fs19 RDF1'),
 ('const CapRec& r = it->second[k % it->second.size()];', 'const CapRec& r = it->second[k % it->second.size()]; g_cur_reads = &r.reads;'),
 ('static void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw) { g_fixed.clear(); g_filled.clear();',
  'static void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw) { g_fixed.clear(); g_filled.clear(); { void fs_read_none(); fs_read_none(); }'),
])
patch('rt.cpp', [
 ('    if (n == "#5030") return ret(0, 1);', '    if (n == "ReadFile") { bool fs_read_serve(u32, u32, u32); if (!a(4) && fs_read_serve(a(1), a(2), a(3))) return ret(1, 5); }   // fs19: the reads of a captured call (RDF1)\n    if (n == "#5030") return ret(0, 1);'),
 ('{ void fd_reset(); fd_reset(); }', '{ void fd_reset(); fd_reset(); void fs_read_reset(); fs_read_reset(); }'),
])
print('patched', d)
