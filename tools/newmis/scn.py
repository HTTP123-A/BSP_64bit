"""scn.py - read / write the game's text scenes (universe/scenes/**/*.scn): header block + entity blocks + traffic/groups tail.
Only what the newmis layer needs: split a scene into blocks, read an entity's name / kind / localframe / properties, write new entities."""
import math, re

ENT = re.compile(r'^entity "([^"]*)" \(([A-Za-z0-9_]+)\) \{', re.M)


def rd(p):
    return open(p, 'rb').read().decode('latin1')


def blocks(text):
    """(head, [(name, kind, text)], tail): head = up to the first entity, tail = from 'traffic {' on"""
    hits = list(ENT.finditer(text))
    t = re.search(r'^traffic \{', text, re.M)
    tail_at = t.start() if t else len(text)
    if not hits:
        return text[:tail_at], [], text[tail_at:]
    ents = []
    for i, m in enumerate(hits):
        end = hits[i + 1].start() if i + 1 < len(hits) else tail_at
        ents.append((m.group(1), m.group(2), text[m.start():end]))
    return text[:hits[0].start()], ents, text[tail_at:]


def prop(ent_text, key):
    m = re.search(r'^\s*%s = (\w+) (.*?) ;\s*$' % re.escape(key), ent_text, re.M)
    return m.group(2).strip() if m else None


def enum_of(ent_text, key='Type'):
    v = prop(ent_text, key)
    if v is None:
        return None
    m = re.match(r'\w+\s*:\s*"?([^"]*?)"?\s*$', v)
    return m.group(1).strip() if m else v


def template(ent_text):
    m = re.search(r'^  template "([^"]*)" ;', ent_text, re.M)
    return m.group(1) if m else None


def frame(ent_text):
    m = re.search(r'^  localframe ([^;]*);', ent_text, re.M)
    return [float(x) for x in m.group(1).split()] if m else None


def pos(ent_text):
    f = frame(ent_text)
    return (f[12], f[13], f[14]) if f else None


def localframe(x, z, heading_deg, y=0.0):
    """game frame: rows right, up, forward, position. heading 0 = +Z (north), 90 = +X (east)"""
    h = math.radians(heading_deg)
    fx, fz = math.sin(h), math.cos(h)          # forward
    rx, rz = fz, -fx                           # right (left-handed: x = cross(up, forward))
    v = [rx, 0, rz, 0, 0, 1, 0, 0, fx, 0, fz, 0, x, y, z, 1]
    return 'localframe ' + ' '.join('%.4f' % a for a in v) + ' ;'
