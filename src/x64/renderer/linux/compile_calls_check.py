"""compile_calls_check.py HOST_DX11_DIR [--plant] - L20.2 (22.12): the DX11 host must reach the HLSL compiler only through
shader_cache.inl (bspCompile / bspReadBlob / bspWriteBlob). Linux has no d3dcompiler: a direct D3DCompile, D3DReadFileToBlob or
D3DWriteBlobToFile elsewhere links on Windows and fails only in the Linux link (B20.8 sun post, GPU flags and thin_aa did), and a
blob made outside bspCompile never reaches the Linux shader cache. This check names the file and line before the build starts.
--plant: the same check on a copy of the folder with one direct D3DCompile added; it must be caught.
Last line: COMPILE CALLS OK (N files) | COMPILE CALLS FAIL (N) | COMPILE PLANT CAUGHT | COMPILE PLANT MISSED."""
import os, re, shutil, sys, tempfile

CALL = re.compile(r'\b(D3DCompile|D3DCompile2|D3DCompileFromFile|D3DReadFileToBlob|D3DWriteBlobToFile)\s*\(')
ALLOWED = {'shader_cache.inl'}   # the one place that talks to d3dcompiler (Windows) or stands in for it (Linux)


def scan(d):
    bad, n = [], 0
    for f in sorted(os.listdir(d)):
        if f in ALLOWED or not f.endswith(('.cpp', '.inl', '.h')):
            continue
        n += 1
        for i, line in enumerate(open(os.path.join(d, f), encoding='utf-8', errors='replace'), 1):
            code = line.split('//', 1)[0]
            m = CALL.search(code)
            if m:
                bad.append('%s:%d %s' % (f, i, m.group(1)))
    return bad, n


def main(a):
    d = a[0]
    if '--plant' in a:
        t = tempfile.mkdtemp(prefix='ccc_')
        try:
            for f in os.listdir(d):
                if os.path.isfile(os.path.join(d, f)):
                    shutil.copy(os.path.join(d, f), t)
            with open(os.path.join(t, 'plant_direct.inl'), 'w') as o:
                o.write('static void plant() { D3DCompile(nullptr, 0, "x", nullptr, nullptr, "main", "ps_5_0", 0, 0, nullptr, nullptr); }\n')
            bad, _ = scan(t)
        finally:
            shutil.rmtree(t, ignore_errors=True)
        print('COMPILE PLANT ' + ('CAUGHT' if any(b.startswith('plant_direct.inl') for b in bad) else 'MISSED'))
        return 0 if bad else 1
    bad, n = scan(d)
    for b in bad:
        print('direct compiler call (use bspCompile / bspReadBlob / bspWriteBlob of shader_cache.inl):', b)
    print('COMPILE CALLS OK (%d files)' % n if not bad else 'COMPILE CALLS FAIL (%d)' % len(bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
