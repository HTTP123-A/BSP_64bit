# run.py - offline check of Options > Graphics and effects / Realism (own/menu/options/video_model.h). No game, no install.
#   python -B src/x64/clean/tests/video_menu/run.py           the test (exit 0 = all hold; the plants are inside the test and must be caught)
# Facts the test gets from the sources (written to obj/t/video_menu/facts.inc):
#   the keys the renderer reads (bsp_r4host.cpp parseV get("key", default)) and their literal defaults; the shipped option string (d3d9/ring.cpp OPT);
#   every key of the shipped bsp_ultra.ini and the game keys the C++ reads (ultra::IniInt / IniFloat / IniString("sec", "key"), [aa] through aa_ini.h);
#   the places that wire the pages into the game (SITES).
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
def read(rel):
    p = os.path.join(REPO, rel)
    return open(p, encoding="latin1").read() if os.path.exists(p) else ""
OWN = 'src/x64/clean/own/'
SITES = [(OWN + 'generated_menu/h5f42d0_01.cpp', ['video_page::adjust(self, int(g_E19650), selectedIndex, float_.field_0)']),
         (OWN + 'menu/options/options_root.cpp', ['video_page::build(advance(self, -8), selectedData)', 'case ::game::video_page::kRealism:', 'case ::game::video_page::kSea:',
                                                  'video_page::mainHelp(']),
         ('src/game/ui/gui/pause_options/options_menu.h', ['g_extraHelpTables[page]']),
         ('src/game/features/settings.cpp', ['if (const char* v = UserValue(s, k))']),
         ('src/x64/d3d9/ring.cpp', ['user_render_options()']),
         (OWN + 'generated_menu/xmenu5f7050b_01.cpp', ['if (eax >= 8u && eax <= 10u) goto at5F7A28;']),
         (OWN + 'menu/options/video_page.cpp', ['namespace gui::pause_options { inline uint32_t g_extraHelpTables[16] = {}; }', 'bsp::video_layout::fitRows(rows, ']),
         ('src/x64/clean/modules.json', ['"video_page": {"own": "menu/options/video_page.cpp"', '"options_root": {"own": "menu/options/options_root.cpp"'])]

