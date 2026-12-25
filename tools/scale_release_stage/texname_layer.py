"""texname_layer.py - data layer "texname" (errskin, 24.12): texture names without extension in our own models get ".tga" again. STAGED only: no install.
22.12 the plane audit (HD textures) renamed the texture slots of the Zero, the Dauntless, their parked twins and the Japanese AA truck with names without
extension (ZeroHD, DauntlessHD, jap_AAtruckHD). The game's lookup (0xBDDC80) never searches a folder for such a name: error.tga on the whole plane.
In the data since B20.8c. ".tga" as in the sold game's models: the lookup takes the .dds beside it (tools/checks/model_textures.py).
  python -B tools/scale_release_stage/texname_layer.py OUT GAME [LAYER ..]     later folder wins; only the changed models go to OUT, + texname_files.tsv
Only a name of kind no_extension whose .dds is in the data is changed; nothing but the length and the text of these names moves. Checks at the end:
T1 the new file with the added ".tga" cut off again is the old file byte for byte; T2 model_textures.py finds every name of the new files; T3 no other
model of the data has such a name left."""
import hashlib, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'checks'))
import model_textures as M


def rebuild(buf, change, parent=None):
    """the chunk tree again, change(name) for the text of every Texture chunk; sizes of the parents follow"""
    out, o = [], 0
    while o < len(buf):
        n = struct.unpack_from('<I', buf, o)[0]; name = buf[o + 4:o + 4 + n]; key = name.decode('cp1252').lower(); o += 4 + n
        size = struct.unpack_from('<I', buf, o)[0]; body = buf[o + 4:o + 4 + size]; o += 4 + size
        head = None
        if key == 'subset' and parent in M.MESHES: head = 24 + struct.unpack_from('<I', body, 20)[0]
        elif key in ('mmod', 'resource') + M.MESHES and not (key in M.MESHES and parent != 'resource'): head = M.CONTAINERS[key]
        if key == 'texture':
            m = struct.unpack_from('<I', body, 0)[0]; new = change(body[4:4 + m].decode('cp1252')).encode('cp1252'); body = struct.pack('<I', len(new)) + new + body[4 + m:]
        elif head is not None: body = body[:head] + rebuild(body[head:], change, key)
        out.append(struct.pack('<I', len(name)) + name + struct.pack('<I', len(body)) + body)
    return b''.join(out)


def main():
    if len(sys.argv) < 3: sys.exit(__doc__)
    out, roots = sys.argv[1].replace('\\', '/'), sys.argv[2:]; data = M.Data(roots)
    rows, models, _ = M.scan(data); todo = {}
    for kind, name, slots, rel in rows:
        if kind == 'no_extension' and M.slip(data, name): todo.setdefault(rel, set()).add(name)
    folders, exts = M.rules(); md5 = lambda b: hashlib.md5(b).hexdigest(); lines, bad = ['file\tbefore_md5\tafter_md5\tnames\tfrom'], []
    for rel, names in sorted(todo.items()):
        src = data.files[rel].replace('\\', '/'); raw = open(src, 'rb').read(); root = next(r for r in reversed(roots) if src.startswith(r.replace('\\', '/')))
        true = os.path.relpath(src, root).replace('\\', '/'); new = rebuild(raw, lambda n: n + '.tga' if n in names else n)
        if rebuild(new, lambda n: n[:-4] if n[:-4] in names else n) != raw: bad.append('T1 ' + rel)
        dst = out + '/' + true; os.makedirs(os.path.dirname(dst), exist_ok=True)
        if os.path.exists(dst): os.remove(dst)                            # never write through a hard link
        open(dst, 'wb').write(new); data.files[rel] = dst; lines.append('\t'.join((true, md5(raw), md5(new), ' '.join(sorted(names)), src)))
    left, _, _ = M.scan(data)
    bad += ['T2 %s "%s" in %s' % (r[0], r[1], r[3]) for r in left if r[3] in todo] + ['T3 "%s" in %s' % (r[1], r[3]) for r in left if r[0] == 'no_extension' and M.slip(data, r[1])]
    open(out + '/texname_files.tsv' if not out.endswith('/overlay') else out[:-8] + '/texname_files.tsv', 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print('\n'.join(lines)); print('\n'.join('FAIL ' + b for b in bad)); print('texname_layer %s: %d of %d models changed' % ('FAIL' if bad else 'PASS', len(todo), models))
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
