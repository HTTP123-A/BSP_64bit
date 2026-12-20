"""campaign_matrix index: MOD/analysis/campaign_matrix/<run>/cases/*.json -> index.html (mission x unit, per label/machine).
usage: python -I build_index.py <run dir>"""
import html, json, os, sys

root = sys.argv[1]
cases = []
for f in sorted(os.listdir(os.path.join(root, 'cases'))):
    if f.endswith('.json'):
        try:
            cases.append(json.load(open(os.path.join(root, 'cases', f), encoding='utf-8-sig')))
        except Exception as e:
            print('skip', f, e)
COL = {'PASS': '#2e7d32', 'FAIL': '#c62828', 'NOUNIT': '#ef6c00', 'INCONCLUSIVE': '#ef6c00', 'INFRA': '#757575'}
labels = sorted({c.get('label', '') for c in cases})
order = lambda u: (0 if u.startswith('def') else 1 if u.startswith('jet') else 2, u)
out = ['<!DOCTYPE html><html><head><meta charset="utf-8"><title>campaign matrix %s</title><style>'
       'body{font:14px system-ui;margin:16px}table{border-collapse:collapse;margin-bottom:24px}td,th{border:1px solid #ccc;padding:4px 6px;vertical-align:top}'
       '.v{color:#fff;padding:1px 6px;border-radius:3px;font-weight:600}img{width:220px;display:block;margin-top:3px}small{color:#555}</style></head><body>'
       % html.escape(os.path.basename(root))]
tot = {}
for c in cases:
    tot[c['verdict']] = tot.get(c['verdict'], 0) + 1
out.append('<h1>Campaign matrix %s</h1><p>%d cases: %s</p>' % (html.escape(os.path.basename(root)), len(cases),
           ', '.join('%s %d' % (k, v) for k, v in sorted(tot.items()))))
note = os.path.join(root, 'NOTE.txt')
if os.path.exists(note):
    out.append('<p><b>%s</b></p>' % html.escape(open(note, encoding='utf-8').read().strip()))
for lb in labels:
    cs = [c for c in cases if c.get('label', '') == lb]
    ms = sorted({c['mission'] for c in cs})
    us = sorted({c['kind'] for c in cs}, key=order)
    out.append('<h2>%s</h2><table><tr><th>mission</th>%s</tr>' % (html.escape(lb), ''.join('<th>%s</th>' % u for u in us)))
    for m in ms:
        row = ['<td><b>%s</b></td>' % m]
        for u in us:
            cc = [c for c in cs if c['mission'] == m and c['kind'] == u]
            if not cc:
                row.append('<td></td>'); continue
            c = cc[-1]
            v = c['verdict']
            cell = '<span class="v" style="background:%s">%s</span> %s<br><small>%s<br>%s class %s, fps %s, %s</small>' % (
                COL.get(v, '#000'), v, html.escape(c['unit']), html.escape(c.get('machine', '')),
                html.escape(c.get('unit_name') or ''), html.escape(str(c.get('unit_class') or '')), c.get('fps_avg'), html.escape(c.get('reason') or ''))
            for l in (c.get('crash') or [])[:2] + (c.get('comp_bad') or [])[:1] + (c.get('white') or [])[:1]:
                cell += '<br><small>%s</small>' % html.escape(str(l)[:160])
            for d in c.get('dumps') or []:
                cell += '<br><small>dump %s</small>' % html.escape(d)
            for s in (c.get('shots') or [])[:3]:
                cell += '<a href="%s"><img src="%s"></a>' % (s, s)
            row.append('<td>%s</td>' % cell)
        out.append('<tr>%s</tr>' % ''.join(row))
    out.append('</table>')
out.append('</body></html>')
p = os.path.join(root, 'index.html')
open(p, 'w', encoding='utf-8').write('\n'.join(out))
print('index', p)
