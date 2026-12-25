"""linux.py - the Linux release lane of release.py (owner 22.12: Linux releases first, Windows follows). N = L20.1, L20.1b ...

  release.py build L20.x --linux      the linux tree (local.json.release "linux_tree", must contain every branch of "linux_bases", default b20rel and
                                      linux_m1, nothing uncommitted) is built on big: boot (bsp_boot_rows with renderer, test driver, input script) on the
                                      lane's core / rows, DXVK 3.2.1 + the BSP patches (RT, NVX: m7_dxvk_check.sh, frame hash + plants), then the
                                      m7 package (tools/linux_pkg: verify, GLIBC <= 2.35, THIRD_PARTY_NOTICES + notices check), frozen as
                                      <lane>/release/N on big. The package id = sha256 of its MANIFEST.tsv (every file's hash).
                                      The lane's core / rows must be the tree's: lane_build.sh rebuilds them when <lane>/lane_stamp.txt names another tree,
                                      translation ("linux_gen") or guest ("linux_guest"); a package whose BUILD.txt is not this tree's, or was
                                      linked with other core / rows, is refused.
  release.py fly L20.x --linux        on big, through the frozen package's bsp.sh only, hidden (Xvfb, 3080 off screen, SDL audio dummy), game folder "linux_game" (home-relative on big): m1 (main
                                      menu), m5 (IJN11 60 s), m3 (input scenario), m4 (sound on without a sound card); then the package's selftest
                                      on pctest (Ubuntu 22.04) and the same four flights there (pc_m1 .. pc_m4, RTX 2080 Ti, its copy of the game folder), and pc_rtflicker = the ray-traced shadow flicker gate there (renderer/rt_vk/rt_flicker_game.sh: ships at rest, RT Low / Medium / High no more flicker than RT off, plant). Flies only what has no PASS for this package on the present game data id.
  release.py install L20.x --linux --note "..."   copies the frozen package to ~/bsp_release/N on big, verify there, `current` -> N, `previous` ->
                                      the one before (rollback: release.py rollback L20.x --linux). Never touches the game data.
  release.py status L20.x --linux
Same rules as the Windows lane: a name is never reused (a frozen or installed N is never written over), a stopped command goes on where it
stopped (<tree>/out/release/N.json), flights count only for this package on this game data (data id = hash of the game folder's file list,
sizes and times on big), --dry checks without building, flying or installing. Nothing is ever pushed.
While the owner plays the game on big's desktop (tools/build/bigplay.py: big's playing_linux.py, no clean answer = playing) build, fly, install
and rollback refuse (--dry: REFUSED and exit 1)."""
import json, os, re, time
import kit
from kit import cfg, refuse

KINDS = ('m1', 'm5', 'm3', 'm4', 'look', 'pctest', 'pc_m1', 'pc_m5', 'pc_m3', 'pc_m4', 'pc_rtflicker')   # pc_*: the same flights on pctest (Ubuntu 22.04, RTX 2080 Ti)
FLY_FILES = 'rel_fly.sh m5_check.py m3_check.py m3_scenario.txt m4_meter.txt m4_check.py'
NAME = re.compile(r'L\d+\.\d+[a-z]?\w*')


def conf(k, d): return cfg().get(k, d)
def tree(): return conf('linux_tree', 'C:/BSP/w/lxm1')
def lane(): return conf('linux_lane', 'lxm1')
def boot(): return tree() + '/src/x64/clean/linux/boot'
def frozen(n): return 'bsp_ci/agents/%s/release/%s' % (lane(), n)    # on big, under the home folder
def game_big(): return conf('linux_game', 'bsp_ci/game_data_b20')     # the game folder the flights read on big (home-relative; ours, not the owner's)
def gen_dir(): return conf('linux_gen', '')      # the translation of the tree's Windows build (out/core_*/game_core/gen): the lane's core is made from it
def guest(): return conf('linux_guest', '')      # bsp_guest.exe of the tree's Windows build
def rgen(): return conf('linux_rgen', '')        # L20.2: obj/renderer/gen (fxc headers) of the tree's Windows build: the renderer is built from the tree too


