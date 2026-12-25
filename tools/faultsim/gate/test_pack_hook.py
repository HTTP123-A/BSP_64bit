"""test_pack_hook.py : proves the pack_player.py -> gate_on_pack.py hook (fault-sim bar criterion 1, 18.12 faultsim2): a package starts the gate detached;
a bad package (PLAYERCHECK fail) does not; FAULTSIM_GATE=0 writes SKIPPED; a tree without the gate tool writes NO-GATE-TOOL (never silent). Runs in a temp dir, starts nothing real."""
import re, os, sys, subprocess, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(HERE, '..', '..', 'build', 'pack_player.py'), encoding='utf-8').read()
fn = re.search(r"def gate_on_pack\(bad\):.*?\n\n\ndef main", src, re.S).group(0)[:-len("\n\ndef main")]
t = tempfile.mkdtemp(); os.makedirs(t + '/tools/faultsim/gate'); os.makedirs(t + '/out/pkg')
open(t + '/tools/faultsim/gate/gate_on_pack.py', 'w').write("import sys,time;time.sleep(0.2);open(sys.argv[sys.argv.index('--out')+1]+'/ran.txt','w').write('ran')")
import types; fake = types.ModuleType('bigplay'); now_ = ['free']; asked = []   # 25.12: the play guard of big, planted answers
fake.refusal = lambda what: asked.append(what) or (None if now_[0] == 'free' else '%s refused: the owner plays on big (%s).' % (what, now_[0])); sys.modules['bigplay'] = fake
g = dict(os=os, sys=sys, subprocess=subprocess, REPO=t, OUT=t + '/out/pkg', LABEL='B10.TEST'); exec(fn, g)
g['gate_on_pack']([]); time.sleep(2); assert os.path.exists(t + '/out/pkg/ran.txt'), 'the hook did not start the gate'
os.remove(t + '/out/pkg/ran.txt'); assert asked, 'the old gate must ask the play guard'
for now_[0] in ('playing', 'unknown'):                                       # planted: the owner plays, big gives no answer
    g['gate_on_pack']([]); time.sleep(1); assert not os.path.exists(t + '/out/pkg/ran.txt'), 'the gate started while big is ' + now_[0]
    assert open(t + '/out/pkg/FAULTSIM_GATE.txt').read().startswith('INFRA NOT RUN') and now_[0] in open(t + '/out/pkg/FAULTSIM_GATE.txt').read()
open(t + '/tools/faultsim/gate/judge_host.py', 'w').write(''); asked.clear(); g['gate_on_pack']([]); time.sleep(2); assert os.path.exists(t + '/out/pkg/ran.txt') and not asked, 'the gate that judges on the A40 starts also while he plays'
os.remove(t + '/tools/faultsim/gate/judge_host.py'); now_[0] = 'free'
os.remove(t + '/out/pkg/ran.txt'); g['gate_on_pack'](['PLAYERCHECK bad']); time.sleep(1); assert not os.path.exists(t + '/out/pkg/ran.txt'), 'a bad package must not gate'
os.environ['FAULTSIM_GATE'] = '0'; g['gate_on_pack']([]); assert open(t + '/out/pkg/FAULTSIM_GATE.txt').read().startswith('SKIPPED')
del os.environ['FAULTSIM_GATE']; os.remove(t + '/tools/faultsim/gate/gate_on_pack.py'); g['gate_on_pack']([]); assert open(t + '/out/pkg/FAULTSIM_GATE.txt').read().startswith('NO-GATE-TOOL')
print('test_pack_hook ok')
