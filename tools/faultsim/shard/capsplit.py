"""capsplit.py QDIR CAP.bin [CAP2.bin ..]: cuts flight captures (CAP1 records, capture_calls.cpp) into one file per shard chunk QDIR/c_NNNN.cap, holding only the
records of that chunk's rows: a worker then loads a few MB, not the whole flight (350 MB on B10.23)."""
import sys, os, glob
q = sys.argv[1]; where = {}
for c in sorted(glob.glob(q + '/c_[0-9]*')):
    if c.endswith(('.cap', '.taken')): continue
    for l in open(c):
        if l.strip(): where[int(l.split()[0], 16)] = c
outs = {}; n = 0
for cap in sys.argv[2:]:
    b = open(cap, 'rb').read(); i = 0
    while i + 12 <= len(b) and b[i:i + 4] == b'CAP1':
        va = int.from_bytes(b[i + 4:i + 8], 'little'); k = int.from_bytes(b[i + 46:i + 48], 'little'); j = i + 48 + 128; L = []
        for _ in range(k): ln = int.from_bytes(b[j + 4:j + 8], 'little'); L.append(ln); j += 8 + ln
        if b[j:j + 4] == b'POST': j += 12 + sum(L)
        if b[j:j + 4] == b'RDF1':          # 17.12: file reads of the call (handle, offset, asked, got, kept + bytes)
            cnt = int.from_bytes(b[j + 8:j + 12], 'little'); j += 12
            for _ in range(cnt): j += 24 + int.from_bytes(b[j + 20:j + 24], 'little')
        c = where.get(va)
        if c: (outs.get(c) or outs.setdefault(c, open(c + '.cap', 'wb'))).write(b[i:j]); n += 1
        i = j
for f in outs.values(): f.close()
print('capsplit: %d records into %d chunk files' % (n, len(outs)))
