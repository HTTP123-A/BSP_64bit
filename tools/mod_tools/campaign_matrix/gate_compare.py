"""auto-test 11/12 (coordinator): compare a gate run with its base run on the same machine.
  python -I tools/campaign_matrix/gate_compare.py --base gate_20261211 --test gate_6214 --machine lggram [--html out.html]
Per case (same id without the machine prefix): verdict base -> test, crash signatures, shot SSIM (same shot index).
Grading (coordinator): a NEW crash signature, or a crash rate clearly above base -> FAIL; heap BAD / A9ECB8 at the known
base rate -> NOTE (not FAIL). Battle SSIM is information only (A/A noise ~0.71); < 0.40 is flagged.
Prints 'BSPCHECK gate_cases= gate_fail= gate_newsig= gate_crash_base= gate_crash_test= gate_ssim_min=' and GATE verdict."""
import argparse, glob, json, os, re, sys
from html import escape

MOD = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(MOD, 'analysis', 'parity'))
try:
    from parity_compare import ssim
except Exception:
    ssim = None
KNOWN = re.compile(r'69ECB8|692403|HEAPCHECK BAD|ntdll\.dll\+9348A')   # known heap family / quit crash (base rate)


def sig(lines):
    out = set()
    for l in lines or []:
        m = re.search(r'CRASH (?:AV|UNHANDLED)[^@]*? at (\S+)', l)
        if m:
            out.add(re.sub(r'([0-9A-F]{4})[0-9A-F]{2}$', r'\1xx', m.group(1)))
    return out


def load(run, machine):
    d = os.path.join(MOD, 'analysis', 'campaign_matrix', run, 'cases')
    r = {}
    for f in glob.glob(os.path.join(d, machine + '_*.json')):
        if f.endswith('.dmp') or os.path.getsize(f) == 0:
            continue
        c = json.load(open(f, encoding='utf-8-sig'))
        r[os.path.basename(f)[len(machine) + 1:-5]] = c
    return r


def pix(p):
    from PIL import Image
    import numpy as np
    return np.asarray(Image.open(p).convert('RGB'))


def main():
    a = argparse.ArgumentParser()
    a.add_argument('--base', required=True); a.add_argument('--test', required=True); a.add_argument('--machine', required=True)
    a.add_argument('--html')
    o = a.parse_args()
    B, T = load(o.base, o.machine), load(o.test, o.machine)
    rows, newsig, fails, cb, ct, scores = [], set(), 0, 0, 0, []
    for k in sorted(set(B) | set(T)):
        b, t = B.get(k), T.get(k)
        vb, vt = (b or {}).get('verdict', '-'), (t or {}).get('verdict', '-')
        sb, st = sig((b or {}).get('crash')), sig((t or {}).get('crash'))
        cb += bool(sb) or vb == 'FAIL' and 'game gone' in (b or {}).get('reason', '')
        ct += bool(st) or vt == 'FAIL' and 'game gone' in (t or {}).get('reason', '')
        new = {s for s in st - sb if not KNOWN.search(s)}
        newsig |= new
        s_case = []
        if ssim and b and t:
            for i, (pb, pt) in enumerate(zip(b.get('shots') or [], t.get('shots') or [])):
                fb = os.path.join(MOD, 'analysis', 'campaign_matrix', o.base, pb); ft = os.path.join(MOD, 'analysis', 'campaign_matrix', o.test, pt)
                try:
                    x, y = pix(fb), pix(ft)
                    if x.shape == y.shape:
                        s_case.append(round(float(ssim(x, y)), 3))
                except Exception:
                    pass
        scores += s_case
        bad = vt == 'FAIL' and vb != 'FAIL' and not all(KNOWN.search(l or '') for l in (t or {}).get('crash') or ['x']) or bool(new)
        fails += bad
        note = 'NEW ' + ','.join(sorted(new)) if new else ('known heap family' if st and not new else '')
        rows.append((k, vb, vt, ','.join(sorted(sb)), ','.join(sorted(st)), s_case, 'FAIL' if bad else ('NOTE' if st else 'ok'), note, (t or {}).get('reason', '')))
    n = len(rows)
    clearly_above = ct >= cb + 2
    verdict = 'FAIL' if fails or clearly_above else 'PASS'
    for r in rows:
        print(f'{r[0]:24} {r[1]:>12} -> {r[2]:12} {r[6]:4} ssim={r[5]} base={r[3] or "-"} test={r[4] or "-"} {r[7]} | {r[8][:80]}')
    smin = min(scores) if scores else -1
    print(f'BSPCHECK gate_cases={n} gate_fail={fails} gate_newsig={len(newsig)} gate_crash_base={cb} gate_crash_test={ct} gate_ssim_min={smin:.3f}')
    print(f'GATE {o.test} vs {o.base} on {o.machine}: {verdict}' + (' (crash rate clearly above base)' if clearly_above else '') +
          (f'; new signatures: {", ".join(sorted(newsig))}' if newsig else '') + ('; SSIM < 0.40 flagged' if 0 <= smin < 0.40 else ''))
    if o.html:
        h = ['<!doctype html><meta charset=utf-8><style>body{font:14px system-ui}td,th{border:1px solid #ccc;padding:3px 6px}table{border-collapse:collapse}</style>',
             f'<h1>{escape(o.test)} vs {escape(o.base)} ({escape(o.machine)}): {verdict}</h1><table><tr><th>case<th>base<th>test<th>grade<th>SSIM<th>crash base<th>crash test<th>note']
        for r in rows:
            h.append('<tr>' + ''.join(f'<td>{escape(str(x))}' for x in (r[0], r[1], r[2], r[6], r[5], r[3], r[4], r[7] + ' ' + r[8][:100])))
        open(o.html, 'w', encoding='utf-8').write('\n'.join(h) + '</table>')
        print('html', o.html)


if __name__ == '__main__':
    main()