def tree_ids():
    """(gen hash, guest hash) of this tree's translation and guest, as lane_build.sh computes them"""
    import hashlib
    g, u = gen_dir(), guest()
    if not g or not os.path.isdir(g): refuse('local.json.release "linux_gen" must name the translation of the tree\'s Windows build (out/core_*/game_core/gen): %r' % g)
    if not u or not os.path.isfile(u): refuse('local.json.release "linux_guest" must name bsp_guest.exe of the tree\'s Windows build: %r' % u)
    h = hashlib.sha256()
    for f in sorted(os.listdir(g)):
        with open(os.path.join(g, f), 'rb') as fh: h.update(fh.read())
    with open(u, 'rb') as fh: uh = hashlib.sha256(fh.read()).hexdigest()[:16]
    return h.hexdigest()[:16], uh


def stamp(text):
    return dict(l.split(None, 1) for l in text.splitlines() if len(l.split(None, 1)) == 2)


def stamp_problems(st, head, gh, uh, now=None, linked=False):
    """what is wrong with a lane stamp / package BUILD.txt for this tree: other tree, translation, guest; core / rows changed since (now = sha16 on big)"""
    p = []
    if st.get('tree') != head: p.append('tree %s, not this tree %s' % ((st.get('tree') or 'none')[:9], head[:9]))
    if st.get('gen') != gh: p.append('translation %s, not this tree\'s %s' % (st.get('gen'), gh))
    if st.get('guest') != uh: p.append('guest %s, not this tree\'s %s' % (st.get('guest'), uh))
    if rgen() and not (st.get('renderer') or '').startswith('tree_'): p.append('renderer %s, not built from this tree (linux_rgen is set)' % (st.get('renderer') or 'unknown'))
    if rgen() and linked and (st.get('renderer_id') or 'none') == 'none': p.append('the program carries no renderer source id (BSP_R4_SRC_ID): its renderer is not this tree\'s')
    for k in ('core_a', 'rows_a'):
        if not st.get(k): p.append('no %s hash' % k)
        elif now and now.get(k) and now[k] != st[k]: p.append('%s is %s on big now, %s when the lane was built' % (k, now[k], st[k]))
        elif linked and st.get('linked_' + k) != st[k]: p.append('the program was linked with %s %s, the lane built %s' % (k, st.get('linked_' + k), st[k]))
    return p


def lane_now():
    """the lane's stamp and the present hashes of its core.a / rows.a on big"""
    rc, out = ssh('cd bsp_ci/agents/%s && cat lane_stamp.txt 2>/dev/null; echo ==; echo core_a $(sha256sum core/core.a 2>/dev/null | cut -c1-16); echo rows_a $(sha256sum rows/rows.a 2>/dev/null | cut -c1-16)' % lane())
    a, _, b = out.partition('==\n'); return stamp(a), stamp(b)


def host():
    """big's ssh address as ub.sh names it (T=...)"""
    t = open(cfg('mod') + '/tools/autotest/ub.sh', encoding='utf-8').read(); m = re.search(r'^T=([^;\s]+)', t, re.M)
    if not m: refuse('ub.sh names no host (T=)')
    return m[1]


def ssh(cmd):
    """one command on big (bash -lc); (exit code, text)"""
    r = kit.run(['ssh', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=15', host(), cmd]); return r.returncode, r.stdout or ''


def lane_run(cmd):
    """a command in x64/ of the lane on big, the linux tree's sources staged first (m1_run.sh), hidden"""
    r = kit.run([kit.bash(), boot() + '/m1_run.sh', 'export LB_NAME=%s BSP_GAME_DIR=$HOME/%s; %s' % (lane(), game_big(), cmd)], env={'LB_NAME': lane(), 'M1_EXTRA': 'd3d9 test renderer/linux/dxvk_bsp'}); return r.returncode, r.stdout or ''


def owner_free(a, what):
    """23.12: nothing starts on big while the owner plays the game on its desktop (tools/build/bigplay.py asks big's playing_linux.py; no clean
    answer counts as playing). True = go on; with --dry the refusal is printed and False returned, else refused"""
    import sys
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'build')); import bigplay
    why = bigplay.refusal(what)
    if not why: return True
    if a.dry: print('REFUSED, ' + why); return False
    refuse(why + ' Nothing was started on big; run it again when the play has ended.')


