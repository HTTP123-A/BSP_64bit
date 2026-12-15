# remote.py - game.play() on a test machine instead of this PC: hidden, with saved pictures, one mission at a time per machine. The runner is clean/tests/lg_run.py of the merged tree
# (stop event, never by force, refuses while somebody uses the machine); only its folder and the name of its start task are changed here.
#   LG  = C:\BSP_test\autotrain        Lap = D:\BSP_test\autotrain  (the third laptop)        only after the people who measure there have said that it is free
import contextlib, io, msvcrt, os, re, shutil, subprocess, sys, threading, time
from common import HIDDEN, OLD_SOURCE, ROOT, Stop, TREE, read
import game

_start = threading.Lock()                                                   # lg_run.py reads its settings from the environment: one start at a time


class Alone:
    """one flight per machine over all programs of this tool (sweep, group tests, gate)"""
    def __init__(self, path):
        self.path = path

    def __enter__(self):
        self.f = open(self.path, 'a+b')
        while True:
            try:
                self.f.seek(0)
                msvcrt.locking(self.f.fileno(), msvcrt.LK_NBLCK, 1)
                return
            except OSError:
                time.sleep(2)

    def __exit__(self, *_):
        self.f.seek(0)
        msvcrt.locking(self.f.fileno(), msvcrt.LK_UNLCK, 1)
        self.f.close()


