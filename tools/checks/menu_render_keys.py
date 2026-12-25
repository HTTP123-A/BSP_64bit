# menu_render_keys.py - the render.* keys of the Options menu rows (src/x64/clean/own/menu/options/video_model.h kItems) against the renderer that reads them.
#   python -s -B tools/checks/menu_render_keys.py              exit 1 = a fault
#   python -s -B tools/checks/menu_render_keys.py --selftest   the check, then each plant (one change in an in-memory copy of a source): every plant must be CAUGHT
# A [render] key of the menu reaches the renderer as "k=v" in its option string (d3d9/ring.cpp user_render_options on Windows, bsp.sh on Linux) and is read by
# bsp_r4host.cpp parseV, on both systems (Linux links the same file as BSP_R4_LIB). Faults this catches:
#   unknown    a row writes render.<k> and parseV never reads <k>: the choice does nothing, silently (dlss_linux 23.12: the fault kind of a new row)
#   word       a row writes a word (render.dlss=quality) for a key parseV reads only through get() (atoi): the word becomes 0 = the default
#   vini       a key that takes words is not in src/shared/r4_vini.h kHostKeys with its word rule: [v] <k>=<word> in bsp_ultra.ini (the hybrid host's way
#              to the same key) would be read by GetPrivateProfileInt as 0. Number keys of the menu need not be there: kHostKeys is the [v] subset of
#              bsp_ultra.ini, not the renderer's key list (most menu keys, post_sun, rain_rings, thin ..., reach the renderer only by the option string).
#   value      a word the renderer's parser of that key (temporal::parseDlss / parseUpscaler in temporal_core.h) does not accept: it falls back to the default
#   file       the Linux launcher (bsp.sh) reads the choices from another file than the menu writes (G64_USER_INI, else boot/bsp_user.ini; train 3 24.12: bsp.sh
#              ignored G64_USER_INI, so with it set every picture choice was lost)
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
MODEL = 'src/x64/clean/own/menu/options/video_model.h'; HOST = 'src/x64/renderer/src/host_dx11/bsp_r4host.cpp'; VINI = 'src/shared/r4_vini.h'
TEMPORAL = 'src/x64/renderer/src/host_dx11/temporal/temporal_core.h'; BSPSH = 'tools/linux_pkg/bsp.sh'

def read(rel): return open(os.path.join(R, rel), encoding='latin1').read()

def menu_sets(model):   # [(key, value)] of every choice of every row
    body = model[model.index('inline const Item kItems[]'):]
    body = body[:body.index('// clang-format on')]
    return re.findall(r'\{"render\.([a-z0-9_]+)",\s*"([^"]*)"\}', body)

def parsev_reads(host):   # keys parseV reads -> 'word' (raw text kept) or 'number' (get(): atoi)
    body = host[host.index('static void parseV('):]
    body = body[:body.index('\n}\n')]
    out = {}
    for k in re.findall(r'\bget\("([a-z0-9_]+)"', body) + re.findall(r'\bkv\.find\("([a-z0-9_]+)"\)', body): out.setdefault(k, 'number')
    for k in re.findall(r'\braw\.count\("([a-z0-9_]+)"\)', body) + re.findall(r'\braw\["([a-z0-9_]+)"\]', body): out[k] = 'word'
    return out

def vini_keys(vini):   # (kHostKeys, keys R4VHostPart reads as words: its strcmp(k, "<key>") special cases)
    m = re.search(r'kHostKeys\[\]\s*=\s*\{(.*?)\};', vini, re.S)
    keys = re.findall(r'"([a-z0-9_]+)"', m.group(1)) if m else []
    part = vini[vini.index('R4VHostPart'):] if 'R4VHostPart' in vini else ''
    words = set(re.findall(r'strcmp\(k,\s*"([a-z0-9_]+)"\)', part))
    return keys, words

def parser_words(host, temporal):   # key -> words its temporal::parse<X>(raw["key"]) accepts (its == "word" tests and the name table it loops over)
    out = {}
    for fn, k in re.findall(r'temporal::(parse\w+)\(raw\["([a-z0-9_]+)"\]', host):
        m = re.search(r'inline int ' + fn + r'\(const char\* s\) \{(.*?)\n\}', temporal, re.S)
        if not m: continue
        words = set(re.findall(r'== "([a-z0-9_]+)"', m.group(1)))
        for name in re.findall(r'== (\w+Name)\(i\)', m.group(1)):   # upscalerName / qualityName: their static table
            n = re.search(r'inline const char\* ' + name + r'\(int \w+\) \{[^{]*\{([^}]*)\}', temporal)
            if n: words |= set(re.findall(r'"([a-z0-9_]+)"', n.group(1)))
        out[k] = words
    return out

