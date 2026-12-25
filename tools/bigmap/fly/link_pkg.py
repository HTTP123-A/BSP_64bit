"""link_pkg.py PACKAGE NEW [--copy] - NEW = PACKAGE as hard links (same drive: no room, seconds), files of folder links included; another drive: a copy.
In place of cp -al of Git Bash, which stood still for good after 285 of 7221 files (24.12., no input or output for 10 minutes; why is not known). NAME.__pre_sync.__pre_sync.. are
backups another tool left in the renderer's shader folders of the train 3 test packages (122 of 7221 files, names over 260 characters). Those are left out and counted. The first error ends it and is named."""
import os, shutil, sys, time


LONG = '\\\\?\\' if os.name == 'nt' else ''


def main():
    a, b = (LONG + os.path.abspath(x) for x in sys.argv[1:3]); t = time.time(); n = c = j = 0
    if os.path.exists(b) and os.listdir(b): raise SystemExit('link_pkg: %s is not empty' % b)
    for d, _, fs in os.walk(a, followlinks=True):
        q = os.path.normpath(os.path.join(b, os.path.relpath(d, a))); os.makedirs(q, exist_ok=True)
        for f in fs:
            if '.__pre_sync' in f: j += 1; continue
            s = os.path.join(d, f); e = os.path.join(q, f)
            if '--copy' in sys.argv or os.stat(s).st_dev != os.stat(b).st_dev: shutil.copy2(s, e); c += 1
            else: os.link(s, e)
            n += 1
    if not n: raise SystemExit('link_pkg: no files in %s' % a)
    print('link_pkg: %d files, %d of them copied, %d __pre_sync backups left out, %.0f s' % (n, c, j, time.time() - t))


main()
