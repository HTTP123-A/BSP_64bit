"""test_release.py - planted faults for every refusal of web.py, bundle.py and release.py, in a made-up game, MOD folder and repository (no network, no real file of this PC).

  python -B tools/release/test_release.py        exit 0 = every fault was refused and the good case went through
  ... test_release.py --quick                    only the cases without child programs (player.py runs this)"""
import contextlib, io, json, os, shutil, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
T = tempfile.mkdtemp(prefix='relkit_').replace('\\', '/'); os.environ['BSP_RELEASE_CONFIG'] = T + '/config.json'
import bundle, flights, kit, release, web
FAIL = []; COUNT = 0


def put(rel, text=''):
    p = T + '/' + rel; os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', encoding='utf-8', newline='\n').write(text); return p


def case(name, want, f, *a):
    """want: a piece of the refusal, or None = must go through"""
    global COUNT
    COUNT += 1; out = io.StringIO(); rc = None
    try:
        with contextlib.redirect_stdout(out): rc = f(*a)
    except kit.Refused as e: rc = 1; out.write('REFUSED: %s' % e)
    t = out.getvalue(); ok = ('REFUSED' in t and want in t) if want else ('REFUSED' not in t and not (isinstance(rc, int) and rc))
    if not ok: FAIL.append(name); print('WRONG  %s\n   wanted %r, got: %s' % (name, want, t.strip()[-500:]))


def setting():
    V = {'tree': T + '/tree', 'main': T, 'game': T + '/game', 'game_exe': 'x', 'mod': T + '/mod', 'playing': T + '/playing.py', 'install_pkg': T + '/install_pkg.sh', 'install_bundle': T + '/install_bundle.py',
         'flight_tools': [T + '/none'], 'overlays': {}, 'handoff': T + '/handoff*.md', 'status': T + '/status.txt', 'web': 'x:y', 'private': ['(?i)sec' + 'retname']}
    put('config.json', json.dumps(V)); kit._cfg = None
    put('playing.py', 'import sys; sys.exit(int(open(r"%s/plays").read()))' % T); put('plays', '1'); put('handoff1.md', 'x\n'); put('status.txt')
    for f, t in (('game/' + kit.EXE, 'old exe'), ('game/bin/build.txt', 'B1.1'), ('game/models/ship.mmod', 'old ship'), ('game/scripts/a.lua', 'a')): put(f, t)
    put('tree/out/lenovo_sync/manifest.py', 'import sys; open(sys.argv[2],"w").write("data " + open(r"%s/game/models/ship.mmod").read())' % T)
    put('mod/tools/bsptool/save_guard.py', 'print("saved")'); put('mod/tools/bsptool/snapshot.py', 'import sys; assert "--game" in sys.argv; print("snap")')


def package(n, exe, src=T + '/tree'):
    for f, t in ((kit.EXE, exe), ('bin/build.txt', n), ('boot.ini', 'x'), ('bin/clean/replace.ini', 'i')): put('tree/out/package/%s/BSP64/%s' % (n, f), t)
    put('tree/out/package/%s/SHA256.txt' % n, '%s *%s\n' % (kit.digest('%s/out/package/%s/BSP64/%s' % (src, n, kit.EXE)), kit.EXE))


def test_judge():
    W = {'pkg': 'aaa', 'exe': 'e' * 64, 'build': 'B1.2', 'data': 'd' * 32, 'mission': 'IJN12', 'play': 60, 'ini': ['k=1'], 'overlay': {'models/S.mmod': 'm1'}}
    G = {'hidden': r'10:00 run X pkg D:\t\pkg_aaa data D:\t\game mission IJN12 play 60 limit', 'exe': W['exe'], 'build': 'B1.2', 'before': W['data'], 'after': W['data'], 'ini': {'k=1'}, 'files': {'models/s.mmod': (True, 'm1')}, 'verdict': '\ufeffPASS X : ok'}

    def j(**kw):
        v, why = flights.judge(W, dict(G, **kw))
        if v != 'PASS': kit.refuse(v + ' ' + '; '.join(why))
    case('a good flight passes', None, j)
    case('another package flew', 'WRONG PACKAGE', lambda: j(hidden=G['hidden'].replace('aaa', 'bbb')))
    case('an older exe flew (20/12: B10.102 taken for B10.103)', 'WRONG EXE', lambda: j(exe='f' * 64))
    case('game data of the morning (20/12)', 'WRONG DATA before', lambda: j(before='0' * 32))
    case('data changed during the flight', 'WRONG DATA after', lambda: j(after='0' * 32))
    case('a setting was cut off', 'did not arrive', lambda: j(ini=set()))
    case('another data folder', 'not the synced one', lambda: j(hidden=G['hidden'].replace('game', 'game_old')))
    case('another mission', 'wanted IJN12', lambda: j(hidden=G['hidden'].replace('IJN12', 'USN05')))
    case('the overlay file is another version', 'another version', lambda: j(files={'models/s.mmod': (True, 'm2')}))
    case('the overlay file is missing', 'was not in the flight', lambda: j(files={}))
    case('no result', 'did not run', lambda: j(hidden=''))
    case('the game crashed', 'FAIL', lambda: j(verdict='FAIL X : exit=1'))
    case('steps cut at ";"', 'cut at', flights.check_steps, 'until:MISSION start:100')
    case('whole steps', None, flights.check_steps, release.MSL)
    case('two settings in one argument', 'one name=value', flights.settings, ['a=1;b=2'], '--extra')