def lgit(*a, ok=False): return kit.git(*a, cwd=tree(), ok=ok)


def check_tree():
    bad = []; head = lgit('rev-parse', 'HEAD')
    d = lgit('status', '--porcelain', '--untracked-files=no')
    if d: bad.append('changes that are not committed in %s:\n    %s' % (tree(), '\n    '.join(d.split('\n')[:6])))
    for b in conf('linux_bases', ['b20rel', 'linux_m1']):
        if lgit('merge-base', '--is-ancestor', b, 'HEAD', ok=True).returncode: bad.append('HEAD does not contain %s: the Linux release is the merge of %s' % (b, ' + '.join(conf('linux_bases', ['b20rel', 'linux_m1']))))
    return head, lgit('branch', '--show-current'), bad


def build(a):
    if not owner_free(a, 'release.py build %s --linux' % a.n): return 1
    n = a.n; S = kit.State(n, a.dry); D = S.setdefault('steps', {}); S['lane'] = 'linux'
    head, branch, bad = check_tree(); print('linux tree %s at %s (%s), lane %s on big' % (tree(), head[:9], branch or 'no branch', lane()))
    if D.get('tree') and D['tree'] != head: bad.append('the branch moved from %s to %s since this build began: a new name' % (D['tree'][:9], head[:9]))
    if not D.get('freeze'):
        rc, out = ssh('test -e %s && echo EXISTS; test -e bsp_release/%s && echo INSTALLED' % (frozen(n), n))
        if 'EXISTS' in out or 'INSTALLED' in out: bad.append('%s exists on big already and is not from this command: choose a new name, nothing is written over' % n)
    if bad:
        if a.dry: print('REFUSED, a real build would stop here:\n  ' + '\n  '.join(bad)); return 1
        refuse('\n  '.join(bad))
    gh, uh = tree_ids()
    left = [s for s in ('tree', 'lane', 'pack', 'freeze') if not D.get(s)]; print('translation %s, guest %s; to do: %s' % (gh, uh, ' '.join(left) or 'nothing'))
    if a.dry: print('DRY: nothing built'); return 0
    for s in left:
        print('%s %s' % (time.strftime('%H:%M:%S'), s), flush=True)
        if s == 'tree': v = head
        elif s == 'lane':   # the lane's core / rows must be this tree's: rebuilt (lane_build.sh) when the stamp names another tree, translation or guest
            st, now = lane_now(); why = stamp_problems(st, head, gh, uh, now)
            if why:
                print('  the lane is not this tree\'s (%s): lane_build.sh' % '; '.join(why), flush=True)
                r = kit.run([kit.bash(), boot() + '/lane_build.sh'], env={'LB_NAME': lane(), 'LB_GEN': gen_dir(), 'LB_GUEST': guest(), 'LB_GAME': conf('linux_game_pc', cfg('game')), 'LB_RGEN': rgen()})
                t = r.stdout or ''; open('%s/out/release/%s_lane.log' % (cfg('tree'), n), 'w', encoding='utf-8').write(t)
                if r.returncode or 'LANE BUILT' not in t: refuse('the lane could not be built for this tree: ' + t.strip()[-600:])
                st, now = lane_now(); why = stamp_problems(st, head, gh, uh, now)
                if why: refuse('the lane was built but its stamp does not match this tree: ' + '; '.join(why))
            else: print('  the lane is this tree\'s already (core %s, rows %s)' % (st['core_a'], st['rows_a']))
            v = {'core_a': st['core_a'], 'rows_a': st['rows_a'], 'gen': gh, 'guest': uh}
        elif s == 'pack':
            r = kit.run([kit.bash(), boot() + '/m7_pack.sh', 'build'], env={'LB_NAME': lane()}); t = r.stdout or ''
            open('%s/out/release/%s_pack.log' % (cfg('tree'), n), 'w', encoding='utf-8').write(t)
            if r.returncode or 'PKG PASS' not in t or 'M7 BUILD FAILED' in t: refuse('the package did not build or verify: ' + t.strip()[-600:])
            rc, d = lane_run('bash clean/linux/boot/m7_dxvk_check.sh')   # the patched DXVK: stock frame without its variables, RT / NVX with them, plants
            open('%s/out/release/%s_dxvk.log' % (cfg('tree'), n), 'w', encoding='utf-8').write(d)
            if 'DXVK_BSP PASS' not in d or d.count('DXVK_BSP PLANT CAUGHT') < 2: refuse('the package\'s DXVK check: ' + d.strip()[-400:])
            rc, b = ssh('cat bsp_ci/agents/%s/pkg/BUILD.txt 2>/dev/null' % lane()); st, now = stamp(b), lane_now()[1]
            why = stamp_problems(st, head, gh, uh, now, linked=True) if b.strip() else ['the package has no BUILD.txt (lane_stamp.txt missing when it was linked)']
            if why: refuse('the package is not this tree\'s game (BUILD.txt): ' + '; '.join(why))
            v = re.findall(r'PKG PASS \(([^)]*)\)', t)[-1]
        else:
            rc, out = ssh('set -e; L=bsp_ci/agents/%s; test ! -e %s; mkdir -p $L/release; cp -a $L/pkg %s.part; python3 -B %s.part/check/bsppkg.py verify %s.part | tail -1; '
                          'mv %s.part %s; sha256sum %s/MANIFEST.tsv | cut -c1-64; sha256sum $L/core/core.a $L/rows/rows.a | cut -c1-16' % ((lane(),) + (frozen(n),) * 7))
            m = re.search(r'\b([0-9a-f]{64})\b', out)
            if rc or 'PKG PASS' not in out or not m: refuse('freeze on big: ' + out.strip()[-400:])
            cr = re.findall(r'\b([0-9a-f]{16})\b', out)[-2:]
            if cr != [D['lane']['core_a'], D['lane']['rows_a']]: refuse('the lane\'s core / rows changed while %s was frozen (%s, built %s %s): build again' % (n, cr, D['lane']['core_a'], D['lane']['rows_a']))
            v = {'id': m[1], 'core_rows': cr, 'at': frozen(n)}
        D[s] = v; S.save()
    print('package %s frozen on big (%s), id %s. Next: release.py fly %s --linux' % (n, D['freeze']['at'], D['freeze']['id'][:12], n))
    kit.status('release.py: Linux package %s built from %s, id %s' % (n, head[:9], D['freeze']['id'][:12])); return 0


