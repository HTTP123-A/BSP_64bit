"""big_write_check.py - no flight script stores or starts anything on "big", the owner's play machine (24.12, flight_linux).

  python -B tools/checks/big_write_check.py [--tree DIR] [--selftest] [FILE...]
Scope: tools/newmis, tools/missionkit/flights, tools/win4060/flights/PW*.sh, tools/lookrender, tools/linuxfly (.sh, .py); or the FILEs.
23.12: fly/lx_fly.sh put 44 MB per flight on big on its way to pctest, pc_prep.sh and test_fly.sh ran there, newmis/layer.py N1 left a copy of every script in its /tmp.

Shell scripts are read statement by statement (quotes, $( ), line joins; variables are followed inside the file). A machine is "big" when its name comes
from out/a40_ssh.txt (first word), big_ssh.txt, newmis_luac.txt or autotest/ub.sh, or is written big / phuonglps. Faults:
  B1 scp / rsync / sftp whose destination is big
  B2 ssh to big whose command does more than read (allowed: cat ls test grep head tail stat df hostname readlink sha256sum wc echo, tar -c; no > file) or
     pass on to another machine (ssh pctest '...'): mkdir, tar -x, tee, cp, bash script ... there
  B3 a command on big, or a machine, that the check cannot read (a bare $1, a pipe into bash): write it through tools/linuxfly/pctest.py
  B4 Python: ssh / scp / rsync started directly (only tools/linuxfly/pctest.py may; its selftest covers what it sends)
Not seen: what a called script outside the scope does (ub.sh is named, others not).
"""
import ast, fnmatch, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SCOPE = ('tools/newmis/*', 'tools/missionkit/flights/*', 'tools/win4060/flights/PW*.sh', 'tools/lookrender/*', 'tools/linuxfly/*')
SELF = 'tools/linuxfly/pctest.py'
BIG = '@BIG@'
A40 = '@A40@'                                                             # the second word of out/a40_ssh.txt: the machine behind the jump host, not big
BIG_SRC = re.compile(r'a40_ssh\.txt|big_ssh\.txt|newmis_luac\.txt|autotest/ub\.sh')
READ = {'cat', 'ls', 'test', '[', 'grep', 'head', 'tail', 'stat', 'df', 'hostname', 'readlink', 'sha256sum', 'wc', 'echo', 'true', 'false', 'exit', 'cd', 'set', 'uptime', 'printf', ':'}
SKIP = {'if', 'then', 'else', 'elif', 'while', 'until', 'do', '!', '{', '(', 'time', 'exec', 'env', 'nohup', 'setsid', 'local', 'export', 'command'}
SSH_ARG = set('bcDEeFIiJLlmOoPpQRSwW')
MOVE = ('scp', 'rsync', 'sftp')


def statements(t, line=1):
    """[(line, text, inner texts of its $( ))] at the top level of a shell text"""
    out, cur, start, inner, i, n = [], '', line, [], 0, len(t)
    st = []                                                              # stack of '"' and '('
    def flush():
        nonlocal cur, start, inner
        if cur.strip(): out.append((start, cur.strip(), inner))
        cur, start, inner = '', line, []
    grab = []                                                            # open $( : (depth, line, position in t)
    while i < n:
        c = t[i]
        if c == '\\' and i + 1 < n:
            if t[i + 1] == '\n': line += 1; cur += ' '
            else: cur += t[i:i + 2]
            i += 2; continue
        if c == "'" and (not st or st[-1] == '('):
            j = t.find("'", i + 1); j = n - 1 if j < 0 else j
            line += t.count('\n', i, j); cur += t[i:j + 1]; i = j + 1; continue
        if c == '"':
            if st and st[-1] == '"': st.pop()
            else: st.append('"')
        elif t.startswith('$(', i) and not t.startswith('$((', i):
            st.append('('); grab.append((len(st), line, i + 2)); cur += '$('; i += 2; continue
        elif c == '(' and st and st[-1] == '(': st.append('(')
        elif c == ')' and st and st[-1] == '(':
            if grab and grab[-1][0] == len(st): _, l0, p0 = grab.pop(); inner.append((l0, t[p0:i]))
            st.pop()
        elif c == '#' and (not st or st[-1] == '(') and (i == 0 or t[i - 1] in ' \t\n;('):
            j = t.find('\n', i); i = n if j < 0 else j; continue
        elif not st and (c in ';\n|&'):
            if c == '&' and (t[i - 1:i] in '<>' or t[i + 1:i + 2] in ('>',)): cur += c; i += 1; continue
            flush()
            if c == '\n': line += 1; start = line
            i += 1; continue
        if c == '\n': line += 1
        if not cur.strip(): start = line
        cur += c; i += 1
    flush()
    return out


