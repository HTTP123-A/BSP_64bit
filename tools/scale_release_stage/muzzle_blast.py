"""Stage the muzzle blast overlay into a new directory."""
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)
import math
from pathlib import Path
import re
import struct
import sys

BASE = Path(__file__).resolve().parents[1] / 'sub/fx'
FX = 'scripts/datatables/autoload/zz_shellblast_fx.lua'


def foam():
    # A feathered double crest on a transparent water plane.
    data = bytearray(struct.pack('<BBB9xHHBB', 0, 0, 2, 128, 128, 32, 8))
    for y in range(128):
        for x in range(128):
            a, b = x - 63.5, y - 63.5
            t = math.atan2(a, b)
            r = math.hypot(a, b) + .55 * math.sin(17*t) + .3 * math.cos(31*t)
            alpha = math.exp(-((r-57)/2.4)**2) + .32 * math.exp(-((r-50)/4)**2)
            data.extend((255, 255, 255, min(255, round(250*alpha))))
    return data


def particle(kind, band, count):
    # Keep the stock file grammar and use a single non-looping area emitter.
    ring = kind == 'ring'
    mist = kind == 'mist'
    source = 'suboilslick' if ring else 'subleakbubbles'
    text = (BASE / (source + '.pes')).read_text().split('ParticleEditorEnvironment')[0]
    text = text.split('\n\tEmitter Emitter1 ')[0].rstrip()
    if not ring:
        text += '\n}'
    assert text.count('{') == text.count('}') and text.count('SmartAreaEmitter') == 1
    width = [12, 18, 26, 36, 42][band]
    speed = 0 if ring else width * (.85 if mist else .46)
    size = width if ring else width * (.11 if mist else .20)
    color = (1, 1, 1) if ring or mist else (.59, .53, .45)
    def const(v):
        return '0.0000 Const %.4f' % v
    values = dict(FrameRate=30, MaxEmitters=1, MaxParticles=count, ExtraRadius=width,
                  LODInnerDistance=2500, LODOuterDistance=3000, LODFadeOut=2500,
                  Radius=0 if ring else .6, RadiusAngle=90 if ring else 86,
                  EmittedSpeed=speed, ParticleEmission=count*30, InitialRotation=0,
                  RotationSpeed=0, Color_R=color[0], Color_G=color[1], Color_B=color[2])
    for key, value in values.items():
        text, n = re.subn(r'Param '+key+r' .*', 'Param '+key+' '+const(value), text)
        assert n == 1, key
    text = re.sub(r'Param MaxParticleSize .*', 'Param MaxParticleSize 48.0000', text)
    head, body = text.split('\n\t\tParticle ')
    head = re.sub(r'Param Lifetime .*', 'Param Lifetime '+const(.034), head)
    fields = dict(Texture='muzzle_foam.tga' if ring else 'p_water_0001.dds' if mist else 'p_smoke_small.tga',
                  Lifetime=const(.42 if ring or mist else .60), TerminateAfter=const(.65),
                  Speed=const(1), VerticalSpeed=const(0 if ring else .8),
                  Size='0.0000 Linear 2 0 %.3f 100 %.3f' % (size*.12, size),
                  Alpha='0.0000 Linear 3 0 0 9 %.2f 100 0' % (.82 if ring else .46 if mist else .24))
    for key, value in fields.items():
        body, n = re.subn(r'Param '+key+r' .*', 'Param '+key+' '+value, body)
        assert n == 1, key
    return head+'\n\t\tParticle '+body+'\n'


def stage(out):
    out.mkdir(parents=True, exist_ok=False)
    (out / 'particles').mkdir()
    (out / FX).parent.mkdir(parents=True)
    (out / 'muzzle_foam.tga').write_bytes(foam())
    rows = []
    for number in range(1150, 1160):
        full, band = divmod(number-1150, 5)
        rows += ['Effects[%d] = {' % number, '\t["Name"] = "MuzzleBlast%d",' % number, '\t["Type"] = "Effect",']
        counts = [1, (2+band)*(1+full), (1+band//2)*(1+full)]
        for i, (kind, count) in enumerate(zip(('ring', 'mist', 'smoke'), counts), 1):
            name = 'blast%d_%s.pes' % (number, kind)
            (out / 'particles' / name).write_text(particle(kind, band, count))
            rows.append('\t[%d] = { ["Autostart"] = true, ["Particle"] = "%s", ["Type"] = "Particle", },' % (i, name))
        rows.append('}')
    (out / FX).write_text('\n'.join(rows)+'\n')


if __name__ == '__main__':
    stage(Path(sys.argv[1]))
