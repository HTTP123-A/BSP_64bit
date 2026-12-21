"""marshal_gen.py - twin marshallers from type tables (Buoc 2a S1, docs/arch/test_tools.md "Twin judge").

  python -B tools/native64/marshal_gen.py gen        every tools/native64/types/<Type>.tsv -> src/x64/clean/own/native64/marshal_<type>.h
  python -B tools/native64/marshal_gen.py check      (test_rules) the committed headers are what gen writes, and every table passes the static round trip
  python -B tools/native64/marshal_gen.py selftest   planted tables: an ignore with no reason, a dropped field, overlaps, unknown rules must fail

A type table maps the exe's layout of one object (the shell, a Legacy32 struct with offset asserts) to its 64-bit twin (an owner, shared/handles.h).
Lines (tab separated, '#' comments):
  type    NAME                       the type's name (file marshal_<snake name>.h, struct <NAME>Marshal)
  shell   STRUCT  SIZE               the C++ struct of the exe layout and its size (hex)
  native  STRUCT                     the owner's struct
  class   TABLE MAKER                a part that is an object of its own: its class table and its constructor (owned_fields follows its users by class, H1 section 11)
  within  TYPE OFFSET COUNT STRIDE   where the part lies: COUNT of them from OFFSET of TYPE, STRIDE apart (that type keeps the bytes as ignore naming this type)
  field   OFFSET SIZE SHELL NATIVE RULE    one exe field (OFFSET, SIZE hex) -> one native member, RULE:
          copy                       the value as it is (static_cast between the two member types)
          copy(LOW..HIGH)            the same for a place number: import refuses a value outside LOW .. HIGH (the native code uses it as an index)
          ptr->ptr[(BYTES)]          a pointer to a shell that stays a shell: a real T* (or a Ref<T>) to the same place; import needs BYTES (default 4) of a
                                     known block there
          ptr->handle(OWNERS; SHELL; MARSHAL)   a pointer to a shell (struct SHELL) whose twin is an owner: native Handle; an object with no owner yet is adopted
                                     by its own marshaller MARSHAL; include the header after SHELL and OWNERS are declared; export = OWNERS.shellOf(handle)
          ptr->owner(OWNERS; SHELL; MARSHAL)    the same, but the native member is a plain pointer to the other owner (N*): for links of objects that live and end together
                                     (the nodes of a planned way). Adopted like ptr->handle, also in a ring; export = OWNERS.shellOf(pointer)
          String->std::string        the game's 8-byte text -> std::string (export keeps an unchanged shell text, else assigns)
          Vector->range              checked vector header to native pointers into game storage
          Vector->list               the 16-byte checked vector header -> a list type of the owner with read(header, check, field) and write(header); write keeps the block of an equal
                                     list and takes a new one else, so the round trip starts from the shell's own header, as for the other containers
          Table->list                a count and the places behind it inside the object (a ship's 128 neighbours): the native member reads and writes it as for Vector->list. The
                                     places behind the count are not the list's: they keep their words, so the round trip starts from the shell's own bytes, as for the containers
          Array->vector(T)           the game's 12-byte array of plain T -> std::vector<T> (export keeps an unchanged array, else rebuilds it)
          Array->pointers(T; ROOM)   the game's 12-byte array of Ref<T> (pointers to shells that stay shells, S3b 20.12) -> the native member as OwnedVector<T*>, and the
                                     array's capacity word -> the native member ROOM (s32): the native code keeps the game's growth rule in ROOM, export gives the shell back
                                     the same count, capacity and items (the block grows through the game's own Array::reserve, as the exe's row did); every item must lie in a
                                     known block (import). The owner took the list over: emptyPointers empties the whole array
          ignore(REASON)             bytes the marshaller leaves alone (they stay in the shell; the judge still compares them). REASON is required and is
                                     printed in every verdict of the type's twin rows
  row     VA NAME MODE [mask(OFFSET SIZE: REASON)] [through(FINDER)] [arg(N)]   a row judged as a twin. MODE: make (the row makes the object, `this` or its answer: no
                                     import), use (import + export), end (destructor: the owner ends in the row). Export = every owner there is. mask = shell bytes not compared after the row, with the reason
                                     (printed in the verdict): only for words the exe writes into a dying object. through(FINDER) (S3b): the row's `this` is another object that holds
                                     shells of this type (a Cloud holds its kind); FINDER names the function that lists them (native64::registerThrough<...>("FINDER")); MODE is `use`. arg(N) (S3b): the shell is the Nth stack argument of the row (1 = the first behind the return address), not `this` (ecx): a constructor that is given the kind.
A settings type has `fixed` lines instead of shell and field lines: words of the exe's fixed data that moved into one owner object. The game fills the owner where
the exe sets the word; the judge carries the words over before a row and back after it. Rows of the table are rows without an object; an object's rows that touch the
settings, too, name them where they are registered (registerTwin<..., FixedTwin<...>>).
  fixed   VA SIZE EXE-NAME NATIVE copy      EXE-NAME is the var of src/game/exe/exe.tsv at VA
Static round trip (check): every byte of the shell is covered by exactly one field line; a byte no rule covers would not survive export(import(x)) == x.
The judge runs the real round trip on every made-up start state of a twin row (judge/eps/patch_twin.py, check_shell)."""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE))
TYPES = os.path.join(HERE, 'types'); OUT = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'native64')
MODES = {'make': 'kTwinExport', 'use': 'kTwinImport | kTwinExport', 'end': 'kTwinImport'}
FIXED_SIZES = (1, 2, 4, 8)
LINKS = ('ptr->handle', 'ptr->owner')                                     # rules that name another type's owners


