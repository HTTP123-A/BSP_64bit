"""Synthetic MissionTree, with no overlay or game files."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[5] / 'tools/scale_release_stage'))
import unitsel_layer as layer

mission = """["id"]="test", ["japanese"]={
["allunitsid"]={9,77,23,14}, ["allunitsnum"]={1,10,3,2},
["changeables"]={23,14,99}, ["allunitslockid"]={77}}"""
layer.present = lambda scene: {77, 23}
edited, removed = layer.edit(mission)
def observe(text, rows):
    block, = layer.blocks(text)
    return [block[k][0] for k in ('allunitsid', 'allunitsnum', 'changeables', 'allunitslockid')] + [
        [r[2:] for r in rows]]


expected = [['77', '23'], ['10', '3'], ['23'], ['77'],
            [('9', '1', 'designated'), ('14', '2', 'changeable'), ('99', '', 'changeable')]]
got = observe(edited, removed)
if got != expected:
    sys.exit(f'FAIL unit rows: {got}')
if '--plant' in sys.argv:
    for index, (name, old, new) in enumerate([
        ('drop designated', '{77,23}', '{23}'),
        ('shift counts', '{10,3}', '{1,10}'),
        ('upgrade designated', '{23}', '{77,23}'),
        ('erase lock', '{77}', '{}'),
        ('misclassify absent unit', '', ''),
    ]):
        rows = removed.copy()
        if index == 4:
            rows[0] = (*rows[0][:-1], 'changeable')
        changed = observe(edited.replace(old, new), rows)
        if [i for i, pair in enumerate(zip(changed, expected)) if pair[0] != pair[1]] != [index]:
            sys.exit(f'MISSED {name}')
        print(f'plant {name} -> caught')
