#!/usr/bin/env python3
"""scenes.py mission SCENE | lua SCENE - the scenes of fly.sh. SCENES[..]['poses'] = (name, target, distance, theta, rho); pose k is held HOLD s from clock 38 + k * HOLD."""
import json, os, sys
H = os.path.dirname(os.path.abspath(__file__)); START, HOLD = 38, 20
PW = dict(think='luaP02_think', ship='Juneau', burning='Jamaica', own=['Juneau', 'Jamaica', 'BlackSwan'], foe=['G5_1', 'G5_2', 'G5_3', 'G5_4', 'Gunboat_1', 'Gunboat_2'] + ['Ammo_%d' % i for i in range(1, 7)])
SV = dict(think='luaSavo_think', ship='Chokai', burning='Kako', own=['Chokai', 'Aoba', 'Kako', 'Kinugasa', 'Furutaka', 'Tenryu', 'Yubari', 'Yunagi'],
          foe=['Canberra', 'Chicago', 'Bagley', 'Patterson', 'Vincennes', 'Quincy', 'Astoria', 'Helm', 'Wilson', 'Blue', 'RalphTalbot'])
def views(b): return [('down', b, 500, 60, 200), ('isle', b, 260, 5, 270), ('far1', b, 800, 10, 0), ('far2', b, 800, 10, 90), ('far3', b, 800, 10, 180), ('far4', b, 800, 10, 270), ('low', b, 420, 3, 180)]
SCENES = {
    'day': dict(PW, mission='PW02', file='newmis/pw_p02_chumonchin_chan.lua', poses=views('Jamaica'), smokes=[(0, 8, -10)]),
    'day2': dict(PW, mission='PW02', file='newmis/pw_p02_chumonchin_chan.lua', poses=[('land', 'Jamaica', 300, 4, 198), ('land2', 'Jamaica', 900, 7, 198), ('far5', 'Jamaica', 1200, 7, 180), ('far6', 'Jamaica', 1600, 6, 198)], smokes=[(0, 8, -10)]),
    'night': dict(SV, mission='WW2SAVO', file='newmis/ww2_savo_island.lua', poses=views('Kako'), smokes=[(0, 8, -10)]),
    'binoc': dict(PW, burning='Juneau', mission='PW02', file='newmis/pw_p02_chumonchin_chan.lua', poses=[], binoc=60, aim=os.environ.get('HLS_AIM', '1, 4'), smokes=[(-160, 5, 2500), (-40, 5, 2500), (80, 5, 2500)], shots=[('eye', 50), ('x2', 70), ('x4', 90), ('x8', 110), ('off', 130)]),
    'cloud': dict(mission='IJN20', file='ijn/ijn_20_fiji.lua', air=1, poses=[dict(name='band1', h=1280, look=(0, 1200, 3000)), dict(name='band2', h=1280, look=(3000, 1200, 0)), dict(name='band3', h=1280, look=(0, 1200, -3000)), dict(name='up', h=1280, look=(0, 2000, 3000))]),
    'spray': dict(mission='IJN23', file='ijn/ijn_23_def_fiji.lua', air=1, rough=1, poses=[('bow', '', 110, 5, 20), ('side', '', 80, 4, 90), ('bow2', '', 120, 6, 340), ('high', '', 900, 9, 0)]),
}
def shots(s):
    """(pose name, clock of the picture in s)"""
    d = SCENES[s]
    if d.get('shots'): return d['shots']
    return [((p['name'] if isinstance(p, dict) else p[0]), START + HOLD * k + 12) for k, p in enumerate(d['poses'])]
def play(s): return max(c for _, c in shots(s)) + 25
def lua(s):
    d = SCENES[s]; q = lambda l: '{ %s }' % ', '.join('"%s"' % x for x in l)
    if d.get('air'):
        P = ['{ h = %g, look = { %g, %g, %g } }' % ((p['h'],) + p['look']) if isinstance(p, dict) else '{ "", %g, %g, %g }' % p[2:] for p in d['poses']]
        return (open(H + '/../win4060/flights/spray_tail.lua').read() if d.get('rough') else '') + '\n-- ==== HLA\nHLA = { hold = %d, rough = %s, poses = { %s } }\n' % (HOLD, 'true' if d.get('rough') else 'false', ', '.join(P)) + open(H + '/air_tail.lua').read()
    return '\n-- ==== HLS\nHLS = { think = "%s", ship = "%s", burning = "%s", hold = %d, binoc = %s, aim = { %s }, own = %s, foe = %s, smokes = { %s }, poses = { %s } }\n' % (
        d['think'], d['ship'], d['burning'], HOLD, d.get('binoc', 'nil'), d.get('aim', '0, 0'), q(d['own']), q(d['foe']), ', '.join('{ %g, %g, %g }' % x for x in d['smokes']), ', '.join('{ "%s", %g, %g, %g }' % p[1:5] for p in d['poses'])) + open(H + '/scene_tail.lua').read()
if __name__ == '__main__':
    c, s = sys.argv[1:3]; print('%s %s %d' % (SCENES[s]['mission'], SCENES[s]['file'], play(s)) if c == 'mission' else lua(s))