def words(s):
    """shell words, the quotes taken off one level (a quoted part keeps its text)"""
    out, cur, q, has, i, depth = [], '', None, False, 0, 0
    while i < len(s):
        c = s[i]
        if c == '\\' and i + 1 < len(s) and q != "'": cur += s[i + 1] if s[i + 1] in '"$`\\\n ' or not q else s[i:i + 2]; has = True; i += 2; continue
        if s.startswith('$(', i) and q != "'": depth += 1; cur += '$('; i += 2; has = True; continue
        if depth: depth += (c == '(') - (c == ')'); cur += c; i += 1; continue
        if q: q, cur = (None, cur) if c == q else (q, cur + c)
        elif c in '"\'': q, has = c, True
        elif c.isspace():
            if cur or has: out.append(cur)
            cur, has = '', False
        else: cur += c
        i += 1
    if cur or has: out.append(cur)
    return out


class Shell:
    def __init__(self, rel, text): self.rel, self.var, self.bad = rel, {}, []; self.scan(text, 1, False)

    def fault(self, line, rule, why, s): self.bad.append('%s:%d %s %s: %s' % (self.rel, line, rule, why, re.sub(r'\s+', ' ', s)[:110]))

    def expand(self, s, n=0):
        if n > 6: return s
        r = re.sub(r'\$(?:\{(\w+)(?:%[^{}]*)?\}|(\w+))', lambda m: self.var.get(m.group(1) or m.group(2), m.group(0)), s)
        return r if r == s else self.expand(r, n + 1)

    def big(self, host):
        h = host.split('@')[-1] if BIG not in host else BIG
        return BIG in host or h in ('big', 'phuonglps')

    def scan(self, text, line, on_big):
        for ln, s, inner in statements(text, line):
            m = re.match(r'(?:(?:local|export)\s+)?read\s+(?:-r\s+)?(\w+)(?:\s+(\w+))?', s)
            if m and BIG_SRC.search(s):
                self.var[m.group(1)] = BIG
                if m.group(2) and 'a40_ssh.txt' in s: self.var[m.group(2)] = A40
            for l2, t in inner:
                if not on_big: self.scan(t, l2, False)
            self.one(ln, s, on_big, inner)

    def one(self, ln, s, on_big, inner):
        s0, rest = s, s
        while True:                                                      # assignments and keywords in front
            rest = rest.lstrip()
            m = re.match(r'(\w+)=', rest)
            if m:
                w, tail = self.first(rest[m.end():]); v = words(w)
                self.var[m.group(1)] = BIG if BIG_SRC.search(w) else self.expand(v[0] if v else ''); rest = tail; continue
            k = re.match(r'(\S+)(\s|$)', rest)
            if k and (k.group(1) in SKIP or re.fullmatch(r'\w+\(\)', k.group(1))): rest = rest[k.end():]; continue
            m = re.match(r'(?:nice(?:\s+-n)?\s+-?\d+|timeout(?:\s+-\w+\s+\d+)?\s+\S+)\s+', rest)
            if m: rest = rest[m.end():]; continue
            break
        if not rest.strip(): return
        w = words(rest)
        head = words(self.expand(w[0])) or ['']                          # $SSH = "ssh -o ... host"
        if re.match(r'\$\w+$|\$\{\w+\}$', w[0]) or w[0] in ('ssh',) + MOVE: w = head + w[1:]
        cmd = os.path.basename(w[0])
        if cmd == 'ssh': return self.ssh(ln, s0, w[1:], on_big)
        if cmd in MOVE:
            a = [self.expand(x) for x in w[1:] if not re.match(r'\d?[<>]', x)]
            if on_big:
                if not re.match(r'[\w@.-]+:', a[-1] if a else '') or self.big(a[-1].split(':')[0]): self.fault(ln, 'B1', 'a copy is stored on big', s0)
            elif a and ':' in a[-1] and not re.match(r'[A-Za-z]:[/\\]', a[-1]) and self.big(a[-1].split(':')[0]): self.fault(ln, 'B1', '%s to big' % cmd, s0)
            elif a and re.match(r'\$\w+:', a[-1]): self.fault(ln, 'B3', 'cannot tell the machine', s0)
            return
        if not on_big: return
        if re.search(r'(?<![<>&\d])(?:\d|&)?>>?\s*(?!&\d)(?!/dev/null)\S', re.sub(r"'[^']*'|\"[^\"]*\"", 'Q', rest)): return self.fault(ln, 'B2', 'writes a file on big', s0)
        if cmd == 'tar':
            if not re.match(r'-?[a-zA-Z]*c', w[1] if len(w) > 1 else '') or re.search(r'f\s+[^-\s]', rest): self.fault(ln, 'B2', 'tar writes on big', s0)
        elif cmd.startswith('$'): self.fault(ln, 'B3', 'a command on big the check cannot read', s0)
        elif cmd not in READ and cmd not in ('fi', 'done', 'esac', '}', ')', 'for'): self.fault(ln, 'B2', "'%s' runs on big" % cmd[:30], s0)

    def first(self, s):
        """(first word raw, rest)"""
        q, d, i = None, 0, 0
        while i < len(s):
            c = s[i]
            if c == '\\' and q != "'": i += 2; continue
            if s.startswith('$(', i) and q != "'": d += 1; i += 2; continue
            if d: d += (c == '(') - (c == ')')
            elif q: q = None if c == q else q
            elif c in '"\'': q = c
            elif c.isspace(): break
            i += 1
        return s[:i], s[i:]

    def ssh(self, ln, s, a, on_big):
        i = 0
        while i < len(a) and a[i].startswith('-'):
            if a[i] in ('-V', '-W', '-N'): return
            i += 2 if a[i][1:2] in SSH_ARG and len(a[i]) == 2 else 1
        if i >= len(a): return
        host = self.expand(a[i]); cmd = ' '.join(x for x in a[i + 1:])
        if not self.big(host):
            if '$' in host: self.fault(ln, 'B3', 'cannot tell the machine', s)
            return
        cmd = re.sub(r'\s\d?>+\s*(?:&\d|\S+)', '', ' ' + cmd) if a[i + 1:] and len(a[i + 1:]) > 1 else cmd      # the local redirections after the quoted command
        if not cmd.strip(): return self.fault(ln, 'B3', 'a shell on big', s)
        if re.match(r'\s*\$(\d|@|\*|\w+)\s*$', self.expand(cmd)): return self.fault(ln, 'B3', 'a command on big the check cannot read', s)
        keep = dict(self.var); self.scan(self.expand(cmd), ln, True); self.var = keep