def test_web():
    D = 'mod/analysis/dash/'
    put(D + 'plan.json', json.dumps({'updated': '', 'rows': [['A', 'Việc số một', '', '', 'vừa', 5, ''], ['A', 'Việc số hai', '', '', 'vừa', 5, '']], 'done': []}))
    put(D + 'exit32.json', json.dumps({'updated': '', 'now': ['Đang làm'], 'news': []})); put(D + 'pics.json', json.dumps({'title': '', 'items': []}))
    put('mod/tools/bsptool/plan_page.py', 'import json,os\nd=os.path.dirname(__file__)+"/../../analysis/dash/"\nj=json.load(open(d+"plan.json",encoding="utf-8")); open(d+"plan.html","w",encoding="utf-8").write("progress.html#plan")')
    put('mod/tools/bsptool/bsptool.py', 'import json,sys,os\ndef main(a):\n o=a[a.index("--out")+1]; R=lambda n: json.load(open("analysis/dash/"+n,encoding="utf-8")); j=R("plan.json")\n if os.path.exists("quiet"): j["rows"]=[]\n open(o+"/progress.html","w",encoding="utf-8").write("cập nhật "+j["updated"]+json.dumps([j,R("exit32.json")["now"]],ensure_ascii=False)); return 0')
    W = lambda *a: web.main(list(a))
    case('news', None, W, 'news', 'Cài bản thử mới hôm nay'); case('done and row out', None, W, 'done', 'Xong việc số hai rồi', '--row', 'số hai'); case('row', None, W, 'row', 'số một', '--pct', '40', '--note', 'còn bay thử')
    assert web.load('plan')['rows'][0][5:] == [40, 'còn bay thử'] and len(web.load('plan')['rows']) == 1 and web.load('plan')['done'][0][1].startswith('Xong')
    b = open(T + '/' + D + 'plan.json', encoding='utf-8').read(); case('dry', None, W, 'row', 'số một', '--pct', '99', '--dry'); assert open(T + '/' + D + 'plan.json', encoding='utf-8').read() == b, '--dry wrote'
    case('match fits nothing', 'fits 0 rows', W, 'row', 'số chín', '--pct', '4')
    for name, t, w in (('private name', 'Máy của Sec' + 'retname đã xong', 'private name'), ('address', 'Máy 10.1.' + '2.3 đã xong', 'an address'), ('path', 'Nằm ở E:' + '\\MODEL nhé', 'a path'), ('word', 'Bản PRIV' + 'ATE đã xong', 'PRIVATE'),
                       ('lost letters', 'C?i b?n th? m?i', '"?" inside'), ('wrong code page', 'CÃ i báº£n thá»­', 'code page'), ('English', 'the new build is installed now', 'no Vietnamese'), ('cut text', 'Cài bản mới và;', 'looks cut'), ('empty', ' ', 'empty')):
        case('news with ' + name, w, W, 'news', t)

    def pages():
        o = tempfile.mkdtemp(dir=T).replace('\\', '/'); web.make(o); bad = web.check_pages(o)
        if bad: kit.refuse(' '.join(bad))
    case('good pages', None, pages)
    j = web.load('plan'); j['rows'][0][1] = 'PRIV' + 'ATE'; put(D + 'plan.json', json.dumps(j)); case('private word on a page, put in by hand', 'progress.html: the word PRIVATE', pages)
    j['rows'][0][1] = 'x'; put(D + 'plan.json', json.dumps(j)); put('mod/quiet'); case('the generator lost a row', 'lacks the plan row', pages); os.remove(T + '/mod/quiet')
    old = lambda: kit.refuse(str(web.stale(web.load('exit32')))) if any(w for _, _, w in web.stale(web.load('exit32'))) else None
    case('lines of today', None, old); case('now', None, W, 'now', '-', 'Đang cài trong game: B1.0 và gói một'); case('a line names an older build than the installed one', 'names B1.0, installed is B1.1', old)
    case('now', None, W, 'now', 'B1.0', 'Sắp cài: B1.2, thay cho B1.0'); case('a line names a newer build', None, old); assert list(web.load('exit32')['now_at']) == web.load('exit32')['now']
    j = web.load('exit32'); j['now_at'][j['now'][0]] = '01/01/2026 10:00'; put(D + 'exit32.json', json.dumps(j)); case('a line nobody touched', 'not touched for', old)


def test_texts():
    for t, w in (('Máy của Sec' + 'retname đã xong', 'private name'), ('Máy 10.1.' + '2.3 đã xong', 'an address'), ('Nằm ở E:' + '\\MODEL nhé', 'a path'), ('Bản PRIV' + 'ATE đã xong', 'PRIVATE'), ('C?i b?n th? m?i', '"?" inside'), ('Cài bản mới và;', 'looks cut')): case('text ' + w, w, kit.check_text, t)
    S = {}; R = lambda **k: [dict({'kind': x, 'exe': 'e', 'data': 'd', 'verdict': 'PASS'}, **(k if x == 'msl3' else {})) for x in release.ALL]
    for k in ({'exe': 'x'}, {'data': 'x'}, {'verdict': 'FAIL'}): assert release.missing({'flights': R(**k)}, 'e', 'd') == ['msl3'], k
    assert release.missing({'flights': R()}, 'e', 'd') == []; package('B9', 'x'); f = 'tree/out/package/B9/FAULTSIM_GATE.txt'; assert release.gate('B9')[0] == 'MISSING'
    for t in ('PASS', 'FAIL', 'INFRA', 'SKIPPED'): put(f, t + ' g_123456789.txt\n'); assert release.gate('B9')[:2] == (t, '123456789')
    put(f, 'PENDING 2026-12-21_15:44 B9 f9b9081b1\n'); assert release.gate('B9')[0] == 'RUNNING'   # 21.12: the gate's first word


def test_snapshot():
    """MOD/tools/bsptool/snapshot.py (not in git) against a made-up game: it must refuse a folder that is not the installed game (20/12: a day of snapshots of the old 32-bit folder)"""
    c = kit.main_checkout() + '/local.json.release'; p = json.load(open(c, encoding='utf-8'))['mod'] + '/tools/bsptool/snapshot.py' if os.path.exists(c) else ''
    if not os.path.exists(p): return print('snapshot.py is not on this PC: not tested')
    put('log', 'B1.0 (exe 0123456789ab) -> out\\game.\nB1.1 (exe %s) -> out\\game.\n' % kit.digest(T + '/game/' + kit.EXE)[:12]); put('saves/s.sav', 's'); put('old/' + kit.EXE, 'an exe of last week'); put('snap/x')

    def s(*a, game='game'):
        r = kit.py(p, *a, '--game', T + '/' + game, '--log', T + '/log', '--root', T + '/snap', '--save-dir', T + '/saves'); print(r.stdout)
        if r.returncode and 'REFUSED' not in r.stdout: kit.refuse(r.stdout)
    case('snapshot of the old folder', 'Wrong folder', lambda: s('take', 'A', game='old')); case('snapshot of a folder without the exe', 'Wrong folder', lambda: s('take', 'A', game='saves')); case('snapshot of the game', None, s, 'take', 'B')
    d = [x for x in os.listdir(T + '/snap') if x.endswith('_B')]; assert len(d) == 1 and os.path.exists('%s/snap/%s/game/bin/build.txt' % (T, d[0])); case('back into another folder', 'this snapshot is of', lambda: s('back', '%s/snap/%s' % (T, d[0]), game='old'))


