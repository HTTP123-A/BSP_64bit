"""pack.py - makes the one-folder Linux package (plan M7) and checks it.
  python3 tools/linux_pkg/pack.py --native <bsp_native> --bink <libbink64.so> --dxvk <folder with libdxvk_*.so*> \\
          --shader-cache <folder with index.tsv and *.dxbc> --out <new folder>
          [--game <folder: bsp_guest.exe, PATCHES.tsv, clean/replace.ini, bsp_ultra.ini, analysis/>]
Layout: bsp.sh, bin/bsp_native, lib/libbink64.so, lib/libdxvk_*.so*, shader_cache/*, check/bsppkg.py, [game/*], MANIFEST.tsv,
licenses/bink64/ (LGPL 2.1 text, README, bink64_source.tar.gz: libbink64.so is FFmpeg code), [BUILD.txt: tree commit, core / rows hashes].
--game: the boot's own files (linux_m1 m7_build.sh); never game data: the player's game folder stays outside (bsp.sh BSP_GAME_DIR), verify refuses it.
--dxvk may also be a dxvk-native prefix (lib/x86_64-linux-gnu inside). The folder must not exist or must be empty.
Ends with the verify of bsppkg.py (exit 0 = PKG PASS): glibc <= 2.35, libstdc++ linked in bsp_native, own libraries inside."""
import argparse, glob, gzip, io, os, shutil, sys, tarfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bsppkg


def put(src, dst):
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    shutil.copyfile(src, dst)   # follows links: the package holds plain files
    shutil.copymode(src, dst)


def bink_build_script(mk):
    """BUILD_LINUX.sh: the gcc lines of media.mk (BK_C, BK_FL) for libbink64.so, run inside the unpacked bink64/ folder"""
    t = open(mk, encoding='utf-8').read().replace('\\\n', ' ')
    import re
    c = re.search(r'^BK_C=(.*)$', t, re.M); fl = re.search(r'^BK_FL=(.*)$', t, re.M)
    if not c or not fl:
        sys.exit('pack.py: %s has no BK_C / BK_FL (the bink64 build lines)' % mk)
    fl = fl[1].replace('$(BK)/', '').replace('$(BK)', '.').strip()
    lines = ['#!/bin/sh', '# libbink64.so of the BSP Linux package, from this folder (GNU LGPL 2.1 or later; lines of media.mk)', 'set -e',
             'cd "$(dirname "$0")"; mkdir -p o']
    for f in c[1].split():
        lines.append('gcc %s -c ffmpeg/%s -o o/%s.o' % (fl, f, os.path.basename(f)[:-2]))
    lines += ['gcc %s -c glue/bink64.c -o o/bink64.o' % fl, 'gcc -shared -Wl,-soname,libbink64.so -Wl,--no-undefined -o libbink64.so o/*.o -lm -pthread', '']
    return '\n'.join(lines).encode()


def bink_source(src, dst, mk=None):
    """bink64's source folder (glue/, ffmpeg/, licence, README, BUILD_LINUX.sh) as bink64/... in a tar.gz whose bytes depend only on the files"""
    buf = io.BytesIO()
    with tarfile.open(fileobj=buf, mode='w', format=tarfile.USTAR_FORMAT) as tf:
        if mk:
            b = bink_build_script(mk); ti = tarfile.TarInfo('bink64/BUILD_LINUX.sh'); ti.size = len(b); ti.mtime = 0; ti.mode = 0o755
            tf.addfile(ti, io.BytesIO(b))
        for dp, dn, fn in sorted(os.walk(src)):
            dn[:] = sorted(d for d in dn if d not in ('obj', '__pycache__', 'build'))
            for f in sorted(fn):
                fp = os.path.join(dp, f); rel = os.path.relpath(fp, src).replace(os.sep, '/')
                ti = tarfile.TarInfo('bink64/' + rel); ti.size = os.path.getsize(fp); ti.mtime = 0; ti.mode = 0o644
                with open(fp, 'rb') as fh:
                    tf.addfile(ti, fh)
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    with open(dst, 'wb') as f, gzip.GzipFile(fileobj=f, mode='wb', mtime=0, filename='') as g:
        g.write(buf.getvalue())