def meant(n):
    S = kit.State(n, True); f = S.get('steps', {}).get('freeze')
    if not f: refuse('no Linux package %s built by release.py: release.py build %s --linux' % (n, n))
    rc, out = ssh('sha256sum %s/MANIFEST.tsv | cut -c1-64; python3 -B %s/check/bsppkg.py verify %s | tail -1' % ((frozen(n),) * 3))
    if rc or f['id'] not in out or 'PKG PASS' not in out: refuse('the frozen package %s on big is not the one release.py built (or does not verify): %s' % (n, out.strip()[-200:]))
    return f['id']


def copy_problem(n, pkg):
    """'' or why pctest's copy of package n is not the package (lxverify 24.12: pctest has bad RAM; a manifest that travelled along proves nothing, so the
    id is the one `freeze` recorded; bsppkg.py verify reads every file)"""
    rc, out = ssh('ssh -o BatchMode=yes pctest "sha256sum bsp_release_test/%s/MANIFEST.tsv; python3 -B bsp_release_test/%s/check/bsppkg.py verify bsp_release_test/%s"' % (n, n, n))
    if pkg in out and 'PKG PASS' in out: return ''
    return 'pctest\'s copy is not the package %s (damaged, or not readable): %s' % (pkg[:12], ' | '.join([x for x in out.split('\n') if x.startswith('FAIL')][:3]) or out.strip()[-150:])


