# translated.py COVERAGE.json - writes docs/TRANSLATED.md from the count of fn_tools/coverage.py: per subject what is still the translated code of the game
import json, os, sys
d = json.load(open(sys.argv[1])); S = d['subjects']; os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); n = lambda x: format(x, ',')
o = ['# What is still translated', '', 'Counted %s. An instruction of the game counts as done when a clean C++ function for it exists; that does not say it is switched on or was seen in the game.' % d['made'],
     'Left out of the count: code that is never reached, libraries with known source, clean-up code made by the compiler, second copies (%s instructions).' % n(sum(d['left_out'].values())), '',
     'All together: %s of %s instructions, %.1f %%.' % (n(d['done']['instructions']), n(d['total']['instructions']), d['done']['percent']), '', '| Subject | Functions left | Instructions left | Done |', '|---|---:|---:|---:|']
for k, s in sorted(S.items(), key=lambda x: x[1]['done_instructions'] - x[1]['instructions'] if 'done_instructions' in x[1] else 0):
    o.append('| %s | %s | %s | %.0f %% |' % (k, n(s['functions'] - s['done_functions']), n(s['instructions'] - s['done_instructions']), s['percent']))
o += ['', '## The largest functions left']
for k, s in sorted(S.items()):
    if s.get('missing'): o += ['- **%s**: ' % k + ', '.join('%s `%s` (%s)' % (m['name'], m['address'], n(m['instructions'])) for m in s['missing'][:6])]
open('docs/TRANSLATED.md', 'w', newline='\n').write('\n'.join(o) + '\n')