def main(av):
    a = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    for n in ('native', 'bink', 'dxvk', 'shader_cache', 'out'):
        a.add_argument('--' + n.replace('_', '-'), required=True)
    a.add_argument('--game', help='folder copied to game/ (the boot files of the real package)')
    a.add_argument('--bink-src', help='bink64 source folder (default: src/x64/imports/films/bink64 of this tree, else bink64/ next to pack.py)')
    a.add_argument('--stamp', help='BUILD.txt: the tree commit and core / rows hashes the program was linked from')
    a.add_argument('--notices', help='THIRD_PARTY_NOTICES.txt (default: src/x64/package/ of this tree, else next to pack.py)')
    o = a.parse_args(av)
    if os.path.isdir(o.out) and os.listdir(o.out):
        sys.exit('pack.py: %s is not empty' % o.out)
    dx = glob.glob(os.path.join(o.dxvk, 'libdxvk_*.so*')) or glob.glob(os.path.join(o.dxvk, 'lib/x86_64-linux-gnu/libdxvk_*.so*'))
    if not dx:
        sys.exit('pack.py: no libdxvk_*.so* in %s' % o.dxvk)
    sc = [f for f in glob.glob(os.path.join(o.shader_cache, '*')) if os.path.isfile(f)]
    if not sc:
        sys.exit('pack.py: no files in %s' % o.shader_cache)
    nt = o.notices or next((p for p in (os.path.join(HERE, '..', '..', 'src', 'x64', 'package', bsppkg.NOTICES), os.path.join(HERE, bsppkg.NOTICES)) if os.path.isfile(p)), None)
    nc = next((p for p in (os.path.join(HERE, '..', 'build', 'notices_check.py'), os.path.join(HERE, 'notices_check.py')) if os.path.isfile(p)), None)
    if not nt or not nc:
        sys.exit('pack.py: %s or notices_check.py not found (src/x64/package/, tools/build/)' % bsppkg.NOTICES)
    put(nt, os.path.join(o.out, bsppkg.NOTICES))
    put(nc, os.path.join(o.out, bsppkg.NOTICES_CHECK))
    put(os.path.join(HERE, 'bsp.sh'), os.path.join(o.out, 'bsp.sh'))
    put(os.path.join(HERE, 'bsppkg.py'), os.path.join(o.out, bsppkg.CHECK))
    put(o.native, os.path.join(o.out, bsppkg.NATIVE))
    put(o.bink, os.path.join(o.out, 'lib/libbink64.so'))
    bs = o.bink_src or next((p for p in (os.path.join(HERE, '..', '..', 'src', 'x64', 'imports', 'films', 'bink64'), os.path.join(HERE, 'bink64'))
                             if os.path.isfile(os.path.join(p, 'COPYING.LGPLv2.1'))), None)
    if not bs:
        sys.exit('pack.py: the bink64 source folder (COPYING.LGPLv2.1, glue/, ffmpeg/) was not found: libbink64.so is LGPL, its source goes along')
    put(os.path.join(bs, 'COPYING.LGPLv2.1'), os.path.join(o.out, bsppkg.BINK_FILES[0]))
    put(os.path.join(bs, 'README.txt'), os.path.join(o.out, bsppkg.BINK_FILES[1]))
    mk = next((p for p in (os.path.join(HERE, '..', '..', 'src', 'x64', 'clean', 'linux', 'media', 'media.mk'), os.path.join(HERE, 'media.mk')) if os.path.isfile(p)), None)
    if not mk:
        sys.exit('pack.py: media.mk (the gcc lines of libbink64.so) was not found: the LGPL source must say how to build it')
    bink_source(bs, os.path.join(o.out, bsppkg.BINK_FILES[2]), mk)
    if o.stamp:
        put(o.stamp, os.path.join(o.out, bsppkg.STAMP))
    for f in dx:
        put(f, os.path.join(o.out, 'lib', os.path.basename(f)))
    for f in sc:
        put(f, os.path.join(o.out, 'shader_cache', os.path.basename(f)))
    if o.game:
        for dp, _dn, fn in os.walk(o.game):
            for f in fn:
                src = os.path.join(dp, f)
                put(src, os.path.join(o.out, 'game', os.path.relpath(src, o.game)))
    for rel in ('bsp.sh', bsppkg.NATIVE):
        os.chmod(os.path.join(o.out, rel), 0o755)
    bsppkg.write_manifest(o.out)
    return bsppkg.main(['bsppkg', 'verify', o.out])


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
