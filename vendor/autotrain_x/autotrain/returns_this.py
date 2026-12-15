# returns_this.py : hand-written functions that return nothing (void) while the exe's function loads eax on purpose just before ret ("mov eax, esi" of a constructor). Callers of the exe use that.
# run in the merged tree: python returns_this.py <rows.tsv>      prints: ADDRESS switch name file | last instructions
import collections, glob, os, pickle, re, struct, sys
import capstone
d = open('obj/bsp_guest.exe', 'rb').read(); pe = struct.unpack_from('<I', d, 60)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]; s = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
sec = [struct.unpack_from('<IIII', d, s + 40 * i + 8) for i in range(n)]
def rd(va, l):
    for vs, v, rs, ro in sec:
        if v <= va - 0x400000 < v + vs: return d[va - 0x400000 - v + ro:][:l]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def ends(va):
    """for each ret reached: how eax was set in its last straight piece: text or ''"""
    out, todo, seen = [], [va], set()
    while todo and len(seen) < 3000:
        a = todo.pop(); last = []; go = True
        while go and a not in seen:
            go = False
            for address, size, m, o in md.disasm_lite(rd(a, 600) or b'', a):      # one straight piece
                if address in seen: break
                seen.add(address); last.append(m + ' ' + o); a = address + size; go = True
                if m.startswith('ret'):
                    eax = ''
                    for t in reversed(last[:-1]):
                        if t.startswith('call'): break
                        if re.match(r'(mov|lea) eax, ', t): eax = t; break
                        if re.match(r'(xor|or|and|add|sub|pop|fnstsw|mov|set\w+|movzx|inc|dec|imul|shl|shr|sar) (eax|al|ax)\b', t): break
                    out.append(eax); go = False; break
                if m == 'jmp':
                    go = o.startswith('0x')
                    if go: a = int(o, 16)
                    break
                if m[0] == 'j' and o.startswith('0x'): todo.append(int(o, 16))
    return out
text = {f: open(f, encoding='latin1').read() for f in glob.glob('clean/own/**/*.cpp', recursive=True) + glob.glob('clean/own/**/*.inc', recursive=True)}
void = collections.defaultdict(set)
for f, t in text.items():
    for m in re.finditer(r'\bvoid (?:\w+::)?(\w+)\(', t): void[f].add(m[1])
rows = [l.split('\t') for l in open(sys.argv[1], encoding='latin1').read().split('\n') if l.count('\t') == 3]
name_at = {}
for f, t in text.items():
    for m in re.finditer(r'0x(?:00)?([0-9A-Fa-f]{5,6})\b[^\n]{0,200}', t): name_at.setdefault(m[1].upper().zfill(8), []).append((f, m[0]))
KEEP = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'obj', 'facts', 'ends.pkl')      # the exe never changes: each function is read once
known = pickle.load(open(KEEP, 'rb')) if os.path.exists(KEEP) else {}
try:
  for va, sw, fn, _ in rows:
      for f, line in name_at.get(va, ()):
          words = set(re.findall(r'\w+', line)); short = re.split(r'::', fn)[-1]
          if '"%s"' % sw not in text[f] and 'REPLACE' not in line and sw not in line: continue
          if short in void[f]:
              e = known[va] if va in known else known.setdefault(va, ends(int(va, 16)))
              if e and all(re.match(r'mov eax, (esi|edi|ebx|ebp|ecx|dword ptr \[esp[^\]]*\])$', x) for x in e): print(va, sw, fn, f, '|', '; '.join(sorted(set(e))))
          break
finally:
  pickle.dump(known, open(KEEP, 'wb'))