def data_id():
    rc, out = lane_run('bash clean/linux/boot/rel_fly.sh /dev/null /tmp/bsp_rel_data data'); m = re.search(r'DATA ([0-9a-f]{16})', out)
    if not m: refuse('the game data id on big could not be read: ' + out.strip()[-200:])
    return m[1]


def missing(S, pkg, data):
    last = {}
    for r in S.get('flights', []):
        if r['pkg'] == pkg and r['data'] == data: last[r['kind']] = r['verdict']
    return [k for k in KINDS if last.get(k) != 'PASS']


def grade_selftest(text):
    """pctest's selftest: the package's own lines must be OK; a system library that is missing there is the machine's (apt), not the package's"""
    fails = [l for l in text.splitlines() if l.startswith('FAIL')]
    own = [l for l in fails if not re.search(r'\(apt: [^)]*\): MISSING|MISSING \(apt:', l)]
    if 'BSP SELFTEST' not in text: return 'FAIL', 'no selftest verdict: ' + text.strip()[-150:]
    if own: return 'FAIL', own[0][:150]
    return 'PASS', 'package OK on Ubuntu 22.04' + ('; the machine needs: ' + '; '.join(l[5:80] for l in fails) if fails else '')


def rtflicker_run(n):
    """the RT flicker gate on the package pctest already has (pc_* / pctest put it into ~/bsp_release_test/N); ~25 min, its own game data and wait for a free GPU"""
    import subprocess
    e = dict(os.environ, RF_PKG='~/bsp_release_test/' + n); bash = conf('git_bash', 'C:/Program Files/Git/bin/bash.exe')
    r = subprocess.run([bash, tree() + '/src/x64/renderer/rt_vk/rt_flicker_game.sh', 'go', 'ww2', 'rel_' + n, 'base_1', 'base_2', 'base_3', 'rt_1', 'rtq1_1', 'rtq2_1'], env=e, stdin=subprocess.DEVNULL, capture_output=True, text=True, errors='replace', creationflags=0x08000000)
    return r.stdout + r.stderr


def grade_rtflicker(text):
    """PASS only when the verdict is PASS and the planted flicker was caught"""
    v = re.findall(r'^RT FLICKER GAME (PASS|FAIL)(.*)$', text, re.M); p = re.findall(r'^RT FLICKER GAME PLANT (CAUGHT|MISSED)', text, re.M)
    if not v: return 'FAIL', 'no verdict: ' + text.strip()[-150:]
    if p != ['CAUGHT']: return 'FAIL', 'plant ' + (p[0] if p else 'not run')
    return v[-1][0], ('RT flicker gate' + v[-1][1])[:200]