def exe_vars():
    """name -> address of every fixed datum of the exe (src/game/exe/exe.tsv)"""
    out = {}
    for l in open(os.path.join(REPO, 'src', 'game', 'exe', 'exe.tsv'), encoding='utf-8', errors='replace'):
        p = l.split('\t')
        if len(p) > 2 and p[0] == 'var': out[p[2]] = int(p[1], 16)
    return out


class TableError(Exception): pass


def snake(name): return re.sub(r'(?<!^)(?=[A-Z])', '_', name).lower()
def cstr(s): return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'


def parse(text, src='table'):
    t = {'type': None, 'shell': None, 'size': None, 'native': None, 'fields': [], 'rows': [], 'fixed': []}
    for n, line in enumerate(text.splitlines(), 1):
        if not line.strip() or line.lstrip().startswith('#'): continue
        f = line.rstrip('\r').split('\t'); k = f[0]
        where = '%s:%d' % (src, n)
        if k == 'type': t['type'] = f[1].strip()
        elif k == 'shell': t['shell'] = f[1].strip(); t['size'] = int(f[2], 16)
        elif k == 'native': t['native'] = f[1].strip()
        elif k == 'class':                                                    # an object of its own inside another (owned_fields follows its users by class)
            if len(f) != 3 or not all(re.fullmatch(r'[0-9A-Fa-f]{6,8}', x.strip()) and int(x, 16) for x in f[1:3]): raise TableError('%s: class CLASS-TABLE MAKER (hex)' % where)   # both, not zero (W1 plants)
            t['class'] = (int(f[1], 16), int(f[2], 16))
        elif k == 'within':
            if len(f) < 5 or not all(re.fullmatch(r'[0-9A-Fa-f]+', x.strip()) for x in f[2:5]): raise TableError('%s: within TYPE OFFSET COUNT STRIDE (hex)' % where)
            t['within'] = (f[1].strip(), int(f[2], 16), int(f[3], 16), int(f[4], 16))
        elif k == 'field':
            if len(f) < 6: raise TableError('%s: a field line needs OFFSET SIZE SHELL NATIVE RULE' % where)
            off, size = int(f[1], 16), int(f[2], 16); rule = f[5].strip()
            m = re.fullmatch(r'(copy|ptr->ptr|ptr->handle|ptr->owner|String->std::string|Array->vector|Array->pointers|Vector->range|Vector->list|Table->list|ignore)(?:\((.*)\))?', rule)
            if not m: raise TableError('%s: unknown rule %r (copy, ptr->ptr, ptr->handle(OWNERS; SHELL; MARSHAL), ptr->owner(OWNERS; SHELL; MARSHAL), String->std::string, Array->vector(T), Array->pointers(T; ROOM), ignore(REASON))' % (where, rule))
            kind, arg = m[1], (m[2] or '').strip()
            if kind == 'copy' and arg and not re.fullmatch(r'\d+\.\.\d+', arg): raise TableError('%s: copy takes a range of numbers or nothing: copy(0..9)' % where)
            if kind == 'ignore' and not arg: raise TableError('%s: ignore needs a reason: ignore(why these bytes need no marshalling)' % where)
            if kind in LINKS and len([x for x in arg.split(';') if x.strip()]) != 3: raise TableError("%s: %s needs the owners, the other object's shell struct and its marshaller: %s(owners(); Shell; TypeMarshal)" % (where, kind, kind))
            if kind == 'Array->vector' and not arg: raise TableError('%s: Array->vector needs the element type: Array->vector(T)' % where)
            if kind == 'Array->pointers' and len([x for x in arg.split(';') if x.strip()]) != 2: raise TableError('%s: Array->pointers needs the element shell struct and the native member for the capacity: Array->pointers(T; room)' % where)
            want = {'Vector->range': 16, 'Vector->list': 16, 'ptr->ptr': 4, 'ptr->handle': 4, 'ptr->owner': 4, 'String->std::string': 8, 'Array->vector': 12, 'Array->pointers': 12}.get(kind)
            if want and size != want: raise TableError('%s: %s covers %d bytes, not %d' % (where, kind, want, size))
            if kind != 'ignore' and (f[3].strip() in ('', '-') or f[4].strip() in ('', '-')): raise TableError('%s: %s needs both members' % (where, kind))
            t['fields'].append({'off': off, 'size': size, 'shell': f[3].strip(), 'native': f[4].strip(), 'kind': kind, 'arg': arg, 'where': where})
        elif k == 'fixed':
            if len(f) < 6: raise TableError('%s: a fixed line needs VA SIZE EXE-NAME NATIVE RULE(copy)' % where)
            va, size = int(f[1], 16), int(f[2], 16)
            if f[5].strip() != 'copy': raise TableError('%s: a fixed word has the rule copy only' % where)
            if size not in FIXED_SIZES: raise TableError('%s: a fixed word has 1, 2, 4 or 8 bytes' % where)
            if exe_vars().get(f[3].strip()) != va: raise TableError('%s: exe.tsv has no var %s at %08X' % (where, f[3].strip(), va))
            t['fixed'].append({'va': va, 'size': size, 'name': f[3].strip(), 'native': f[4].strip(), 'where': where})
        elif k == 'row':
            if len(f) < 4 or f[3].strip() not in MODES: raise TableError('%s: row VA NAME MODE(make|use|end) [mask(OFFSET SIZE: REASON)]' % where)
            mask = None; via = None; selfarg = 0
            for extra in (x.strip() for x in f[4:] if x.strip()):
                if extra.startswith('arg('):
                    m = re.fullmatch(r'arg\(\s*([1-9][0-9]?)\s*\)', extra)
                    if not m: raise TableError('%s: arg needs the number of the stack argument: arg(2)' % where)
                    selfarg = int(m[1]); continue
                if extra.startswith('through('):
                    m = re.fullmatch(r'through\(\s*([A-Za-z_]\w*)\s*\)', extra)
                    if not m: raise TableError('%s: through needs the name of a finder: through(cloud)' % where)
                    if f[3].strip() != 'use': raise TableError('%s: a through row is a `use` row' % where)
                    via = m[1]; continue
                m = re.fullmatch(r'mask\(\s*(?:0x)?([0-9A-Fa-f]+)\s+(?:0x)?([0-9A-Fa-f]+)\s*:\s*(.*)\)', extra)
                if not m or not m[3].strip(): raise TableError('%s: mask needs OFFSET SIZE and a reason: mask(10 4: why)' % where)
                mask = (int(m[1], 16), int(m[2], 16), m[3].strip())
            t['rows'].append({'va': int(f[1], 16), 'name': f[2].strip(), 'mode': f[3].strip(), 'mask': mask, 'via': via, 'arg': selfarg})
        else: raise TableError('%s: unknown line %r' % (where, k))
    for k in ('type', 'native') if t['fixed'] else ('type', 'shell', 'native'):
        if not t[k]: raise TableError('%s: no %s line' % (src, k))
    if t['fixed'] and (t['shell'] or t['fields']): raise TableError('%s: a settings type (fixed lines) has no shell: give the object its own table' % src)
    for r in t['rows']:
        if t['fixed'] and (r['mode'] != 'use' or r['mask']): raise TableError('%s: a row of a settings type is `use` with no mask (it has no object)' % src)
    return t


