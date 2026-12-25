"""Appends to fixed blocks of the game by address (fixed_limits.py): the crash of 24.12.2026 and its relatives must be found, the bounded ones must not."""
import re
import fixed_limits as f

ENQUEUE = f.ROOT / 'src/game/core/app_core/src/appc_jobs.h'
OLD_B8 = f.ROOT / 'src/game/core/b8/b8_jobs.cpp'
WAVES = f.ROOT / 'src/game/world/fast_lists/src/fast_lists.h'
PARTS = f.ROOT / 'src/game/units/unit_entity/src/ue_l3_c.h'


def cut(path, pattern):
    code = path.read_bytes().replace(b'\r\n', b'\n')
    left, n = re.subn(pattern, b'', code, count=1, flags=re.S)
    if n != 1:
        raise RuntimeError('%s: the plant finds nothing to take away' % path.name)
    return code, left


PLANTS = [('the pool has no check (the crash)', ENQUEUE, rb'    if \(i >= kFrameJobPlaces\) \{.*?\n    \}\n'),
          ('its older twin has none', OLD_B8, rb'    if \(i >= kFrameJobPlaces\)[^\n]*\n'),
          ('the tick waves forget their limit', WAVES, rb' && i < env\.queueCap'),
          ('a wreck takes any number of parts', PARTS, rb'if \(n < 10\) ')]


def main():
    for what, path, pattern in PLANTS:
        good, bad = cut(path, pattern)
        if list(f.appends(good)):
            raise RuntimeError('%s: a bounded append is reported' % path.name)
        if not f.inspect(path, bad):
            raise RuntimeError('not caught: ' + what)
        print('caught:', what)
    read = lambda file: (f.ROOT / file).read_text(encoding='utf8', errors='replace')
    if f.pool_places(read):
        raise RuntimeError(f.pool_places(read))
    for file, _ in f.POOL_PLACES:
        if not f.pool_places(lambda x: read(x).replace('10000', '12000') if x == file else read(x)):
            raise RuntimeError('not caught: another number of places in ' + file)
    print('caught: another number of places, in each of %d files' % len(f.POOL_PLACES))


if __name__ == '__main__':
    main()
