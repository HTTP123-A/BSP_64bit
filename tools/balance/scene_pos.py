"""scene_pos.py SCENE.scn [NAME ..] - where the units of a scene stand (x east, z north, metres), hidden ones marked H. For planning a start."""
import re, sys
ENT = re.compile(r'(?m)^[ \t]*entity\s+"([^"]*)"\s*\((\w+)\)')
KINDS = ('AirField', 'NavPoint', 'LandFort', 'ExitZone')


def units(text):
    e = ENT.split(text)
    for name, kind, body in zip(e[1::3], e[2::3], e[3::3]):
        if kind.endswith('Gen') or kind in KINDS or kind == 'Path':
            f = re.search(r'localframe\s+([^;]*);', body); n = [float(x) for x in f[1].split()] if f else []
            if len(n) < 15: continue
            cls = re.search(r'\bType\s*=\s*E\s+ShipClasses\s*:\s*"?([^";\n]+)', body) or re.search(r'\bType\s*=\s*E\s+\w+\s*:\s*"?([^";\n]+)', body)
            party = re.search(r'\bParty\s*=\s*E\s+Party\s*:\s*(\w+)', body)
            yield dict(name=name, kind=kind, cls=cls[1].strip() if cls else '', party=party[1] if party else '', x=n[12], y=n[13], z=n[14], hidden=bool(re.search(r'\bHidden\s*=\s*B\s*true', body)), body=body)


if __name__ == '__main__':
    for u in units(open(sys.argv[1], encoding='latin-1').read()):
        if (u['name'] in sys.argv[2:]) if sys.argv[2:] else u['kind'] != 'Path': print('%-30s %-16s %-9s %-16s %9.0f %7.0f %9.0f %s' % (u['name'], u['kind'], u['party'], u['cls'], u['x'], u['y'], u['z'], 'H' if u['hidden'] else ''))