def render_fixed(t, src):
    """a settings type: words of the exe's fixed data that moved into one owner object"""
    T = t['type']; M = T + 'Marshal'
    L = ['// marshal_%s.h - GENERATED by tools/native64/marshal_gen.py from tools/native64/types/%s: do not edit (test_rules regenerates and compares).' % (snake(T), src),
         "// Fixed data of the exe <-> native %s (one settings owner): the game fills it where the exe sets the words, the judge imports and exports them." % t['native'],
         '#pragma once', '#include "own/native64/marshal.h"', '#include <cstddef>', '#include <cstring>', '#include <type_traits>', '',
         'namespace game::native64 {', 'struct %s {' % M, '    static constexpr const char* kType = %s;' % cstr(T),
         '    static constexpr const char* kNotes = %s;' % cstr('fixed words: ' + ', '.join(f['name'] for f in t['fixed'])),
         '    static constexpr FixedWord kFixed[] = {'] + ['        {0x%X, %s, %d},' % (f['va'], cstr(f['name']), f['size']) for f in t['fixed']] + ['    };']
    L += ['    static constexpr TwinRowSpec kRows[] = {'] + (['        {0x%X, %s, %s, 0, 0, nullptr},' % (r['va'], cstr(r['name']), MODES[r['mode']]) for r in t['rows']] or ['        {0, "", 0, 0, 0, nullptr},']) + ['    };']
    L += ['    // at(i) = where word i lies (its place in the exe, or a copy)', '    template <class N, class AT_> static void importFixed(N& to, AT_ at) {']
    for i, f in enumerate(t['fixed']): L += ['        static_assert(sizeof(to.%s) == %d, "%s: %s is not %d bytes (a bool would not give back every value)");' % (f['native'], f['size'], T, f['native'], f['size']), '        std::memcpy(&to.%s, at(%d), %d);' % (f['native'], i, f['size'])]
    L += ['    }', '    template <class N, class AT_> static void exportFixed(const N& from, AT_ at) {'] + ['        std::memcpy(at(%d), &from.%s, %d);' % (i, f['native'], f['size']) for i, f in enumerate(t['fixed'])] + ['    }']
    return '\n'.join(L + ['};', '}  // namespace game::native64', '']), []


