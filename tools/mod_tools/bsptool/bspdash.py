"""bsptool dash: one static HTML page (MOD\\analysis\\dash\\index.html) with the state of the test machines.
Read only: it reads the two game folders (bsphosts snapshots), runs bsptool verify on every package (main), and reads
the newest reports of the night runner (analysis\\bench\\nightly_*), the bench runs and the Ubuntu CI (analysis\\ci).
Nothing is installed or changed; the only files written are index.html and dash.json in the dash folder."""
import datetime
import glob
import html
import json
import os
import re
import time

import bsphosts as H
import bspinstall as I
from bsptext import MOD

ANALYSIS = os.path.join(MOD, 'analysis')
DASH_DIR = os.path.join(ANALYSIS, 'dash')


# ------------------------------------------------------------------ small markdown -> html (headings, tables, lists, links)
def _inline(s):
    s = html.escape(s, quote=False)
    s = re.sub(r'\*\*(.+?)\*\*', r'<b>\1</b>', s)
    s = re.sub(r'`([^`]+)`', r'<code>\1</code>', s)
    s = re.sub(r'\[([^\]]+)\]\(([^)]+)\)', lambda m: f'<a href="{_href(m.group(2))}">{m.group(1)}</a>', s)
    return s


def _href(target):
    t = html.unescape(target)
    if re.match(r'^[A-Za-z]:\\', t):
        t = 'file:///' + t.replace('\\', '/')
    return html.escape(t, quote=True)


def md_to_html(text, base=None):
    out, table, lst = [], None, False
    for raw in text.replace('\r', '').lstrip('﻿').split('\n'):
        ln = raw.rstrip()
        if ln.startswith('|') and ln.endswith('|'):
            cells = [c.strip() for c in ln.strip('|').split('|')]
            if all(re.fullmatch(r':?-{3,}:?', c) for c in cells):
                continue
            if table is None:
                table = []
            table.append(cells)
            continue
        if table is not None:
            out.append('<table>' + ''.join('<tr>' + ''.join(f'<{"th" if i == 0 else "td"}>{_inline(c)}</{"th" if i == 0 else "td"}>' for c in r) + '</tr>'
                                           for i, r in enumerate(table)) + '</table>')
            table = None
        if re.match(r'^\s*[-*] ', ln):
            if not lst:
                out.append('<ul>'); lst = True
            out.append('<li>' + _inline(re.sub(r'^\s*[-*] ', '', ln)) + '</li>')
            continue
        if lst:
            out.append('</ul>'); lst = False
        m = re.match(r'^(#{1,4}) (.*)', ln)
        if m:
            n = min(len(m.group(1)) + 2, 6)
            out.append(f'<h{n}>{_inline(m.group(2))}</h{n}>')
        elif ln.strip():
            out.append('<p>' + _inline(ln) + '</p>')
    if table is not None:
        out.append('<table>' + ''.join('<tr>' + ''.join(f'<td>{_inline(c)}</td>' for c in r) + '</tr>' for r in table) + '</table>')
    if lst:
        out.append('</ul>')
    return '\n'.join(out)


# ------------------------------------------------------------------ sources
def _read(p):
    return open(p, 'rb').read().decode('utf-8-sig', 'replace')


def _age(p):
    s = time.time() - os.path.getmtime(p)
    return f'{int(s // 60)} phut truoc' if s < 7200 else f'{s / 3600:.1f} gio truoc'


def latest_ci():
    days = sorted(d for d in glob.glob(os.path.join(ANALYSIS, 'ci', '*')) if os.path.isdir(d))
    if not days:
        return None
    d = days[-1]
    reps = sorted(glob.glob(os.path.join(d, 'report*.md')), key=os.path.getmtime, reverse=True)
    out = {'dir': d, 'reports': []}
    for p in reps:
        t = _read(p)
        m = re.search(r'^Kết luận: (.*)$', t, re.M)
        out['reports'].append({'file': p, 'name': os.path.basename(p), 'verdict': m.group(1) if m else '?', 'age': _age(p), 'text': t})
    return out


def latest_nightly():
    ds = [d for d in glob.glob(os.path.join(ANALYSIS, 'bench', 'nightly_*')) if os.path.isfile(os.path.join(d, 'report.md'))]
    ds.sort(key=lambda d: os.path.getmtime(os.path.join(d, 'report.md')))
    res = []
    for d in ds[-2:][::-1]:
        p = os.path.join(d, 'report.md')
        res.append({'dir': d, 'name': os.path.basename(d), 'age': _age(p), 'text': _read(p)})
    return res


