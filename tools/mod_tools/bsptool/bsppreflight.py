"""PREFLIGHT (09/12 coordinator): seconds, offline, before a spec may take a machine lock.

Today's wasted runs were wrong tests / missing setup, not code bugs (R7_REPLACE: run key IJN02P as a mission id;
LOGIC64_DR1/DR1J: no [dyn64] shadow=1; LOGIC64_D4: no contact segment; DF1J/DF2J: an expected line the DLL never
prints; a host log path that did not exist). preflight(spec) -> list of problems, empty = may run.

  1. mission / scenario ids exist (preflight_map.json "missions", or named literally by the scenario script)
  2. a component the spec checks is enabled by the package ini (preflight_map.json "checks")
  3. every expected 'must' regex is printable: its text is in the scenario script, the automation scripts, or the
     strings of the package binaries / r4 host
  4. referenced files exist: scenario script, package binaries, r4 host, host log folder; main: MD5 in MAIN_DLL_OK
  5. the package ini applied to a temp copy of an ini gives the keys (bspini.set_value + get)

"preflight": false in a spec skips it (say why in "_"); "preflight_skip": ["strings", "ini", ...] skips parts.
"""
import glob
import json
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
MAP = os.path.join(HERE, 'preflight_map.json')
_STR_CACHE = {}
_MISSION_FLAGS = ('-mission', '-missions', '-only')


def load_map():
    with open(MAP, encoding='utf-8-sig') as f:
        return json.load(f)


# ------------------------------------------------------------------ helpers
def binary_strings(path, minlen=4):
    """ASCII runs (>= minlen) of a binary, cached by (path, mtime)"""
    try:
        k = (path, os.path.getmtime(path))
    except OSError:
        return ''
    if k not in _STR_CACHE:
        with open(path, 'rb') as f:
            data = f.read()
        _STR_CACHE[k] = '\n'.join(m.decode('ascii', 'replace') for m in re.findall(rb'[\x20-\x7e]{%d,}' % minlen, data))
    return _STR_CACHE[k]


def _alternatives(rx):
    """top-level '|' split (not inside (), [])"""
    out, depth, cur, esc, br = [], 0, '', False, False
    for ch in rx:
        if esc:
            cur += ch
            esc = False
            continue
        if ch == '\\':
            cur += ch
            esc = True
            continue
        if br:
            br = ch != ']'
        elif ch == '[':
            br = True
        elif ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        elif ch == '|' and depth == 0:
            out.append(cur)
            cur = ''
            continue
        cur += ch
    return out + [cur]


def literal_parts(rx):
    """the literal runs of a regex (escapes unescaped, classes/groups/quantifiers cut): 'DYN64 replace: ghi [1-9]' ->
    ['DYN64 replace: ghi ']"""
    parts, cur, i = [], '', 0
    while i < len(rx):
        ch = rx[i]
        if ch == '\\' and i + 1 < len(rx):
            n = rx[i + 1]
            if n in 'dDwWsSbBAZ':
                parts.append(cur)
                cur = ''
            else:
                cur += n
            i += 2
            continue
        if ch in '[(':
            parts.append(cur)
            cur = ''
            close = ']' if ch == '[' else ')'
            depth = 1
            i += 1
            while i < len(rx) and depth:
                if rx[i] == '\\':
                    i += 2
                    continue
                depth += (rx[i] == ch) - (rx[i] == close)
                i += 1
            continue
        if ch in '*?{':   # quantifier: the char before it is optional / repeated
            cur = cur[:-1]
            parts.append(cur)
            cur = ''
            if ch == '{':
                i = rx.find('}', i) + 1 or len(rx)
                continue
        elif ch in '+.^$)|':
            parts.append(cur)
            cur = ''
        else:
            cur += ch
        i += 1
    parts.append(cur)
    return [p for p in parts if len(p.strip()) >= 4]


def _word_in(w, corpus_low):
    """a word of a must regex is in the corpus, or a key built at run time from a literal prefix + a variable
    ("shadowall_TRN3" from "shadowall_$run" / "BEHAVIOR $Key": 09/12 13:59 base_b10 false preflight fail)"""
    if w in corpus_low:
        return True
    cut = w.rfind('_')
    while cut >= 3:
        if w[:cut + 1] in corpus_low:
            return True
        cut = w.rfind('_', 0, cut)
    return False


def text_printable(rx, corpus, corpus_low):
    """-> None if some alternative's text is in the corpus, else the missing text"""
    miss = None
    for alt in _alternatives(rx):
        parts = literal_parts(alt)
        if not parts:
            return None   # nothing literal to look for: cannot judge
        bad = []
        for p in parts:
            if p in corpus:
                continue
            words = re.findall(r'[A-Za-z_][A-Za-z0-9_]{2,}', p)
            if words and all(_word_in(w.lower(), corpus_low) for w in words):
                continue   # format text built in pieces ("DYN64 %s: BAT"): every word is there
            bad.append(p)
        if not bad:
            return None
        miss = miss or bad[0]
    return miss


