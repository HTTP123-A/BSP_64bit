#!/usr/bin/env python3
# lp64_check.py - the same numbers on Windows and Linux (owner 23.12). `long` is 4 bytes on Windows (LLP64) and 8 on Linux (LP64); wchar_t is
# 2 bytes on Windows and 4 on Linux. In the code the Linux player shares with Windows (src/x64: the clean C++, host, runtime, shims, d3d9
# facade, imports, renderer; the Lua bindings of src/game/script and src/game/ui) a bare `long` / `unsigned long` is refused:
#   int32_t / uint32_t where Windows meant 4 bytes; LONG / DWORD (4 bytes in every shim) for Windows API words; WinLong (pre_x64.h) for the
#   4-byte word of an MSVC Interlocked intrinsic; int64_t / intptr_t where 64 bits or a pointer are meant.
# `long long` and `long double` have one size on both and stay. A line that must name long (an MSVC-only branch, a check that refuses long)
# carries "lp64-ok: <why>" on it or on the line before. Third-party code and the 32-bit DLL tree: lp64_allow.tsv, with the reason.
# wchar_t: a guest UTF-16 text read as wchar_t (AP(wchar_t, ..), gp<wchar_t>, a (wchar_t*) cast) outside a Windows-only #if branch is refused:
# char16_t there (wchar_t is 4 bytes on Linux: two UTF-16 units would be read as one character).
#   python lp64_check.py            -> "LP64 OK: N files" or one line per finding + "LP64 FAIL: N"
#   python lp64_check.py --plant    -> planted findings (a long in a save header, a guest text as wchar_t) must be caught: "LP64 PLANT CAUGHT"
#   python lp64_check.py --list     -> every finding, allowed ones too (the audit list)
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.normpath(os.path.join(HERE, '..', '..'))                      # src/
ROOTS = ('x64', 'game/script', 'game/ui')
SKIP_DIRS = {'_retired', '.git', '__pycache__', 'obj', 'out', 'gen_src'}
EXTS = ('.c', '.cc', '.cpp', '.h', '.hpp', '.inl', '.inc')
LONG = re.compile(r'\b(?:(?:unsigned|signed)\s+)?long\b(?!\s+(?:long|double)\b)')
GUEST_WIDE = re.compile(r'\bAP\(\s*(?:const\s+)?wchar_t\b|\bgp<\s*(?:const\s+)?wchar_t\b|\(\s*(?:const\s+)?wchar_t\s*\*\s*\)|reinterpret_cast<\s*(?:const\s+)?wchar_t\s*\*')
PLANTS = ('struct SaveHeader { uint32_t magic; long size; };\n',
          '#ifdef __linux__\nvoid f(Cpu& c) { const std::wstring g = AP(wchar_t, 0); }\n#endif\n')
TOKENS = re.compile(r'//[^\n]*|/\*.*?\*/|R"(\w*)\(.*?\)\1"|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
WIN_IF = re.compile(r'#\s*(?:ifdef\s+_WIN32|if\s+defined\s*\(?\s*_WIN32|if\s+_WIN32|ifndef\s+__linux__|if\s+!\s*defined\s*\(?\s*__linux__|ifdef\s+_MSC_VER|if\s+defined\s*\(?\s*_MSC_VER)\b')
NOT_WIN_IF = re.compile(r'#\s*(?:ifdef\s+__linux__|if\s+defined\s*\(?\s*__linux__|ifndef\s+_WIN32|if\s+!\s*defined\s*\(?\s*_WIN32)\b')

def strip(text):
    """comments and string / char literals blanked, line breaks kept"""
    return TOKENS.sub(lambda m: '\n' * m.group(0).count('\n') or ' ', text)

def windows_only(code):
    """per line (1-based): True inside an #if branch that only Windows compiles"""
    out, stack = [False], []                                                 # stack of [kind, in_else]; kind 'w' (Windows), 'n' (not Windows), '' (other)
    for line in code.split('\n'):
        s = line.strip()
        if s.startswith('#'):
            if re.match(r'#\s*if', s): stack.append(['w' if WIN_IF.match(s) else 'n' if NOT_WIN_IF.match(s) else '', False])
            elif re.match(r'#\s*(else|elif)', s) and stack: stack[-1][1] = True
            elif re.match(r'#\s*endif', s) and stack: stack.pop()
        out.append(any((k == 'w' and not e) or (k == 'n' and e) for k, e in stack))
    return out

def find(text):
    code = strip(text)
    raw = text.split('\n')
    win = windows_only(code)
    hits = []
    for k, line in enumerate(code.split('\n'), 1):
        marked = 'lp64-ok' in raw[k - 1] or (k > 1 and 'lp64-ok' in raw[k - 2])
        for m in LONG.finditer(line):
            if re.search(r'\blong\s*$', line[:m.start()]): continue          # second word of `long long`
            hits.append((k, 'long', line.strip(), marked))
        if GUEST_WIDE.search(line) and not win[k]: hits.append((k, 'wchar_t', line.strip(), marked))
    return hits

def allow_rules():
    rules = []
    for l in open(os.path.join(HERE, 'lp64_allow.tsv'), encoding='utf-8'):
        if l.startswith('#') or not l.strip(): continue
        f = l.rstrip('\n').split('\t')
        rules.append((f[0], f[1], f[2] if len(f) > 2 else ''))                # path prefix (from src/), what (long | wchar_t | *), reason
    return rules

def allowed(rules, path, what):
    return any(path.startswith(p) and w in ('*', what) for p, w, _ in rules)

def files():
    for r in ROOTS:
        for d, dirs, fs in os.walk(os.path.join(SRC, r)):
            dirs[:] = [x for x in dirs if x not in SKIP_DIRS]
            for f in sorted(fs):
                if f.endswith(EXTS): yield os.path.relpath(os.path.join(d, f), SRC).replace('\\', '/')

def main():
    if '--plant' in sys.argv:
        caught = [bool([h for h in find(p) if not h[3]]) for p in PLANTS]
        print('LP64 PLANT CAUGHT' if all(caught) else 'LP64 PLANT MISSED %s' % caught); return 0 if all(caught) else 1
    rules, bad, n, every = allow_rules(), [], 0, []
    for rel in files():
        n += 1
        for k, what, line, marked in find(open(os.path.join(SRC, rel), encoding='utf-8', errors='replace').read()):
            every.append('%s:%d: %s%s: %s' % (rel, k, what, ' (lp64-ok)' if marked else '', line[:150]))
            if not marked and not allowed(rules, rel, what): bad.append(every[-1])
    for l in (every if '--list' in sys.argv else bad): print(l)
    print('LP64 %s: %d files%s' % ('OK' if not bad else 'FAIL', n, '' if not bad else ', %d bare long / guest wchar_t outside lp64_allow.tsv' % len(bad)))
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