def test_bundle():
    put('install_bundle.py', 'import sys,shutil\nshutil.copytree(sys.argv[3], r"%s/game", dirs_exist_ok=True); print("verified")' % T)
    package('B1.1', 'old exe'); o = T + '/ov'; put('ov/models/ship.mmod', 'new ship'); put('ov/models/ship_enemy.mmod', 'new ship'); put('ov/models/tex.dds', 'picture')
    B = lambda *a: bundle.main(['install', 'NEW', o, '--note', 'a ship that is new', *a]); case('never flew', 'never flew', B)

    def flown(used=('models/ship.mmod', 'models/tex.dds'), verdict='PASS'):
        F = bundle.overlay([o]); S = kit.State('bundle_NEW'); S['flights'] = [{'verdict': verdict, 'line': verdict, 'build': 'B1.1', 'used': list(used), 'seen': {k: v[2] for k, v in F.items()}, 'replaces': {v[0]: bundle.target(v[0]) for v in F.values()}}]; S.save()
    flown(('models/ship.mmod',)); case('a file nobody read', 'never read', B); case('reason without text', '--unseen needs', B, '--unseen', 'models/tex.dds=')
    flown(verdict='FAIL'); case('the flight failed', 'no flight of this overlay passed', B)
    flown(); put('ov/models/ship.mmod', 'newer ship'); case('the overlay was changed after the flight', 'not the one that flew', B); put('ov/models/ship.mmod', 'new ship')
    put('game/models/ship.mmod', 'ship of another bundle'); case('the game got a newer file', 'would undo it', B); put('game/models/ship.mmod', 'old ship')
    for k in '02': put('plays', k); case('playing.py says ' + k, 'the game runs', B)
    put('plays', '1'); case('no note', 'is missing', bundle.main, ['install', 'NEW', o]); case('dry installation', None, B, '--dry'); assert open(T + '/game/models/ship.mmod').read() == 'old ship'
    case('a good bundle', None, B); assert open(T + '/game/models/ship.mmod').read() == 'new ship'
    put('ov2/stuff/x.mmod', 'x'); case('wrong layout', 'laid out as', bundle.main, ['install', 'NEW', T + '/ov2', '--note', 'a ship that is new'])
    put('ov3/models/x.mmod.bak', 'x'); case('a working copy', 'working copy', bundle.main, ['fly', 'NEW', T + '/ov3', '--dry'])
    put('game/' + kit.EXE, 'third exe'); case('the package is not the installed build', 'is not the installed exe', bundle.main, ['fly', 'NEW', o, '--dry']); put('game/' + kit.EXE, 'old exe')


def test_release():
    R = T + '/tree'; put('tree/docs/git_scan.md', 'names'); put('tree/a.txt', 'good\n'); put('tree/.gitignore', 'out/\n'); put('tree/tools/build/exe_names.py'); put('tree/tools/checks/mission_counts.py')
    put('tree/src/x64/clean/changes/a.tsv', 'r\n'); put('tree/src/x64/clean/MOD_CHANGES.tsv', 'head\nr\n'); e = {'GIT_%s_%s' % (x, y): 'x' for x in ('AUTHOR', 'COMMITTER') for y in ('NAME', 'EMAIL')}
    git = lambda *a: kit.git('-c', 'core.hooksPath=none', '-c', 'core.autocrlf=false', *a, cwd=R, env=e)
    for k in ('GIT_DIR', 'GIT_WORK_TREE', 'GIT_INDEX_FILE', 'GIT_COMMON_DIR'): os.environ.pop(k, None)   # set by a git hook: they would win over the folder (temp_git_check.py)
    git('init', '-q', '-b', 'main'); git('add', '-A'); git('commit', '-qm', 'one'); git('update-ref', 'refs/remotes/origin/main', 'HEAD'); git('checkout', '-qb', 'b12'); put('tree/a.txt', 'better\n'); git('commit', '-qam', 'two'); c = git('rev-parse', 'HEAD')
    tree = lambda: (lambda bad: kit.refuse(' '.join(bad)) if bad else None)(release.check_tree()[2])
    case('a clean tree', None, tree); put('tree/a.txt', 'x'); case('changes not committed', 'not committed', tree); put('tree/a.txt', 'better\n')
    put('tree/src/x64/clean/changes/a.tsv', 'r\ns\n'); case('MOD_CHANGES forgotten', 'MOD_CHANGES.tsv is not up to date', tree); put('tree/src/x64/clean/changes/a.tsv', 'r\n')
    put('tree/out/freeze_b13/x'); case('an old freeze is there', 'nothing is written over', release.main, ['build', 'B1.3']); case('a bad name', 'N is a name', release.main, ['build', '104'])
    def moved(**steps): S = kit.State('B1.4'); S['steps'] = dict({'tree': 'f' * 40}, **steps); S.save(); return release.main(['build', 'B1.4', '--dry'])
    case('branch moved, nothing made yet: goes on as --from tree (22.12)', None, moved); case('branch moved after the freeze', 'branch moved', lambda: moved(freeze='e' * 64))
    package('B1.2', 'new exe'); exe = release.meant('B1.2'); data = flights.main_manifest(True); f = 'tree/out/package/B1.2/FAULTSIM_GATE.txt'; G = 'PASS 20:00 report gate/g_%s.txt\n' % c[:9]
    put('install_pkg.sh', 'cp -r "$1/." "%s/game/"; echo copied\n' % T)

    def fl(**kw): S = kit.State('B1.2'); S['flights'] = [dict({'kind': k, 'exe': exe, 'data': data, 'verdict': 'PASS', 'line': k}, **(kw if k == 'msl3' else {})) for k in release.ALL]; S.save()
    I = lambda *a: release.main(['install', 'B1.2', '--note', 'a build that is new', *a])
    fl(); case('no gate verdict', 'judge gate: MISSING', I); put(f, G.replace('PASS', 'FAIL') + 'U3  FAIL  x\n'); case('gate FAIL', 'judge gate: FAIL. U3', I); case('gate FAIL waived by the owner', None, I, '--dry', '--waive', 'gate', '--why', 'the owner said so'); case('gate waived without words', 'judge gate: FAIL', I, '--waive', 'gate'); put(f, 'SKIPPED (FAULTSIM_GATE=0)\n'); case('gate skipped', 'judge gate: SKIPPED', I)
    put(f, 'PASS g_%s\n' % ('1' * 9)); case('the gate judged something else', 'names no commit', I); put(f, G)
    fl(verdict='FAIL'); case('waived without the owner\'s words', '--waive needs --why', I, '--waive', 'msl3'); case('waive an unknown flight', '--waive takes', I, '--waive', 'x', '--why', 'the owner said so'); case('a waived failed flight', None, I, '--dry', '--waive', 'msl3', '--why', 'the owner said so')   # 21.12
    fl(verdict='FAIL'); case('a flight failed', 'no PASS with this exe on the present game data', I); fl(data='0'); case('flown on old data', ': msl3 ->', I); fl(exe='0'); case('flown with another exe', ': msl3 ->', I); fl()
    for k in '02': put('plays', k); case('the owner plays (%s)' % k, 'the game runs', I)
    put('plays', '1'); put('tree/out/package/B1.2/BSP64/' + kit.EXE, 'broken'); case('a damaged package', 'is damaged', I); package('B1.2', 'new exe'); put(f, G)
    put('tree/out/package/B1.2/BSP64/bin/build.txt', 'B1.1'); case('the folder holds another build', 'holds build B1.1', I); put('tree/out/package/B1.2/BSP64/bin/build.txt', 'B1.2')
    put('tree/a.txt', 'by Sec' + 'retname\n'); git('commit', '-qam', 'bad'); put(f, G.replace(c[:9], git('rev-parse', 'HEAD')[:9])); case('a private word in the published tree', 'private words in 1 lines', I); git('reset', '-q', '--hard', c); put(f, G)
    S = kit.State('B1.2'); S.setdefault('steps', {})['tree'] = c; S.save()   # 21.12: a judge fix after the build
    put('tree/tools/j.py', 'fix\n'); git('add', '-A'); git('commit', '-qm', 'judge'); put(f, G.replace(c[:9], git('rev-parse', 'HEAD')[:9])); case('a tools-only commit after the build', None, I, '--dry')
    put('tree/src/s.cpp', 'x\n'); git('add', '-A'); git('commit', '-qm', 'game'); put(f, G.replace(c[:9], git('rev-parse', 'HEAD')[:9])); case('a game change after the build', 'differ outside tools/', I)
    git('reset', '-q', '--hard', c); put(f, G); S = kit.State('B1.2'); S['steps'].pop('tree'); S.save()
    case('dry', None, I, '--dry'); assert kit.installed()[0] == 'B1.1' and git('rev-parse', 'main') != c
    case('a good installation', None, I); p = git('rev-parse', 'publish')
    assert kit.installed() == ('B1.2', exe) and git('rev-parse', 'main') == c and git('rev-parse', p + '^') == git('rev-parse', 'origin/main') and 'git_scan' not in git('ls-tree', '-r', '--name-only', p) and git('log', '-1', '--format=%an %ae', p) == 'BSP bsp@localhost'
    assert 'INSTALLED B1.2' in open(T + '/handoff1.md').read(); x = [i for i in (git('status', '--porcelain', '--untracked-files=no'),) if i]; assert not x, 'the index of the tree was touched: %s' % x


