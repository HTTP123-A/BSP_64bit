"""readback_wait.py - no hidden wait for the GPU in the renderer's frame (25.12.2026).
Map with D3D11_MAP_FLAG_DO_NOT_WAIT looks free, but on Linux DXVK first waits until its worker thread has worked off everything recorded before the
copy: with the GPU behind that made every 30th frame 13-67 ms late (sea foam threshold, RTX 3080). GetData of a query waits in the same way, also with
DONOTFLUSH (measured 25.12: 90 .. 140 ms); this check passed that version until then. Rule for src/x64/renderer/src/host_dx11: such a Map is allowed only in
the places of ALLOW, each with its reason; a readback that runs in play first reads the value of a fence (memory only) and then maps with DO_NOT_WAIT, still
busy = next frame; no GetData in it. Plants: the old line back in the sea pass; a plain Map after the fence; an event query in place of the fence; no fence test.
What a player feels is judged in a flight: tools/visuals/beat_judge.py."""
import re, sys
from pathlib import Path
HOST = Path(__file__).resolve().parents[2] / 'src/x64/renderer/src/host_dx11'
ALLOW = {('bsp_r4host.cpp', 'ctx->Map(p.stg.Get()'): 'screenshot: only after the player pressed the key',
         ('bsp_r4host_wrg.inl', 'ctx->Map(stage[i].Get()'): 'white-rectangle guard: a test tool, off in the player settings (white_guard=0)'}
def faults(files):
    out, used = [], set()
    for name, text in files.items():
        code = [re.sub(r'//.*', '', l) for l in text.splitlines()]
        for n, l in enumerate(code, 1):
            if 'DO_NOT_WAIT' not in l: continue
            k = [a for a in ALLOW if a[0] == name and a[1] in l]
            if name == 'bsp_r4host.cpp' and l.strip().startswith('D3D11_MAPPED_SUBRESOURCE ms; const HRESULT hr = ctx->Map(o->tex.Get()'): continue   # foamTileRead, after its fence (below)
            f = code[max([i for i in range(n) if code[i].startswith('static ')] or [0]):n]; f = '\n'.join(f); q = f.find('GetCompletedValue()')   # its function up to the Map
            if q >= 0 and 'return;' in f[q:] and 'GetData(' not in f and name != 'bsp_r4host.cpp': continue   # leaves before the Map while its fence is not there (flash meter, hull marks)
            if k: used.add(k[0])
            else: out.append('%s:%d: Map with DO_NOT_WAIT waits on Linux; read it after a fence (foamTileRead)' % (name, n))
        body = '\n'.join(code)
        if name == 'bsp_r4host.cpp':
            i = body.find('static bool foamTileRead('); f = body[i:body.find('\n}', i)] if i >= 0 else ''
            q, s, m = f.find('GetCompletedValue()'), f.find('if (!done && !wait) return false;'), f.find('->Map(')
            if 'GetData(' in f: out.append('bsp_r4host.cpp: foamTileRead asks a query: GetData waits for the DXVK worker')
            if m >= 0 and 'wait ? 0 : D3D11_MAP_FLAG_DO_NOT_WAIT' not in f[m:f.find(';', m)]: out.append('bsp_r4host.cpp: foamTileRead maps without DO_NOT_WAIT: the copy is free only when the whole command list is done')
            if not 0 <= q < s < m: out.append('bsp_r4host.cpp: foamTileRead does not leave before its Map while the fence has not reached the copy')
    return out + ['ALLOW names %s %s, which is gone' % a for a in ALLOW if a not in used]
def main():
    files = {p.name: p.read_text(encoding='utf-8', errors='replace') for p in list(HOST.glob('*.cpp')) + list(HOST.glob('*.inl'))}
    if len(files) < 10: print('READBACK WAIT FAIL: the renderer sources are not here'); return 1
    bad = faults(files); [print('  ' + b) for b in bad]
    h = files['bsp_r4host.cpp']; miss = 0
    for what, a, b in (('the old line', '    if (foamTileRead(px, syncReadback)) {', '    ctx->Map(stage.Get(), 0, D3D11_MAP_READ, syncReadback ? 0 : D3D11_MAP_FLAG_DO_NOT_WAIT, &ms);\n    if (foamTileRead(px, syncReadback)) {'),
                       ('plain Map after the fence', 'D3D11_MAP_READ, wait ? 0 : D3D11_MAP_FLAG_DO_NOT_WAIT, &ms)', 'D3D11_MAP_READ, 0, &ms)'),
                       ('an event query', 'const bool done = foamFence ?', 'BOOL q = FALSE; const bool done = ctx->GetData(ev.Get(), &q, 4, D3D11_ASYNC_GETDATA_DONOTFLUSH) == S_OK && foamFence ?'),
                       ('no fence test', '    if (!done && !wait) return false;\n', '')):
        p = dict(files); p['bsp_r4host.cpp'] = h.replace(a, b, 1); ok = p['bsp_r4host.cpp'] != h and len(faults(p)) > len(bad)
        print('plant %s: %s' % (what, 'CAUGHT' if ok else 'MISSED')); miss += not ok
    m, a = 'bsp_r4host_flashmeter.inl', 'g_fence->GetCompletedValue() >= o->order'
    for what, b in (('flash meter without its fence test', 'true'), ('flash meter with an event query', 'ctx->GetData(ev.Get(), &q, 4, 0) == S_OK && ' + a)):
        p = dict(files); p[m] = p.get(m, '').replace(a, b, 1); ok = p[m] != files.get(m) and len(faults(p)) > len(bad); print('plant %s: %s' % (what, 'CAUGHT' if ok else 'MISSED')); miss += not ok
    m, a = 'bsp_r4host_hulldecal.inl', 'g_copied->GetCompletedValue() >= m.order'   # the triangles of a mesh with hull marks (train 6)
    p = dict(files); p[m] = p.get(m, '').replace(a, 'true', 1); ok = p[m] != files.get(m) and len(faults(p)) > len(bad); print('plant hull marks without their fence test: %s' % ('CAUGHT' if ok else 'MISSED')); miss += not ok
    print('READBACK WAIT ' + ('FAIL' if bad or miss else 'PASS')); return 1 if bad or miss else 0
if __name__ == '__main__': sys.exit(main())
