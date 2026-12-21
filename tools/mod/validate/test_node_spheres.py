"""Plant for the node sphere rule of game_validate.py: the Emily of 21 Dec 2026 hung all its glass, nose to tail,
on the tail node (sphere 0.98 m), and the game did not draw it. The plant gives the installed Emily that sphere
again; game_validate must fail it and pass the file as it is. python test_node_spheres.py [models dir]"""
import os, sys, struct, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mmodio, game_validate

base = sys.argv[1] if len(sys.argv) > 1 else r"C:\BSP\BSP_Source\out\game\models"
good = os.path.join(base, "planes", "japan", "h8k_emily.mmod")
root, raw = mmodio.load(good)
for node in root.one("Hierarchy").kids:
    if node.one("Name") and b"farok_lod1" in node.one("Name").data:
        s = node.one("BoundingSphere"); s.data = struct.pack("<4f", 0.0, 0.44, -17.53, 0.98)
plant = os.path.join(tempfile.mkdtemp(), "planes", "japan", "h8k_emily.mmod"); os.makedirs(os.path.dirname(plant))
mmodio.save(plant, root)
a, b = game_validate.node_spheres(good), game_validate.node_spheres(plant)
print("installed:", a or "pass"); print("plant:", b or "pass")
ok = not a and any("farok" in x for x in b)
print("RESULT", "PASS" if ok else "FAIL"); sys.exit(0 if ok else 1)