def test_build_guards():
    """23.12: the DLSS SDK comes from the configuration; a pack that fails or dies leaves no half package that blocks the run again; the privacy check runs at build time"""
    R = T + '/tree'; e = {'GIT_%s_%s' % (x, y): 'x' for x in ('AUTHOR', 'COMMITTER') for y in ('NAME', 'EMAIL')}
    git = lambda *a: kit.git('-c', 'core.hooksPath=none', '-c', 'core.autocrlf=false', *a, cwd=R, env=e)
    c0 = json.load(open(T + '/config.json')); old_env = os.environ.pop('BSP_DLSS_SDK', None)
    def conf(**kw): put('config.json', json.dumps(dict(c0, **kw))); kit._cfg = None
    try:
        conf(); assert 'BSP_DLSS_SDK' not in kit.build_env() or json.load(open(kit.main_checkout() + '/local.json')).get('dlss_sdk'), kit.build_env()
        for f in ('include/nvsdk_ngx.h', 'lib/Windows_x86_64/x64/nvsdk_ngx_s.lib', 'lib/Windows_x86_64/rel/nvngx_dlss.dll'): put('dlss/' + f, 'x')
        conf(dlss_sdk=T + '\\dlss\\'); assert kit.build_env()['BSP_DLSS_SDK'] == T + '/dlss' and not kit.dlss_problem(kit.build_env()), kit.build_env()
        os.environ['BSP_DLSS_SDK'] = T + '/elsewhere'; assert kit.build_env()['BSP_DLSS_SDK'] == T + '/elsewhere', 'the environment must win over the file'; del os.environ['BSP_DLSS_SDK']
        conf(dlss_sdk=T + '/nodlss'); case('a configured DLSS SDK that is not there', 'has no include/nvsdk_ngx.h', release.main, ['build', 'B1.5', '--dry'])
        conf(dlss_sdk=T + '/dlss')
        put('tree/a.txt', 'by Sec' + 'retname\n'); git('commit', '-qam', 'private'); case('a private word, found at build time', 'private words in 1 lines', release.main, ['build', 'B1.5', '--dry'])
        git('reset', '-q', '--hard', 'HEAD~1'); c = git('rev-parse', 'HEAD')
        # pack_player.py that dies half way: writes into the package, then fails
        put('tree/tools/build/pack_player.py', 'import os,sys\nos.makedirs("out/package/"+sys.argv[1]+"/BSP64",exist_ok=True); open("out/package/"+sys.argv[1]+"/BSP64/half","w").write(os.environ.get("BSP_DLSS_SDK","none")); sys.exit(1)\n')
        put('tree/out/freeze_b16/boot.exe', 'frozen')
        def ready(): S = kit.State('B1.6'); S['steps'] = {'tree': c, 'player': {'boot': 'x'}, 'freeze': 'f'}; S.save()
        ready(); case('a pack that fails', 'half package was moved', release.main, ['build', 'B1.6'])
        pk = R + '/out/package/B1.6'; assert not os.path.exists(pk), 'the half package is still in the way'
        g = [x for x in os.listdir(R + '/out/package/_failed') if x.startswith('B1.6_')]; assert len(g) == 1, g
        assert open(R + '/out/package/_failed/%s/BSP64/half' % g[0]).read() == T + '/dlss', 'pack_player.py did not get the DLSS SDK of the configuration'
        case('the same command again is not blocked by it', 'half package was moved', release.main, ['build', 'B1.6'])
        put('tree/out/package/B1.6/BSP64/half', 'killed'); S = kit.State('B1.6'); S['packing'] = 'killed'; S.save()   # a pack killed with its process: no exception ran
        out = io.StringIO()
        with contextlib.redirect_stdout(out): release.main(['build', 'B1.6'])
        assert 'a pack of this command stopped' in out.getvalue() and 'nothing is written over' not in out.getvalue(), out.getvalue()[-400:]
        put('tree/out/package/B1.7/x'); S = kit.State('B1.7'); S['steps'] = {'tree': c, 'player': {'boot': 'x'}, 'freeze': 'f'}; S.save()
        case('a package that is not from this command is still never touched', 'nothing is written over', release.main, ['build', 'B1.7']); assert os.path.exists(R + '/out/package/B1.7/x')
    finally:
        conf()
        if old_env is not None: os.environ['BSP_DLSS_SDK'] = old_env