def recent_runs(n=10):
    ds = [d for d in glob.glob(os.path.join(ANALYSIS, 'bench', '*')) if os.path.isdir(d) and not os.path.basename(d).startswith('nightly_')
          and os.path.isfile(os.path.join(d, 'report.md'))]
    ds.sort(key=lambda d: os.path.getmtime(os.path.join(d, 'report.md')), reverse=True)
    out = []
    for d in ds[:n]:
        p = os.path.join(d, 'report.md')
        t = _read(p)
        head = next((l.lstrip('# ').strip() for l in t.splitlines() if l.strip()), '')
        res = ''
        rj = os.path.join(d, 'results.json')
        if os.path.isfile(rj):
            try:
                j = json.loads(_read(rj))
                res = str(j.get('result') or j.get('verdict') or j.get('status') or '')[:160] if isinstance(j, dict) else ''
            except ValueError:
                pass
        out.append({'dir': d, 'name': os.path.basename(d), 'age': _age(p), 'head': head[:140], 'result': res, 'report': p})
    return out


def verify_all():
    rows = []
    for name, st, *_ in I.list_packages():
        lines = []
        try:
            rc = I.verify(name, 'main', say=lines.append)
        except Exception as e:
            rc, lines = 1, [f'error: {e}']
        probs = [l.strip()[8:] for l in lines if l.strip().startswith('PROBLEM')]
        warns = [l.strip()[5:] for l in lines if l.strip().startswith('WARN') and 'lock held' not in l and 'is running' not in l]
        rows.append({'package': name, 'status': st, 'ok': rc == 0, 'problems': probs, 'warns': warns})
    return rows


def collect(laptop=True, verify=True):
    pkg, pkg_ini = H.package_files(), H.package_ini()
    data = {'time': datetime.datetime.now().isoformat(timespec='seconds'), 'machines': {}, 'errors': []}
    snaps = {}
    from bsptargets import SSH_HOSTS
    for spec in ('main', 'laptop', *SSH_HOSTS) if laptop else ('main',):     # every test machine; one that does not answer is listed as an error
        try:
            snaps[spec] = H.snapshot(spec, None, pkg)
        except Exception as e:
            data['errors'].append(f'{spec}: {e}')
    for spec, s in snaps.items():
        data['machines'][spec] = {'game': s['game'], 'running': s['running'], 'lock': s['lock'], 'status': s['status'],
                                  'packages': H.package_states(s, pkg, pkg_ini), 'records': H.last_records(s),
                                  'dll': s['md5'].get('bsp_ultra.dll'), 'host': s.get('host')}
    if 'main' in snaps and 'laptop' in snaps:
        d = H.compare(snaps['main'], snaps['laptop'], pkg, pkg_ini)
        data['diff'] = d
        data['diff_md'] = H.render(snaps['main'], snaps['laptop'], d, limit=20)
    data['verify'] = verify_all() if verify else None
    data['ci'] = latest_ci()
    data['nightly'] = latest_nightly()
    data['runs'] = recent_runs()
    import bsptrace
    data['trace_suite'] = bsptrace.latest_suite()
    data['trace_gpu'] = bsptrace.latest_gpu()
    data['vcmp'] = bsptrace.vcmp_runs(6)
    data['packages'] = [{'name': n, 'status': st, 'desc': desc, 'n': k} for n, st, desc, k, _ in I.list_packages()]
    try:
        import bsppipeline
        data['pipeline'] = bsppipeline.summary()
    except Exception as e:
        data['errors'].append(f'pipeline: {e}')
    return data


# ------------------------------------------------------------------ page
CSS = """
body{font:14px/1.45 system-ui,Segoe UI,sans-serif;margin:0;background:#f6f7f9;color:#1d2330}
header{background:#1d2330;color:#fff;padding:12px 20px}header h1{margin:0;font-size:19px}header p{margin:2px 0 0;color:#b9c0cc;font-size:12px}
main{display:grid;grid-template-columns:repeat(auto-fit,minmax(460px,1fr));gap:14px;padding:14px}
section{background:#fff;border:1px solid #dde1e8;border-radius:8px;padding:10px 14px;overflow:auto}
section.wide{grid-column:1/-1}h2{font-size:15px;margin:2px 0 8px}h3,h4,h5,h6{font-size:13px;margin:10px 0 4px}
table{border-collapse:collapse;font-size:12px;margin:4px 0}td,th{border:1px solid #e3e6ec;padding:2px 6px;text-align:left;vertical-align:top}
th{background:#f0f2f5}code{font-size:11px;background:#f0f2f5;padding:0 3px;border-radius:3px}
.ok{color:#137333;font-weight:600}.bad{color:#b3261e;font-weight:600}.warn{color:#9a6700}.muted{color:#6b7280;font-size:12px}
details{margin:4px 0}summary{cursor:pointer;color:#2457c5}
.kv td:first-child{color:#6b7280;white-space:nowrap}
"""