def python(rel, text):
    bad = []
    try: tree = ast.parse(text)
    except SyntaxError as e: return ['%s:%s B4 does not parse' % (rel, e.lineno)]
    for n in ast.walk(tree):
        if isinstance(n, (ast.List, ast.Tuple)) and n.elts and isinstance(n.elts[0], ast.Constant) and n.elts[0].value in ('ssh',) + MOVE and len(n.elts) > 1:
            if len([e for e in n.elts if isinstance(e, ast.Constant) and e.value in ('ssh',) + MOVE]) < len(n.elts): bad.append('%s:%d B4 %s started directly: use %s' % (rel, n.lineno, n.elts[0].value, SELF))
        if isinstance(n, ast.Call) and n.args and isinstance(n.args[0], ast.Constant) and isinstance(n.args[0].value, str) and re.match(r'(ssh|scp|rsync|sftp)\s', n.args[0].value) \
           and getattr(n.func, 'attr', getattr(n.func, 'id', '')) in ('run', 'Popen', 'call', 'check_call', 'check_output', 'system', 'popen'):
            bad.append('%s:%d B4 %s started directly: use %s' % (rel, n.lineno, n.args[0].value.split()[0], SELF))
    return bad


def check_text(rel, text):
    if rel == SELF: return []
    text = text.replace('\r\n', '\n')
    return python(rel, text) if rel.endswith('.py') else Shell(rel, text).bad