def test_stray():
    """plant: an ignored clean/gen_src left in src/ (21.12, fixed_limits read 199 old lines) is refused; build output is not"""
    import release
    assert release.stray('!! src/x64/clean/gen_src/\n') == ['src/x64/clean/gen_src/'], 'planted stray folder not caught'
    assert release.stray('!! src/x64/clean/obj/\n!! src/x64/clean/out_asm_open.json\n') == [], 'build output refused'
    assert release.stray('!! src/x64/clean/own/a.cpp\n') == ['src/x64/clean/own/a.cpp']


def test_console():
    """the owner works at this PC: every subprocess call of the release tools carries creationflags=HIDDEN (no console window); plant: one without is found"""
    import re
    def bare(text): return [m.group(0)[:60] for m in re.finditer(r'subprocess\.(?:run|Popen|call|check_output|check_call)\((?:[^()]|\([^()]*\))*\)', text) if 'creationflags' not in m.group(0)]
    assert bare("subprocess.run(['git', 'log'], cwd=x)") and not bare("subprocess.run(['git'], creationflags=HIDDEN)"), 'planted bare call not found'
    d = os.path.dirname(os.path.abspath(__file__))
    for f in sorted(os.listdir(d)):
        if f.endswith('.py') and f != 'test_release.py': assert not bare(open(os.path.join(d, f), encoding='utf-8').read()), '%s: subprocess call without creationflags (console window)' % f


def test_scripted():
    """MENU_MOUSE / CHECKPOINT / SIEGE_REL through release.py: speed default per flight, W4060_BURST passed on, verdict from the script's own line; refused on other game data"""
    import release
    ft = T + '/ft'; put('ft/machines/win4060.env', 'M_NAME=win4060\nM_ROOT=D:\\x\n'); kit._cfg = None; c = json.load(open(T + '/config.json')); c['flight_tools'] = [ft]; put('config.json', json.dumps(c)); kit._cfg = None
    for n in ('MENU_MOUSE', 'CHECKPOINT', 'SIEGE_REL'): put('ft/flights/%s.sh' % n, 'echo "noise"; echo "%s $( [ -f %s/fail ] && echo FAIL || echo PASS ) $1 speed=$W4060_SPEED burst=$W4060_BURST args=$2 $3"\n' % (n, T))
    old = flights.main_manifest, flights.Machine.manifest, flights.Machine.ps; flights.main_manifest = lambda dry=False: 'data1'; flights.Machine.manifest = lambda s: 'data1'
    try:
        r = release.scripted('menu_mouse', 'PKG'); assert r['verdict'] == 'PASS' and 'speed=4' in r['line'] and 'args=win4060' in r['line'], r
        os.environ['W4060_BURST'] = '60:15:6'; os.environ['W4060_SPEED'] = '2'
        r = release.scripted('checkpoint', 'PKG'); assert 'burst=60:15:6' in r['line'] and 'speed=2' in r['line'] and 'args=win4060 REL' in r['line'], r
        del os.environ['W4060_BURST'], os.environ['W4060_SPEED']
        r = release.scripted('siege', 'PKG'); assert r['verdict'] == 'PASS' and 'speed=1' in r['line'], r
        put('fail'); r = release.scripted('siege', 'PKG'); assert r['verdict'] == 'FAIL', 'a FAIL line was read as PASS'; os.remove(T + '/fail')
        put('ft/flights/SIEGE_REL.sh', 'echo "crashed before the summary"\n'); r = release.scripted('siege', 'PKG'); assert r['verdict'] == 'FAIL' and 'no summary line' in r['line'], r
        flights.Machine.manifest = lambda s: 'old'; case('scripted flight on old game data', 'w4060_sync.sh first', release.scripted, 'menu_mouse', 'PKG')
        # 22.12 B20.51: '#< CLIXML' of PowerShell's progress stream glued to the hash line; equal data was refused ("348770c1 ... 348770c1: sync first")
        h = '348770c19588274991fcb3bd9e189258'; flights.main_manifest = lambda dry=False: h; flights.Machine.manifest = old[1]
        flights.Machine.ps = lambda s, t: h + '#< CLIXML\n<Objs Version="1.1.0.1"><Obj S="progress" RefId="0"></Obj></Objs>'
        r = release.scripted('menu_mouse', 'PKG'); assert r['verdict'] == 'PASS', 'equal data behind CLIXML noise was refused: %r' % r
        for t, want in ((h.upper() + '\r\n', h), ('#< CLIXML\n' + h, h), ('', ''), ('no manifest', ''), (h + '0', '')): assert flights.manifest_of(t) == want, (t, flights.manifest_of(t))
        flights.Machine.ps = lambda s, t: '0' * 32 + '#< CLIXML'; case('scripted flight on old game data behind CLIXML noise', 'w4060_sync.sh first', release.scripted, 'menu_mouse', 'PKG')
        assert set(release.ALL) >= {'menu_mouse', 'checkpoint', 'siege', 'smoke'}
    finally:
        flights.main_manifest, flights.Machine.manifest, flights.Machine.ps = old; c['flight_tools'] = [T + '/none']; put('config.json', json.dumps(c)); kit._cfg = None


def test_gate():
    """23.12 the main PC as a flight machine (M_GATE=1): main_gate.py says no -> no flight before the lock and none after; a gated machine without the gate script flies nothing"""
    ft = T + '/ftg'; put('ftg/machines/win4060.env', 'M_NAME=win4060\nM_ROOT=D:\\x\n'); put('ftg/machines/main.env', "M_NAME=main\nM_ROOT='D:\\BSP_test_main'\nM_MODE=local\nM_GATE=1\n")
    c = json.load(open(T + '/config.json')); old = c['flight_tools']; c['flight_tools'] = [ft]; put('config.json', json.dumps(c)); kit._cfg = None
    try:
        assert flights.Machine('win4060').gate() == (True, ''), 'a machine without M_GATE was gated'
        go, why = flights.Machine('main').gate(); assert not go and 'no ' in why and 'main_gate.py' in why, 'gated machine flew without its gate script: %r' % (why,)
        put('ftg/main_gate.py', 'import sys; t = open(r"%s/gate").read(); print("main: " + t); sys.exit(0 if t == "go" else 1)' % T)
        put('gate', 'not now, the owner plays'); go, why = flights.Machine('main').gate(); assert not go and 'owner plays' in why, why
        put('gate', 'go'); assert flights.Machine('main').gate()[0], 'gate said go, refused'
        put('gate', 'not now, the owner plays'); f = {'name': 'G1', 'pkg': 'x', 'mission': 'IJN12', 'play': 60}
        case('main PC while the owner plays: no flight, the flight stays unflown', 'were not flown', flights.fly_all, [f], 'data1', 'test', lambda *a: None, 'main')
        seen = []; m0 = flights.Machine
        class Fake(m0):                   # gate goes at the lock and turns to "plays" before the first flight: the machine stops taking flights
            def alive(s): return True
            def lock(s, owner, wait=3600): s.tok = 't'; return True
            def unlock(s): s.tok = None
            def sync(s, want, say): put('gate', 'not now, the owner plays')
            def gate(s): r = m0.gate(s); seen.append(r[0]); return r
        flights.Machine = Fake; put('gate', 'go')
        try: case('owner starts the game after the lock: no flight', 'were not flown', flights.fly_all, [f], 'data1', 'test', lambda *a: None, 'main')
        finally: flights.Machine = m0
        assert seen == [True, False], seen
    finally:
        c['flight_tools'] = old; put('config.json', json.dumps(c)); kit._cfg = None


