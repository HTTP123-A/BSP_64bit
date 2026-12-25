"""v4 item 3: shading normals of the Tripo body LODs (used by c_lod.py inside Blender; gated by env SU_SMOOTH=1, default off = v3 result).
v3 cause of the faceted look: LOD0 was never re-sharpened after decimation - the sharp-edge flags were set at 35 deg on the 29k Tripo mesh
and then carried (interpolated) through the collapse decimator, so on the 9-11k LOD0 most real creases (dihedral > 60 deg) were smooth-shaded
across (normals bent up to 90+ deg away from their faces -> dark/light triangle streaks on flat panels) while gently curved fenders/hoods
had random split edges. Fix, per LOD on the decimated mesh: reset sharp edges by angle, then Weighted Normal (face area, keep sharp):
big panel faces dominate the vertex normals, so flat panels shade flat, curved panels (dihedral < angle) shade continuously, true
seams/corners (dihedral > angle) stay hard. Normals never split at UV seams (Blender corner normals ignore UVs).
Positions / UVs / triangles are untouched (only the normal split pattern changes the vertex count)."""
import os
ON = os.environ.get('SU_SMOOTH', '1') == '1'
DEF = dict(angle=(50, 50, 50), mode='FACE_AREA', weight=50, thresh=0.01)   # angle: auto-smooth limit per LOD (deg)
# per-unit overrides (cfg.json is not used for this item)
UNITS = {
    'jap_truck': {}, 'jap_aatruck': {}, 'us_jeep': {}, 'us_ambulance': {}, 'jap_ambulance': {}, 'jap_amphibtank': {}, 'jap_apc': {},
}
def params(u):
    p = dict(DEF); p.update(UNITS.get(u, {}))
    if os.environ.get('SU_SMOOTH_ANGLE'): p['angle'] = tuple(float(x) for x in os.environ['SU_SMOOTH_ANGLE'].split(','))   # experiments only
    if os.environ.get('SU_SMOOTH_WEIGHT'): p['weight'] = int(os.environ['SU_SMOOTH_WEIGHT'])
    if os.environ.get('SU_SMOOTH_MODE'): p['mode'] = os.environ['SU_SMOOTH_MODE']
    return p
def apply(obj, u, li):
    """obj = decimated LOD object (its data already final: geometry + UVs). Sets smooth + sharp-by-angle + Weighted Normal modifier
    (evaluated by c_lod.dump through the depsgraph). Returns the parameters used."""
    import bpy, math
    p = params(u); me = obj.data
    me.shade_smooth(); me.set_sharp_from_angle(angle=math.radians(p['angle'][li]))
    md = obj.modifiers.new('wn', 'WEIGHTED_NORMAL'); md.mode = p['mode']; md.weight = p['weight']; md.keep_sharp = True; md.thresh = p['thresh']
    return dict(angle=p['angle'][li], mode=p['mode'], weight=p['weight'])