def fly(a):
    if not owner_free(a, 'release.py fly %s --linux' % a.n): return 1
    n = a.n; S = kit.State(n, a.dry); pkg = meant(n); data = data_id(); todo = list(KINDS) if a.again else missing(S, pkg, data)
    print('%s package %s, game data %s, to fly: %s' % (n, pkg[:12], data, ' '.join(todo) or 'nothing, all passed'))
    if a.dry: print('DRY: nothing flown'); return 0

    def keep(k, v, line): S.setdefault('flights', []).append({'kind': k, 'pkg': pkg, 'data': data, 'verdict': v, 'line': line, 'time': kit.stamp()}); S.save(); print('  %s: %s %s' % (k, v, line))
    big = [k for k in todo if k != 'pctest' and not k.startswith('pc_')]
    if big:
        rc, out = lane_run('bash clean/linux/boot/rel_fly.sh $HOME/%s $HOME/bsp_ci/agents/%s/relfly/%s %s' % (frozen(n), lane(), n, ' '.join(big)))
        for k in big:
            m = re.search(r'^FLY %s (?:M\d )?(PASS|FAIL)\b.*$' % k, out, re.M); keep(k, m[1] if m else 'FAIL', m[0][4:].strip() if m else 'no summary line: ' + out.strip()[-150:])
    pc = [k[3:] for k in todo if k.startswith('pc_') and k != 'pc_rtflicker']
    if pc:   # the package and the flight scripts of the tree copied from big to pctest, flown there the same way (its own game folder copy)
        D = 'bsp_release_test'
        rc, out = lane_run('set -e; ssh -o BatchMode=yes pctest "mkdir -p ~/%s/fly/clean/linux/boot"; (cd clean/linux/boot && scp -q %s pctest:%s/fly/clean/linux/boot/); '
                           '(cd $HOME/%s/.. && tar -czf - %s) | ssh -o BatchMode=yes pctest "rm -rf ~/%s/%s && tar -C ~/%s -xzf -"; '
                           'ssh -o BatchMode=yes pctest "cd ~/%s/fly && BSP_GAME_DIR=~/%s bash clean/linux/boot/rel_fly.sh ~/%s/%s ~/%s/relfly_%s %s"'
                           % (D, FLY_FILES, D, frozen(n), n, D, n, D, D, game_big(), D, n, D, n, 'data ' + ' '.join(pc)))
        pd = re.search(r'DATA ([0-9a-f]{16})', out); why = copy_problem(n, pkg)
        for k in pc:
            if why: keep('pc_' + k, 'FAIL', why); continue
            if not pd or pd[1] != data: keep('pc_' + k, 'FAIL', 'pctest\'s game folder %s is not big\'s %s (sync it: rsync -a from big)' % (pd[1] if pd else 'unread', data)); continue
            m = re.search(r'^FLY %s (?:M\d )?(PASS|FAIL)\b.*$' % k, out, re.M); keep('pc_' + k, m[1] if m else 'FAIL', (m[0][4:].strip() if m else 'no summary line: ' + out.strip()[-150:]) + ' (pctest)')
    if 'pctest' in todo:
        rc, out = ssh('cd %s/.. && tar -czf - %s | ssh -o BatchMode=yes pctest "rm -rf ~/bsp_release_test/%s && mkdir -p ~/bsp_release_test && tar -C ~/bsp_release_test -xzf - && '
                      'XDG_DATA_HOME=~/bsp_release_test/state_%s DISPLAY= ~/bsp_release_test/%s/bsp.sh --selftest"' % (frozen(n), n, n, n, n))
        v, line = grade_selftest(out); why = copy_problem(n, pkg); keep('pctest', 'FAIL' if why else v, why or line)
    if 'pc_rtflicker' in todo:
        keep('pc_rtflicker', *grade_rtflicker(rtflicker_run(n)))
    left = missing(S, pkg, data); print('%s: %s' % (n, 'all %d flights PASS' % len(KINDS) if not left else 'NOT passed: ' + ' '.join(left))); return 1 if left else 0