def test_data():
    """B20.5 data overlay of a release (after test_release: B1.2 is installed): recorded at build, flights must carry its id, a changed folder is refused,
    install copies it with a backup, undo-data puts the game back"""
    c = json.load(open(T + '/config.json')); c['bundle_backups'] = T + '/backups'; put('config.json', json.dumps(c)); kit._cfg = None
    put('install_bundle.py', 'import sys,os,shutil\nN,_,o=sys.argv[1:4]; G=r"%s/game"; B=r"%s/backups/pre_"+N; add=[]\n'
        'for r,_,fs in os.walk(o):\n for x in fs:\n  p=os.path.join(r,x); rel=os.path.relpath(p,o); q=os.path.join(G,rel)\n'
        '  if os.path.exists(q): t=os.path.join(B,"game",rel); os.makedirs(os.path.dirname(t),exist_ok=True); shutil.copy2(q,t)\n  else: add.append(q)\n'
        '  os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copy2(p,q)\nos.makedirs(B,exist_ok=True); open(B+"/added.txt","w").write("\\n".join(add)); print("verified")\n' % (T, T))
    put('dat/models/ship.mmod', 'data ship'); put('dat/scripts/new.lua', 'new'); d = T + '/dat'; put('dat_bad/stuff/x.lua', 'x')
    case('a data overlay laid out wrong', 'laid out as', release.main, ['build', 'B1.2', '--data', T + '/dat_bad', '--dry'])
    put('tree/tools/checks/scene_grid.py', 'import sys, os; bad = os.path.exists(sys.argv[2] + "/scripts/far.lua"); print("scene_grid: 1 scenes, " + ("1 with units outside" if bad else "every unit inside its grid")); sys.exit(bad)')
    put('dat_far/models/ship.mmod', 'x'); put('dat_far/scripts/far.lua', 'x')
    case('a data overlay with units outside the spatial grid (B20.51 IJN12 STOP)', 'outside the spatial grid', release.record_data, kit.State('B1.2', True), T + '/dat_far')
    put('tree/tools/checks/mode_boxes.py', 'import sys, os; bad = os.path.exists(sys.argv[2] + "/scripts/box.lua"); print("mode_boxes: planted"); sys.exit(bad)')
    put('dat_box/models/ship.mmod', 'x'); put('dat_box/scripts/box.lua', 'x')
    case('a data overlay that loses units of a skirmish mode (siege11 24.12)', 'loses units of a skirmish mode', release.record_data, kit.State('B1.2', True), T + '/dat_box')
    case('--data outside build', '--data belongs to build', release.main, ['fly', 'B1.2', '--data', d, '--dry'])
    S = kit.State('B1.2'); release.record_data(S, d); S = kit.State('B1.2'); did = S['data']['id']; exe = release.meant('B1.2'); data = flights.main_manifest(True)
    assert S['data']['files'] == 2 and len(did) == 16
    assert release.missing(S, exe, data, did) == release.ALL, 'flights without the data overlay count'
    S['flights'] = [{'kind': k, 'exe': exe, 'data': data, 'verdict': 'PASS', 'line': k, 'data_overlay': did} for k in release.ALL]; S.save()
    assert release.missing(kit.State('B1.2'), exe, data, did) == []
    put('dat/scripts/new.lua', 'changed'); case('data overlay changed after it was recorded', 'changed since it was recorded', release.main, ['fly', 'B1.2', '--dry'])
    I = lambda *a: release.main(['install', 'B1.2', '--note', 'a build that is new', *a]); case('install with a changed data overlay', 'changed since it was recorded', I)
    put('dat/scripts/new.lua', 'new'); case('install data, dry', None, I, '--dry'); assert open(T + '/game/models/ship.mmod').read() != 'data ship'
    case('undo before any data install', 'no data overlay of B1.2', release.main, ['undo-data', 'B1.2'])
    before = open(T + '/game/models/ship.mmod').read()
    case('install the data overlay after the exe', None, I); assert open(T + '/game/models/ship.mmod').read() == 'data ship' and os.path.exists(T + '/game/scripts/new.lua')
    assert kit.State('B1.2')['install']['data']['id'] == did
    for k in '02': put('plays', k); case('undo while the owner plays (%s)' % k, 'the game runs', release.main, ['undo-data', 'B1.2'])
    put('plays', '1'); case('undo the data overlay', None, release.main, ['undo-data', 'B1.2'])
    assert open(T + '/game/models/ship.mmod').read() == before and not os.path.exists(T + '/game/scripts/new.lua'), 'undo did not put the game back'
    case('undo twice', 'undone already', release.main, ['undo-data', 'B1.2'])


