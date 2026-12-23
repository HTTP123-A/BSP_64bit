"""classes.py - the plane class limits the attack controller and its simulator use, read from the game's own vehicleclasses.lua
(top-level scalars of each VehicleClass[N] block; nested tables are skipped by brace depth)."""
import json
import re
import sys
from pathlib import Path

LUA = Path('C:/BSP/BSP_Source/out/game/scripts/datatables/autoload/vehicleclasses.lua')
KEYS = ('MaxSpd', 'TravelSpeed', 'StallSpd', 'Accel', 'PitchSpd', 'PitchAccel', 'RollSpd', 'YawSpd', 'TurnCircleRadius', 'TurnRoll',
        'DropAngle', 'BombDelay', 'NegativePitchRatio', 'DragPitchRatio', 'GlideRate', 'AirBrakeDrag', 'HP', 'Mass')


SCALED = ('MaxSpd', 'TravelSpeed', 'StallSpd', 'Accel', 'TurnCircleRadius')     # the plane rescale multiplies these by the factor


def speed_scale():
    """the one map-scale factor of attack_ctl (scale.tsv)"""
    for line in open(Path(__file__).with_name('scale.tsv')):
        if line.startswith('speed_scale\t'):
            return float(line.split('\t')[1])
    raise SystemExit('classes.py: scale.tsv has no speed_scale line')


def read(path=LUA, scale=None):
    """class numbers of vehicleclasses.lua; speeds, acceleration and turn radius x speed_scale (scale.tsv; 1.0 = the file as it is)"""
    f = speed_scale() if scale is None else scale
    out = read_lua(path)
    if f != 1.0:
        for c in out.values():
            for k in SCALED:
                if k in c:
                    c[k] *= f
    return out


def read_lua(path=LUA):
    out, cur, depth = {}, None, 0
    for line in open(path, encoding='latin1'):
        m = re.match(r'VehicleClass\[(\d+)\] = -- (.*)', line)
        if m:
            cur, depth = int(m.group(1)), 0
            out[cur] = {'name': m.group(2).strip()}
            continue
        if cur is None:
            continue
        if depth == 1:
            m = re.match(r'\s*\["(\w+)"\] = (-?[0-9.]+),', line)
            if m and m.group(1) not in out[cur]:
                out[cur][m.group(1)] = float(m.group(2))
        depth += line.count('{') - line.count('}')
    return out


def types(path=LUA):
    """{class number: its Type in vehicleclasses.lua ("DiveBomber", "TorpedoBomber", "LevelBomber", ...)}: the exe's kind of the plane"""
    out, cur, depth = {}, None, 0
    for line in open(path, encoding='latin1'):
        m = re.match(r'VehicleClass\[(\d+)\] = ', line)
        if m:
            cur, depth = int(m.group(1)), 0
            continue
        if cur is None:
            continue
        if depth == 1:
            m = re.match(r'\s*\["Type"\] = "(\w+)",', line)
            if m and cur not in out:
                out[cur] = m.group(1)
        depth += line.count('{') - line.count('}')
    return out


PLANES = {38: 'SB2C', 108: 'SBD', 112: 'TBD', 113: 'TBF', 116: 'B-17', 118: 'B-25', 125: 'PBY', 150: 'A6M', 158: 'D3A', 159: 'D4Y', 162: 'B5N',
          163: 'B6N', 166: 'G3M', 167: 'G4M', 174: 'H6K', 175: 'H8K'}   # 158 D3A = Val, 159 D4Y = Judy

if __name__ == '__main__':
    d = read()
    want = [int(a) for a in sys.argv[1:]] or None
    for k, v in sorted(d.items()):
        if (want and k in want) or (not want and 'PitchSpd' in v and 'MaxSpd' in v and 'DropAngle' in v):
            print(k, v['name'], ' '.join(f'{x}={v[x]:g}' for x in KEYS if x in v))
