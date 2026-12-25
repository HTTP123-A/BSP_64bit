#!/usr/bin/env python3
"""host_trust.py - may this build host's objects be believed? (24.12: pctest has bad RAM: single bits flip in a page, on every core, also in the file cache.
The compiler crashed at random, and worse: rows.a got two objects with flipped bits (one in an instruction) and nm took a good object for a broken one.)
Runs ON the build host, from a file or from stdin; needs python3 and g++, writes only a temporary folder, about a minute.
  python3 host_trust.py ram [--plant]               pattern test of half the free memory (RAM_MB=n for another size): HOST RAM OK | HOST RAM BAD (exit 1)
                                                    OK is no proof: a bad page is seen only when the test gets it (pctest: 2 of the first 3 runs of 6 GB, then 0 of
                                                    14: the page was in other hands). BAD is one, so it is kept: ~/bsp_ci/HOST_RAM_BAD.txt, and every later run
                                                    says BAD until that file is taken away by hand, after the memory was changed.
                                                    A game or flight on the machine: HOST RAM SKIPPED (exit 0), nothing is run. The plant (64 MB) runs all the
                                                    same: lane_build.sh takes SKIPPED for the test, but wants every plant caught.
  python3 host_trust.py objects LANE [--plant]      LANE/rows, LANE/core: every member of the archive = the object it was made from, both read from the disk
                                                    twice (file cache dropped): HOST OBJECTS OK <n> list <sha16> | HOST OBJECTS BAD (exit 1)
  python3 host_trust.py list LANE > a.txt           name and sha256 of every object (k3_exe.o too)
  python3 host_trust.py same a.txt b.txt            the lists of two hosts: same sources + same g++ = same objects (24.12: 3,546 of 3,547, the other was the fault)
A host that was BAD once builds nothing that ships until its memory is changed; its objects count only when `same` holds against a second host."""
import glob, hashlib, os, subprocess, sys, tempfile, time

SOURCE = r'''
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <emmintrin.h>
#include <sys/mman.h>
#include <thread>
#include <unistd.h>
#include <vector>
#include <atomic>
typedef uint64_t u; static u mix(u x) { x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; return x ^ x >> 33; }
static u want(volatile u* p, size_t i, int k, int m) {       // the address, its complement, all 0, all 1, stripes, noise, one walking bit
  switch (m) { case 0: return (u)(uintptr_t)(p + i); case 1: return ~(u)(uintptr_t)(p + i); case 2: return 0; case 3: return ~0ULL; case 4: return 0xAAAAAAAAAAAAAAAAULL;
               case 5: return 0x5555555555555555ULL; case 6: return mix(i + k * 977 + 1); default: return 1ULL << ((i + k) & 63); } }
int main(int, char** v) {
  const size_t n = (size_t)atol(v[1]) << 17; const bool plant = atoi(v[2]); const int jobs = 4; std::atomic<long> bad{0};
  volatile u* p = (volatile u*)mmap(0, n * 8, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_POPULATE, -1, 0); if ((void*)p == MAP_FAILED) return 2;
  for (int k = 0; k < 2; k++) for (int m = 0; m < 8; m++) for (int step = 0; step < 2; step++) {
    std::vector<std::thread> pool;
    for (int j = 0; j < jobs; j++) pool.emplace_back([=, &bad] { const size_t a = n / jobs * j, e = j == jobs - 1 ? n : n / jobs * (j + 1);
      if (!step) { for (size_t i = a; i < e; i++) p[i] = want(p, i, k, m); return; }
      for (size_t i = a; i < e; i++) if (const u g = p[i], w = want(p, i, k, m); g != w) { _mm_clflush((const void*)(p + i)); _mm_mfence(); const u again = p[i];
        if (++bad <= 20) printf("  bad word: page offset %03zx, wanted %016lx, read %016lx, bits %016lx, read again past the caches %s\n", (size_t)((uintptr_t)(p + i) & 4095), w, g, g ^ w, again == w ? "right" : "wrong"); } });
    for (auto& t : pool) t.join();
    if (plant && !k && m == 6 && !step) p[n / 3] = p[n / 3] ^ 1ULL << 17;
    if (!step && !plant) usleep(1000000); }   // a weak cell loses its bit with time
  printf("%zu MB, 16 patterns, %ld wrong\n", n >> 17, bad.load()); return bad ? 1 : 0; }
'''
KEPT = '~/bsp_ci/HOST_RAM_BAD.txt'
GAMES = ('bsp_native', 'bsp_boot', 'bsp_boot_rows', 'bsp_hybrid.exe', 'BSP64.exe', 'boot.exe')


