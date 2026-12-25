"""variant.py - a test package of the helm checks from a player package (never shipped, never installed).
  python -B tools/helm/variant.py PKGDIR OUTDIR "law=1;look=1;trace=1;..." [PLAN] [GAME]
Copies PKGDIR/BSP64 to OUTDIR/BSP64, sets the [helm] keys in bin\\bsp_ultra.ini (own/ai/helm_law.cpp reads them once at the start) and, with
PLAN (turns | island | sweep), puts (with $HT_LUA in front of the harness, if set) user\\scripts\\global\\smartweapons.lua = GAME's own (default C:/BSP/BSP_Source/out/game) + HT_PLAN + tools/helm/helmtest.lua
into the package's user folder (the data overlay of the flights). Prints the folder."""
import os, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))


def set_keys(ini, keys):
    text = open(ini, encoding='utf-8', errors='replace').read().replace('\r\n', '\n')
    lines, out, inside, seen = text.split('\n'), [], False, set()
    names = [k.split('=', 1)[0].strip() for k in keys]

    def rest():
        return [k for k, n in zip(keys, names) if n not in seen]
    for line in lines:
        s = line.strip()
        if s.startswith('['):
            if inside:
                out += rest(); seen.update(names)
            inside = s.lower() == '[helm]'
        elif inside and '=' in s and not s.startswith(';'):
            n = s.split('=', 1)[0].strip()
            if n in names: line = keys[names.index(n)]; seen.add(n)
        out.append(line)
    if inside: out += rest(); seen.update(names)
    if not any(l.strip().lower() == '[helm]' for l in lines): out += ['', '[helm]'] + keys
    open(ini, 'w', encoding='utf-8', newline='\r\n').write('\n'.join(out))
    return [l for l in out if l.split('=', 1)[0].strip() in names]


def main(a):
    if len(a) < 3: print(__doc__); return 2
    pkg, out, keys = a[0], a[1], [k.strip() for k in a[2].split(';') if '=' in k]
    plan = a[3] if len(a) > 3 else ''
    game = a[4] if len(a) > 4 else 'C:/BSP/BSP_Source/out/game'
    src = os.path.join(pkg, 'BSP64')
    if not os.path.isfile(os.path.join(src, 'Battlestations Pacific x64.exe')): print('INFRA: no BSP64 in %s' % pkg); return 2
    if os.path.exists(out): shutil.rmtree(out)
    shutil.copytree(src, os.path.join(out, 'BSP64'))
    got = set_keys(os.path.join(out, 'BSP64', 'bin', 'bsp_ultra.ini'), keys)
    if plan:
        sw = os.path.join(game, 'scripts', 'global', 'smartweapons.lua')
        dst = os.path.join(out, 'BSP64', 'user', 'scripts', 'global')
        os.makedirs(dst, exist_ok=True)
        body = open(sw, 'rb').read().rstrip(b'\x00')
        harness = open(os.path.join(HERE, 'helmtest.lua'), 'rb').read()
        with open(os.path.join(dst, 'smartweapons.lua'), 'wb') as f:
            extra = os.environ.get('HT_LUA', '').encode()   # more Lua in front of the harness, e.g. HT_LUA='HT_ROLE = false' (ships only taken from the AI, not given to the player slot)
            f.write(body + b'\r\n-- helm test (tools/helm/variant.py)\r\nHT_PLAN = "' + plan.encode() + b'"\r\n' + (extra + b'\r\n' if extra else b'') + harness)
    # the flight tools copy a package once per content: make this one's content its own
    import hashlib
    h = hashlib.sha256()
    for d, _, fs in sorted(os.walk(os.path.join(out, 'BSP64'))):
        for n in sorted(fs):
            q = os.path.join(d, n); st = os.stat(q); h.update(('%s %d %d\n' % (os.path.relpath(q, out), st.st_size, int(st.st_mtime))).encode())
    for q in (os.path.join(out, 'BSP64', 'bin', 'bsp_ultra.ini'), os.path.join(out, 'BSP64', 'user', 'scripts', 'global', 'smartweapons.lua')):
        if os.path.exists(q): h.update(open(q, 'rb').read())
    with open(os.path.join(out, 'SHA256.txt'), 'w') as f: f.write('helm variant %s %s\n' % (h.hexdigest(), plan))
    print('variant %s: %s plan %s' % (out, got, plan or '-'))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