def coverage(t):
    """-> (uncovered byte list, overlap texts)"""
    owner = [None] * t['size']; over = []
    for fl in t['fields']:
        if fl['off'] + fl['size'] > t['size']: over.append('%s: +%X..+%X lies past the shell (0x%X bytes)' % (fl['where'], fl['off'], fl['off'] + fl['size'] - 1, t['size'])); continue
        for i in range(fl['off'], fl['off'] + fl['size']):
            if owner[i] is not None: over.append('%s: byte +%X is also in %s' % (fl['where'], i, owner[i]['where']))
            owner[i] = fl
    return [i for i, o in enumerate(owner) if o is None], over


def spans(bytes_):
    out = []
    for i in bytes_:
        if out and out[-1][1] == i: out[-1][1] = i + 1
        else: out.append([i, i + 1])
    return out


def span_text(s): return ', '.join('+%X..+%X' % (a, b - 1) for a, b in s) or 'none'


def render(t, src):
    if t['fixed']: return render_fixed(t, src)
    unc, over = coverage(t)
    if over: raise TableError('; '.join(over))
    T = t['type']; M = T + 'Marshal'; S = t['size']
    ign = [f for f in t['fields'] if f['kind'] == 'ignore']
    cont = [f for f in t['fields'] if f['kind'] in ('String->std::string', 'Array->vector', 'Array->pointers', 'Vector->list', 'Table->list')]
    notes = '; '.join('ignore +%X..+%X: %s' % (f['off'], f['off'] + f['size'] - 1, f['arg']) for f in ign)
    unc_text = 'exe bytes no rule covers: ' + span_text(spans(unc))
    L = ['// marshal_%s.h - GENERATED by tools/native64/marshal_gen.py from tools/native64/types/%s: do not edit (test_rules regenerates and compares).' % (snake(T), src),
         '// Shell %s (0x%X bytes, the exe layout) <-> native %s (a 64-bit owner). Rules, see marshal_gen.py:' % (t['shell'], S, t['native'])]
    for f in sorted(t['fields'], key=lambda f: f['off']):
        L.append('//   +%-3X..+%-3X %-22s %s%s' % (f['off'], f['off'] + f['size'] - 1, f['kind'] + ('(%s)' % f['arg'] if f['arg'] and f['kind'] != 'ignore' else ''),
                                                 ('%s -> %s' % (f['shell'], f['native'])) if f['kind'] != 'ignore' else '', f['arg'] if f['kind'] == 'ignore' else ''))
    L += ['// ' + unc_text[0].upper() + unc_text[1:] + '.',
          '#pragma once', '#include "own/native64/marshal.h"', '#include <cstddef>', '#include <string>', '#include <string_view>', '#include <type_traits>', '#include <vector>', '',
          'namespace game::native64 {', 'struct %s {' % M,
          '    static constexpr const char* kType = %s;' % cstr(T),
          '    static constexpr std::uint32_t kSize = %d;' % S,   # decimal: own/CONVENTIONS.md allows hex only in layout asserts and row lines (exe_names.py)
          '    static constexpr const char* kNotes = %s;' % cstr(notes),
          '    static constexpr const char* kUncovered = %s;' % cstr(unc_text),
          '    static constexpr Span kIgnored[] = {%s};' % (', '.join('{%d, %d}' % (f['off'], f['size']) for f in ign) or '{0, 0}'),
          '    static constexpr int kIgnoredCount = %d;' % len(ign),
          '    static constexpr Span kContainers[] = {%s};' % (', '.join('{%d, %d}' % (f['off'], f['size']) for f in cont) or '{0, 0}'),
          '    static constexpr int kContainerCount = %d;' % len(cont)]
    marshallers = sorted({f['arg'].split(';')[2].strip() for f in t['fields'] if f['kind'] in LINKS} - {M})
    if marshallers:
        at = L.index('struct %s {' % M); L[at:at] = ['struct %s;' % m for m in marshallers]
        at = L.index('#pragma once'); L[at:at] = ['// Include it after the shell structs and the declarations of the owners it names (%s): %s.' % (', '.join(k for k in LINKS if any(f['kind'] == k for f in t['fields'])), '; '.join(f['arg'] for f in t['fields'] if f['kind'] in LINKS))]
    rows = []
    for r in t['rows']:
        m = r['mask'] or (0, 0, None)
        rows.append('        {0x%X, %s, %s, %d, %d, %s%s%s},' % (r['va'], cstr(r['name']), MODES[r['mode']], m[0], m[1], cstr(m[2]) if m[2] else 'nullptr',
                                                          (', ' + cstr(r['via'])) if r.get('via') else (', nullptr' if r.get('arg') else ''), (', %d' % r['arg']) if r.get('arg') else ''))
    L += ['    static constexpr TwinRowSpec kRows[] = {'] + (rows or ['        {0, "", 0, 0, 0, nullptr},']) + ['    };']
    imp = ['    template <class L, class N> static bool importFrom(const L& from, N& to, Check& check) {',
           '        [[maybe_unused]] const ::game::watch::Pause importing{};     // the import reads the old place on purpose: at birth, or after the exe in a meeting (word watch)',
           '        static_assert(sizeof(L) == 0x%X, "%s: the shell is not 0x%X bytes");' % (S, T, S)]
    exp = ['    template <class N, class L> static void exportTo(const N& from, L& to) {']
    for f in sorted(t['fields'], key=lambda f: f['off']):
        if f['kind'] == 'ignore': continue
        s, n, k, a = f['shell'], f['native'], f['kind'], f['arg']; lab = '%s +%X' % (s, f['off'])
        imp.append('        static_assert(offsetof(L, %s) == 0x%X && sizeof(from.%s) == %d, "%s: %s is not at +%X (%d bytes)");' % (s, f['off'], s, f['size'], T, s, f['off'], f['size']))
        if k == 'copy':
            if a: imp.append('        if (from.%s < %s || from.%s > %s) return check.fail("%s", static_cast<std::uint32_t>(from.%s), "is outside %s");' % (s, a.split('..')[0], s, a.split('..')[1], lab, s, a))
            imp.append('        to.%s = static_cast<std::remove_cvref_t<decltype(to.%s)>>(from.%s);' % (n, n, s))
            exp.append('        to.%s = static_cast<std::remove_cvref_t<decltype(to.%s)>>(from.%s);' % (s, s, n))
        elif k in ('Vector->range', 'Vector->list', 'Table->list'):
            imp += [f'        if (!to.{n}.read(from.{s}, check, "{lab}")) return false;']
            exp += [f'        from.{n}.write(to.{s});']
        elif k == 'ptr->ptr':
            imp.append('        if (!check.pointer(from.%s.address, %s, "%s")) return false;' % (s, a or '4', lab))
            imp.append('        setPointer(to.%s, from.%s.address);' % (n, s))
            exp.append('        to.%s.address = shellAddress(from.%s);' % (s, n))
        elif k == 'ptr->handle':
            own, lay, mar = [x.strip() for x in a.split(';')]
            imp.append('        if (!handleFor<%s, %s>(%s, from.%s.address, to.%s, check, "%s")) return false;' % (lay, mar, own, s, n, lab))
            exp.append('        to.%s.address = from.%s ? %s.shellOf(from.%s) : 0;' % (s, n, own, n))
        elif k == 'ptr->owner':
            own, lay, mar = [x.strip() for x in a.split(';')]
            imp.append('        if (!ownerFor<%s, %s>(%s, from.%s.address, to.%s, check, "%s")) return false;' % (lay, mar, own, s, n, lab))
            exp.append('        to.%s.address = %s.shellOf(from.%s);' % (s, own, n))
        elif k == 'String->std::string':
            imp += ['        {',
                    '            const auto& text = from.%s;' % s,
                    '            if (text.length < 0 || (text.length > 0 && !text.characters)) return check.fail("%s", text.characters.address, "is a text of length < 0 or with no characters");' % lab,
                    '            if (text.length > 0 && !check.pointer(text.characters.address, static_cast<std::uint32_t>(text.length) + 1, "%s characters")) return false;' % lab,
                    '            to.%s.assign(text.view());' % n,
                    '        }']
            exp.append('        if (to.%s.view() != std::string_view(from.%s)) to.%s.assign(std::string_view(from.%s));' % (s, n, s, n))
        elif k == 'Array->pointers':
            elem, room = [x.strip() for x in a.split(';')]
            imp += ['        {',
                    '            const auto& list = from.%s;' % s,
                    '            if (list.count < 0 || list.count > list.capacity || (list.capacity > 0 && !list.items)) return check.fail("%s", list.items.address, "is an array with a count below 0 or above its room, or a room and no block");' % lab,
                    '            if (list.capacity > 0 && !check.block(list.items.address, list.capacity, 4, "%s items")) return false;     // the block of a list holds its whole room, not only the places in use: the export grows it to that room' % lab,
                    '            to.%s.clear();' % n,
                    '            for (std::int32_t i = 0; i < list.count; ++i) {',
                    '                const std::uint32_t at = list.items.get()[i].address;',
                    '                if (at == 0 && check.known) return check.fail("%s item", 0, "is an empty place in the list: nothing to read (the judge refuses it, the game takes what it has)");' % lab,
                    '                if (!check.pointer(at, sizeof(%s), "%s item")) return false;' % (elem, lab),
                    '                to.%s.push_back(reinterpret_cast<%s*>(static_cast<std::uintptr_t>(at)));' % (n, elem),
                    '            }',
                    '            to.%s = list.capacity;' % room,
                    '        }']
            exp += ['        {',
                    '            auto& list = to.%s;' % s,
                    '            bool same = list.count == static_cast<std::int32_t>(from.%s.size()) && list.capacity == from.%s;' % (n, room),
                    '            for (std::size_t i = 0; same && i < from.%s.size(); ++i) same = list.items.get()[i].address == shellAddress(from.%s[i]);' % (n, n),
                    '            if (!same) {',
                    '                list.count = 0;                                    // the elements are not ended: the shell never held a count for them (the owner does)',
                    '                list.reserve(from.%s);                              // the game\'s own growth: a block of the room, the old one let go' % room,
                    '                for (std::size_t i = 0; i < from.%s.size(); ++i) list.items.get()[i].address = shellAddress(from.%s[i]);' % (n, n),
                    '                list.count = static_cast<std::int32_t>(from.%s.size());' % n,
                    '            }',
                    '        }']
        elif k == 'Array->vector':
            imp += ['        {',
                    '            static_assert(std::is_trivially_copyable_v<%s>, "%s: Array->vector takes plain elements");' % (a, lab),
                    '            const auto& list = from.%s;' % s,
                    '            if (list.count < 0 || list.count > list.capacity || (list.count > 0 && !list.items)) return check.fail("%s", list.items.address, "is an array with a count below 0 or above its room");' % lab,
                    '            if (list.count > 0 && !check.block(list.items.address, list.count, sizeof(%s), "%s items")) return false;' % (a, lab),
                    '            to.%s.assign(list.items.get(), list.items.get() + list.count);' % n,
                    '        }']
            exp += ['        {',
                    '            auto& list = to.%s;' % s,
                    '            const bool same = list.count == static_cast<std::int32_t>(from.%s.size()) && (from.%s.empty() || std::memcmp(list.items.get(), from.%s.data(), from.%s.size() * sizeof(%s)) == 0);' % (n, n, n, n, a),
                    '            if (!same) { list.resize(0); list.reserve(static_cast<std::int32_t>(from.%s.size())); for (const auto& item : from.%s) list.append(item); }' % (n, n),
                    '        }']
    imp += ['        (void)check;', '        return true;', '    }']; exp += ['    }']
    ptr = [f for f in sorted(t['fields'], key=lambda f: f['off']) if f['kind'] in ('ptr->ptr', *LINKS, 'Array->pointers')]
    take = ['    // the owner took these over: the shell keeps no second pointer to them (the game: after it adopted a shell, and in the destructor, where the exe zeroes them)',
            '    template <class L> static void emptyPointers(L& shell) {'] + sum((['        shell.%s.items.address = 0; shell.%s.count = 0; shell.%s.capacity = 0;' % ((f['shell'],) * 3)] if f['kind'] == 'Array->pointers' else ['        shell.%s.address = 0;' % f['shell']] for f in ptr), []) + ['    }'] if ptr else []
    L += imp + exp + take + ['};', '}  // namespace game::native64', '']
    return '\n'.join(L), unc


