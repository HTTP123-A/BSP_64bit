"""An object that a game function has built in a local must not be handed on word by word when its address is kept somewhere: an observer (the watched
unit's list points at it), a LuaObject (the slot list of the Lua state), a list node, a lock. The copy has another address: the one that gets it
takes the copy off the list, the local stays on it, and the list writes into dead stack memory later (elevator_write_state_6fbfd0, 25.12.2026: each
save of a carrier with a plane on its lift). Such an object is built where the called function finds its argument: e.call_inplace, OnGameStack + callPlaced,
x32::asm_call_object, ExeFrame.
Looked for, function by function: a local whose address went into a game call and whose words (first, second, third) are then copied into an
argument list, an argument array or another object. moved_objects.tsv says why nobody keeps the address, for the function that makes the object
(* <TAB> function <TAB> why) or for one place (file, function, local, why); else the check fails. Exit 0 = every hit explained, 1 = a new one, or a line without its hit.   moved_objects.py [--selftest] [--list]"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
NOTES = Path(__file__).with_suffix('.tsv')
TREES = ('src/game', 'src/x64/clean/own')
SKIP = ('/tests/', '/harness/', '/_retired/', 'exe/addresses.h')
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
NAME_OF = re.compile(r'([\w~]+)\s*\([^;{}]*\)[^;{}()]*\{')
E_LOCAL = re.compile(r'\b(\w+) = e\.local\(')
HOST_LOCAL = re.compile(r'(?m)^\s+(?:const )?(?:[A-Z]\w*(?:<[^;>]*>)?|[su](?:32|8|16)|Word) (\w+)(?:\[(?:\d|0x)\w*\])?(?:\{[^;{}]*\})?;')
GAME = r'(?:\bcall\w*(?:<[^;()]*>)?|\bexe::\w+|\bExeThis<\w+>|\bfastcall<[^;()]*>|\bthiscall<[^;()]*>|\bvcall<[^;()]*>|\bgame::\w+|\bh\.\w+)\('


def functions(text):
    """(name, body) of every function body: from a `{` at depth 0 (namespaces do not count) to its `}`"""
    depth, start, name, out, opened = 0, None, '', [], []
    for m in re.finditer(r'[{}]|"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)\'', text):
        c = m[0]
        if c == '{':
            head = text[max(0, m.start() - 600):m.end()]
            head = head[max(head.rfind(';', 0, -1), head.rfind('}', 0, -1), head.rfind('{', 0, -1)) + 1:]
            is_space = start is None and re.search(r'\bnamespace\b[\w:\s]*\{$|\bextern\s+"C(?:\+\+)?"\s*\{$|\b(?:struct|class|union)\b[^()]*\{$', head)
            opened.append(bool(is_space))
            if start is None and not is_space:
                named = re.findall(r'([\w~]+)\s*\(', head)
                start, name, depth = m.end(), named[0] if named else '?', len(opened)
        elif c == '}' and opened:
            if start is not None and len(opened) == depth:
                out.append((name, text[start:m.start()]))
                start = None
            opened.pop()
    return out


def getters(body, pattern, end):
    """the game functions that got the local before `end`: the name behind the last :: of a call's target"""
    names = set()
    for m in re.finditer(pattern, body[:end]):
        line = m[0]
        target = re.match(r'(?:e\.)?call\w*\(\s*(?:e, )?([\w:]+)', line) or re.match(r'[\w:.]*?(\w+)(?:<[^;()]*>)?\(', line)
        names.add(target[1].split('::')[-1] if target else '?')
    return names


def moved(body):
    """{local: who got its address} for the locals whose words are copied on after a game call got their address"""
    found = {}
    for local in dict.fromkeys(E_LOCAL.findall(body)):
        x = re.escape(local)
        lent = r'\b(?:e\.)?call\w*\([^;]*?(?:, |\{|\()%s(?=, ?\{|\}|, |\))' % x
        word = r'e\.r32\(%s(?: \+ (?:4 \* \w+|\w+ \* 4|4u? \* \(?\w+\)?\w*))\)' % x
        listed = r'e\.r32\(%s\)[^;]{0,40}e\.r32\(%s \+ (?:0x)?0?4u?\)[^;]{0,40}e\.r32\(%s \+ (?:0x)?0?8u?\)' % (x, x, x)
        copied = re.search(r'\w+\[[^\]]*\] = ' + word, body) or re.search(r'e\.w32\([^;]*, ' + word, body) or re.search(listed, body)
        if copied and (who := getters(body, lent, copied.start())):
            found[local] = who
    for local in dict.fromkeys(HOST_LOCAL.findall(body)):
        x = re.escape(local)
        lent = GAME + r'[^;]*?(?:&%s\b(?!\.|->|\[)|[(,{] ?%s(?=[,)}]))' % (x, x)
        field = r'(?:\b%s(?:\.\w+(?:\[\d+\])?|\[\d+\]))' % x
        at = r'at<\w+>\(&?%s, \w+\)' % x
        copied = re.search(r'%s, %s, %s' % (field, field, field), body) or re.search(r'%s, %s, %s' % (at, at, at), body)
        if copied and (who := getters(body, lent, copied.start())):
            found[local] = who
    return found


