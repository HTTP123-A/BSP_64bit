"""Audit host tables. Run from any directory with Python 3.10+."""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
LIST = Path(__file__).with_suffix('.tsv')
TREES = {'own': ROOT/'src/x64/clean/own', 'game': ROOT/'src/game'}
TYPES = r'(?:unordered_map|unordered_set|map|set|vector|deque|string)'
STD = re.compile(r'\bstd\s*::\s*'+TYPES+r'\b')
COMMENT = re.compile(r''''(?:\\.|[^'\\\n])'|//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"''', re.S)
ARRAY = re.compile(r'\b(?:static\s+(?:thread_local\s+)?(?:[\w:]+\s+)+|(?:[\w:]+\s+)+(?=g_))(\w+)\s*\[([^\]]+)\]')
FUNC = re.compile(r'\b(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?(?:noexcept\s*)?\{$')
CALL = re.compile(r'\b(\w+)\s*\(')
CLASSES = {'locked', 'one thread', 'thread_local', 'filled at start only'}

def declarations(line):
    for match in STD.finditer(line):
        prefix = line[:match.start()]
        rest = line[match.end():].lstrip()
        if rest.startswith('<'):
            depth = 0
            for i, ch in enumerate(rest):
                depth += (ch == '<') - (ch == '>')
                if depth == 0:
                    rest = rest[i+1:]
                    break
        var = re.match(r'[\s*&]*(\w+)\s*(?=[;={,\[])', rest)
        if not var and re.search(r'\bstatic\b',prefix):
            var = re.match(r'\s*(\w+)\s*\(\s*(?=[0-9"\'])', rest)
        if var and not re.search(r'\b(?:using|return|new|typedef)\b|[=(<]', prefix):
            yield var[1]
            for name in re.findall(r',\s*[*&]?(\w+)\s*(?=[;,\[])', rest.split('=')[0].split('{')[0]):
                yield name
        if 'new ' in prefix or ('auto' in prefix and '=' in prefix):
            alias = re.search(r'\bauto\s*[*&]*\s*(\w+)\s*=', prefix)
            if alias:
                yield alias[1]

def scan(path, code):
    rows, bodies, roots = [], defaultdict(str), set()
    if '(' not in code and 'std' not in code and '[' not in code:
        return rows, bodies, roots
    code = COMMENT.sub(lambda m: '\n'*m[0].count('\n'), code)
    if path.endswith(('step_jobs.cpp','frame_jobs.cpp')):
        roots.update(re.findall(r'GAME_\w+\(\s*(\w+)\s*\)', code))
    # The dispatcher runs on the caller. Only its wave targets run on helpers.
    roots.discard('runFixedSteps')
    roots.update(re.findall(r'\b(?:JOB_ROW|FRAME_JOB|STEP_JOB)\(\s*&?(\w+)', code))
    aliases = dict(re.findall(r'\busing\s+(\w+)\s*=\s*(std::'+TYPES+r'\b[^;]*);', code))
    # Join continued declarations and signatures, retaining the first line number.
    stack = []
    pending = ''
    start = 0
    for n, line in enumerate(code.splitlines(), 1):
        if line.lstrip().startswith('#'): continue
        for part in re.findall(r'[^{};]*[{};]|[^{};]+$', line):
            if not pending: start = n
            part = pending + part
            if part[-1] not in '{};':
                pending = part.strip() + ' ' if part.strip() else ''
                continue
            pending = ''
            if part.endswith('}'):
                if stack: stack.pop()
                continue
            fn = next((x for x in reversed(stack) if x and x != '@'), '')
            if fn:
                bodies[fn] += part + '\n'
            member = '@' in stack
            if part.endswith('{'):
                m = FUNC.search(part)
                # Function pointer template arguments can resemble a signature.
                if m and m[1] == 'void':
                    m = FUNC.search(part[part.rfind('>')+1:])
                scope = '@' if re.search(r'\b(class|struct|union)\s+\w+', part) else ''
                if m and m[1] not in ('if','for','switch','while','catch'):
                    scope = m[1]
                stack.append(scope)
            static = re.search(r'\b(static|thread_local|CRT_TLS)\b', part)
            if not static and (fn or member): continue
            if re.search(r'\b(?:constexpr|extern|typedef)\b', part): continue
            for alias, target in aliases.items():
                if alias in part and 'using ' not in part:
                    part = re.sub(r'^(\s*(?:(?:inline|static|thread_local|const)\s+)*)'+alias+r'\b',
                                  lambda m: m[1]+target, part)
            if 'std' in part:
                for name in sorted(set(declarations(part))):
                    rows.append((path, start, name, fn, part.strip()))
            if '[' in part and not STD.search(part) and not re.search(r'\b(const|constexpr|Rep|extern|return)\b|\(', part):
                for a in ARRAY.finditer(re.sub(r'std::atomic<[^>]+>', 'Atomic', part)):
                    rows.append((path,start,a[1],fn,part.strip()))
    return rows, bodies, roots

