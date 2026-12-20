"""bsptool classdb new-plane, clone form: a new plane made from an existing one ("from": VC).

Clone definition (UTF-8 JSON), or the same through flags (new-plane --from 1024 --name "F-15X" [--vc N] [--model-dst ...]):
{
  "name": "F-15X Test",                 # Name/ShortName of the class, Name of the unitlib entry (unless set)
  "from": 1024,                         # template vehicle class
  "vc": 1031,                           # optional: new VehicleClass id (default: first free id above every used one,
                                        #   in the mod range 1000..1899, also above ids claimed by bsptool packages not installed yet)
  "set": {"MaxSpd": 190},               # other class fields, merged as in the definition form
  "model": {"dst": "models/planes/us/f-15x.mmod", "src": "C:/.../f-15x.mmod"},
                                        # src optional: default = a copy of the template's mesh file from the game
  "hardpoints": {"52": [775], "64": {"Gun": [773]}, "63": null},
                                        # Platforms by mmod slot: list = Gun devices (rest copied from the template
                                        #   hardpoint, or from its first one for a new slot), dict = merged, null = removed
  "loadouts": {"1": {"52": 775, "53": {"Platform": 775, "Ammo": 2}}, "7": null},
                                        # Equipments: a loadout given replaces the old one; device id alone takes Ammo /
                                        #   ReloadTime from the template's use of that device (default 1 / 60)
  "devices": {"775": "new"},            # copy device classes to new ids (or a given id) and use the copies
  "unitlib": {"name": "USA - F-15X", "description": ["", "", "..."], "set": {...}, "after_vc": 1024}
                                        # false = no unitlib entry; default: copy of the template's entry, added at
                                        #   the end of its group (no other entry moves)
}
Checks before any package is written: the class tables parsed again (asked classes read back, nothing else changed),
every hardpoint / loadout slot exists as "Identifier slot #N" in the model (mmodtool dump), at most 8 hardpoints per
loadout (fixed 8-entry array in the exe plane object, MIGRATE_NEXT 07/12), new ids not used by the game or a package,
the new model file not already in the game."""
import copy
import glob
import os
import re
import subprocess

from bsptext import MOD
import bspclassdb as K
import bspclassfix as F

PKG_DIR = os.path.join(MOD, 'tools', 'bsptool', 'packages')
MMODTOOL = os.path.join(MOD, 'migrate', 'mmod', 'mmodtool.exe')
MAX_HARDPOINTS = 8
MOD_RANGE = {'vehicleclass': (1000, 1899), 'deviceclasses': (2000, 2899)}   # mod ids; the stock game also has VC 1906..1922


def next_id(fam, taken):
    lo, hi = MOD_RANGE[fam]
    n = max([i for i in taken if lo <= i <= hi] or [lo - 1]) + 1
    if n > hi:
        raise ValueError(f'{fam}: no free id left in {lo}..{hi}')
    return n


def _as_dict(v):
    if isinstance(v, list):
        return {str(i): x for i, x in enumerate(v, 1)}
    return dict(v or {})


def _vc_of(fields):
    if isinstance(fields, dict):
        return fields.get('VehicleClass')
    return None


def claimed_ids(pkg_dir=PKG_DIR):
    """ids written by bsptool packages (installed or not): {'vehicleclass': set, 'deviceclasses': set, 'bulletclasses': set}"""
    out = {'vehicleclass': set(), 'deviceclasses': set(), 'bulletclasses': set()}
    for p in glob.glob(os.path.join(pkg_dir, '**', '*.lua'), recursive=True):
        name = os.path.basename(p).lower()
        fam = ('vehicleclass' if name == 'vehicleclasses.lua' else 'deviceclasses' if name == 'deviceclasses.lua'
               else 'bulletclasses' if name == 'bulletclasses.lua' else None)
        if not fam:
            continue
        txt = open(p, 'rb').read().decode('latin-1')
        for m in re.finditer(r'^\s*(?:VehicleClass|ArcadeTable|RealisticTable|Table)\s*\[\s*(\d+)\s*\]\s*=', txt, re.M):
            out[fam].add(int(m.group(1)))
    return out


