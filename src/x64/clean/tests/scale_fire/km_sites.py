# km_sites.py - the places in the game's Lua scripts that turn machine metres into km or miles for a text (dist / 1000 and the like).
# With [scale_fire] shown_metres_per_km=500 the HUD and the map show shown km (machine metres / 500); these script texts still divide by
# 1000 until the owner of the mission scripts changes them (data, not C++). Lists them; edits nothing.
#   python -B src/x64/clean/tests/scale_fire/km_sites.py [assets folder]  ->  km_sites.tsv beside this file
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..', '..'))
def assets():
    for a in sys.argv[1:] + [os.environ.get('BSP_ASSETS', ''), os.path.join(REPO, 'assets'), r'C:\BSP\BSP_Source\assets']:
        if a and os.path.isdir(os.path.join(a, 'scripts')): return a
    sys.exit('km_sites: no assets folder with scripts (give it as the argument)')
SITE = re.compile(r'/\s*(1000|1852|1609)(?:\.0*)?\b')
def main():
    root = os.path.join(assets(), 'scripts'); rows = []
    for d, _, files in os.walk(root):
        for f in sorted(files):
            if not f.endswith('.lua'): continue
            p = os.path.join(d, f)
            for n, line in enumerate(open(p, encoding='latin1'), 1):
                code = line.split('--')[0]
                if SITE.search(code): rows.append((os.path.relpath(p, root).replace('\\', '/'), n, SITE.search(code).group(1)))
    out = os.path.join(HERE, 'km_sites.tsv')
    open(out, 'w', encoding='utf-8', newline='\n').write('# file\tline\tdivisor   (km_sites.py; no game text is kept here: divide by 500 / 926 for shown km / nmi when the scale plan is installed)\n' + ''.join('%s\t%d\t%s\n' % r for r in rows))
    print('km_sites: %d places in %d files -> %s' % (len(rows), len({r[0] for r in rows}), out))
if __name__ == '__main__':
    main()