def tables():
    return sorted(f for f in os.listdir(TYPES) if f.endswith('.tsv')) if os.path.isdir(TYPES) else []


def out_name(t): return os.path.join(OUT, 'marshal_%s.h' % snake(t['type']))


def gen(write=True):
    """-> list of problems (check) ; writes the headers when write"""
    probs = []
    for fn in tables():
        src = open(os.path.join(TYPES, fn), encoding='utf-8').read()
        try:
            t = parse(src, fn); text, unc = render(t, fn)
        except TableError as e:
            probs.append(str(e)); continue
        if unc: probs.append('%s: round trip: bytes %s have no rule, export(import(x)) == x fails there (add a field line or ignore(REASON))' % (fn, span_text(spans(unc))))
        p = out_name(t)
        if write:
            os.makedirs(OUT, exist_ok=True); open(p, 'w', encoding='utf-8', newline='\n').write(text); print('wrote %s (%s)' % (os.path.relpath(p, REPO), 'exe bytes no rule covers: ' + span_text(spans(unc))))
        else:
            have = open(p, encoding='utf-8').read().replace('\r\n', '\n') if os.path.exists(p) else None
            if have != text: probs.append('%s: %s is not what marshal_gen.py writes (run: python -B tools/native64/marshal_gen.py gen)' % (fn, os.path.relpath(p, REPO)))
    return probs


