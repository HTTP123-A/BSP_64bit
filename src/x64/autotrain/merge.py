# merge.py - step 1: a fresh branch auto/NAME from master, every writer's head merged into it. List files are joined by rule; a real conflict leaves that branch out.
import fnmatch, json, os, re, subprocess
from common import Stop, TREE, ROOT, git, read

LISTS = ('.tsv', '.ini', 'extra_vas.txt', 'not_functions.txt', '.gitignore')      # one entry per line: both sides are kept


def wanted():
    """[(branch, taken)] from branches.tsv"""
    rows = [l.split('\t')[0].strip() for l in read(os.path.join(ROOT, 'autotrain', 'branches.tsv')).split('\n') if l.strip() and l[0] != '#']
    return [(r.lstrip('-'), r[0] != '-') for r in rows]


def prepare(base):
    if not os.path.exists(os.path.join(TREE, '.git')):
        git('worktree', 'add', '--detach', TREE, base, cwd=ROOT)
    git('merge', '--abort', check=False)
    git('reset', '--hard')


def join_json(base, ours, theirs, notes):
    b, o, t = (json.loads(x or '{}') for x in (base, ours, theirs))
    for key, value in t.items():
        if key not in o:
            if key not in b:                                                 # removed on our side on purpose: stays removed
                o[key] = value
        elif o[key] != value:
            if o[key] == b.get(key):
                o[key] = value
            elif value != b.get(key):
                notes.append('%s differs on both sides, the earlier one stays' % key)
    for key in [k for k in o if k in b and k not in t and o[k] == b[k]]:
        del o[key]
    return json.dumps(o, indent=1) + '\n'


def join_lines(base, ours, theirs):
    """three-way for lists: lines the branch added go to the end, lines it took away go"""
    b, o, t = (x.replace('\r', '').rstrip('\n').split('\n') for x in (base, ours, theirs))
    in_base, in_theirs, have = set(b), set(t), set(o)
    out = [l for l in o if not l.strip() or l not in in_base or l in in_theirs]
    return '\n'.join(out + [l for l in t if l.strip() and l not in in_base and l not in have]) + '\n'


def stage(number, path):
    code, data = git('show', ':%d:%s' % (number, path), check=False, raw=True)
    return data.decode('latin1') if not code else ''


def solve(path, notes):
    if path.startswith('clean/tests/'):                                      # tests of the writers are not in the program: the earlier text stays, the writer's own branch keeps his
        code, data = git('show', ':2:' + path, check=False, raw=True)
        code3, data3 = (0, b'') if not code else git('show', ':3:' + path, check=False, raw=True)
        if code and code3:
            return False
        with open(os.path.join(TREE, path), 'wb') as f:
            f.write(data if not code else data3)
        git('add', path)
        notes.append('test file %s: conflict, the earlier text stays' % path)
        return True
    base, ours, theirs = (stage(n, path) for n in (1, 2, 3))
    if not ours or not theirs:
        return False
    if re.search(r'^<{7,}', base, re.M):                                    # several common ancestors: git made one of them itself, with conflict marks in it. The newest real one instead
        code, data = git('show', git('merge-base', 'HEAD', 'MERGE_HEAD') + ':' + path, check=False, raw=True)
        base = data.decode('latin1') if not code else ''
    if path.endswith('modules.json'):
        text = join_json(base, ours, theirs, notes)
    elif path.endswith(LISTS):
        text = join_lines(base, ours, theirs)
    else:
        return False
    with open(os.path.join(TREE, path), 'w', encoding='latin1', newline='\n') as f:
        f.write(text)
    git('add', path)
    return True