def install(a):
    if not owner_free(a, 'release.py install %s --linux (it moves ~/bsp_release/current under the running game)' % a.n): return 1
    n = a.n; S = kit.State(n, a.dry); D = S.setdefault('install', {}); bad = []; pkg = meant(n); data = data_id()
    if not D.get('copied'):
        m = missing(S, pkg, data)
        if m: bad.append('no PASS for package %s on game data %s: %s -> release.py fly %s --linux' % (pkg[:12], data, ' '.join(m), n))
        rc, out = ssh('test -e bsp_release/%s && echo INSTALLED; readlink bsp_release/current' % n)
        if 'INSTALLED' in out: bad.append('bsp_release/%s exists on big: a name is never installed twice' % n)
    if not a.note or len(a.note) < 10: bad.append('--note "what is new" is missing')
    elif kit.private_hits(a.note): bad.append('the note holds ' + kit.private_hits(a.note)[0][0])
    if bad:
        if a.dry: print('REFUSED, a real installation would stop here:\n  ' + '\n  '.join(bad)); return 1
        refuse('nothing installed:\n  ' + '\n  '.join(bad))
    if a.dry: print('DRY: %s would go to ~/bsp_release/%s on big, current -> %s' % (n, n, n)); return 0
    if not D.get('copied'):
        rc, out = ssh('set -e; mkdir -p bsp_release; cd bsp_release; test ! -e %s; cp -a ~/%s %s.part; echo "%s  %s.part/MANIFEST.tsv" | sha256sum -c --quiet; python3 -B %s.part/check/bsppkg.py verify %s.part; mv %s.part %s; '   # a failed check stops here (set -e; `| tail -1` hid it until `current` had moved)
                      'P=$(readlink current || true); ln -sfn %s current.new; mv -Tf current.new current; [ -n "$P" ] && [ "$P" != %s ] && ln -sfn "$P" previous; '
                      'echo "current $(readlink current) previous $(readlink previous || echo none)"' % ((n, frozen(n), n, pkg) + (n,) * 7))
        if rc or 'PKG PASS' not in out or 'current %s' % n not in out: refuse('INSTALL NOT COMPLETE on big (the previous `current` is kept unless the line below says otherwise): ' + out.strip()[-400:])
        D['copied'] = kit.stamp(); D['line'] = out.strip().split('\n')[-1]; D['note'] = a.note; S.save(); print(D['line'])
    if 'handoff' not in D:
        f = max(__import__('glob').glob(cfg('handoff')), key=os.path.getmtime)
        open(f, 'a', encoding='utf-8').write('\n- %s INSTALLED Linux %s on big (~/bsp_release/%s, package %s), %s. %s\n' % (kit.stamp(), n, n, pkg[:12], D['line'], a.note))
        D['handoff'] = f; S.save(); kit.status('INSTALLED Linux %s on big (package %s)' % (n, pkg[:12]))
    print('done. Start: ~/bsp_release/current/bsp.sh (M8_HOWTO.md). The page: web.py news "CÀI %s (Linux): ..."' % n); return 0


def rollback(a):
    """current -> previous (the package before), current's target kept as it is"""
    if not owner_free(a, 'release.py rollback %s --linux (it moves ~/bsp_release/current under the running game)' % a.n): return 1
    S = kit.State(a.n, a.dry)
    if not S.get('install', {}).get('copied'): refuse('%s was not installed by release.py' % a.n)
    if a.dry: print('DRY: current would go back to previous'); return 0
    rc, out = ssh('set -e; cd bsp_release; P=$(readlink previous); C=$(readlink current); test -n "$P"; ln -sfn "$P" current.new; mv -Tf current.new current; ln -sfn "$C" previous; echo "current $(readlink current) previous $(readlink previous)"')
    if rc: refuse('rollback on big: ' + out.strip()[-200:])
    S['install']['rolled_back'] = kit.stamp(); S.save(); print(out.strip()); kit.status('Linux rollback on big: ' + out.strip()); return 0


def show(a):
    S = kit.State(a.n, True); print('build: %s' % (S.get('steps') or 'not by this command'))
    for r in S.get('flights', []): print('%s %s %s (package %s, data %s)' % (r['kind'], r['verdict'], r['line'], r['pkg'][:12], r['data']))
    print('install: %s' % (S.get('install') or 'no')); return 0


def main(a):
    if not NAME.fullmatch(a.n): refuse('a Linux release is named as L20.1 or L20.1b')
    if a.data: refuse('--data is not in the Linux lane yet: game data stays the player\'s folder')
    return {'build': build, 'fly': fly, 'install': install, 'status': show, 'rollback': rollback}[a.cmd](a)