def _e(s):
    return html.escape(str(s if s is not None else ''), quote=True)


def _machine(name, m):
    st = m.get('status') or {}
    unit = st.get('unit') or {}
    exc = st.get('exception') or {}
    rows = [('thu muc game', m['game']), ('game', 'DANG CHAY' if m['running'] else 'tat'),
            ('khoa', ' '.join((m['lock'] or 'trong').split())[:160]),
            ('bsp_status', f'{st.get("time", "?")} | {st.get("state_name", "?")} | mission {st.get("mission_id") or "-"} | '
                           f'auto: {st.get("auto_step") or "-"}' if st else '(khong co bsp_status.json)'),
            ('don vi', f'{unit.get("class_name") or "-"} ({unit.get("class")})' if st else ''),
            ('speed', json.dumps(st.get('speed')) if st.get('speed') else ''),
            ('exception', f'{exc.get("count", 0)} lan, code {exc.get("code")}' if exc else ''),
            ('bsp_ultra.dll', (m['dll'] or '')[:8]), ('host r4', ((m.get('host') or {}).get('md5') or '(khong co)')[:8])]
    inst = sorted(n for n, s in m['packages'].items() if s == 'INSTALLED')
    t = '<table class="kv">' + ''.join(f'<tr><td>{_e(k)}</td><td>{_e(v)}</td></tr>' for k, v in rows) + '</table>'
    bad = exc.get('count') if exc else 0
    return (f'<section><h2>{_e(name)} {"<span class=bad>exception</span>" if bad else ""}</h2>{t}'
            f'<p class=muted>Goi dang cai (theo file trong game): {_e(", ".join(inst) or "-")}</p></section>')


