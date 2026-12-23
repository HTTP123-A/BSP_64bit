"""staged_includes.py SOURCES TREE [--plant] - run in the build folder on big (linux_sim.sh, after the stage is unpacked).
Every quoted #include reached from the Linux host's sources (SOURCES = linux_sources.txt, paths below clean/) must exist in the build folder
when it exists in the PC's tree (TREE = git ls-files of src/x64, staged by linux_sim.sh as src_x64_files.txt). Else the build stops with
"No such file or directory" on a header that is only on the PC (21.12: own/generated_mixed/xshared8f7d00e_01.cpp -> ../../../patches/image_id.h:
the player build failed after d35a17ed1 because linux_sim.sh did not stage src/x64/patches). One line per such include; exit 1 if any, 0 if none.
--plant: adds a made-up source that includes ../../patches/plant_not_staged.h (put into TREE in memory, not on disk): must be reported."""
import os
import re
import sys

INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def missing(build, sources, tree, extra=None):
    """build = the folder holding clean/ (= src/x64 on the PC). Includes that exist on the PC (tree) but not here."""
    seen, bad, todo = set(), [], [os.path.join(build, 'clean', s) for s in sources]
    while todo:
        path = os.path.normpath(todo.pop())
        if path in seen:
            continue
        seen.add(path)
        text = extra.get(path) if extra else None
        if text is None:
            try:
                text = open(path, encoding='utf-8', errors='replace').read()
            except OSError:
                continue
        for name in INCLUDE.findall(text):
            target = os.path.normpath(os.path.join(os.path.dirname(path), name))
            if os.path.isfile(target):
                todo.append(target)
                continue
            rel = os.path.relpath(target, build).replace('\\', '/')
            if rel in tree:
                bad.append('%s includes "%s" = src/x64/%s: on the PC, not staged' % (os.path.relpath(path, build).replace('\\', '/'), name, rel))
    return bad


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    build = os.getcwd()
    sources = [l.strip() for l in open(sys.argv[1], encoding='utf-8') if l.strip() and not l.startswith('#')]
    tree = {l.strip() for l in open(sys.argv[2], encoding='utf-8') if l.strip()}
    extra = None
    if '--plant' in sys.argv:
        planted = os.path.join(build, 'clean', 'own', 'plant_staged_includes.cpp')
        sources.append(os.path.relpath(planted, os.path.join(build, 'clean')))
        extra = {os.path.normpath(planted): '#include "../../patches/plant_not_staged.h"\n'}
        tree.add('patches/plant_not_staged.h')
    bad = missing(build, sources, tree, extra)
    for line in bad:
        print('LINUXHOST INFRA: ' + line)
    if '--plant' in sys.argv:
        print('staged_includes plant ' + ('CAUGHT' if bad else 'MISSED'))
        return 0 if bad else 1
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