def inspect_file(item):
    path, file = item
    return scan(path, file.read_text(encoding='utf8',errors='replace'))

def sources():
    for key, root in TREES.items():
        for f in root.rglob('*'):
            if f.suffix in {'.cpp','.c','.h','.hpp','.inc','.inl','.cc'}:
                yield key+'/'+f.relative_to(root).as_posix(), f

# Native entries behind indirect guest calls. Include both frame pool entry points
# and known worker callbacks whose address is installed outside the job rows.
CALLBACKS = {
    'own/scene/step_jobs.cpp': {'moveWave', 'tickWave', 'stepWave'},
    'own/shared/frame_jobs.cpp': {'worker', 'execute'},
    'own/hot_tick.cpp': {'runAllRow'},
    'own/camera_input/render_camera_job.cpp': {'runRenderCameraJob'},
    'own/physics/contact_jobs.h': {'findOne'},
    'own/effects/sprite_jobs.h': {'claimRuns', 'prepareRun', 'commitRunOf'},
    'own/ai/gunnery_step.cpp': {'step'},
    'own/weapons/aa/aa_gun.h': {'isCiwsGun', 'bandOf'},
    'own/weapons/aa/aa_settings.h': {'bandOfClass'},
    'own/weapons/bomb_sight.cpp': {'onStation'},
    'own/scene/scene_walk.cpp': {'walkScene', 'drawMeshAlone', 'drawOne'},
    'own/menu/aids/aa_aids.cpp': {'keepsLast'},
    'own/ai/attack_ctl_torpedo_run.cpp': {'torpedoTaskTick'},
    'own/ai/bot_state_dive_bomb_aim_glide_tick.cpp': {'tick', 'diveTaskTick'},
    'own/planes/airgroup.cpp': {'slotsStep', 'queueStep'},
    'own/ships/deck_crew.cpp': {'postsTick', 'pathInView'},
}

def reachable(data):
    index = defaultdict(list)
    todo = []
    for path, (_, bodies, roots) in data.items():
        for fn in bodies:
            index[fn].append(path)
        for fn in roots | CALLBACKS.get(path, set()):
            todo.append((path, fn))
    seen = set()
    while todo:
        path, fn = todo.pop()
        if (path, fn) in seen: continue
        seen.add((path, fn))
        bodies = data[path][1]
        for name in CALL.findall(bodies.get(fn, '')):
            if name in bodies:
                todo.append((path, name))
            elif len(index.get(name, ())) == 1:
                todo.append((index[name][0], name))
    return seen

def entries(data):
    counts = Counter()
    for path, (rows, _, _) in sorted(data.items()):
        for _, line, name, fn, decl in rows:
            key = (fn + '::' if fn else '') + name
            counts[path, key] += 1
            if counts[path, key] > 1:
                key += '#' + str(counts[path, key])
            yield (path, key), (line, name, fn, decl)

