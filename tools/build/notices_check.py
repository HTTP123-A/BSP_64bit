# notices_check.py - taa 22/12: a package whose program carries third-party code must carry its notice (THIRD_PARTY_NOTICES.txt at the
# package root, from src/x64/package/THIRD_PARTY_NOTICES.txt). Used by pack_player.py (Windows) and usable by the Linux packer:
#   python -B tools/build/notices_check.py <package dir> <program file>...      exit 0 = ok, 1 = a notice is missing (printed)
# A component is detected by strings its code leaves in the binary (wide strings: UTF-16 on Windows, UTF-32 on Linux; plain strings).
# Plant: tools/build/test_notices_check.py (file missing / section missing -> caught).
import os, sys

NOTICE = 'THIRD_PARTY_NOTICES.txt'
# component: (markers in the program, text the notice must contain)
COMPONENTS = {
    'FSR2': ([b'FSR2_PreparedInputColor', b'r_input_color_jittered'], ['FidelityFX Super Resolution 2', 'Advanced Micro Devices']),
    'DLSS': ([b'NVSDK_NGX_', b'nvngx_dlss', b'libnvidia-ngx-dlss'], ['NVIDIA DLSS', 'NVIDIA Corporation']),
}


def _forms(s):
    t = s.decode('ascii')
    return [s, t.encode('utf-16-le'), t.encode('utf-32-le')]


def components(blob):
    return sorted(c for c, (marks, _) in COMPONENTS.items() if any(f in blob for m in marks for f in _forms(m)))


def check(pkg, programs):
    """-> list of problems (empty = ok)"""
    used = set()
    for p in programs:
        with open(p, 'rb') as f: used.update(components(f.read()))
    if not used: return []
    n = os.path.join(pkg, NOTICE)
    if not os.path.exists(n): return ['%s is missing, the program contains %s' % (NOTICE, ', '.join(sorted(used)))]
    text = open(n, encoding='utf-8-sig', errors='replace').read()
    return ['%s has no %s notice (needs: %s)' % (NOTICE, c, ' / '.join(w for w in COMPONENTS[c][1] if w not in text)) for c in sorted(used) if any(w not in text for w in COMPONENTS[c][1])]


if __name__ == '__main__':
    if len(sys.argv) < 3: sys.exit(open(__file__).read().split('\nimport')[0])
    bad = check(sys.argv[1], sys.argv[2:])
    print('NOTICES', 'ok' if not bad else 'FAIL', *bad, sep='\n  ')
    sys.exit(1 if bad else 0)
