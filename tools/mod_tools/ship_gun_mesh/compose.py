"""compose.py out.obj hull_dir/hull.obj gun_dir/gun.obj x,y,z [x,y,z ...]: hull + gun copies translated to slot origins (game frame)"""
import sys, os
out, hull, gun = sys.argv[1], sys.argv[2], sys.argv[3]
slots = [tuple(map(float, s.split(','))) for s in sys.argv[4:]]
O = open(out, 'w'); M = open(out[:-4] + '.mtl', 'w'); O.write('mtllib %s\n' % (os.path.basename(out[:-4]) + '.mtl'))
nv = nt = 0
def add(path, off, tag):
    global nv, nt
    d = os.path.dirname(os.path.abspath(path)); lv = lt = 0
    mtl = path[:-4] + '.mtl'
    skip = set(); cur = None
    for line in open(mtl):
        if line.startswith('newmtl'): cur = line.split()[1]
        elif line.startswith('map_Kd') and ('destroyed' in line.lower() or '_dead' in line.lower()) and tag != 'hull': skip.add(cur)
    on = True
    for line in open(mtl):
        if line.startswith('newmtl'): M.write('newmtl %s_%s\n' % (tag, line.split()[1]))
        elif line.startswith('map_Kd'): M.write('map_Kd %s\n' % os.path.join(d, line.split(None, 1)[1].strip()).replace('\\', '/'))
        else: M.write(line)
    for line in open(path):
        if line.startswith('v '):
            x, y, z = map(float, line.split()[1:4]); O.write('v %f %f %f\n' % (x + off[0], y + off[1], z + off[2])); lv += 1
        elif line.startswith('vt '): O.write(line); lt += 1
        elif line.startswith('usemtl'): on = line.split()[1] not in skip; O.write('usemtl %s_%s\n' % (tag, line.split()[1]))
        elif line.startswith('f ') and on:
            parts = []
            for p in line.split()[1:]:
                a = p.split('/'); parts.append('%d/%d' % (int(a[0]) + nv, int(a[1]) + nt) if len(a) > 1 and a[1] else str(int(a[0]) + nv))
            O.write('f ' + ' '.join(parts) + '\n')
        elif line.startswith('o ') or line.startswith('g '): O.write(line.split()[0] + ' %s_%s\n' % (tag, '_'.join(line.split()[1:])))
    nv += lv; nt += lt
add(hull, (0, 0, 0), 'hull')
for i, s in enumerate(slots): add(gun, s, 'gun%d' % i)