class Machine:
    def __init__(self, name):
        self.name, self.far_folder, self.one, self.pushed = name, (r'D:' if name == 'Lap' else r'C:') + r'\BSP_test\autotrain', threading.Lock(), None
        path = TREE + '/clean/tests/lg_run.py'
        text = open(path, encoding='utf-8').read()
        for old, new in ((r"r'D:\BSP_test\one64\w'", "r'%s'" % self.far_folder), (r"r'C:\BSP_test\one64\w'", "r'%s'" % self.far_folder), ("T='BSPONE64W'", "T='BSPAUTOTRAIN'"),
                         ("L=C+'\\\\obj\\\\t\\\\'+('lapw' if LAP else 'lgw')", "L=r'%s'" % os.path.join(ROOT, 'obj', 'far', name)),
                         ("if e('TIMES')", "if e('COUNT'): shutil.copy2(e('COUNT'),d+'/boot/count_calls.txt')\n            if e('TIMES')")):
            if text.count(old) != 1:
                raise Stop('lg_run.py has another shape now: ' + old)
            text = text.replace(old, new)
        text = text.replace(r"r'C:\BSP\BSP_Source\config", "r'%s\\config" % OLD_SOURCE)
        self.near = ROOT + '/obj/far/' + name
        os.makedirs(self.near, exist_ok=True)
        self.code = compile(text, path, 'exec')
        self.path = path
        with _start:
            os.environ['MACH'] = name
            self.space = {'__file__': path, '__name__': 'lg_run'}
            exec(self.code, self.space)
        self.ps, self.cp, self.far = self.space['ps'], self.space['cp'], self.space['far']

    def main_part(self, words, **env):
        """the command line of lg_run.py, in this process"""
        with _start:
            for k in ('INI', 'COUNT', 'TIMES', 'D3D', 'SHOW', 'FPS'):
                os.environ.pop(k, None)
            os.environ.update(env, MACH=self.name)
            old, out, sys.argv = sys.argv, io.StringIO(), ['lg_run.py'] + words
            try:
                with contextlib.redirect_stdout(out):
                    exec(self.code, {'__file__': self.path, '__name__': '__main__'})
            finally:
                sys.argv = old
        return out.getvalue()

    def renderer(self, freeze):
        """bsp_r4.dll of the build and its shaders (the shaders go over once, as one archive)"""
        there = self.far_folder + r'\BSP64\bin\renderer'
        have = self.ps(r"New-Item -ItemType Directory -Force '%s' | Out-Null; (Get-ChildItem '%s\analysis' -Recurse -File -EA 0 | Measure-Object).Count" % (there, there)).strip()
        self.cp([freeze + '/bsp_r4.dll'], self.far('BSP64/bin/renderer/bsp_r4.dll'))
        if have != str(sum(len(f) for _, _, f in os.walk(freeze + '/analysis'))):
            pack = shutil.make_archive(self.near + '/analysis', 'zip', freeze, 'analysis')
            self.cp([pack], self.far('analysis.zip'))
            self.ps(r"Expand-Archive '%s\analysis.zip' '%s' -Force" % (self.far_folder, there))

    def play(self, say, label, freeze, switches, mission, seconds, visible=False, speed=2, count=None):
        with self.one, Alone(self.near + '/flight.lock'):
            end = time.time() + 7200
            while self.ps("(Get-Process | ? { $_.Name -match '^(bsp|battlestations|boot|replay)' }).Count").strip() not in ('', '0') and time.time() < end:
                time.sleep(15)                                               # a run of somebody else, or one of ours whose driver was stopped: its files are in use
            if self.pushed != freeze or read(self.near + '/pushed.txt') != freeze:     # another program of this tool may have sent its own build in between
                self.main_part(['push', freeze + '/boot.exe'])
                self.renderer(freeze)
                self.pushed = freeze
                with open(self.near + '/pushed.txt', 'w') as f:
                    f.write(freeze)
            while True:
                stays = self.ps(r"Get-ChildItem '%s\STAYS.txt','%s\one64\*\STAYS.txt' -EA 0 | ForEach-Object { $_.FullName }" % (self.far_folder, os.path.dirname(self.far_folder))).strip()
                if stays:                                                    # a program of somebody's earlier run stayed: nobody starts anything there
                    raise Stop('%s: %s is there, no run; tell the coordinator' % (self.name, stays))
                limit = 300 + seconds * 3
                d3d = r'renderer=2 msaa=4 sync=0 %s shot_every=400 shot_dir=%s\%s' % (game.SETTINGS, self.far_folder, label)
                self.main_part(['go', label, ''], INI=switches, MISSION=mission, PLAY=str(seconds), SPEED=str(speed), END='2', DUMP='40', LIMIT=str(limit), IDLE='300', D3D=d3d, **({'COUNT': count} if count else {}))
                end = time.time() + limit + 300
                state = ''
                while time.time() < end:
                    time.sleep(6)
                    state = self.ps(r"Get-Content '%s\out.txt' -EA 0; Test-Path '%s\done.txt'" % (self.far_folder, self.far_folder))
                    if state.strip().endswith('True'):
                        break
                else:
                    raise Stop('%s: no answer for %s, nothing ended by force: %s' % (self.name, label, state[-300:]))
                if 'STAYS' in state or 'a program of an earlier run stayed' in state:
                    raise Stop('%s: a program stays there, no further run: %s' % (self.name, state[-300:]))
                if 'SOMEBODY USES' in state or 'another game runs' in state:
                    say(self.name, 'is in use, waiting:', state.strip().split('\n')[0][:120])
                    time.sleep(60)
                    continue
                break
            near = ROOT + '/obj/run/' + label
            shutil.rmtree(near, ignore_errors=True)
            os.makedirs(near)
            for f in ('all.txt', 'world.txt', 'engine.log', 'guest64.log', 'boot/calls.txt', 'frame_*.png'):
                subprocess.run([self.space['SCP'], '-q', *self.space['O'], self.far(label + '/' + f), near + '/'], stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN)
            self.ps(r"Remove-Item '%s\%s' -Recurse -Force -EA 0" % (self.far_folder, label) if label.startswith('G') else '1')      # the many flights of group tests keep nothing there
            code = re.search(r'exit (-?\d+) after', state)
            r = game.judge(read(near + '/all.txt'), mission, seconds, label, int(code[1]) if code else None, 'over the limit of %d s' % limit if 'over the limit' in state else '', game.picture_is_black(near, 0), 0)
            r['machine'] = self.name
            return r


_machines = {}


def machine(name='LG'):
    return _machines.setdefault(name, None) or _machines.update({name: Machine(name)}) or _machines[name]


def play(say, label, freeze, switches, mission, seconds, visible=False, speed=2, count=None):
    return machine('LG').play(say, label, freeze, switches, mission, seconds, visible, speed, count)
