"""Build analysis/dash/plan.html from analysis/dash/plan.json (rows: group, task, effort, eta, risk; done: date, task)."""
import json, os, html
D = os.path.join(os.path.dirname(__file__), '..', '..', 'analysis', 'dash')
j = json.load(open(os.path.join(D, 'plan.json'), encoding='utf-8'))
G = {"A": "Port & chất lượng", "B": "Thử trong game", "C": "Tối ưu hiệu năng", "D": "Làm đẹp model", "E": "Tính năng mới", "F": "Dọn dẹp"}
C = {"thấp": "#3a7", "vừa": "#c90", "cao": "#c44", "—": "#888"}
e = html.escape
tr = ''.join(f'<tr><td>{G[g]}</td><td>{e(t)}</td><td>{e(f)}</td><td>{e(d)}</td><td style="color:{C.get(r, "#888")};font-weight:600">{e(r)}</td></tr>' for g, t, f, d, r in j['rows'])
dn = ''.join(f'<li><span style="color:#888">{e(a)}</span> ✅ {e(b)}</li>' for a, b in j.get('done', [])[:8])
page = f'''<!DOCTYPE html><html lang="vi"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>BSP — Việc còn lại + ước tính</title>
<style>body{{font-family:system-ui,sans-serif;background:#111;color:#ddd;margin:16px;max-width:1100px}}h1{{font-size:20px}}h2{{font-size:16px}}table{{border-collapse:collapse;width:100%}}th,td{{border-bottom:1px solid #333;padding:6px 8px;text-align:left;vertical-align:top}}th{{color:#aaa}}a{{color:#7bf}}p,li{{color:#aaa;font-size:14px}}</style></head><body>
<p><a href="progress.html">← Tiến độ</a></p><h1>Việc còn lại + ước tính công sức (cập nhật {e(j['updated'])})</h1>
<p>Ước tính theo tốc độ làm việc gần đây, là khoảng, chưa đo. Việc xong được bỏ khỏi bảng và ghi ở mục "Vừa xong".</p>
<table><tr><th>Nhóm</th><th>Việc</th><th>Công sức</th><th>Dự kiến</th><th>Rủi ro</th></tr>{tr}</table>
<h2>Vừa xong</h2><ul>{dn}</ul>
<ul><li>Nhân lực: Max từ 19/12 10:00, Codex 19/12 19:00, claude3 20/12 12:00, tài khoản chính 22/12 22:00, Gemini ~23/12.</li>
<li>Mục A dự kiến xong ~25–30/12; bước 2 và việc sau port làm tháng 1.</li></ul></body></html>'''
open(os.path.join(D, 'plan.html'), 'w', encoding='utf-8').write(page)
print('plan.html', len(j['rows']), 'rows')
