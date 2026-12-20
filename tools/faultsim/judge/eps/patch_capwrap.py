# patch_capwrap.py SRC_DIR (after patch_poisonexe.py: ora_fs31 -> ora_fs32), crit5_1219 19.12 (judge segfault at 00424C40):
# 'signal 11 at 0x67a22bdc address ffffffc4 outside a run' while fs_replay loads the boot records of 00424C40 (flight CAPFS4A, 200 captured objects each). The capture holds
# 0x4000 bytes for every argument-looking word, among them float bit patterns such as FE3EE650 / FFFFF000, i.e. 'objects' whose end (at + len) passes 4 GB. The classification
# of an object as 'a global of the image' (at >= DATA && at + len <= IMAGE_END) is done in 32 bits: the sum wraps to a small number, the object counts as a global and the
# judge writes its words to the host address 0xFFFFxxxx (the segfault, in the judge's own process, not in a run: the whole row dies).
# Now an object whose end passes 4 GB cannot exist in a 32-bit guest and is skipped (its words stay as captured, like an object that was never captured), and the global test is
# done in 64 bits. Bug class: a 32-bit range test on captured addresses; planted: a capture with a wrapping object (fs/capwrap selftest, see faultsim_status.txt).
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
a1 = 'std::vector<const CapObj*> gl; for (auto& o : r.obj) if (o.at >= DATA && o.at + o.len <= IMAGE_END) gl.push_back(&o);'
a2 = 'for (auto& o : r.obj) { if (o.at >= DATA && o.at + o.len <= IMAGE_END) continue;'
assert t.count(a1) == 1 and t.count(a2) == 1, 'cmp.cpp: fs_replay object tests not found'
b1 = 'std::vector<const CapObj*> gl; for (auto& o : r.obj) if (!((u64)o.at + o.len > 0x100000000ull) && o.at >= DATA && (u64)o.at + o.len <= IMAGE_END) gl.push_back(&o);   // crit5_1219: a 32-bit sum that wraps made an object at FFFFF000 a "global" (segfault in the judge)'
b2 = 'for (auto& o : r.obj) { if ((u64)o.at + o.len > 0x100000000ull) continue; if (o.at >= DATA && (u64)o.at + o.len <= IMAGE_END) continue;'
t = t.replace(a1, b1).replace(a2, b2)
open(p, 'w').write(t); print('patched capwrap', d)