def files(tree):
    for pat in SCOPE:
        d = os.path.join(tree, os.path.dirname(pat))
        for r, ds, fs in os.walk(d):
            ds[:] = [x for x in ds if x != '__pycache__'] if pat.endswith('/*') else []
            for f in sorted(fs):
                rel = os.path.relpath(os.path.join(r, f), tree).replace('\\', '/')
                if f.endswith(('.sh', '.py')) and fnmatch.fnmatch(rel, pat): yield rel


HEAD = "T=$(awk '{print $1; exit}' C:/BSP/g2d_wt/out/a40_ssh.txt); SSH=\"ssh -o BatchMode=yes -o ConnectTimeout=20 $T\"; D=x/runs/a\n"
PLANTS = {   # the first six are the lines that were in the tree on 23.12
    'lx_fly upload': HEAD + '$SSH "mkdir -p ~/$D" && scp -q -o BatchMode=yes "$L/ov.tar" "$HERE/nm3_fly.sh" "$T:$D/" || exit 2\n',
    'lx_fly relay': HEAD + "$SSH \"set -e; ssh -o BatchMode=yes pctest 'mkdir -p ~/$D' && scp -q ~/$D/ov.tar pctest:$D/\n mkdir -p ~/$D/back; scp -q pctest:$D/summary.txt ~/$D/back/ ; true\" > \"$L/remote.txt\" 2>&1\n",
    'pc_prep self-test on big': HEAD + "ssh -o BatchMode=yes $T \"set -e; test -x ~/$R/pkg/bsp.sh; cd ~/$R && ./pkg/bsp.sh --selftest | ssh pctest 'cat > x'\"\n",
    'test_fly scp': HEAD + 'scp -q "$HERE/nm3_fly.sh" $T:$R/nm3_fly.sh || exit 2\n',
    'fly_look big tools': 'big() {\n read BIG _A < C:/BSP/g2d_wt/out/a40_ssh.txt || return 2\n X="ssh -o BatchMode=yes $BIG"; RB=bsp_ci/agents/lookrender\n $X "rm -rf ~/$RB/runs/$TAG; mkdir -p ~/$RB/tools"\n}\n',
    'fly_look big flight': 'read BIG _A < C:/BSP/g2d_wt/out/a40_ssh.txt\nX="ssh $BIG"\n$X "cd ~/$RB && bash tools/big_fly.sh \'$PK\'" 2>&1 | tee -a "$RT"\n',
    'tar unpacked on big': HEAD + 'tar -cf - a b | ssh $T "tar -C ~/x -xf -"\n',
    'cat into a file': HEAD + 'tar -cf - a | $SSH "cat > /tmp/kit.tar; ssh pctest \'tar -xf -\' < /tmp/kit.tar"\n',
    'rsync by name': 'rsync -a out/ big:bsp_ci/x/\n',
    'inside $( )': HEAD + 'V=$($SSH "touch ~/x; hostname")\n',
    'line joined': HEAD + 'scp -q a.txt \\\n  "$T:$D/"\n',
    'command from $1': HEAD + 'pc() { ssh $T "$1"; }\n',
    'shell on big': HEAD + 'cat run.sh | ssh $T\n',
    'on big inside the way to the A40': 'read -r BIG A < C:/BSP/g2d_wt/out/a40_ssh.txt; A=${A%$\'\\r\'}\nP() { ssh $BIG "mkdir -p x; ssh $A \'$1\'"; }\n',
    'the two names changed over': 'read A BIG < C:/BSP/g2d_wt/out/a40_ssh.txt\nssh $A "mkdir -p x"\n',
    'python scp': "import subprocess\nsubprocess.run(['scp', '-q', p, '%s:%s' % (host, n)])\n",
    'python ssh': "import subprocess\nr = subprocess.run(['ssh', '-o', 'BatchMode=yes', host, 'mkdir -p ' + d])\n",
}
FINE = {
    'read a result': HEAD + '$SSH "cat ~/$D/summary.txt | tail -1; ls ~/$D 2>/dev/null"; scp -q "$T:$D/engine.log" "$L/"\n',
    'pass on': HEAD + 'S="ssh -o BatchMode=yes"\npc() { $S $T "$S pctest $(printf %q "$1")"; }\ntar -cf - a | $S $T "$S pctest \'mkdir -p ~/$W && tar -C ~/$W -xf - > ~/$W/log\'"\n',
    'tar sent on': HEAD + "$SSH \"cd ~/$R && tar -cf - pkg | ssh pctest 'tar -C ~/$R -xf -'\"\n",
    'local work': 'mkdir -p "$L"; tar -xf a.tar -C "$L"; scp -q win4060:x.log "$L/"  # scp a big:x\necho "scp to big: refused"\n',
    'on to the A40': 'read -r BIG A < C:/BSP/g2d_wt/out/a40_ssh.txt; A=${A%$\'\\r\'}\nP() { ssh $BIG "ssh -o BatchMode=yes $A \'$1\'"; }\nssh $BIG "ssh $A \'cat x/$1/home.tgz\'" < /dev/null | tar -xzf -\n',
    'helper': 'PC="python -B $NM/../linuxfly/pctest.py"; $PC put "$D" "$L/ov.tar" && $PC run "bash x.sh"\n',
}


