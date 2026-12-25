"""msl_scene.py IN.scn OUT.scn - the scene of BSM03 with the player's ship Kane as a Perry (ShipClasses : PerryUltra = 985; test packages only)."""
import re, sys
t = open(sys.argv[1], encoding='latin-1', newline='').read()
m = re.search(r'entity "Kane" \(DestroyerGen\) \{.*?\n\}', t, re.S)
if not m: sys.exit('msl_scene: no Kane')
b, n = re.subn(r'Type = E\s+ShipClasses : Clemson\s*;', 'Type = E ShipClasses : PerryUltra  ;', m[0])
if n != 1: sys.exit('msl_scene: Kane is not a Clemson')
open(sys.argv[2], 'w', encoding='latin-1', newline='').write(t[:m.start()] + b + t[m.end():]); print('msl_scene: Kane is a Perry')