def audit(data, registry):
    jobs = reachable(data)
    used = set()
    # Follow references to unique global names even when their definition is
    # in a header.
    globals_by_name = Counter(v[1] for _,v in entries(data) if not v[2])
    references = defaultdict(set)
    for p, job in jobs:
        for word in re.findall(r'\b\w+\b', data[p][1].get(job,'')):
            if word in globals_by_name:
                references[word].add((p, job))
    errors = []
    for key, (line, name, fn, decl) in entries(data):
        path, label = key
        where = f'{path}:{line} {label}'
        used.add(key)
        category = registry.get(key)
        if not category:
            errors.append(f'{where}: unlisted')
        elif category == 'one thread':
            if fn:
                hits = {(path, fn)} & jobs
            else:
                hits = {(p,job) for p,job in references[name]
                        if p == path or (path.endswith(('.h','.hpp','.inl')) and
                           globals_by_name[name] == 1 and name.startswith('g_'))}
            if hits:
                p, job = min(hits)
                errors.append(f'{where}: one thread reached by job {job} in {p}')
        elif category == 'thread_local' and not re.search(r'\b(thread_local|CRT_TLS|__thread)\b',decl):
            errors.append(f'{where}: lost thread_local')
    for path, label in sorted(registry.keys() - used):
        if not label.startswith('@'):
            errors.append(f'{path} {label}: stale entry')
    # Explicitly recorded members and custom caches can also be reached from jobs.
    for (path, label), category in registry.items():
        if label.startswith('@') and category == 'one thread' and path in data:
            name = label[1:].split('#')[0]
            for p, job in jobs:
                if path == p and re.search(r'\b'+re.escape(name)+r'\b',data[p][1].get(job,'')):
                    errors.append(f'{path} {label}: one thread reached by job {job}')
                    break
    return errors

def self_test():
    def check(path, code, registry, expected):
        errors = audit({path: scan(path, code)}, {(path,k):v for k,v in registry.items()})
        if len(errors) != len(expected) or any(s not in e for s,e in zip(expected,errors)):
            raise AssertionError((code, errors, expected))
    check('own/weapons/bomb_sight.cpp', '''
        namespace bomb_sight { std::unordered_map<u32, Shape> g_shapes;
        void onStation(Cpu& c) { auto it = g_shapes.find(1); } }
        ''', {}, ['g_shapes: unlisted'])
    path = 'own/scene/step_jobs.cpp'
    plant = '''void helper() { static std::map<int, int> planted; }
        void moveWave(Thing* t) { helper(); }
        Row rows[] = { GAME_STDCALL(moveWave) };'''
    check(path, plant, {}, ['planted: unlisted'])
    check(path, plant, {'helper::planted':'one thread'}, ['reached by job helper'])
    check(path, plant.replace('static ', 'static thread_local '),
          {'helper::planted':'thread_local'}, [])
    check(path, 'void tickWave() { static std::unordered_map<int,int> bad; } GAME_STDCALL(tickWave)',
          {}, ['bad: unlisted'])
    check(path, 'std::vector<int> values; void stepWave() { values.clear(); } GAME_STDCALL(stepWave)',
          {'values':'one thread'}, ['reached by job stepWave'])
    check('own/weapons/bomb_sight.cpp',
          'std::unordered_map<u32, Shape> g_shapes; void onStation(Cpu& c) { g_shapes.clear(); }',
          {'g_shapes':'one thread'}, ['reached by job onStation'])
    check(path, 'using Store = std::map<int,int>; void stepWave() { static Store m; } GAME_STDCALL(stepWave)',
          {}, ['m: unlisted'])
    header = 'own/example.h'
    caller = 'void stepWave() { readIt(); } GAME_STDCALL(stepWave)'
    cache = 'inline std::map<int,int> g_table; void readIt() { g_table.clear(); }'
    errors = audit({header:scan(header,cache), path:scan(path,caller)},
                   {(header,'g_table'):'one thread'})
    if not errors or 'reached by job readIt' not in errors[0]:
        raise AssertionError(errors)
    print('shared_tables: planted faults and thread-local control passed')

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--self-test', action='store_true')
    if parser.parse_args().self_test:
        self_test()
        return
    registry = {}
    for line in LIST.read_text(encoding='utf8').splitlines():
        if not line or line.startswith('#'): continue
        path, key, category, location, evidence = line.split('\t')
        if key.startswith('@'):
            tree, rel = path.split('/', 1)
            source = (TREES[tree]/rel).read_text(encoding='utf8',errors='replace')
            if not re.search(r'\b'+re.escape(key[1:].split('#')[0])+r'\b', source):
                raise ValueError('stale member: '+line)
        if category not in CLASSES or (path,key) in registry:
            raise ValueError(line)
        registry[path,key] = category
    items = list(sources())
    with ThreadPoolExecutor(12) as pool:
        data = {path:result for (path,_),result in zip(items,pool.map(inspect_file,items))
                if any(result)}
    errors = audit(data, registry)
    print(f'{len(items)} files, {len(registry)} entries', dict(Counter(registry.values())))
    for error in errors: print(error)
    return int(bool(errors))

if __name__ == '__main__':
    raise SystemExit(main())