def render(data):
    P = [f'<!doctype html><html lang="vi"><head><meta charset="utf-8"><title>BSP dash</title><style>{CSS}</style></head><body>',
         f'<header><h1>BSP – tình hình máy thử</h1><p>bsptool dash, {_e(data["time"])} (chỉ đọc; chạy lại: '
         f'<code>bsptool.cmd dash</code>)</p></header><main>']
    for e in data['errors']:
        P.append(f'<section class=wide><p class=bad>{_e(e)}</p></section>')
    pl = data.get('pipeline')
    if pl:
        last = pl['last'][0] if pl['last'] else None
        lt = ('-' if not last else f'<span class={"ok" if last.get("passed") else "bad"}>{_e(last.get("package"))} '
              f'{"DAT" if last.get("passed") else "TRUOT"}</span> <span class=muted>{_e(last.get("ended"))} {_e(last.get("machine") or "")}</span>')
        hb = pl.get('heartbeat')
        if not hb:
            hbt = '<span class=bad>watcher: chưa có heartbeat</span>'
        else:
            hbt = (f'<span class={"bad" if hb["stale"] else "ok"}>watcher {"CHẾT/ĐỨNG" if hb["stale"] else "sống"}</span> '
                   + (f'— đang chạy <b>{_e(hb["running"]["package"])}</b> trên {_e(hb["running"]["machine"])}, '
                      f'{hb["running"].get("minutes", "?")} phút (giới hạn {hb["running"].get("limit_min")})'
                      f'{" <span class=bad>QUÁ GIỜ</span>" if hb.get("overrun") else ""} '
                      if hb.get('running') else '')
                   + f'<span class=muted>pid {hb.get("pid")}, nhịp {hb["age"]} s; việc cuối {hb.get("progress_age")} s trước: '
                     f'{_e((hb.get("phase") or "")[:80])}</span>')
        sc = pl.get('selfcheck')
        if sc and not sc.get('ok'):
            hbt += (f'; <span class=bad>SELFCHECK HỎNG ({_e(sc.get("time"))}): {_e("; ".join(sc.get("missing") or []) or sc.get("detail"))}'
                    f' — inbox tạm dừng</span>')
        elif sc:
            hbt += f' <span class=muted>(selfcheck OK {_e(sc.get("time"))})</span>'
        mn = pl.get('main') or {}
        if mn.get('halt'):
            hbt += f'; <span class=bad>MÁY CHÍNH DỪNG (MAIN_HALT.txt): {_e(mn["halt"][:200])}</span>'
        else:
            hbt += (f'; máy chính: {"<span class=ok>mở</span>" if mn.get("enabled") else "<span class=muted>đóng</span>"}'
                    f' <span class=muted>({mn.get("dll_ok", 0)} MD5 DX11 cho phép)</span>')
        P.append(f'<section class=wide><b>Pipeline</b>: {hbt}; inbox {pl["inbox"]}, chờ máy: {_e(", ".join(pl["waiting"]) or "-")}, '
                 f'hàng chờ DX11 (main_queue): {_e(", ".join(pl["queue"]) or "-")}; lần cuối: {lt} '
                 f'<span class=muted>(MOD\\pipeline\\reports)</span></section>')
    for name, m in data['machines'].items():
        P.append(_machine(name, m))

    # packages: state on each machine
    ms = list(data['machines'])
    rows = []
    for p in data['packages']:
        cells = []
        for mname in ms:
            s = data['machines'][mname]['packages'].get(p['name'], '-')
            r = data['machines'][mname]['records'].get(p['name'])
            note = '' if not r else (' (go ' + str(r.get('uninstalled_at'))[:16] + ')' if r.get('uninstalled_at') else ' (cai ' + str(r.get('installed_at'))[:16] + ')')
            cls = 'ok' if s == 'INSTALLED' else ('warn' if s.startswith('partial') else 'muted')
            cells.append(f'<td><span class={cls}>{_e(s)}</span><span class=muted>{_e(note)}</span></td>')
        v = next((x for x in data['verify'] or [] if x['package'] == p['name']), None)
        vcell = '' if v is None else (f'<span class=ok>OK</span>' if v['ok'] else f'<span class=bad>{len(v["problems"])} loi</span>')
        if v and (v['problems'] or v['warns']):
            vcell += '<details><summary>chi tiet</summary>' + ''.join(f'<div class=bad>{_e(x)}</div>' for x in v['problems']) + \
                     ''.join(f'<div class=warn>{_e(x)}</div>' for x in v['warns']) + '</details>'
        rows.append(f'<tr><td><b>{_e(p["name"])}</b><div class=muted>{_e(p["desc"][:140])}</div></td><td class=muted>{_e(p["status"])}</td>'
                    + ''.join(cells) + f'<td>{vcell}</td></tr>')
    nver = data['verify'] and sum(1 for x in data['verify'] if not x['ok'])
    vsum = '' if data['verify'] is None else (f'<span class=ok>verify all: {len(data["verify"])} goi OK</span>' if not nver
                                              else f'<span class=bad>verify all: {nver}/{len(data["verify"])} goi co loi</span>')
    P.append(f'<section class=wide><h2>Gói bsptool ({len(data["packages"])}) — {vsum}</h2><table><tr><th>Gói</th><th>status</th>'
             + ''.join(f'<th>{_e(m)}</th>' for m in ms) + '<th>verify (main)</th></tr>' + ''.join(rows) + '</table>'
             '<p class=muted>INSTALLED = mọi file và khoá ini của gói đúng như gói trong thư mục game; ngoặc = bản ghi cài/gỡ cuối của bsptool.</p></section>')

    if data.get('diff_md'):
        d = data['diff']
        nk = sum(1 for k in d['key_files'] if k[1] != k[2])
        P.append(f'<section class=wide><h2>main ↔ laptop: {nk} file chính khác, {len(d["ini"])} khoá ini khác, {len(d["files"])} file lệch, '
                 f'{len(d["packages"])} gói lệch</h2><details><summary>mở bảng so sánh</summary>{md_to_html(data["diff_md"])}</details></section>')

    for n in data['nightly']:
        P.append(f'<section><h2>Runner đêm: {_e(n["name"])} <span class=muted>({_e(n["age"])})</span></h2>{md_to_html(n["text"])}</section>')
    if data['runs']:
        P.append('<section><h2>Lần chạy gần đây (analysis\\bench)</h2><table><tr><th>Thư mục</th><th>Tiêu đề</th><th>Kết quả</th></tr>'
                 + ''.join(f'<tr><td><a href="{_href(r["report"])}">{_e(r["name"])}</a><div class=muted>{_e(r["age"])}</div></td>'
                           f'<td>{_e(r["head"])}</td><td>{_e(r["result"])}</td></tr>' for r in data['runs']) + '</table></section>')
    ts = data.get('trace_suite')
    gpu = data.get('trace_gpu')
    if ts or gpu:
        P.append('<section><h2>Trace DX11</h2>')
    if ts:
        cls = 'ok' if ts['passed'] == ts['total'] else 'bad'
        def status(r):
            if r.get('known') and not r['pass']:
                return f'<td class=warn>{_e(r.get("match"))}/{_e(r.get("frames"))} (known: {_e(r["known"])})</td>'
            cls = 'ok' if r['pass'] else 'bad'
            return f'<td class={cls}>{_e(r.get("match"))}/{_e(r.get("frames"))}</td>'

        rows = ''.join(f'<tr><td><code>{_e(r.get("trace"))}</code><div class=muted>{_e(r.get("label"))}</div></td>'
                       f'{status(r)}'
                       f'<td>{_e(r.get("d3d9_ms"))}</td><td>{_e(r.get("dx11_ms"))} ({_e(r.get("dx11_p95"))})</td></tr>' for r in ts['rows'])
        vc = ''.join(f'<li><a href="{_href(v["report"])}">{_e(v["name"])}</a> <span class=muted>{_e(v["head"])}</span></li>'
                     for v in data.get('vcmp') or [])
        P.append(f'<h3>{_e(ts["name"])} — <span class={cls}>{ts["passed"]}/{ts["total"]} trace khớp ({ts.get("known", 0)} known)</span></h3>'
                 f'<table><tr><th>trace</th><th>khớp</th><th>D3D9/DXVK ms</th><th>DX11 ms (p95)</th></tr>{rows}</table>'
                 + (f'<h3>v_compare gần đây</h3><ul>{vc}</ul>' if vc else '')
                 + '<p class=muted>Chỉ đọc kết quả của script DX11 (bench_all.ps1, v_compare.ps1); xem thêm: bsptool.cmd traces</p>')
    if gpu:
        columns = ('trace', 'msaa', 'fps', 'gpu_ms', 'gpu_p95')
        headers = ''.join(f'<th>{key}</th>' for key in columns)
        P.append(f'<h3>{_e(gpu["name"])}</h3><table><tr>{headers}</tr>')
        for row in gpu['rows']:
            cells = ''.join(f'<td>{_e(row.get(key))}</td>' for key in columns)
            P.append(f'<tr>{cells}</tr>')
        P.append('</table>')
    if ts or gpu:
        P.append('</section>')
    ci = data['ci']
    if ci:
        parts = []
        for r in ci['reports']:
            cls = 'ok' if r['verdict'].startswith('ĐẠT') else 'bad'
            parts.append(f'<h3>{_e(r["name"])} <span class=muted>({_e(r["age"])})</span>: <span class={cls}>{_inline(r["verdict"])}</span></h3>'
                         f'<details><summary>report</summary>{md_to_html(r["text"])}</details>')
        P.append(f'<section><h2>CI Ubuntu: {_e(os.path.basename(ci["dir"]))}</h2>{"".join(parts)}</section>')
    P.append('</main></body></html>')
    return '\n'.join(P)


def cmd_dash(a):
    data = collect(laptop=not a.no_laptop, verify=not a.no_verify)
    os.makedirs(a.out, exist_ok=True)
    page = os.path.join(a.out, 'index.html')
    with open(page, 'w', encoding='utf-8', newline='\n') as f:
        f.write(render(data))
    with open(os.path.join(a.out, 'dash.json'), 'w', encoding='utf-8') as f:
        json.dump({k: v for k, v in data.items() if k != 'diff_md'}, f, ensure_ascii=False, indent=1, default=str)
    for e in data['errors']:
        print('WARN', e)
    print(f'dash: {page}')
    return 0


def register(sub):
    d = sub.add_parser('dash', help='static HTML page with both machines, packages, verify, night runner, CI (read only)')
    d.add_argument('--out', default=DASH_DIR, help='folder (default MOD\\analysis\\dash)')
    d.add_argument('--no-laptop', action='store_true', help='main machine only (no ssh)')
    d.add_argument('--no-verify', action='store_true', help='skip bsptool verify all')
    d.set_defaults(fn=cmd_dash)