def mmod_slots(path):
    """-> set of slot numbers ("Identifier slot #N") or None when mmodtool is not available here."""
    if not os.path.isfile(MMODTOOL) or os.name != 'nt':
        return None
    r = subprocess.run([MMODTOOL, 'dump', path], capture_output=True)
    if r.returncode:
        raise RuntimeError(f'mmodtool dump {path}: {r.stderr.decode("utf-8", "replace")[-300:]}')
    return {int(n) for n in re.findall(r'Identifier\s+slot #(\d+)', r.stdout.decode('utf-8', 'replace'))}


def find_game_file(game, rel):
    """case-insensitive path of rel inside game (the game itself ignores case) or None"""
    cur = game
    for part in re.split(r'[\\/]', rel):
        if not os.path.isdir(cur):
            return None
        hit = [x for x in os.listdir(cur) if x.lower() == part.lower()]
        if not hit:
            return None
        cur = os.path.join(cur, hit[0])
    return cur if os.path.isfile(cur) else None


def _mesh_paths(mesh):
    if isinstance(mesh, str):
        return [mesh]
    if isinstance(mesh, dict) and mesh.get('$call') == 'Platform':
        return [a for a in mesh.get('args', []) if isinstance(a, str)]
    return []


def _remap(v, mp):
    """device ids in a Gun list / Platform value (also inside Platform(pc, xenon) calls)"""
    if isinstance(v, bool):
        return v
    if isinstance(v, int):
        return mp.get(v, v)
    if isinstance(v, dict) and v.get('$call') == 'Platform':
        return {'$call': 'Platform', 'args': [_remap(a, mp) for a in v.get('args', [])]}
    if isinstance(v, list):
        return [_remap(x, mp) for x in v]
    return v


def _plain_id(v):
    if isinstance(v, dict) and v.get('$call') == 'Platform' and v.get('args'):
        return v['args'][0]
    return v