def merge_one(branch, sha):
    """returns None when it is in, else the reason"""
    code, _ = git('merge', '--no-ff', '--no-commit', sha, check=False, raw=True)
    open_files = git('diff', '--name-only', '--diff-filter=U').split('\n')
    notes = []
    left = [f for f in open_files if f and not solve(f, notes)]
    if left:
        with open(os.path.join(ROOT, 'obj', 'conflict_%s.txt' % branch), 'w', encoding='utf-8', errors='replace', newline='\n') as f:
            f.write(git('diff', '--', *left))                                # for the writer: what does not fit
    if left or (code and not any(open_files)):
        git('merge', '--abort', check=False)
        git('reset', '--hard')
        return 'conflict in ' + ', '.join(left[:6]) if left else 'git refuses the merge', notes
    git('commit', '--allow-empty', '-m', 'Merge %s (automatic train)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % branch)
    return None, notes


def one_module_per_file():
    """several names for one source file in modules.json (a writer listed his switches there) would compile and link it several times: the first name stays. The switches are in the source"""
    path = os.path.join(TREE, 'clean', 'modules.json')
    modules, seen, gone = json.loads(read(path)), {}, []
    for name, m in list(modules.items()):
        if 'own' in m:
            first = seen.setdefault(m['own'], name)
            if first != name:
                del modules[name]
                gone.append('%s (= %s)' % (name, first))
    if not gone:
        return []
    with open(path, 'w', encoding='latin1', newline='\n') as f:
        f.write(json.dumps(modules, indent=1) + '\n')
    git('commit', '-am', 'modules.json: one name per source file (automatic train)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>')
    return ['modules.json: second names of one source file taken out: ' + ', '.join(gone)]


def package_settings():
    """what the package's start program writes into boot\\d3d9.ini at every start (it writes the file anew): the draw path the series of 15.12 chose, each key can be set in the player's boot.ini;
    less_draws=0 in boot.ini switches off the fewer far shadow pictures"""
    path = os.path.join(TREE, 'boot', 'launcher.cpp')   # G6: start.cpp is inside boot.exe
    text, old = read(path), ' + get("overlay", "1") + "\\r\\n");'
    if 'short_many' in text:
        return []
    copy = '(root + L"logs\\\\clean\\\\replace.ini").c_str(), FALSE);'
    if text.count(old) != 1 or text.count(copy) != 1:
        raise Stop('package/start.cpp: the lines of d3d9.ini and replace.ini are other ones, the settings have no place')
    new = old[:-2] + ' + "packet=" + get("packet", "0") + "\\r\\nshort_path=" + get("short_path", "1") + "\\r\\nshort_many=" + get("short_many", "5") + "\\r\\n" + (k.count("same_sets") ? "same_sets=" + k["same_sets"] + "\\r\\n" : ""));'
    text = text.replace(old, new).replace(copy, copy + ' if (k.count("less_draws")) write(root + L"logs\\\\clean\\\\replace.ini", read(root + L"bin\\\\clean\\\\replace.ini") + "\\r\\nless_draws=" + k["less_draws"] + "\\r\\n");')
    with open(path, 'w', encoding='latin1', newline='\n') as f:                # read() gave latin1: the bytes stay as they are
        f.write(text)
    git('commit', '-am', 'package: draw path of the series of 15.12, less_draws in boot.ini (automatic train)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>')
    return ['package/start.cpp writes packet=0, short_path=1, short_many=5; same_sets and less_draws only when boot.ini names them']


def step(train, skip=()):
    """skip = {branch: reason} left out on purpose (does not compile)"""
    heads = dict(l.split(' ') for l in git('for-each-ref', '--format=%(refname:lstrip=2) %(objectname)', 'refs/heads', cwd=ROOT).split('\n'))
    plan = [(b, heads[b]) for b, yes in wanted() if yes and b in heads] if not train.get('heads') else [tuple(x) for x in train.get('heads')]
    base = train.get('base') or heads['master']
    prepare(base)
    train.set(heads=plan, base=base)
    git('checkout', '-f', '-B', 'auto/' + train.name, base)
    taken, out, notes, again = [], dict(skip), [], []
    for branch, commit in plan:
        if branch in skip:
            continue
        if git('merge-base', commit, 'HEAD') == commit:
            taken.append([branch, commit[:7], 'already in'])
            continue
        why, more = merge_one(branch, commit)
        notes += ['%s: %s' % (branch, n) for n in more]
        if why:
            again.append((branch, commit))
            out[branch] = why
        else:
            taken.append([branch, commit[:7], 'merged'])
    for branch, commit in again:                                             # another branch may have brought the missing common ground meanwhile
        why, more = merge_one(branch, commit)
        if not why:
            del out[branch]
            taken.append([branch, commit[:7], 'merged, second try'])
    notes += one_module_per_file() + package_settings()
    known = [b for b, _ in wanted()] + ['master']
    new = [b for b in heads if not any(fnmatch.fnmatch(b, k) for k in known) and not b.startswith(('auto/', 'train')) and git('merge-base', heads[b], 'HEAD') != heads[b]]
    train.set(merge=git('rev-parse', 'HEAD'), taken=taken, left_out=out, merge_notes=notes, unknown_branches=new)
    train.say('merged', len(taken), 'branches, left out:', out or 'none', '| not in the list:', new or 'none')