def _ini_map(m):
    return {(e.get('section', '').lower(), e.get('key', '').lower()): str(e.get('value')).strip()
            for e in m.get('ini') or []}


def _musts(s):
    out = []
    for k in ('pass', 'log_pass'):
        out += [('out', r) for r in (s.get(k) or {}).get('must') or []]
    out += [('host', r) for r in (s.get('host_pass') or {}).get('must') or []]
    return out


def scenario_ids(s):
    """mission / run ids the spec names: args after -Mission/-Missions/-Only, runner steps 'mission'"""
    ids = []
    args = [str(a) for a in (s.get('scenario') or {}).get('args') or []]
    take = False
    for a in args:
        if a.startswith('-'):
            take = a.lower() in _MISSION_FLAGS
            continue
        if take:
            ids += [x for x in a.split(',') if x]
    r = s.get('runner')
    if isinstance(r, dict):
        if set(r) == {'file'}:
            try:
                with open(os.path.join(_mod(), r['file']), encoding='utf-8-sig') as f:
                    r = json.load(f)
            except (OSError, ValueError):
                r = {}
        ids += [st['mission'] for st in r.get('steps') or [] if st.get('mission')]
    return ids


def _mod():
    return os.path.dirname(os.path.dirname(HERE))


def _automation_text():
    k = ('auto',)
    if k not in _STR_CACHE:
        t = []
        for p in glob.glob(os.path.join(_mod(), 'analysis', 'automation', '**', '*.ps*1'), recursive=True):
            try:
                with open(p, encoding='utf-8-sig', errors='replace') as f:
                    t.append(f.read())
            except OSError:
                pass
        _STR_CACHE[k] = '\n'.join(t)
    return _STR_CACHE[k]