BRANCHES = ['visland', 'vrain', 'vfoam', 'vsea', 'vglare', 'rt_vk', 'taa', 'vfire']   # features whose rows wait for a merge (coordinator 22.12)
def facts():
    host = read('src/x64/renderer/src/host_dx11/bsp_r4host.cpp')
    body = host[host.index('static void parseV('):]
    body = body[:body.index('\n}\n')]
    keys, defaults = [], {}
    for k, d in re.findall(r'\bget\("([a-z0-9_]+)",\s*([^)]*)\)', body):
        if k not in keys: keys.append(k)
        if re.fullmatch(r'-?\d+', d.strip()) and k not in defaults: defaults[k] = d.strip()
    for k in re.findall(r'\braw\.count\("([a-z0-9_]+)"\)', body):   # taa: upscaler / upscaler_quality read as text (temporal::parseUpscaler)
        if k not in keys: keys.append(k)
    defaults['scale'] = '100'          # kScale[preset 0]
    defaults.setdefault('aniso', '0')   # kAniso[preset 0]
    defaults['upscaler'] = '0'         # preset 0 (4 = Laptop: 1)
    defaults.setdefault('dlss', '0')   # dlss_linux: read as a word (raw.count, temporal::parseDlss); not given = off
    opt = re.search(r'static const char\* const OPT = "([^"]*)"', read('src/x64/d3d9/ring.cpp')).group(1)
    ini, section = {}, ''
    for line in read('config/game/bsp_ultra.ini').splitlines():
        line = line.strip()
        if not line or line[0] in ';#': continue
        if line[0] == '[': section = line[1:line.index(']')]; continue
        if '=' in line: k, v = line.split('=', 1); ini.setdefault(section + '.' + k.strip(), v.strip())
    reads = set()
    for dp, dn, fs in os.walk(os.path.join(REPO, 'src')):
        if '_retired' in dp or os.sep + 'tests' in dp: continue
        for f in fs:
            if not f.endswith(('.h', '.cpp', '.inl')): continue
            t = open(os.path.join(dp, f), encoding='latin1').read()
            for s, k in re.findall(r'Ini(?:Int|Float|String)\("([a-z0-9_]+)",\s*"([a-z0-9_]+)"', t): reads.add(s + '.' + k)
            for lam, sec in re.findall(r'auto (\w+) = \[\]\(const char\* key[^)]*\) \{ return ultra::Ini\w+\("([a-z0-9_]+)", key', t):   # reader lambdas (vfire, vdecal)
                for k in re.findall(r'\b' + lam + r'\("([a-z0-9_]+)"', t): reads.add(sec + '.' + k)
            if f == 'aa_ini.h':
                for k in re.findall(r'\b[if]\("([a-z0-9_]+)"', t): reads.add('aa.' + k)
    # rows of features still on other branches (video_model.h kBuildOnly bits not in kBuilt): their keys / defaults come from those branches, when the
    # branch is still there (after the merge the keys are in this tree and the rows' bits go into kBuilt)
    bkeys, bdefaults, breads, bini = [], {}, set(), {}
    for br in BRANCHES:
        if subprocess.run(['git', 'rev-parse', '--verify', '-q', br], cwd=REPO, capture_output=True).returncode: continue
        h = subprocess.run(['git', 'show', br + ':src/x64/renderer/src/host_dx11/bsp_r4host.cpp'], cwd=REPO, capture_output=True, text=True, errors='replace').stdout
        if 'static void parseV(' in h:
            b = h[h.index('static void parseV('):]; b = b[:b.index('\n}\n')]
            for k, d in re.findall(r'\bget\("([a-z0-9_]+)",\s*([^)]*)\)', b):
                if k not in bkeys: bkeys.append(k)
                if re.fullmatch(r'-?\d+', d.strip()) and k not in bdefaults: bdefaults[k] = d.strip()
        g = subprocess.run(['git', 'grep', '-h', '-o', '-E', r'Ini(Int|Float|String)\("[a-z0-9_]+", *"[a-z0-9_]+"', br, '--', 'src'], cwd=REPO, capture_output=True, text=True, errors='replace').stdout
        for s, k in re.findall(r'\("([a-z0-9_]+)",\s*"([a-z0-9_]+)"', g): breads.add(s + '.' + k)
        # a reader lambda (vfire: auto i = [](const char* key, int v) { return ultra::IniInt("fire_fx", key, v); }; then i("oil_fire", 1))
        for fn in subprocess.run(['git', 'grep', '-l', '-E', r'IniInt\("[a-z0-9_]+", key', br, '--', 'src'], cwd=REPO, capture_output=True, text=True, errors='replace').stdout.split():
            src = subprocess.run(['git', 'show', fn], cwd=REPO, capture_output=True, text=True, errors='replace').stdout
            for lam, sec in re.findall(r'auto (\w+) = \[\]\(const char\* key[^)]*\) \{ return ultra::Ini\w+\("([a-z0-9_]+)", key', src):
                for k in re.findall(r'\b' + lam + r'\("([a-z0-9_]+)"', src): breads.add(sec + '.' + k)
        sec = ''
        for line in subprocess.run(['git', 'show', br + ':config/game/bsp_ultra.ini'], cwd=REPO, capture_output=True, text=True, errors='replace').stdout.splitlines():
            line = line.strip()
            if not line or line[0] in ';#': continue
            if line[0] == '[': sec = line[1:line.index(']')]; continue
            if '=' in line: k, v = line.split('=', 1); bini.setdefault(sec + '.' + k.strip(), v.strip())
    q = lambda s: '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'
    out = ['static const char* const kRenderKeys[] = {%s};' % ', '.join(q(k) for k in keys),
           'static const Fact kRenderDefaults[] = {%s};' % ', '.join('{%s, %s}' % (q(k), q(v)) for k, v in sorted(defaults.items())),
           'static const char* const kShippedOpt = %s;' % q(opt),
           'static const Fact kShippedIni[] = {%s};' % ', '.join('{%s, %s}' % (q(k), q(v)) for k, v in sorted(ini.items())),
           'static const char* const kGameReads[] = {%s};' % ', '.join(q(k) for k in sorted(reads)),
           'static const char* const kBranchRenderKeys[] = {"", %s};' % ', '.join(q(k) for k in bkeys),
           'static const Fact kBranchRenderDefaults[] = {{"", ""}, %s};' % ', '.join('{%s, %s}' % (q(k), q(v)) for k, v in sorted(bdefaults.items())),
           'static const char* const kBranchGameReads[] = {"", %s};' % ', '.join(q(k) for k in sorted(breads)),
           'static const Fact kBranchIni[] = {{"", ""}, %s};' % ', '.join('{%s, %s}' % (q(k), q(v)) for k, v in sorted(bini.items()))]
    return '\n'.join(out) + '\n'

def main():
    wrong = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in read(f)]
    for w in wrong: print('FAIL site', w)
    out = os.path.join(C, 'obj', 't', 'video_menu'); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'video_menu_test.exe')
    open(os.path.join(out, 'facts.inc'), 'w').write(facts())
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O1', '/EHsc', '/std:c++20', '/W3', '/I' + os.path.join(C, ''), '/I' + out, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'video_menu_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    return 1 if r.returncode or wrong else 0
if __name__ == '__main__':
    sys.exit(main())
