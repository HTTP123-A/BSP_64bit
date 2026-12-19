"""capcount.py CAP... : rows (VA) and number of CAP1 records, objects and bytes per row in capture files (the ingest's own walk, nothing sent anywhere)."""
import sys, collections
for cp in sys.argv[1:]:
    b = open(cp, 'rb').read(); i = 0; n = collections.Counter(); ob = collections.Counter(); by = collections.Counter()
    while i + 12 <= len(b) and b[i:i + 4] == b'CAP1':
        va = int.from_bytes(b[i + 4:i + 8], 'little'); k = int.from_bytes(b[i + 46:i + 48], 'little'); j = i + 48 + 128; lens = []
        for _ in range(k): ln = int.from_bytes(b[j + 4:j + 8], 'little'); lens.append(ln); j += 8 + ln
        if b[j:j + 4] == b'POST': j += 12 + sum(lens)
        n['%08X' % va] += 1; ob['%08X' % va] += k; by['%08X' % va] += sum(lens)
        i = j
        while b[i:i + 4] == b'RDF1' and i + 12 <= len(b): break
    print(cp, 'records', sum(n.values()), 'ended at', i, 'of', len(b))
    for va in sorted(n): print('  %s calls %d objects %d bytes %d' % (va, n[va], ob[va], by[va]))