# ------------------------------------------------------------------ the check
def preflight(s, m, host_exe=None, host_log=None, main_ok_set=None, wants_main=False, skip=()):
    """s spec, m manifest (bspinstall.load_manifest), host_exe r4 host path or None, host_log path when the spec
    judges the host log, main_ok_set the MD5s of MAIN_DLL_OK when the spec may run on main -> [problems]"""
    if s.get('preflight') is False:
        return []
    skip = set(skip) | set(s.get('preflight_skip') or [])
    mp = load_map()
    probs = []
    # 09/12 REPLACE_ALL_B11L: manifest copied from B11 kept "name": "REPLACE_ALL_B11" -> installed/recorded as B11,
    # the pipeline looked for B11L, never uninstalled it (7 files left on main)
    if m and s.get('package') and str(m.get('name') or '').upper() != str(s['package']).upper():   # never skippable (coordinator 09/12)
        probs.append(f'name: manifest "name" is {m.get("name")!r} but the package is {s["package"]!r} - bsptool records the '
                     f'install under the manifest name; set "name": "{str(s["package"]).upper()}" in the manifest')
    mod = _mod()
    script = (s.get('scenario') or {}).get('script')
    script_text = ''
    if script:
        sp = os.path.join(mod, script)
        if not os.path.isfile(sp):
            probs.append(f'files: scenario script missing: {script}')
        else:
            with open(sp, encoding='utf-8-sig', errors='replace') as f:
                script_text = f.read()

    # 1. mission ids
    if 'missions' not in skip:
        pats = [re.compile(p + r'\Z', re.I) for p in mp.get('missions') or []]
        for i in scenario_ids(s):
            if any(p.match(i) for p in pats):
                continue
            if script_text and re.search(r"['\"\s,(]" + re.escape(i) + r"\b", script_text):
                continue   # the script knows it (run key / alias)
            probs.append(f'missions: "{i}" is neither a mission id ({", ".join(mp.get("missions") or [])}) nor named '
                         f'by {script or "the runner"} (a run key passed to a script that does not know it?)')

    # 1b. 09/12 coordinator (BSM04 skipped silently by shadow_all in B15/B16D/B17S): shadow_all.ps1 -Only names must be
    # keys of its $runs table, a valid mission id is not enough
    if 'missions' not in skip and script and os.path.basename(script).lower() == 'shadow_all.ps1' and script_text:
        tm = re.search(r'^\$runs = \[ordered\]@\{(.*?)^\}', script_text, re.M | re.S)
        keys = set(re.findall(r'^\s*(\w+)\s*=\s*@\{', tm.group(1), re.M)) if tm else set()
        a = [str(x) for x in (s.get('scenario') or {}).get('args') or []]
        only = []
        for i, x in enumerate(a):
            if x.lower() == '-only' and i + 1 < len(a):
                only += [y for y in a[i + 1].split(',') if y]
        bad = [y for y in only if keys and y not in keys]
        if bad:
            probs.append(f'missions: shadow_all.ps1 has no run {", ".join(bad)} (-Only takes run keys: {", ".join(sorted(keys))})')

    ini = _ini_map(m)
    has = lambda sec, key, val: ini.get((sec.lower(), key.lower()), '').lower() == str(val).lower()   # noqa: E731
    args = ' '.join(str(a) for a in (s.get('scenario') or {}).get('args') or [])

    # 2. component enabled by the package ini / scenario args
    if 'ini' not in skip:
        musts = [r for _, r in _musts(s)]
        for c in mp.get('checks') or []:
            hit = [r for r in musts if re.search(c['when'], r)]
            if not hit:
                continue
            if any(has(*x) for x in c.get('or_ini') or []):
                continue
            miss = [x for x in c.get('need_ini') or [] if not has(*x)]
            if c.get('need_any') and not any(has(*x) for x in c['need_any']):
                miss.append(' or '.join(f'{a}.{b}={v}' for a, b, v in c['need_any']))
            if miss:
                probs.append(f'ini: check /{hit[0]}/ needs ' + ', '.join(
                    f'[{x[0]}] {x[1]}={x[2]}' if isinstance(x, list) else x for x in miss)
                    + f' in package {m.get("name")} - {c.get("why", "")}')
            if c.get('need_args') and not re.search(c['need_args'], args):
                probs.append(f'scenario: check /{hit[0]}/ - {c.get("why", "")} (args: {args or "none"})')

    # 4. files
    bins = [f for f in m.get('files') or [] if f['dst'].lower().endswith(('.dll', '.exe'))]
    if 'files' not in skip:
        for f in bins:
            if not os.path.isfile(f.get('src_abs') or ''):
                probs.append(f'files: package binary missing: {f.get("src")}')
        if host_exe and not os.path.isfile(host_exe):
            probs.append(f'files: r4 host in the package ini does not exist: {host_exe}')
        if host_log and not os.path.isdir(os.path.dirname(host_log)):
            probs.append(f'files: host log folder does not exist: {os.path.dirname(host_log)}')
        if wants_main and main_ok_set is not None:
            for f in bins:
                h = (f.get('md5_pinned') or f.get('md5') or '').upper()
                if h and h not in main_ok_set:
                    probs.append(f'files: {f["dst"]} {h[:8]} not in MAIN_DLL_OK (main runs need DX11 to clear it)')

    # 3b. lines only an exit path prints (REMOTE64_G1 09/12: "guns exit:" missing, the runner kills the game before
    # atexit) -> say so; the spec should check a periodic line instead, or "preflight_skip": ["exit"] when its script
    # quits the game cleanly
    if 'exit' not in skip:
        ex = [re.compile(x, re.I) for x in mp.get('exit_only') or []]
        for where, rx in _musts(s):
            if any(e.search(rx) for e in ex):
                probs.append(f'exit: /{rx}/ is printed only when the game exits (atexit), but the runner kills the game '
                             f'- check a periodic line instead (or "preflight_skip": ["exit"] if the script quits cleanly)')

    # 3. expected text printable
    if 'strings' not in skip:
        corpus = [script_text, _automation_text()]
        corpus += [binary_strings(f['src_abs']) for f in bins if os.path.isfile(f.get('src_abs') or '')]
        host_corpus = binary_strings(host_exe) if host_exe and os.path.isfile(host_exe) else None
        out_c = '\n'.join(corpus)
        for where, rx in _musts(s):
            if where == 'host':
                if host_corpus is None:
                    continue   # no host binary to read: cannot judge
                c = host_corpus
            else:
                c = out_c
            miss = text_printable(rx, c, c.lower())
            if miss:
                probs.append(f'strings: /{rx}/ - "{miss.strip()}" is printed by neither {script or "the runner"}, '
                             f'the automation scripts nor the {"host" if where == "host" else "package binaries"}')

    # 5. dry install of the ini on a temp copy
    if 'ini' not in skip and m.get('ini'):
        try:
            import bspini
            raw = b'[ultra]\r\n'
            for e in m['ini']:
                raw = bspini.set_value(raw, e['section'], e['key'], str(e['value']))[0]
            for e in m['ini']:
                got = bspini.get(raw, e['section'], e['key'])
                if str(got) != str(e['value']):
                    probs.append(f'ini: dry install gives [{e["section"]}] {e["key"]}={got!r}, package says {e["value"]!r}')
        except Exception as ex:   # noqa: BLE001 - report, do not crash the pass
            probs.append(f'ini: dry install failed: {ex!r}')
    return probs
