# patch_freshlive.py SRC_DIR (after patch_keep.py), 21.12: the fresh-memory check (poison_check, "C++ ends with 5A5A5A5A ... the exe ends the same with the same fill")
# compared a C++ block with the exe block that starts at the same address and has the same size. When the two sides take blocks in another order, that exe
# block is a different object: 9E97B0 (and 9E9A50, 9E9CE0, 9E9EB0) keep a vector of 1 or 3 tubes in a 16-byte block; at that address the exe had a temporary
# block that it gave back (DDDDDDDD with either fill), so the unused bytes 4..F of the C++ vector were taken for "C++ depends on fresh memory".
# Now: a byte counts only where the normal run of both sides ended with the same value there, and, in a heap block, only when the whole block ended the same on
# both sides (then it is the same object). Where they differ (another object of the exe at that address, alive or given back: 9E9A50 has the exe's 2-tube vector
# where C++ keeps its 1-tube one; 9E9CE0 a list node of the exe where C++ has its vector, both 0 in one word by chance) the bytes say nothing about fresh memory;
# the normal comparison judges them (heap layout). Where both sides agreed and only C++ changes with 0x5A, it is still a finding.
# Plant (gate/test_rules.py, _rc53): the recipe line and the patched condition; the run proof is 9E97B0 (finding gone) and 008D0140 (open list: still found).
import sys
d = sys.argv[1]
def rep(path, pairs):
    t = open(path).read()
    for a, b in pairs: assert t.count(a) == 1, '%s: %d x %r' % (path, t.count(a), a[:70]); t = t.replace(a, b)
    open(path, 'w').write(t)
rep(d + '/cmp.cpp', [
    ('bool byte_ = false; for (int b_ = 0; b_ < 32; b_ += 8) if (((v1 ^ v3) >> b_ & 255) && !((e1 ^ e2) >> b_ & 255) && ',
     'if (xn_) { bool same_ = true; for (u32 k_ = xb_ & ~3u; same_ && k_ < xb_ + xn_; k_ += 4) { u32 c_ = m32(k_); for (auto& q_ : c1) if (q_.first == (k_ & ~4095u)) { memcpy(&c_, q_.second.data() + (k_ & 4095), 4); break; } if (c_ != word(1, k_)) same_ = false; } if (!same_) continue; }   /* patch_freshlive: the same object on both sides */\n'
     '            bool byte_ = false; for (int b_ = 0; b_ < 32; b_ += 8) if (((v1 ^ v3) >> b_ & 255) && !((e1 ^ e2) >> b_ & 255) && !((v1 ^ e1) >> b_ & 255) /* patch_freshlive: both sides ended the same in the normal run */ && '),
])
print('patch_freshlive: ok')
