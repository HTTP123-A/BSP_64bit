"""drive_ub.py [COMMAND]: builds own/shared, own/ai and tests/ai with g++ on the Ubuntu machine in ~/bsp_ci/agents/laneE_ai (the judge
comes from ../ai_ora/judge, the oracle from ../fn_ora) and runs COMMAND there, by default the drive group (tests/ai/drive_test.cpp).
Like ai_linux.py build + stage, for one lane without the local fn_tools.  python -B tests/ai/drive_ub.py ["ROUNDS=3000 ./o/test drive"]"""
import os, re, subprocess, sys, tarfile, io
C = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); R = os.path.normpath(C + '/../../..')
UB = os.path.normpath(R + '/../Battlestation Pacifics/MOD/tools/autotest/ub.sh'); O = R + '/out/linux/drive'; BASH = r'C:\Program Files\Git\bin\bash.exe'
def text(p): return open(p, encoding='latin1', newline='').read().replace('\r\n', '\n')
def pack():
    os.makedirs(O, exist_ok=True); out = O + '/linux.tar'; d = {}
    for r in ('own/shared', 'own/ai', 'tests/ai', 'tests/writer'):
        for f in os.listdir(C + '/' + r):
            if f.endswith(('.h', '.cpp', '.inc', '.mk')) and (r != 'tests/writer' or f.startswith('harness')): d[r + '/' + f] = text(C + '/' + r + '/' + f)
    d = {k: v for k, v in d.items() if '#include <windows.h>' not in v or not k.endswith('.cpp')}   # Windows only (frame_jobs)
    for f in ('own/hot.h', 'own/hot_node.h', 'own/exe/addresses.h', 'own/weapons/parts/weapon_group_ids.h', 'own/exe/globals.h', 'entry.h', 'entry.cpp', 'clean.h', 'asmx64.h', 'call_check.h', 'guestfn.h', 'pre_x64.h'):
        if os.path.exists(C + '/' + f): d[f] = text(C + '/' + f)
    d = {k: v.replace('"../runtime/', '"').replace('"../../runtime/', '"') for k, v in d.items()}
    d['guestfn.h'], k = re.subn(r'static const u64 base.*?\n\s*return a - base < size[^\n]*;', 'return a - 0x70000000u < 0x0F000000u;', d['guestfn.h'], flags=re.S); assert k == 1
    h = 'tests/writer/harness.cpp'; d[h] = d[h].replace('    if (!std::getenv("ORA_CHILD")) return ori::relaunch();\n', '').replace('C:/BSP/BSP_Source/out/ref/', '')
    with tarfile.open(out, 'w') as t:
        for n, s in d.items(): i = tarfile.TarInfo('new/' + n); b = s.encode('latin1'); i.size = len(b); t.addfile(i, io.BytesIO(b))
    return out
cmd = sys.argv[1] if len(sys.argv) > 1 else './o/test drive'
r = subprocess.run([BASH, UB, 'big', 'laneE_ai', "rm -rf new; export LC_ALL=C; tar xf linux.tar; mkdir -p o; [ -d judge ] || cp -r ../ai_ora/judge .; rsync -rc --delete --exclude=/o --exclude=/new --exclude=/judge --exclude=/linux.tar new/ ./; cp ../ai_ora/tests/writer/harness.cpp ../ai_ora/tests/writer/harness.h tests/writer/; "
                    "make -k -j8 -f tests/ai/linux.mk o/test > make.log 2>&1; grep -E 'error|undefined' make.log | cut -c1-260 | sort -u | head -40; cd ../fn_ora; export LC_ALL=C; " + cmd.replace('./o/test', 'timeout 3000 ../laneE_ai/o/test') + " < /dev/null 2>&1 | tail -60", pack()], capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=C)
print(r.stdout, r.stderr[-1500:])
