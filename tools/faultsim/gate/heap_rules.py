"""heap_rules.py : which rows of a res.fs (heap findings of the guarded judge) FAIL the gate (18.12 heapfix).
res.fs line = VA<TAB>case<TAB>side<TAB>kind<TAB>text<TAB>writer. side CPP = only our C++ makes the finding, EXE = only the exe, BOTH = the exe does it too.
WRITE kinds (OVERRUN = a write past the end of a block, OVERWRITTEN = the header of the next block): a CPP write past a block end FAILS unless the row is in known.tsv
(explained, with evidence); open_baseline.tsv does NOT excuse it, so a tracked heap row that starts to overrun fails too.
Other kinds (NOT A LIVE GUEST BLOCK, OWNER = a free of a block that is not live / not owned): tracked rows (known.tsv or open_baseline.tsv) pass, a new row fails."""
WRITE = ('OVERRUN', 'OVERWRITTEN')
def heap_fail(fs_lines, known, tracked):
    rows = set()
    for l in fs_lines:
        q = l.split('\t')
        if len(q) < 4 or q[2] != 'CPP': continue
        if q[3] in WRITE:
            if q[0] not in known: rows.add(q[0])
        elif q[0] not in known and q[0] not in tracked: rows.add(q[0])
    return sorted(rows)
