"""rank.py CENSUS_TSV OUTDIR --battle CALLS... --boot CALLS... - the two work lists of docs/roadmap (needs hot.py's CENSUS_TSV.sub.json):
retire_executed_lifted.tsv  functions that ran and still run the translation of bsp_guest.exe (out/gen)
retire_rewrite_rank.tsv     functions that ran our C++ which is not readable yet (machine = generated_/lanec_/auto, offsets = src/game port), hottest first"""
import collections, csv, json, sys

census, outdir, rest = sys.argv[1], sys.argv[2], sys.argv[3:]
cut = rest.index('--boot'); battle, boot = rest[1:cut], rest[cut + 1:]
rows = {x['addr']: x for x in csv.DictReader(open(census, encoding='utf8'), delimiter='\t')}
subsystem = json.load(open(census + '.sub.json'))


def counted(files):
    c = collections.Counter()
    for f in files:
        for l in open(f): a, n = l.split(); c[a] += int(n)
    return c


fights, boots = counted(battle), counted(boot)
work = {a: fights[a] * max(1, int(x['lifted_lines'])) for a, x in rows.items()}
total = sum(work.values()); ran = [a for a in rows if fights[a] or boots[a]]
kind = {a: 'lifted' if rows[a]['status'] == 'lifted_runs' else rows[a]['owner_kind'] for a in ran}
ran.sort(key=lambda a: (-work[a], -boots[a], a))
with open(outdir + '/retire_executed_lifted.tsv', 'w', encoding='utf8', newline='\n') as f:
    f.write('# Exe functions that ran in the count flights of 23.12.2026 with no C++ row (tools/retire/census.py with the row list of B20.11).\n'
            'subsystem\taddress\tbattle_calls\tboot_menu_load_calls\tlifted_lines\tbattle_work\trdata_refs\tbss_refs\tname\n')
    for a in ran:
        x = rows[a]
        if kind[a] == 'lifted': f.write('\t'.join([subsystem.get(a, x['subsystem']), a, str(fights[a]), str(boots[a]), x['lifted_lines'], str(work[a]), x['rdata'], x['bss'], x['name']]) + '\n')
with open(outdir + '/retire_rewrite_rank.tsv', 'w', encoding='utf8', newline='\n') as f:
    f.write('# Functions that ran our C++ which is not readable yet; battle_pct = share of all battle work (calls x lifted lines, USN10 + USN15).\n'
            'battle_pct\tkind\tsubsystem\taddress\tbattle_calls\tlifted_lines\tmodule\tfile\tname\n')
    for a in ran:
        x = rows[a]
        if kind[a] in ('machine', 'offsets'): f.write('\t'.join(['%.4f' % (100 * work[a] / total), kind[a], subsystem.get(a, x['subsystem']), a, str(fights[a]), x['lifted_lines'], x['owner_module'], x['owner_file'], x['name']]) + '\n')
share = collections.Counter(); number = collections.Counter()
for a in ran: share[kind[a]] += work[a]; number[kind[a]] += 1
for k, v in share.most_common(): print('%-10s %5d functions %5.1f%% of battle work' % (k, number[k], 100 * v / total))
