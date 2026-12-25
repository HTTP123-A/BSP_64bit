"""pack.py STAGE ID OUT_TAR [--quick] - the newmis files of a stage (files.tsv rows whose layer has 'newmis') as a tar for a Linux flight
(nm3_fly.sh unpacks it into the save overlay over the game data of the same release). --quick: the mission's script is staged again from
tools/newmis/lua (layer.staged_lua: NMT texts -> lockit keys) - a Lua-only change flies without a new 7-minute layer run (new NMT texts then show
their key; the next full layer run makes the records)."""
import io, os, sys, tarfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))


def main():
    st, mid, out = sys.argv[1:4]; quick = '--quick' in sys.argv
    rows = [l.rstrip('\r\n').split('\t') for l in open(os.path.join(st, 'files.tsv'), encoding='utf-8')][1:]
    files = [r[0] for r in rows if len(r) > 1 and 'newmis' in r[1].split('+')]
    sub = None
    if quick:
        import layer as LY, missions as MS
        m = [m for m in MS.MISSIONS if m['id'] == mid][0]
        sub = (LY.lua_rel(m), LY.staged_lua(m, LY.rd(LY.lua_src(m))).encode('latin1'))
    n = 0
    with tarfile.open(out, 'w') as tf:
        for f in files:
            p = os.path.join(st, 'overlay', f)
            if not os.path.exists(p): raise SystemExit('pack: %s listed but not in the overlay' % f)
            if sub and f == sub[0]:
                ti = tarfile.TarInfo(f); ti.size = len(sub[1]); tf.addfile(ti, io.BytesIO(sub[1]))
            else:
                tf.add(p, arcname=f)
            n += 1
    print('pack: %d files -> %s%s' % (n, out, ' (quick: %s from tools/newmis/lua)' % sub[0] if sub else ''))


if __name__ == '__main__':
    main()
