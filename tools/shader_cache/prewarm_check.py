"""prewarm_check.py DUMP_OUT PROGRAM - every shader a draw can ask for is made before play (shader_prewarm.inl, shader_prewarm_check.inl). No device, no window, no game.
DUMP_OUT = dump.py's OUT (analysis/, cache/); PROGRAM = r4test.exe of this tree (Windows) or sweep_linux (linux_sweep.sh). A real prewarm on its threads for 5 sets of
options, and at the same time each shader of the game as a draw asks for it. Then the plants: one shader left off the list, the integer variants left out: both must be found,
by this check and by the line of the session. Last line: PREWARM CHECK PASS | FAIL.
  prewarm_check.py log FILE...   the bsp_r4lib.log of a flight (Windows, Linux): a mission was drawn, all shaders were made before it, none was made in play."""
import os, re, subprocess, sys, tempfile, time


def judge(text):
    """faults of a flight's log; a game that was killed has no last line, but each shader made in play has one of its own at once"""
    bad = ['made in play: ' + x for x in re.findall(r'shader made in play: (.*)', text)] + ['the session says FAIL: ' + x for x in re.findall(r'BSPCHECK shaders_in_play FAIL: (.*)', text)]
    if 'shaders: play begins' not in text:
        bad.append('no "shaders: play begins" line: no mission was drawn, or the renderer has no prewarm')
    return bad + ['cannot be made: ' + x for x in re.findall(r'; ([1-9]\d* cannot be made.*)', text)]


def flight(logs):
    text = '\n'.join(open(f, encoding='utf-8', errors='replace').read() for f in logs); bad = judge(text)
    for x in re.findall(r'(?:shaders: (?:all|play begins)|BSPCHECK shaders_in_play).*', text) + ['  ' + b for b in bad]:
        print(x)
    print('SHADERS IN PLAY %s' % ('FAIL (%d)' % len(bad) if bad else 'PASS')); return 1 if bad else 0


def go(out, exe, plant=''):
    log = os.path.join(tempfile.mkdtemp(prefix='prewarm_'), 'check.log')
    env = dict(os.environ, BSP_SHADER_CACHE='read', BSP_SHADER_CACHE_DIR=os.path.join(out, 'cache'), BSP_SHADER_PREWARM_CHECK='1', BSP_SHADER_PREWARM_PLANT=plant); env.pop('BSP_SHADER_NEED', None); t = time.time()
    r = subprocess.run([exe] + (['--shader-dump'] if exe.endswith('.exe') else []) + [os.path.join(out, 'analysis'), log], env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=600,
                       creationflags=0x4000 | 0x08000000 if os.name == 'nt' else 0)
    said = open(log, encoding='utf-8', errors='replace').read().splitlines() if os.path.exists(log) else []
    try:
        os.remove(log); os.rmdir(os.path.dirname(log))
    except OSError:
        pass
    return r.returncode, [ln.split('] ', 1)[-1] for ln in said if 'prewarm check:' in ln or 'SHADER PREWARM' in ln or 'BSPCHECK shaders_in_play' in ln], time.time() - t


def main(a):
    if a[:1] == ['log'] and len(a) > 1:
        return flight(a[1:])
    if len(a) != 2:
        print(__doc__); return 2
    out, exe = os.path.abspath(a[0]), os.path.abspath(a[1])
    code, said, s = go(out, exe); print('\n'.join(x for x in said if 'prewarm check' in x)); sets = sum(x.endswith('-> ok') for x in said)
    ok = code == 0 and sets == 5 and 'SHADER PREWARM PASS' in said; print('the tree as it is: exit %d, %d of 5 sets, %.1f s: %s' % (code, sets, s, 'ok' if ok else 'FAIL'))
    for name, what in (('ocean_vertexsampler0T3.pso', 'one pixel shader not on the list'), ('variants', 'the integer and thin variants not made ahead')):
        code, said, s = go(out, exe, name); hit = code == 1 and 'SHADER PREWARM FAIL' in said; ok = ok and hit
        print('PLANT %s: %s -> %s' % ('CAUGHT' if hit else 'MISSED', what, next((x for x in said if x.endswith('-> FAIL')), said[-1:])))
    good = 'shaders: all 488 ready 2.0 s after the start; 0 cannot be made\nshaders: play begins (frame 9)\nBSPCHECK shaders_in_play ok'
    for name, text in (('a log with a shader made in play', good + '\nshader made in play: x0T3.pso'), ('a log without a prewarm', good.replace('play begins', 'x')), ('a log with a shader that cannot be made', good.replace(' 0 cannot', ' 2 cannot'))):
        hit = bool(judge(text)) and not judge(good); ok = ok and hit; print('PLANT %s: %s' % ('CAUGHT' if hit else 'MISSED', name))
    print('PREWARM CHECK %s' % ('PASS' if ok else 'FAIL')); return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