def test_linux():
    """the Linux lane (linux.py) with big and pctest played by fakes: names, no reuse, flights bound to package + data, install / rollback"""
    import linux, subprocess
    big = {'files': set(), 'current': '', 'previous': '', 'data': 'd' * 16}; ID = 'a' * 64
    put('lx/gen/g_000.cpp', 'int x;'); put('lx/bsp_guest.exe', 'MZ'); c = json.load(open(T + '/config.json')); c.update(linux_gen=T + '/lx/gen', linux_guest=T + '/lx/bsp_guest.exe')
    put('config.json', json.dumps(c)); kit._cfg = None; GH, UH = linux.tree_ids(); HEAD = '0' * 40
    lane_st = lambda tree=HEAD, gh=GH: 'tree %s\ngen %s\nguest %s\ncore_a %s\nrows_a %s\n' % (tree, gh, UH, 'c' * 16, 'b' * 16)
    big['stamp'] = lane_st(tree='1' * 40)   # the lane holds an older tree: build must rebuild it

    def ssh(cmd):
        if 'cat lane_stamp.txt' in cmd: return 0, big['stamp'] + '==\ncore_a %s\nrows_a %s\n' % (big.get('core_now', 'c' * 16), 'b' * 16)
        if 'pkg/BUILD.txt' in cmd: return 0, big.get('build_txt', big['stamp'] + 'linked_core_a %s\nlinked_rows_a %s\n' % ('c' * 16, 'b' * 16))
        if 'test -e bsp_release/' in cmd and 'cp -a' not in cmd:
            n = cmd.split('test -e bsp_release/')[1].split()[0]; f = cmd.split('test -e ')[1].split()[0]
            return 0, ('EXISTS ' if f in big['files'] else '') + ('INSTALLED' if 'R/' + n in big['files'] else '')
        if 'mv %s.part' in cmd or ('mkdir -p $L/release' in cmd):
            f = cmd.split('test ! -e ')[1].split(';')[0]; big['files'].add(f); return 0, 'PKG PASS (10 files)\n%s\n%s\n%s\n' % (ID, 'c' * 16, 'b' * 16)
        if 'mkdir -p bsp_release;' in cmd:
            assert 'echo "%s  ' % ID in cmd and '| sha256sum -c' in cmd and 'verify' in cmd and '| tail' not in cmd.split('mv ')[0], cmd   # the id of the build, before `current` moves
            n = cmd.split('test ! -e ')[1].split(';')[0]; big['files'].add('R/' + n); big['previous'] = big['current'] or big['previous']; big['current'] = n
            return 0, 'PKG PASS (10 files)\ncurrent %s previous %s' % (n, big['previous'] or 'none')
        if 'pctest' in cmd and 'sha256sum' in cmd: return 0, big.get('pc_copy', ID + '  x/MANIFEST.tsv\nPKG PASS (10 files)\n')
        if 'sha256sum' in cmd and 'MANIFEST' in cmd: return 0, ID + '\nPKG PASS (10 files)\n'
        if 'pctest' in cmd: return 0, big.get('selftest', 'OK x\nFAIL SDL2 (apt: libsdl2-2.0-0): MISSING\nBSP SELFTEST FAIL (1 problem)\n')
        if 'readlink previous' in cmd: big['current'], big['previous'] = big['previous'], big['current']; return 0, 'current %s previous %s' % (big['current'], big['previous'])
        return 1, 'unknown ' + cmd[:60]

    def lane_run(cmd):
        if 'pctest' in cmd and 'rel_fly.sh' in cmd:
            return 0, 'DATA %s 100 files\n' % big.get('pc_data', big['data']) + '\n'.join('FLY %s %s x' % (k, big.get('fly_pc_' + k, 'PASS')) for k in ('m1', 'm5', 'm3', 'm4') if ' ' + k in cmd)
        if ' data' in cmd: return 0, 'DATA %s 100 files' % big['data']
        if 'm7_dxvk_check' in cmd: return 0, big.get('dxvk', 'DXVK_BSP PASS\nDXVK_BSP PLANT CAUGHT (rt)\nDXVK_BSP PLANT CAUGHT (nvx)\n')
        return 0, '\n'.join('FLY %s %s%s x' % (k, 'M%s ' % k[1] if k[0] == 'm' else '', big.get('fly_' + k, 'PASS')) for k in ('m1', 'm5', 'm3', 'm4', 'look') if ' ' + k in cmd)
    good = lambda: ('0' * 40, 'linux_m1', [])   # a new list each time: build appends to it
    linux.ssh, linux.lane_run, linux.check_tree, linux.rtflicker_run = ssh, lane_run, good, lambda n: 'RT FLICKER GAME %s\nRT FLICKER GAME PLANT CAUGHT (x)' % big.get('rtflicker', 'PASS')
    def krun(cmd, **kw):
        if any('lane_build.sh' in str(x) for x in cmd):
            big['lane_builds'] = big.get('lane_builds', 0) + 1
            if big.get('lane_fail'): return subprocess.CompletedProcess(cmd, 1, stdout='LANE FAILED rows: x\n')
            big['stamp'] = lane_st(); return subprocess.CompletedProcess(cmd, 0, stdout='LANE BUILT x\n')
        return subprocess.CompletedProcess(cmd, 0, stdout='PKG PASS (6700 files, highest GLIBC 2.35)\n')
    run0 = kit.run; kit.run = krun
    try:
        os.makedirs(T + '/tree/out/release', exist_ok=True)
        case('a Linux name without --linux', 'add --linux', release.main, ['build', 'L20.1', '--dry'])
        case('a Windows name in the Linux lane', 'named as L20.1', release.main, ['build', 'B1.9', '--linux', '--dry'])
        case('rollback of a Windows release', 'Linux lane', release.main, ['rollback', 'B1.9'])
        linux.check_tree = lambda: ('0' * 40, 'x', ['HEAD does not contain b20rel'])
        case('a tree without b20rel', 'does not contain b20rel', release.main, ['build', 'L20.1', '--linux'])
        linux.check_tree = good
        big['files'].add(linux.frozen('L20.0'))
        case('a name frozen on big already (no reuse)', 'choose a new name', release.main, ['build', 'L20.0', '--linux'])
        big['dxvk'] = 'DXVK_BSP FAIL\n'; case('the patched DXVK changes the stock frame', "DXVK check", release.main, ['build', 'L20.1', '--linux'])
        big.pop('dxvk')
        S = kit.State('L20.1'); S['steps'].pop('lane', None); S.save(); big['stamp'] = lane_st(tree='1' * 40); big['lane_builds'] = 0
        big['lane_fail'] = 1; case('the lane cannot be built for this tree', 'could not be built for this tree', release.main, ['build', 'L20.1', '--linux'])
        big.pop('lane_fail'); S = kit.State('L20.1'); S['steps'].pop('lane', None); S.save()
        big['build_txt'] = lane_st(tree='1' * 40) + 'linked_core_a %s\nlinked_rows_a %s\n' % ('c' * 16, 'b' * 16)
        case('a package linked from another tree (BUILD.txt)', "not this tree's game", release.main, ['build', 'L20.1', '--linux'])
        big['build_txt'] = lane_st() + 'linked_core_a %s\nlinked_rows_a %s\n' % ('x' * 16, 'b' * 16)
        case('a package linked with other core.a than the lane built', 'linked with core_a', release.main, ['build', 'L20.1', '--linux'])
        big['build_txt'] = lane_st()
        case('a package without its link hashes', 'linked with core_a', release.main, ['build', 'L20.1', '--linux'])
        big.pop('build_txt')
        case('build L20.1', None, release.main, ['build', 'L20.1', '--linux'])
        assert kit.State('L20.1')['steps']['freeze']['id'] == ID and big['lane_builds'] == 2 and kit.State('L20.1')['steps']['lane']['gen'] == GH
        assert linux.stamp_problems(linux.stamp(lane_st()), HEAD, GH, UH, {'core_a': 'z' * 16}) and not linux.stamp_problems(linux.stamp(lane_st()), HEAD, GH, UH)
        assert linux.stamp_problems(linux.stamp(lane_st(gh='9' * 16)), HEAD, GH, UH)   # another translation
        c = json.load(open(T + '/config.json')); c['linux_rgen'] = T + '/lx'; put('config.json', json.dumps(c)); kit._cfg = None   # L20.2: the renderer must be the tree's
        assert any('not built from this tree' in x for x in linux.stamp_problems(linux.stamp(lane_st() + 'renderer linux_p_l4\n'), HEAD, GH, UH))
        assert not linux.stamp_problems(linux.stamp(lane_st() + 'renderer tree_ab\n'), HEAD, GH, UH)
        assert any('BSP_R4_SRC_ID' in x for x in linux.stamp_problems(linux.stamp(lane_st() + 'renderer tree_ab\nrenderer_id none\nlinked_core_a %s\nlinked_rows_a %s\n' % ('c' * 16, 'b' * 16)), HEAD, GH, UH, linked=True))
        c.pop('linux_rgen'); put('config.json', json.dumps(c)); kit._cfg = None
        case('install before any flight', 'no PASS for package', release.main, ['install', 'L20.1', '--linux', '--note', 'the first Linux build'])
        big['fly_m4'] = 'FAIL'; case('a flight fails', 'NOT passed: m4', lambda: release.main(['fly', 'L20.1', '--linux']) and kit.refuse('NOT passed: m4'))
        big['fly_m4'] = 'PASS'; case('fly again: only m4 is missing', None, release.main, ['fly', 'L20.1', '--linux'])
        assert [r['kind'] for r in kit.State('L20.1')['flights']][-1] == 'm4' and len(kit.State('L20.1')['flights']) == 12, [r['kind'] for r in kit.State('L20.1')['flights']]
        big['pc_data'] = 'f' * 16; big['fly_m1'] = 'FAIL'; case('pctest has other game data: its flights fail', 'NOT passed', lambda: release.main(['fly', 'L20.1', '--linux', '--again']) and kit.refuse('NOT passed'))
        assert all(r['verdict'] == 'FAIL' for r in kit.State('L20.1')['flights'][-10:] if r['kind'].startswith('pc_') and r['kind'] != 'pc_rtflicker')   # (the flicker gate flies on its own game data)
        for bad in ('b' * 64 + '  x/MANIFEST.tsv\nPKG PASS (10 files)\n', ID + '  x/MANIFEST.tsv\nFAIL bin/bsp_native: DAMAGED\nPKG FAIL (1)\n', ''):   # pctest's bad RAM: another manifest, a damaged file, no answer
            big['pc_copy'] = bad; case('pctest got a damaged copy: its flights do not count', 'NOT passed', lambda: release.main(['fly', 'L20.1', '--linux', '--again']) and kit.refuse('NOT passed'))
        big.pop('pc_copy')
        big['rtflicker'] = 'FAIL: rt (rock 0.340 > 0.057)'; case('ray-traced shadows flicker', 'NOT passed', lambda: release.main(['fly', 'L20.1', '--linux', '--again']) and kit.refuse('NOT passed'))
        assert [r['verdict'] for r in kit.State('L20.1')['flights'] if r['kind'] == 'pc_rtflicker'][-1] == 'FAIL'; big['rtflicker'] = 'PASS'
        big.pop('pc_data'); big.pop('fly_m1'); case('fly again after the sync', None, release.main, ['fly', 'L20.1', '--linux'])
        big['data'] = 'e' * 16; case('other game data: the flights count no more', 'no PASS for package', release.main, ['install', 'L20.1', '--linux', '--note', 'the first Linux build'])
        big['data'] = 'd' * 16
        assert linux.grade_selftest('FAIL lib/x.so: GLIBC_2.38\nBSP SELFTEST FAIL (1 problem)')[0] == 'FAIL'
        assert linux.grade_selftest('OK a\nFAIL SDL2 (apt: libsdl2-2.0-0): MISSING\nBSP SELFTEST FAIL (1 problem)')[0] == 'PASS'
        assert linux.grade_rtflicker('RT FLICKER GAME PASS\nRT FLICKER GAME PLANT CAUGHT (x)')[0] == 'PASS'
        for t in ('RT FLICKER GAME FAIL: rt (rock 0.340 > 0.057)\nRT FLICKER GAME PLANT CAUGHT (x)', 'RT FLICKER GAME PASS\nRT FLICKER GAME PLANT MISSED (x)', 'RT FLICKER GAME PASS', 'ssh: timed out', ''): assert linux.grade_rtflicker(t)[0] == 'FAIL', t
        case('install without a note', 'note', release.main, ['install', 'L20.1', '--linux'])
        case('install L20.1', None, release.main, ['install', 'L20.1', '--linux', '--note', 'the first Linux build'])
        assert big['current'] == 'L20.1'
        S = kit.State('L20.1'); S.pop('install'); S.save()   # as if the record were lost: big still says L20.1 is there
        case('install L20.1 twice', 'never installed twice', release.main, ['install', 'L20.1', '--linux', '--note', 'again the first build'])
        n0 = big['lane_builds']; case('build L20.2', None, release.main, ['build', 'L20.2', '--linux']); assert big['lane_builds'] == n0   # same tree: the lane is kept
        case('fly L20.2', None, release.main, ['fly', 'L20.2', '--linux'])
        case('install L20.2', None, release.main, ['install', 'L20.2', '--linux', '--note', 'the second Linux build'])
        assert big['current'] == 'L20.2' and big['previous'] == 'L20.1'
        case('rollback L20.2', None, release.main, ['rollback', 'L20.2', '--linux']); assert big['current'] == 'L20.1'
    finally: kit.run = run0


if __name__ == '__main__':
    try:
        setting()
        for t in (test_judge, test_texts, test_stray, test_console) if '--quick' in sys.argv else (test_judge, test_stray, test_console, test_texts, test_web, test_snapshot, test_bundle, test_scripted, test_gate, test_release, test_build_guards, test_data, test_linux): t()
    finally: shutil.rmtree(T, ignore_errors=True)
    print('test_release: %d cases, %s' % (COUNT, 'all as they must be' if not FAIL else '%d WRONG: %s' % (len(FAIL), '; '.join(FAIL)))); sys.exit(bool(FAIL))

