# patch_onetext.py SRC_DIR (DIFFS1219 20.12, o4fs43): one_text() compares a text of the exe with a text of our program, byte by byte, up to 200 bytes. PROG_END is the end of the
# address RANGE, not of the linked image: a word that looked like an address behind the image made the judge itself fault (0067BCB0, 006898C0 'crash' with correct C++).
# A byte at or behind the linker's _end ends the comparison: not the same text.
import sys
p = sys.argv[1] + '/cmp.cpp'; t = open(p).read()
def sub(a, b):
    global t
    assert t.count(a) == 1, 'cmp.cpp: one_text anchor %d' % t.count(a); t = t.replace(a, b)
sub('static bool one_text(u32 a, u32 b) {', 'extern "C" char _end; static bool one_text(u32 a, u32 b) { const u64 image_end_ = (u64)(uintptr_t)&_end;')
sub('for (int i = 0; i < 200; ++i) { const u8 x = m8(a + i), y = m8(b + i); if (x != y) return false; if (!x) return true; if (x < 9', 'for (int i = 0; i < 200; ++i) { if ((u64)b + i >= image_end_) return false; const u8 x = m8(a + i), y = m8(b + i); if (x != y) return false; if (!x) return true; if (x < 9')
open(p, 'w').write(t); print('patched onetext', sys.argv[1])
