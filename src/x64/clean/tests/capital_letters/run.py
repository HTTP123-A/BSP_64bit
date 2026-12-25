# run.py - the capital letters of texts that are drawn in capitals ("^" keys, fonts with capitals only): own/text/capital_letters.h, one rule for both.
#   python -B src/x64/clean/tests/capital_letters/run.py [--plant] [--cxx g++]      exit 0 = all hold; --plant: every fault put in must be found
#   L1 every Vietnamese letter (12 vowels in 6 tones, d with stroke) has its capital: the result page read "HOàN THàNH"
#   L2 a letter that is changed becomes the capital that Unicode gives it; no capital is changed again
#   L3 tools/loc/layout.py upper_latin (offline pictures, letters of the font atlases) is the same rule
#   L4 the game's two ways to capitals end in it: capitalOf (a single letter, "^" keys) and makeCapitals (a whole text), and nobody has a rule of his own
import ctypes, os, re, subprocess, sys, unicodedata
if os.name == 'nt': ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path[:0] = [os.path.join(REPO, 'tools', 'loc'), os.path.join(REPO, 'tools', 'build')]
import layout
CXX = sys.argv[sys.argv.index('--cxx') + 1] if '--cxx' in sys.argv else None if os.name == 'nt' else 'g++'
RULE, WIDE, LINES, KEYS = (C + '/own/' + f for f in ('text/capital_letters.h', 'text/wide_string.cpp', 'menu/widgets/text_lines.cpp', 'menu/localization_resolve_key.cpp'))
VIETNAMESE = [unicodedata.normalize('NFC', v + tone) for v in 'aăâeêioôơuưy' for tone in ('', '\u0300', '\u0301', '\u0309', '\u0303', '\u0323')] + ['đ']
SITES = [(WIDE, 'return latinCapital(call<u16>(exe::fn::other::upperCaseOfRuntime, 0, {letter}));'),
         (WIDE, 's->characters.get()[i] = capitalOf(language, s->characters.get()[i]);'),
         (LINES, 'if (w->font->isUpperCaseOnly) call(::game::exe::fn::menu::upperCase,'),
         (KEYS, 'exe::Localization_UppercaseCodeUnit(')]


def built(header, name):
    """{small: capital} of a header with the rule"""
    out = os.path.join(REPO, 'out', 't', 'capital_letters', name); os.makedirs(out + '/own/text', exist_ok=True); os.makedirs(out + '/tests/capital_letters', exist_ok=True)
    with open(out + '/own/text/capital_letters.h', 'w', encoding='utf-8') as f: f.write(header)
    src = out + '/tests/capital_letters/test.cpp'
    with open(src, 'w', encoding='utf-8') as f: f.write(open(HERE + '/capital_letters_test.cpp', encoding='utf-8').read())
    exe = os.path.join(out, 'test.exe' if os.name == 'nt' else 'test')
    if CXX: cmd, env = [CXX, '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror', src, '-o', exe], None
    else:
        import toolchain
        cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/utf-8', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, src], toolchain.env()
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: sys.exit('does not compile:\n' + (r.stdout + r.stderr).decode('utf-8', 'replace')[-2000:])
    lines = subprocess.run([exe], capture_output=True, text=True, check=True).stdout.split()
    return {int(a, 16): int(b, 16) for a, b in zip(lines[::2], lines[1::2])}


def problems(rule, texts):
    bad = []
    runtime = lambda c: c - 32 if 0x61 <= c <= 0x7A else c                    # towupper of the game's runtime
    capital = lambda c: rule.get(runtime(c), runtime(c))
    wrong = [v for v in VIETNAMESE if chr(capital(ord(v))) != v.upper()]
    if wrong: bad.append('L1 %d Vietnamese letters without their capital: %s' % (len(wrong), ' '.join(wrong[:12])))
    for a, b in sorted(rule.items()):
        if chr(a).upper() != chr(b): bad.append('L2 U+%04X %s becomes U+%04X %s, Unicode says %s' % (a, chr(a), b, chr(b), chr(a).upper())); break
    again = [b for b in rule.values() if capital(b) != b]
    if again: bad.append('L2 the capital U+%04X is changed again' % again[0])
    other = [c for c in range(0x10000) if layout.upper_latin(c) != capital(c)]
    if other: bad.append('L3 layout.py upper_latin says another capital for U+%04X (%d letters)' % (other[0], len(other)))
    bad += ['L4 %s: lost "%s"' % (os.path.relpath(f, REPO), want) for f, want in SITES if want not in texts[f]]
    bad += ['L4 %s has a rule for capitals of its own' % os.path.relpath(f, REPO) for f in (LINES, KEYS) if re.search(r"0x1EA0|u1EA0|- \('a' - 'A'\)", texts[f])]
    return bad


def main():
    header, texts = open(RULE, encoding='utf-8').read(), {f: open(f, encoding='utf-8').read() for f, _ in SITES}
    bad = problems(built(header, 'now'), texts)
    for b in bad: print('FAIL', ascii(b)[1:-1])
    if bad: return 1
    print('capital_letters OK: %d Vietnamese letters, one rule for "^" keys and capital fonts' % len(VIETNAMESE))
    if '--plant' not in sys.argv: return 0
    plants = [('L1', 'grave stays', 'if (c >= u\'\\u00E0\' && c <= u\'\\u00FE\' && c != u\'\\u00F7\')', 'if (c >= u\'\\u00E1\' && c <= u\'\\u00FE\' && c != u\'\\u00F7\')', RULE),
              ('L1', 'horn stays', 'c == u\'\\u01A1\' || c == u\'\\u01B0\'', 'c == u\'\\u01A1\'', RULE),
              ('L1', 'two marks stay', '|| (c >= u\'\\u1EA0\' && c <= u\'\\u1EFF\')', '', RULE),
              ('L2', 'the division sign', ' && c != u\'\\u00F7\'', '', RULE),
              ('L3', 'Latin Extended-A stays', '(c >= u\'\\u014A\' && c <= u\'\\u0177\') || ', '', RULE),
              ('L4', 'single letters go without (24.12)', 'latinCapital(call<u16>(exe::fn::other::upperCaseOfRuntime, 0, {letter}))', 'call<u16>(exe::fn::other::upperCaseOfRuntime, 0, {letter})', WIDE)]
    ok = True
    for n, (rule, name, old, new, file) in enumerate(plants):
        if (header if file == RULE else texts[file]).count(old) != 1: print('  plant %s: its line is gone' % name); ok = False; continue
        found = problems(built(header.replace(old, new), 'plant%d' % n), texts) if file == RULE else problems(built(header, 'now'), dict(texts, **{file: texts[file].replace(old, new)}))
        hit = [b for b in found if b.startswith(rule)]
        print('  plant %-34s %s' % (name, 'caught: ' + ascii(hit[0])[1:110] if hit else 'NOT CAUGHT')); ok &= bool(hit)
    return 0 if ok else 1


sys.exit(main())
