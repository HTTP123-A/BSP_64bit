# patch_crtio.py SRC_DIR (after patch_preset.py: ora_fs38 -> ora_fs39), zerocase1219 19.12: the CRT's low-level io table exists in the judge's world.
# Bug class 'a start the real process always has, the judge never made': the exe's CRT (VC 2008, statically linked) fills __pioinfo (array of 32 ioinfo blocks of 0x38 bytes
# at 0109EDA0) and __nhandle (0109ED84) in _ioinit, which mainCRTStartup runs BEFORE _cinit. The judge runs the _cinit constructors (o4fs22) but never _ioinit, so
# __pioinfo[0] is 0 and every stream call of the CRT (fputs / fprintf / fwrite / _flsbuf to stdout / stderr: Lua's print and error reporting, the game's log lines)
# reads _pioinfo(fh)->textmode at 0 + (fh & 31) * 38h + 24h and faults: 'exe faults at BF819E, address 94' (fh 2 = stderr) in ~25 rows that ran 0 real cases.
# Now, once at load (base image, shared by every case and both sides): a block of 32 ioinfo; handles 0, 1, 2 open (osfile FOPEN|FDEV = 41h, textmode ANSI, osfhnd
# = the Win32 standard handle words -10/-11/-12 as GetStdHandle would give: the WriteFile/GetFileType imports are the judge's stubs either way), lock initialised (+8 = 1,
# so _lock_fhandle never calls InitializeCriticalSectionAndSpinCount); __nhandle = 32. ORA_CRTIO=0 leaves the table empty (the o4fs38 world: the plant).
import sys
d = sys.argv[1]
p = d + '/rt.cpp'; t = open(p).read()
a1 = 'bool load(const char* exe, std::string& err) {'
a2 = 'open_lua(); if (!getenv("ORA_KEEPFREED"))'
assert t.count(a1) == 1 and t.count(a2) == 1, 'rt.cpp: load() / open_lua anchors not found'
fn = '''static void crt_io() {   // zerocase1219 (patch_crtio.py): what _ioinit gives the real process before _cinit
    if (getenv("ORA_CRTIO") && !strcmp(getenv("ORA_CRTIO"), "0")) return;
    if (m32(0x109EDA0)) return; const u32 b = gmalloc(32 * 0x38, true); if (!b) return;
    for (u32 i = 0; i < 32; ++i) { const u32 e = b + 0x38 * i; m32(e) = 0xFFFFFFFFu; m8(e + 4) = 0; m32(e + 8) = 1; m8(e + 0x24) = 0; }
    for (u32 i = 0; i < 3; ++i) { const u32 e = b + 0x38 * i; m32(e) = 0xFFFFFFF6u - i; m8(e + 4) = 0x41; }
    m32(0x109EDA0) = b; m32(0x109ED84) = 32; glog("ora: CRT io table %X (32 handles, 0..2 open)", b);
}
'''
t = t.replace(a1, fn + a1).replace(a2, 'crt_io(); ' + a2)
open(p, 'w').write(t); print('patched crtio', d)
