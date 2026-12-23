"""lan.py - the game's lockit string tables (lockit/<name>.lan) and the loc tables of this repository (data/loc/*.tsv).

.lan record: ASCII "<group> <key> ", the text in UTF-16LE, then the bytes 00 0A 00 0D. The game reads <name>.lan, then <name>0.lan .. <name>98.lan
(a later record overwrites the same key). A text may hold '##' (a new line in the game's own texts).
Loc TSV (UTF-8, LF, one header line): columns by name; a text never holds a TAB or a new line: they are written as \\t and \\n (and \\\\ for one \\).
"""
import os

END = b'\x00\n\x00\r'


def read_lan(path_or_bytes):
    """[(id 'group.key', text)] in file order; raises ValueError when a record is not well formed"""
    data = path_or_bytes if isinstance(path_or_bytes, bytes) else open(path_or_bytes, 'rb').read()
    out, i = [], 0
    while i < len(data):
        a = data.find(b' ', i)
        b = data.find(b' ', a + 1)
        if a < 0 or b < 0:
            raise ValueError('record at %d: no group / key' % i)
        j = b + 1
        while data[j:j + 2] != END[:2]:
            if j + 2 > len(data):
                raise ValueError('record at %d: no end' % i)
            j += 2
        if data[j:j + 4] != END:
            raise ValueError('record at %d: end is %r' % (i, data[j:j + 4]))
        out.append((data[i:a].decode('ascii') + '.' + data[a + 1:b].decode('ascii'), data[b + 1:j].decode('utf-16-le')))
        i = j + 4
    return out


def lan_bytes(rows):
    """rows [(id, text)] -> .lan bytes. A text must not hold U+0000 (it would end the record early)."""
    parts = []
    for ident, text in rows:
        group, key = ident.split('.', 1)
        if ' ' in group or ' ' in key or not group or not key:
            raise ValueError('bad id %r' % ident)
        if '\x00' in text:
            raise ValueError('%s: NUL in text' % ident)
        parts.append(group.encode('ascii') + b' ' + key.encode('ascii') + b' ' + text.encode('utf-16-le') + END)
    return b''.join(parts)


def esc(s):
    return s.replace('\\', '\\\\').replace('\t', '\\t').replace('\r', '\\r').replace('\n', '\\n')


def unesc(s):
    out, i = [], 0
    while i < len(s):
        c = s[i]
        if c == '\\' and i + 1 < len(s):
            n = s[i + 1]
            out.append({'t': '\t', 'n': '\n', 'r': '\r', '\\': '\\'}.get(n, '\\' + n))
            i += 2
            continue
        out.append(c)
        i += 1
    return ''.join(out)


def read_tsv(path):
    """[dict] of a loc TSV (header line = column names)"""
    if not os.path.exists(path):
        return []
    with open(path, encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    head = lines[0].split('\t')
    rows = []
    for n, line in enumerate(lines[1:], 2):
        if not line:
            continue
        cells = line.split('\t')
        if len(cells) != len(head):
            raise ValueError('%s:%d: %d cells, header has %d' % (path, n, len(cells), len(head)))
        rows.append({h: unesc(c) for h, c in zip(head, cells)})
    return rows


def write_tsv(path, head, rows):
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='') as f:
        f.write('\t'.join(head) + '\n')
        for r in rows:
            f.write('\t'.join(esc(str(r.get(h, ''))) for h in head) + '\n')
