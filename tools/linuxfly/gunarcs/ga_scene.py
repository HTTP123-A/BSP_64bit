"""ga_scene.py IN.scn OUT.scn - BSM03 with the test ships (copies of the player's Kane, other classes) and one cargo ship / flying boat for each as targets."""
import re, sys
SHIPS = (('GA Perry', 'PerryUltra', -4200), ('GA Fletcher', 'Fletcher', -2100), ('GA Iowa', 'Iowa', 0), ('GA Baltimore', 'Baltimore', 2100), ('GA Yamato', 'Yamato1945', 4200))
t = open(sys.argv[1], encoding='latin-1', newline='').read()
def block(name): m = re.search(r'entity "%s" \(\w+\) \{.*?\n\}' % re.escape(name), t, re.S); assert m, name; return m
def put(b, x, y, z): b, n = re.subn(r'localframe [^;]*;', 'localframe 1.0 0.0 0.0 0.0 0.0 1.0 0.0 0.0 0.0 0.0 1.0 0.0 %.1f %.1f %.1f 1.0 ;' % (x, y, z), b, count=1); assert n == 1; return b
def swap(b, old, new): assert b.count(old) == 1, old; return b.replace(old, new)
kane, cargo, mavis = (block(n) for n in ('Kane', 'Hayo Maru', 'H6K Mavis')); new = []
for name, cls, x in SHIPS:
    k = name.split()[1]; b = put(swap(kane[0], 'entity "Kane"', 'entity "%s"' % name), x, 0, -16500); b = swap(b, 'S "USS Kane"', 'S "%s"' % name)
    b, n = re.subn(r'Type = E\s+ShipClasses : Clemson\s*;', 'Type = E ShipClasses : %s  ;\r\n    FireStance = E FireStances : FreeFire  ;' % cls, b); assert n == 1; new.append(b)
    new.append(swap(put(swap(cargo[0], 'entity "Hayo Maru"', 'entity "GT %s"' % k), x, 0, -15000), 'S "Hayo Maru"', 'S "GT %s"' % k))
    new.append(put(swap(mavis[0], 'entity "H6K Mavis"', 'entity "GP %s"' % k), x, 200, -15200))
at = kane.end(); open(sys.argv[2], 'w', encoding='latin-1', newline='').write(t[:at] + '\r\n' + '\r\n'.join(new) + t[at:]); print('ga_scene: %d ships' % len(SHIPS))
