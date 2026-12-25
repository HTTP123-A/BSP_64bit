# ddshore_pw04.py STAGE USER_DIR [--buried] - the PW04 scene and flight script of DDSHORE.sh, made by this tree's tools/newmis/layer.py into a user overlay
#   STAGE = a data stage with the game's scenes (...\overlay). The script = the mission's own + newmis_tail.lua (auto-play) + ddshore_tail.lua (cruisers hold fire).
#   --buried: the batteries at 0 m, as the layer wrote them until 24.12 (the fault, for a comparison flight)
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, '..', '..', 'newmis'))
stage, out, buried = sys.argv[1], sys.argv[2], '--buried' in sys.argv; sys.argv = ['layer.py']
import layer as L
NMA = ('\n-- ==== NEWMIS flight tail ====\nNMA = { think = "luaP04_think", own = { %s }, foe = { %s }, prio = {  }, stand = 3500, nomove = true }\n' % (
    ','.join('"%s"' % n for n in 'Mansfield DeHaven Swenson Collett Gurke Henderson Toledo Rochester Jamaica Kenya'.split()), ','.join('"Battery_%d"' % i for i in range(1, 9))))
ov = L.OUT_OV = os.path.join(stage, 'overlay'); m = [m for m in L.MS.MISSIONS if m['id'] == 'PW04'][0]
scene = L.scene_text(m, L.rd(L.stage_file(ov, 'universe/scenes/' + m['template'] + '.scn')))
if buried: scene = re.sub(r'(entity "Battery_\d".*?localframe (?:\S+ ){13})\S+', r'\g<1>0.0000', scene, flags=re.S)
print('batteries at', [x.split()[13] for x in re.findall(r'entity "Battery_\d".*?localframe ([^;]*);', scene, flags=re.S)])
L.wr(os.path.join(out, L.scn_rel(m)), scene)
L.wr(os.path.join(out, L.nav_rel(m)), open(L.stage_file(ov, 'universe/scenes/' + m['template'] + '.nav'), 'rb').read())
L.wr(os.path.join(out, L.lua_rel(m)), L.staged_lua(m, L.rd(L.lua_src(m))) + NMA + ''.join(L.rd(os.path.join(HERE, f)) for f in ('newmis_tail.lua', 'ddshore_tail.lua')))