def build_definition(spec, db, game, pkg_dir=PKG_DIR, say=print):
    """clone spec -> (definition for bspnewplane.apply, extra files [(local src, dst rel)], problems, warnings, info)"""
    import bspnewplane as N
    recs = N._view(db)
    problems, warns, info = [], [], []
    src_vc = int(spec['from'])
    tr = recs.get(('vehicleclass', 'autoload', src_vc))
    if tr is None:
        raise ValueError(f'template VehicleClass {src_vc} not found')
    claimed = claimed_ids(pkg_dir)
    used = {fam: {K._id(r['key']) for r in db['records'] if r['family'] == fam} for fam in ('vehicleclass', 'deviceclasses', 'bulletclasses')}

    # ---- ids
    vc = spec.get('vc')
    if vc is None:
        vc = next_id('vehicleclass', used['vehicleclass'] | claimed['vehicleclass'])
        info.append(f'VehicleClass moi: {vc} (tu cap: sau id mod lon nhat 1000..1899 trong game va trong goi bsptool)')
    vc = int(vc)
    if vc in used['vehicleclass']:
        problems.append(f'VehicleClass {vc} da co trong game')
    if vc in claimed['vehicleclass']:
        problems.append(f'VehicleClass {vc} da co trong mot goi bsptool (chua chac da cai)')

    name = spec['name']
    fields = N.to_def(tr['fields'])
    kind = spec.get('kind', 'plane')
    is_ship = isinstance(fields.get('Hull'), dict)
    if kind == 'ship' and not is_ship:
        raise ValueError(f'VC {src_vc} is not a ship (no Hull) - use new-plane')
    if kind == 'plane' and is_ship:
        raise ValueError(f'VC {src_vc} is a ship (has Hull) - use new-ship')
    fields = N.merge(fields, {k: name for k in ('Name', 'ShortName', 'Comment') if k == 'Name' or k in fields})
    fields = N.merge(fields, spec.get('set', {}))

    # ---- devices copied to new ids
    dev_map, devices = {}, []
    nxt = next_id('deviceclasses', used['deviceclasses'] | claimed['deviceclasses'])
    for old, new in (spec.get('devices') or {}).items():
        old = int(old)
        if new == 'new':
            new, nxt = nxt, nxt + 1
        new = int(new)
        if new in used['deviceclasses'] or new in claimed['deviceclasses']:
            problems.append(f'device {new} da co (game hoac goi bsptool)')
        modes = [m for m in ('arcade', 'realistic') if ('deviceclasses', m, old) in recs]
        if not modes:
            problems.append(f'device {old} khong co trong arcade/realistic')
            continue
        dev_map[old] = new
        for m in modes:
            dname = N.to_def(recs['deviceclasses', m, old]['fields']).get('Name')
            devices.append({'id': new, 'mode': m, 'base': old, 'comment': f'{name}: copy of {old}',
                            'set': {'Name': f'{dname} ({name})'} if isinstance(dname, str) else {}})
        info.append(f'device {old} -> {new} ({", ".join(modes)})')

    # ---- hardpoints (Platforms) and loadouts (Equipments)
    plats = _as_dict(fields.get('Platforms'))
    shape = next(iter(plats.values()), None)
    directions, removed, added = {}, set(), set()
    orig = copy.deepcopy(plats)                 # "like" refers to the template's hardpoints, whatever order the spec has
    for slot, hv in (spec.get('hardpoints') or {}).items():
        slot = str(int(slot))
        if hv is None:
            plats.pop(slot, None)
            removed.add(slot)
            continue
        like = None
        if isinstance(hv, dict):
            hv = dict(hv)
            if 'direction' in hv:
                d = hv.pop('direction')
                directions[slot] = str(d).upper() if d else None     # null = take the slot out of PlatformDirections
            like = hv.pop('like', None)
            if like is not None and str(int(like)) not in orig:
                problems.append(f'hardpoint {slot}: like {like} is not a hardpoint of the template')
        if slot not in plats:
            added.add(slot)
        cur = copy.deepcopy((orig.get(str(int(like))) if like is not None else None) or plats.get(slot) or shape or {'Name': 'missile', 'DefaultGun': -1, 'PilotFires': False, 'UseBayDoor': False,
                                                         'Windows': [{'MaxHorzAngle': 0, 'MaxVertAngle': 0, 'MinHorzAngle': 0, 'MinVertAngle': 0}]})
        cur = N.merge(cur, {'Gun': {'$replace': hv}} if isinstance(hv, list) else hv)
        plats[slot] = cur
    for p in plats.values():
        if isinstance(p, dict) and 'Gun' in p:
            p['Gun'] = _remap(p['Gun'], dev_map)
    if plats:
        fields['Platforms'] = dict(sorted(plats.items(), key=lambda kv: int(kv[0])))

    # ---- ships: PlatformDirections (slot lists per side) follow the hardpoints; no loadouts
    if kind == 'ship':
        if spec.get('loadouts'):
            problems.append('ships have no loadouts (Equipments): remove "loadouts"')
        pdir = {k: [str(int(x)) for x in (v if isinstance(v, list) else _as_dict(v).values())]
                for k, v in _as_dict(fields.get('PlatformDirections')).items()}
        before = {x for v in pdir.values() for x in v}
        # stock tables list slots there that are not hardpoints (Fubuki: 3 5 13..16 20 21 95), so the meaning is not
        # certain: only an explicit "direction" in the spec changes it
        for k in pdir:
            pdir[k] = [x for x in pdir[k] if x not in directions or directions[x] == k]
        for slot, d in directions.items():
            if d:
                pdir.setdefault(d, [])
                if slot not in pdir[d]:
                    pdir[d].append(slot)
        for slot in sorted(added - set(directions), key=int):
            warns.append(f'hardpoint {slot} is new and has no "direction": PlatformDirections unchanged')
        for slot in sorted(removed & before, key=int):
            warns.append(f'hardpoint {slot} removed but still in PlatformDirections (give "direction": null to take it out)')
        if directions:     # untouched lists keep their order (RIGHT [95, 13, 15] in Fubuki is not sorted)
            fields['PlatformDirections'] = {k: [int(x) for x in v] for k, v in pdir.items()}
        info.append(f'PlatformDirections: ' + ', '.join(f'{k} {len(v)}' for k, v in pdir.items()))

    eq = {k: _as_dict(v) for k, v in _as_dict(fields.get('Equipments')).items()}
    usage = {}
    for lo in eq.values():
        for e in lo.values():
            if isinstance(e, dict) and 'Platform' in e:
                usage.setdefault(_plain_id(e['Platform']), e)
    for lo_id, lo in (spec.get('loadouts') or {}).items():
        lo_id = str(int(lo_id))
        if lo is None:
            eq.pop(lo_id, None)
            continue
        new_lo = {}
        for slot, e in lo.items():
            if isinstance(e, int):
                t = usage.get(e, {})
                e = {'Ammo': t.get('Ammo', 1), 'Platform': e, 'ReloadTime': t.get('ReloadTime', 60)}
            new_lo[str(int(slot))] = e
        eq[lo_id] = dict(sorted(new_lo.items(), key=lambda kv: int(kv[0])))
    for lo in eq.values():
        for e in lo.values():
            if isinstance(e, dict) and 'Platform' in e:
                e['Platform'] = _remap(e['Platform'], dev_map)
    if eq:
        fields['Equipments'] = {k: eq[k] for k in sorted(eq, key=int)}
    for lo_id, lo in (fields.get('Equipments') or {}).items():
        if len(lo) > MAX_HARDPOINTS:
            problems.append(f'loadout {lo_id}: {len(lo)} hardpoint > {MAX_HARDPOINTS} (mang 8 o co dinh trong exe, plane+974h)')
        for slot in lo:
            if slot not in fields.get('Platforms', {}):
                problems.append(f'loadout {lo_id} slot {slot}: khong co hardpoint (Platforms) cung so')

    # ---- model
    extra = []
    model = spec.get('model') or {}
    mesh = fields.get('Mesh')
    old_paths = _mesh_paths(mesh)
    slot_src = None
    if model.get('dst'):
        dst = model['dst'].replace('\\', '/')
        if find_game_file(game, dst):
            problems.append(f'model {dst} da co trong game (chon ten khac)')
        src = model.get('src')
        if src:
            if not os.path.isfile(src):
                problems.append(f'model src khong co: {src}')
        else:
            src = find_game_file(game, old_paths[0]) if old_paths else None
            if not src:
                problems.append(f'khong tim thay model mau {old_paths[:1]} trong {game}')
            else:
                info.append(f'model: chep {old_paths[0]} -> {dst}')
        if src and os.path.isfile(src):
            extra.append((src, dst))
            slot_src = src
        if isinstance(mesh, dict) and mesh.get('$call') == 'Platform':
            fields['Mesh'] = {'$call': 'Platform', 'args': [dst, dst]}
        else:
            fields['Mesh'] = dst
    else:
        slot_src = find_game_file(game, old_paths[0]) if old_paths else None
        warns.append('khong co "model": may bay moi dung chung model voi mau')

    # ---- slots in the model
    want = {int(s) for s in fields.get('Platforms', {})} | {int(s) for lo in (fields.get('Equipments') or {}).values() for s in lo}
    slots = None
    if slot_src:
        try:
            slots = mmod_slots(slot_src)
        except RuntimeError as e:
            warns.append(str(e))
    if slots is None:
        warns.append('KHONG kiem duoc slot cua model (can mmodtool.exe tren Windows)')
    else:
        miss = sorted(want - slots)
        if miss:
            problems.append(f'slot {miss} khong co trong model {os.path.basename(slot_src)} (co: {sorted(slots)})')
        else:
            info.append(f'slot: {len(want)} hardpoint/loadout slot deu co trong model ({len(slots)} slot)')

    vehicle = {'id': vc, 'comment': name, 'fields': fields}

    # ---- unitlib
    unit = []
    us = spec.get('unitlib', {})
    if us is not False:
        us = us or {}
        tpl = [r for r in db['records'] if r['family'] == 'unitlib' and _vc_of(N.to_def(r['fields'])) == src_vc]
        if not tpl:
            warns.append(f'VC {src_vc} khong co muc unitlib: khong them muc cho may bay moi')
        else:
            r = tpl[0]
            group = r['key'][0]
            f = N.to_def(r['fields'])
            f = N.merge(f, {'VehicleClass': vc, 'Name': us.get('name', name)})
            if 'description' in us:
                f['Description'] = us['description']
            f = N.merge(f, us.get('set', {}))
            after = us.get('after_vc')
            if after is None:
                last = max((x for x in db['records'] if x['family'] == 'unitlib' and x['key'][0] == group), key=lambda x: x['key'][1])
                after = _vc_of(N.to_def(last['fields']))
            unit.append({'vc': vc, 'group': group, 'after_vc': after, 'comment': name, 'fields': f})
            info.append(f'unitlib: muc moi trong nhom {group}, sau VC {after}')

    defn = {'name': name, 'vehicles': [vehicle], 'devices': devices, 'bullets': [], 'unitlib': unit}
    return defn, extra, problems, warns, info