def game():
    for p in glob.glob('/proc/[0-9]*/cmdline'):
        try: word = open(p, 'rb').read().split(b'\0')[:3]
        except OSError: continue
        if any(os.path.basename(w.decode('utf-8', 'replace').replace('\\', '/')) in GAMES for w in word): return True


def ram(plant, kept=None):
    kept = os.path.expanduser(kept or KEPT)
    if not plant and os.path.exists(kept): print(open(kept).read().rstrip() + '\nHOST RAM BAD: found earlier (%s); take the file away when the memory is changed' % kept); return 1
    busy = (lambda: True) if plant else game                                 # the plant stands beside a game every time: a skip that also skips the plant stops every lane
    if busy() and not plant: print('HOST RAM SKIPPED: a game runs on this machine'); return 0
    free = next(int(l.split()[1]) for l in open('/proc/meminfo') if l.startswith('MemAvailable')) >> 10
    size = min(int(os.environ.get('RAM_MB') or min(free // 2, 12000)), free * 3 // 4) if not plant else 64
    with tempfile.TemporaryDirectory() as d:
        src, exe = d + '/ram.cpp', d + '/ram'; open(src, 'w').write(SOURCE)
        for _ in range(3):                                                   # on such a host the compiler itself may crash
            r = subprocess.run(['g++', '-O2', '-std=c++17', '-w', '-pthread', src, '-o', exe], capture_output=True, text=True)
            if r.returncode == 0: break
        else: print(r.stderr[-1500:] + '\nHOST RAM BAD: the test does not compile in 3 tries'); return 1
        r = subprocess.run(['nice', '-n', '19', exe, str(size), str(int(plant))], capture_output=True, text=True)
    print(r.stdout.rstrip()); caught = r.returncode == 1
    if plant:                                                                # the verdict is kept: the next run is BAD without a test
        with tempfile.TemporaryDirectory() as d: keep(d + '/bad.txt', r.stdout); caught = caught and ram(False, d + '/bad.txt') == 1
    elif caught: keep(kept, r.stdout)
    if plant: print('HOST RAM PLANT ' + ('CAUGHT' if caught else 'MISSED')); return 0 if caught else 1
    print('HOST RAM ' + ('OK (%d MB)' % size if r.returncode == 0 else 'BAD: change the memory; nothing built here ships')); return 0 if r.returncode == 0 else 1


def keep(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True); open(path, 'w').write(time.strftime('%Y-%m-%d %H:%M ') + 'host_trust.py ram\n' + text)


def from_disk(path):
    """the file as it lies on the disk: its pages in the file cache are written out and dropped first (a page not yet written cannot be dropped)"""
    fd = os.open(path, os.O_RDONLY)
    try:
        os.fsync(fd); os.posix_fadvise(fd, 0, 0, os.POSIX_FADV_DONTNEED); parts = []
        while True:
            b = os.read(fd, 1 << 22)
            if not b: return b''.join(parts)
            parts.append(b)
    finally: os.close(fd)


def read_so_far():
    """the bytes this process had from a disk until now, not from the file cache"""
    return next(int(l.split()[1]) for l in open('/proc/self/io') if l.startswith('read_bytes'))


def members(data):
    """{name: bytes} of a GNU ar archive"""
    if data[:8] != b'!<arch>\n': raise ValueError('no archive')
    at, names, out = 8, b'', {}
    while at + 60 <= len(data):
        head = data[at:at + 60]; size = int(head[48:58]); name = head[:16].rstrip(); body = data[at + 60:at + 60 + size]; at += 60 + size + (size & 1)
        if name == b'//': names = body; continue
        if name in (b'/', b'/SYM64/'): continue
        if name[:1] == b'/': o = int(name[1:]); name = names[o:names.index(b'/\n', o)]
        out[name.rstrip(b'/').decode('utf-8', 'replace')] = body
    return out


sha = lambda b: hashlib.sha256(b).hexdigest()


def compare(archive, folder):
    """[fault] of one archive and the objects it was made from"""
    first, second = from_disk(archive), from_disk(archive); bad = []
    if first != second: bad.append('%s: two reads differ' % archive)
    try: inside = members(first)
    except (ValueError, IndexError) as e: return bad + ['%s: cannot be read as an archive (%s)' % (archive, e)], 0, []
    sums = []
    for name, body in sorted(inside.items()):
        p = os.path.join(folder, name)
        if not os.path.exists(p): bad.append('%s: no object for the member %s' % (archive, name)); continue
        one = from_disk(p); sums.append('%s %s' % (sha(one), name))
        if one != body:
            at = [i for i in range(min(len(one), len(body))) if one[i] != body[i]]
            bad.append('%s: %s differs from its object at %d bytes (%s), sizes %d / %d' % (os.path.basename(archive), name, len(at), ' '.join('%d:%02x>%02x' % (i, one[i], body[i]) for i in at[:6]), len(one), len(body)))
    return bad, len(inside), sums


def objects(lane, plant):
    if plant:
        with tempfile.TemporaryDirectory() as d:
            for n in 'abc': open('%s/%s.o' % (d, n), 'wb').write(hashlib.sha256(n.encode()).digest() * 400)
            subprocess.run(['ar', 'qc', d + '/x.a', d + '/a.o', d + '/b.o', d + '/c.o'], check=True); clean = compare(d + '/x.a', d)[0]
            b = bytearray(open(d + '/x.a', 'rb').read()); b[len(b) // 2] ^= 2; open(d + '/x.a', 'wb').write(b); hit = compare(d + '/x.a', d)[0]
        with tempfile.TemporaryDirectory(dir='/var/tmp') as d:               # a file written a moment ago, as rows.a is: it has to come from the disk
            open(d + '/new', 'wb').write(os.urandom(1 << 20)); was = read_so_far(); from_disk(d + '/new')
            if read_so_far() - was < 1 << 20: clean.append('a new file was read from the file cache, not from the disk')
        ok = not clean and len(hit) == 1 and 'b.o differs' in hit[0]; print('HOST OBJECTS PLANT ' + ('CAUGHT (one flipped bit)' if ok else 'MISSED %r %r' % (clean, hit))); return 0 if ok else 1
    bad, count, sums = [], 0, []
    for a, o in ((lane + '/rows/rows.a', lane + '/rows/o'), (lane + '/core/core.a', lane + '/core/o')):
        if not os.path.exists(a): bad.append(a + ': missing'); continue
        b, n, s = compare(a, o); bad += b; count += n; sums += s
    for b in bad[:20]: print('  ' + b)
    print('HOST OBJECTS BAD: %d faults in %d objects' % (len(bad), count) if bad or not count else 'HOST OBJECTS OK %d list %s' % (count, sha('\n'.join(sums).encode())[:16])); return 1 if bad or not count else 0


def listing(lane):
    for part in ('rows', 'core'):
        for p in sorted(glob.glob('%s/%s/o/*.o' % (lane, part))): print(sha(from_disk(p)), part + '/' + os.path.basename(p))
    return 0


def same(a, b):
    a, b = ({l.split()[1]: l.split()[0] for l in open(p) if len(l.split()) == 2} for p in (a, b)); bad = sorted(n for n in set(a) | set(b) if a.get(n) != b.get(n))
    for n in bad[:40]: print('  %s: %s' % (n, 'differs' if n in a and n in b else 'only in the %s list' % ('first' if n in a else 'second')))
    print('HOSTS ' + ('DIFFER: %d of %d objects' % (len(bad), len(set(a) | set(b))) if bad or not a else 'SAME (%d objects)' % len(a))); return 1 if bad or not a else 0


def main(a):
    plant = '--plant' in a; a = [x for x in a if x != '--plant']
    if a[:1] == ['ram']: return ram(plant)
    if a[:1] == ['objects'] and (plant or len(a) == 2): return objects(os.path.expanduser(a[1]) if len(a) > 1 else '', plant)
    if a[:1] == ['list'] and len(a) == 2: return listing(os.path.expanduser(a[1]))
    if a[:1] == ['same'] and len(a) == 3: return same(a[1], a[2])
    print(__doc__); return 2


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