def scan(root=ROOT):
    hits = {}
    for tree in TREES:
        for path in sorted((root / tree).rglob('*')):
            rel = path.relative_to(root).as_posix()
            if path.suffix not in ('.h', '.cpp', '.inl', '.hpp') or any(s in '/' + rel for s in SKIP):
                continue
            text = COMMENT.sub(lambda m: '\n' * m[0].count('\n'), path.read_text('utf-8', errors='replace'))
            if 'e.local(' not in text and '&' not in text:
                continue
            for name, body in functions(text):
                for local, who in moved(body).items():
                    hits[rel, name, local] = who
    return hits


def check(hits, notes):
    bad, said, builders = [], set(), set()
    for line in notes.splitlines():
        if line and line[0] != '#':
            part = line.split('\t')
            if part[0] == '*' and len(part) == 3 and part[2].strip():
                builders.add(part[1])
            elif len(part) == 4 and part[3].strip():
                said.add(tuple(part[:3]))
            else:
                bad.append('neither "file, function, local, why it may move" nor "*, builder, why what it makes may move": ' + line)
    open_ = {key: who for key, who in hits.items() if not who <= builders}
    bad += ['%s: %s copies the words of `%s`, whose address %s got: does anything keep that address? '
            'Build it in the argument slot, or say in moved_objects.tsv why it may move' % (*key, ', '.join(sorted(open_[key]))) for key in sorted(set(open_) - said)]
    bad += ['%s: %s does not copy `%s` any more, its line can go' % key for key in sorted(said - set(open_))]
    bad += ['nothing that %s makes is copied any more, its line can go' % name for name in sorted(builders - {n for who in hits.values() for n in who})]
    return bad


PLANT_GAME = '''template <class E>
void plant_write(E& e, u32 s, u32 ref) {
    const u32 obj = e.local(24);
    call_v(e, kCopyConstruct, obj, {s + 0x20});
    u32 args[8] = {0, 1};
    for (u32 i = 0; i < 6; ++i) args[2 + i] = e.r32(obj + 4 * i);
    e.call(kWrite, ref, args, 8, 0);
}'''
PLANT_OWN = '''namespace game {
void plantWrite(Site* self, Writer* writer) {
    FollowObserverMember copy;
    exe::FollowObserverMember_CopyConstruct(&copy, &self->field_4);
    exe::SaveWriter_WriteObserverRef(writer, 0, 1, copy.field_0, copy.field_4, copy.field_8, copy.field_C);
}
}'''
GOOD = '''template <class E>
void good_write(E& e, u32 s, u32 ref) {
    const u32 from[1] = {s + 0x20};
    e.call_inplace(kCopyConstruct, from, 1, 24, kWrite, ref, 0);
    const u32 at = e.local(12);
    call_v(e, kPlace, s, {at});
    e.wf(s + 4, e.rf(at));
}'''


def plant():
    ok = True
    for what, text, want in (('words of a watcher, game side', PLANT_GAME, 1), ('words of a watcher, own side', PLANT_OWN, 1), ('built in place', GOOD, 0)):
        hits = {('plant', name, local): who for name, body in functions(text) for local, who in moved(body).items()}
        told = check(hits, '')
        good = len(told) == want
        ok &= good
        print('plant %-32s %s' % (what, 'ok' if good else 'NOT SEEN' if want else 'FALSE ALARM: ' + told[0]))
    good = bool(check({}, 'a\tb\tc\twhy'))
    print('plant %-32s %s' % ('a line without its hit', 'ok' if good else 'NOT SEEN'))
    return ok and good


if __name__ == '__main__':
    if '--selftest' in sys.argv and not plant():
        sys.exit(1)
    hits = scan()
    if '--list' in sys.argv:
        for key in sorted(hits):
            print('\t'.join(key) + '\t' + ' '.join(sorted(hits[key])))
        sys.exit(0)
    bad = check(hits, NOTES.read_text('utf-8') if NOTES.exists() else '')
    print('\n'.join(bad))
    print('moved_objects: %d object(s) copied word by word, %d fault(s)' % (len(hits), len(bad)))
    sys.exit(1 if bad else 0)