GOOD = 'type\tT\nshell\tS\t0x18\nnative\tN\nfield\t0x0\t4\t-\t-\tignore(class table stays in the shell)\nfield\t0x4\t4\ta\tb\tcopy\n' \
       'field\t0x8\t4\tp\tq\tptr->handle(units(); Unit; UnitMarshal)\nfield\t0xC\t8\ts\tt\tString->std::string\nfield\t0x14\t4\tm\tn\tptr->ptr(16)\nrow\t00123450\tf\tuse\nrow\t00123460\tg\tend\tmask(14 4: the exe zeroes it while the object dies)\n'


def selftest():
    def fails(text, needle):
        try:
            t = parse(text, 'plant'); _, unc = render(t, 'plant')
        except TableError as e:
            assert needle in str(e), (needle, str(e)); return
        assert unc and needle == 'round trip', 'planted table must fail: ' + needle
    fails(GOOD + '\nclass\t0\t1234\n', 'class CLASS-TABLE MAKER')
    fails(GOOD + '\nclass\t1234\n', 'class CLASS-TABLE MAKER')
    t = parse(GOOD, 'good'); text, unc = render(t, 'good')
    assert not unc and 'handleFor<Unit, UnitMarshal>(units(), from.p.address, to.q' in text and 'shellOf' in text and 'text.view()' in text and 'check.pointer(from.m.address, 16' in text and 'kTwinImport | kTwinExport' in text, 'all rules render'
    assert 'struct UnitMarshal;' in text and text.index('struct UnitMarshal;') < text.index('struct TMarshal {'), 'ptr->handle: the other marshaller is declared before it is named'
    LINK = GOOD.replace('ptr->handle(units()', 'ptr->owner(units()'); text_o = render(parse(LINK, 'link'), 'link')[0]
    assert 'ownerFor<Unit, UnitMarshal>(units(), from.p.address, to.q' in text_o and 'to.p.address = units().shellOf(from.q);' in text_o and 'struct UnitMarshal;' in text_o and 'handleFor' not in text_o, 'ptr->owner renders'
    fails(LINK.replace('ptr->owner(units(); Unit; UnitMarshal)', 'ptr->owner(units(); Unit)'), 'ptr->owner needs the owners')          # plant: no marshaller
    fails(LINK.replace('field\t0x8\t4\tp', 'field\t0x8\t8\tp'), 'covers 4 bytes')                                                       # plant: wrong size
    assert '"ignore +0..+3: class table stays in the shell"' in text, 'the ignore reason goes into the verdict notes'
    fails(GOOD.replace('ignore(class table stays in the shell)', 'ignore'), 'ignore needs a reason')                  # plant 3
    fails(GOOD.replace('ignore(class table stays in the shell)', 'ignore()'), 'ignore needs a reason')
    fails(GOOD.replace('field\t0x4\t4\ta\tb\tcopy\n', ''), 'round trip')                                               # plant 1 (static): a dropped field
    t2 = parse(GOOD.replace('field\t0x4\t4\ta\tb\tcopy\n', ''), 'p'); _, u2 = render(t2, 'p'); assert u2 == [4, 5, 6, 7], u2
    fails(GOOD.replace('field\t0x4\t4\ta\tb\tcopy', 'field\t0x2\t4\ta\tb\tcopy'), 'is also in')
    fails(GOOD.replace('copy', 'memcpy'), 'unknown rule')
    fails(GOOD.replace('field\t0x4\t4\ta\tb\tcopy', 'field\t0x4\t4\ta\tb\tcopy(0-9)'), 'copy takes a range')
    assert 'if (from.a < 0 || from.a > 9) return check.fail("a +4"' in render(parse(GOOD.replace('field\t0x4\t4\ta\tb\tcopy', 'field\t0x4\t4\ta\tb\tcopy(0..9)'), 'r'), 'r')[0], 'copy(0..9) refuses a place outside the range'
    fails(GOOD.replace('mask(14 4: the exe zeroes it while the object dies)', 'mask(14 4: )'), 'mask needs')
    fails(GOOD.replace('row\t00123450\tf\tuse', 'row\t00123450\tf\tuse\tthrough(1x)'), 'through needs the name')
    fails(GOOD.replace('row\t00123460\tg\tend\tmask(14 4: the exe zeroes it while the object dies)', 'row\t00123460\tg\tend\tthrough(cloud)'), 'a through row is a `use` row')
    fails(GOOD.replace('row\t00123450\tf\tuse', 'row\t00123450\tf\tuse\targ(x)'), 'arg needs the number')
    assert '0x123450, "f", kTwinImport | kTwinExport, 0, 0, nullptr, nullptr, 2}' in render(parse(GOOD.replace('row\t00123450\tf\tuse', 'row\t00123450\tf\tuse\targ(2)'), 'a'), 'a')[0], 'arg(2) renders as the selfArg of the row'
    fails(GOOD.replace('ptr->ptr(16)', 'ptr->ptr').replace('0x14\t4\tm', '0x14\t2\tm'), 'covers 4 bytes')
    LIST = 'type\tL\nshell\tS\t0x14\nnative\tN\nfield\t0x0\t8\t-\t-\tignore(rest stays in the shell)\nfield\t0x8\t0xC\titems\tseen\tArray->pointers(Item; room)\n'
    tl = parse(LIST, 'list'); text_l, unc_l = render(tl, 'list')
    assert not unc_l and 'to.seen.push_back(reinterpret_cast<Item*>' in text_l and 'to.room = list.capacity;' in text_l and 'list.reserve(from.room);' in text_l and 'shell.items.items.address = 0; shell.items.count = 0; shell.items.capacity = 0;' in text_l, 'Array->pointers renders'
    assert 'check.pointer(at, sizeof(Item)' in text_l, 'Array->pointers: every item must lie in a known block'
    fails(LIST.replace('Array->pointers(Item; room)', 'Array->pointers(Item)'), 'needs the element shell struct')                  # plant: no capacity member
    fails(LIST.replace('\t0xC\titems', '\t8\titems'), 'covers 12 bytes')                                                         # plant: wrong size
    HEAD = LIST.replace('Array->pointers(Item; room)', 'Vector->list').replace('\t0xC\titems', '\t0x10\titems').replace('\t0x14\n', '\t0x18\n'); text_h = render(parse(HEAD, 'head'), 'head')[0]
    assert 'to.seen.read(from.items, check' in text_h and 'from.seen.write(to.items)' in text_h and 'kContainerCount = 1' in text_h, 'Vector->list renders as a container'
    fails(HEAD.replace('\t0x10\titems', '\t0xC\titems'), 'covers 16 bytes')                                                     # plant: the allocator word is part of the header
    TABLE = HEAD.replace('Vector->list', 'Table->list'); text_t = render(parse(TABLE, 'table'), 'table')[0]
    assert 'to.seen.read(from.items, check' in text_t and 'from.seen.write(to.items)' in text_t and 'kContainerCount = 1' in text_t, 'Table->list renders as a container'
    fails(TABLE.replace('items\tseen', '-\tseen'), 'needs both members')                                                        # plant: no table named
    print('marshal_gen selftest ok: all 10 rules render; planted: ignore without a reason (2), a dropped field (round trip), overlap, unknown rule, mask without a reason, wrong size, an array of pointers without its room all fail')


def gen_to(types, out):
    """every table of the folder `types` -> headers in the folder `out` (tools/checks/native64_unit.py: the probe types of the unit test)"""
    for fn in sorted(f for f in os.listdir(types) if f.endswith('.tsv')):
        t = parse(open(os.path.join(types, fn), encoding='utf-8').read(), fn); text, unc = render(t, fn)
        if unc: raise TableError('%s: bytes %s have no rule' % (fn, span_text(spans(unc))))
        open(os.path.join(out, 'marshal_%s.h' % snake(t['type'])), 'w', encoding='utf-8', newline='\n').write(text)


def main(a):
    if a == ['gen']:
        p = gen(True)
        for x in p: print('PROBLEM ' + x)
        return 1 if p else 0
    if a == ['check']:
        p = gen(False)
        for x in p: print('FAIL ' + x)
        if not p: print('marshal_gen check ok: %d type table(s), headers as generated, static round trip holds' % len(tables()))
        return 1 if p else 0
    if a == ['selftest']: selftest(); return 0
    print(__doc__); return 2


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