def check(model, host, vini, temporal='', quiet=False, bspsh=None):
    sets, reads, accepts = menu_sets(model), parsev_reads(host), parser_words(host, temporal)
    hostKeys, viniWords = vini_keys(vini)
    faults = []
    if bspsh is not None and not re.search(r'^\s*UOPT=.*"\$\{G64_USER_INI:-\$RUN/boot/bsp_user\.ini\}"', bspsh, re.M): faults.append('file: %s UOPT does not read ${G64_USER_INI:-$RUN/boot/bsp_user.ini}, the file the menu writes' % BSPSH)
    for k in sorted({k for k, _ in sets}):
        values = sorted({v for kk, v in sets if kk == k})
        wordy = [v for v in values if not re.fullmatch(r'-?\d+', v)]
        if k not in reads: faults.append('unknown: render.%s (values %s) is not read by parseV (%s)' % (k, '/'.join(values), HOST)); continue
        if wordy and reads[k] != 'word': faults.append('word: render.%s=%s but parseV reads %s only as a number (get / atoi)' % (k, wordy[0], k))
        for v in wordy:
            if k in accepts and v not in accepts[k]: faults.append('value: render.%s=%s is not a word its parser accepts (%s)' % (k, v, ', '.join(sorted(accepts[k]))))
        if wordy and (k not in hostKeys or k not in viniWords): faults.append('vini: render.%s takes words (%s) but %s kHostKeys %s' % (
            k, '/'.join(wordy), VINI, 'lacks it' if k not in hostKeys else 'has it without a word rule (GetPrivateProfileInt reads "%s" as 0)' % wordy[0]))
    if not quiet:
        keys = sorted({k for k, _ in sets})
        print('menu_render_keys: %d render keys of %d choices; parseV reads %d keys; r4_vini kHostKeys %d (words: %s); parsers: %s' % (len(keys), len(sets), len(reads), len(hostKeys),
              ', '.join(sorted(viniWords)), '; '.join('%s %s' % (k, '/'.join(sorted(w))) for k, w in sorted(accepts.items()))))
        print('  info: menu keys not in r4_vini kHostKeys (option string only, expected): %s' % ', '.join(k for k in keys if k not in hostKeys))
        for f in faults: print('FAIL ' + f)
    return faults

# name: (file, old text, new text, fault the check must report)
PLANTS = [
    ('parseV forgets dlss', HOST, 'raw.count("dlss") ? temporal::parseDlss(raw["dlss"].c_str()) : -1', '-1', 'unknown: render.dlss'),
    ('parseV reads dlss as a number', HOST, 'raw.count("dlss") ? temporal::parseDlss(raw["dlss"].c_str()) : -1', 'get("dlss", 0)', 'word: render.dlss'),
    ('r4_vini.h kHostKeys loses dlss', VINI, '"upscaler", "dlss", ', '"upscaler", ', 'vini: render.dlss'),
    ('a row key the renderer does not know', MODEL, '{"render.dlss", "balanced"}', '{"render.dlss_mode", "balanced"}', 'unknown: render.dlss_mode'),
    ('a word parseDlss does not take', MODEL, '{"render.dlss", "performance"}', '{"render.dlss", "perf"}', 'value: render.dlss=perf'),
    ('bsp.sh ignores G64_USER_INI', BSPSH, '"${G64_USER_INI:-$RUN/boot/bsp_user.ini}"', '"$RUN/boot/bsp_user.ini"', 'file: '),
]

def main():
    src = {MODEL: read(MODEL), HOST: read(HOST), VINI: read(VINI), TEMPORAL: read(TEMPORAL), BSPSH: read(BSPSH)}
    faults = check(src[MODEL], src[HOST], src[VINI], src[TEMPORAL], bspsh=src[BSPSH])
    bad = len(faults)
    if '--selftest' in sys.argv:
        for name, f, old, new, want in PLANTS:
            copy = dict(src)
            if copy[f].count(old) != 1: print('PLANT %s: NOT PLANTED ("%s" is %d times in %s)' % (name, old, copy[f].count(old), f)); bad += 1; continue
            copy[f] = copy[f].replace(old, new)
            got = check(copy[MODEL], copy[HOST], copy[VINI], copy[TEMPORAL], quiet=True, bspsh=copy[BSPSH])
            caught = any(g.startswith(want) for g in got)
            print('PLANT %s: %s%s' % (name, 'CAUGHT' if caught else 'MISSED', (' (' + next(g for g in got if g.startswith(want)) + ')') if caught else ''))
            bad += not caught
    print('menu_render_keys: %s' % ('OK' if not bad else '%d fault(s)' % bad))
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