def selftest():
    bad = 0
    for n, t in PLANTS.items():
        got = check_text('plant.py' if n.startswith('python') else 'plant.sh', t)
        print('  plant %-26s %s' % (n, 'caught: ' + got[0].split(' ', 1)[1][:100] if got else 'MISSED')); bad += not got
    for n, t in FINE.items():
        got = check_text('fine.sh', t); bad += bool(got)
        if got: print('  FALSE ALARM %s: %s' % (n, got))
    print('big_write_check selftest: %d of %d plants, %d good cases: %s' % (len(PLANTS) - sum(not check_text('plant.py' if n.startswith('python') else 'plant.sh', t) for n, t in PLANTS.items()), len(PLANTS), len(FINE), 'FAIL' if bad else 'PASS'))
    return bad


def main(a):
    tree = ROOT
    if '--tree' in a: i = a.index('--tree'); tree = a[i + 1]; del a[i:i + 2]
    rc = 0
    if '--selftest' in a: a.remove('--selftest'); rc = bool(selftest())
    todo = [(os.path.relpath(f, tree).replace('\\', '/') if os.path.splitdrive(os.path.abspath(f))[0] == os.path.splitdrive(os.path.abspath(tree))[0] else f, f) for f in a] or [(r, os.path.join(tree, r)) for r in files(tree)]
    bad = [b for rel, p in todo for b in check_text(rel, open(p, encoding='utf-8', errors='replace').read())]
    for b in bad: print('FAIL', b)
    print('big_write_check: %d files, %d faults: %s' % (len(todo), len(bad), 'FAIL' if bad else 'PASS'))
    return 1 if rc or bad else 0


if __name__ == '__main__':
    for s in (sys.stdout, sys.stderr): s.reconfigure(encoding='utf-8', errors='replace')
    sys.exit(main(sys.argv[1:]))
