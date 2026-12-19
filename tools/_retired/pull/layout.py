# layout.py - where a file of the two older source trees lives in this tree. First match wins; "" = not taken.
# g/ = guest64 (the one-program project), s/ = BSP_Source main (after port.py: without 32-bit assembler)
SUBJECT = {
    'script': 'lua lua_cpp lua_lift lua_binding lua_bindhot',
    'ai': 'ai ai64 bot_ai_lift data',
    'weapons': 'weapon weapon64 guns ballistic collide',
    'physics': 'physics physics_port dyn_physics dyn_physics_lift dyn_gjk flight motion',
    'camera': 'camera camera64 camera_input',
    'ui': 'gui ui_menu frontend_ui_lift',
    'effects': 'effect fxcam64 particles ocean',
    'animation': 'anim anim_cpp model_anim mmod mmod_hook',
    'render': 'render_core render_misc render_rest scene_lod fast_scene',
    'mission': 'mission mission_rules',
    'units': 'unit_entity vehicle_device sensor hard_lift',
    'world': 'game_world world_geo scene_data fast_lists many_loops save',
    'math': 'math_geom',
    'core': 'app_core app_core_lift platform_core vfs vfs_asset vfs64 audio_port x32common b8 lift_lab common alloc argchk frame frame64 rest_lift rest_lift2 rest_lift3 net_lift',
}
OF_MODULE = {m: s for s, l in SUBJECT.items() for m in l.split()}
OWN = {  # hand-written replacements of guest64/clean/own, by the start of the name
    'lua': 'script', 'ai_': 'ai', 'anim_': 'animation', 'camera': 'camera', 'effect_': 'effects', 'gui_call': 'replace', 'gui_': 'ui', 'hot.h': 'replace', 'hot_entry': 'replace',
    'hot_draw': 'render', 'hot_flag': 'render', 'hot_node': 'render', 'hot_scene': 'render', 'hot_math': 'math', 'hot_particle': 'effects', 'hot_sea': 'effects', 'motion': 'physics',
    'no_online': 'core', 'strip_': 'core', 'render_': 'render', 'weapon_': 'weapons', 'glue': 'replace', 'portmem': 'replace',
}
X64 = {'ballistic': 'weapons', 'weapon': 'weapons', 'guns': 'weapons', 'dmgq': 'weapons', 'math_geom': 'math', 'physics_port': 'physics', 'shipphys': 'physics', 'vdclass': 'units'}
RULES = [  # (old start, new start)
    ('g/boot/train3_replace.ini', 'config/replace.ini'), ('g/boot/train3_safe.ini', 'config/replace_safe.ini'), ('g/boot/train', ''),
    ('g/tests/argcount/argcheck.h', 'src/game/replace/argcheck.h'), ('g/tests/argcount/argcount.inc', 'src/game/replace/argcount.inc'), ('g/d3d9/next/', ''),
    ('g/runtime/x32fast.h', ''), ('g/runtime/', 'src/runtime/'), ('g/eh/gen_resume.py', 'tools/lifter/eh/gen_resume.py'), ('g/eh/resume.tsv', 'tools/lifter/eh/resume.tsv'), ('g/eh/entries.tsv', 'tools/lifter/eh/entries.tsv'),
    ('g/eh/', 'src/runtime/eh/'), ('g/boot/run_lock.py', ''), ('g/boot/paths.txt', ''), ('g/boot/b2_replace.ini', 'config/replace_b2.ini'), ('g/boot/', 'src/runtime/boot/'),
    ('g/imports/films/films32', ''), ('g/imports/films/', 'src/platform/films/'), ('g/imports/audio/', 'src/platform/audio/'), ('g/imports/IMPORTS.tsv', 'src/platform/windows/IMPORTS.tsv'), ('g/imports/', 'src/platform/windows/'),
    ('g/d3d9/', 'src/platform/render/d3d9/'), ('g/renderer/r4', 'src/platform/render/r4'), 
    ('g/renderer/src/host_dx11/CMakeLists.txt', ''), ('g/renderer/src/host_dx11/', 'src/platform/render/host_dx11/'), ('g/renderer/src/shared/', 'src/shared/'), ('g/renderer/', ''),
    ('g/package/start.cpp', 'src/start/start.cpp'), ('g/package/boot.ini', 'src/start/boot.ini'), ('g/package/HUONG_DAN.txt', 'src/start/README_x64.txt'),
    ('g/lifter/', 'tools/lifter/'), ('g/patches/gen_patches.py', ''), ('g/patches/image_test.py', ''), ('g/patches/lift_check.py', ''), ('g/patches/check.cpp', 'src/runtime/patches/check.cpp'), ('g/patches/image_id.h', 'src/runtime/patches/image_id.h'),
    ('g/patches/image_sites.inc', 'src/runtime/patches/image_sites.inc'), ('g/patches/', 'tools/lifter/patches/'),
    ('g/clean/own/crt', 'src/runtime/crt2008/crt'), ('g/clean/modules.json', ''), ('g/clean/replace.ini', 'config/replace_all_off.ini'), ('g/clean/MOD_CHANGES.tsv', ''), ('g/clean/asm_manual.txt', ''), ('g/clean/.gitignore', ''),
    ('g/clean/tests/', ''), ('g/clean/tables/', ''), ('g/clean/changes/', ''),
    ('s/dll/features/', 'src/game/features/'), ('s/dll/', 'src/game/features/'), ('s/shared/', 'src/shared/'), ('s/entry_x64/common/', 'src/shared/entry/'), ('s/logic64/', 'src/game/world/logic64/'),
    ('s/host_dx11/', ''),                                                                           # the renderer is kept in guest64 now
]
def place(old):
    if old.startswith('s/modules/'):
        m, rest = old[10:].split('/', 1)
        return 'src/game/%s/%s/%s' % (OF_MODULE.get(m, m), m, rest)
    if old.startswith('g/clean/') and not old.startswith(('g/clean/own/crt', 'g/clean/tests/', 'g/clean/tables/', 'g/clean/changes/')) and not any(old == a for a, b in RULES):
        n = old[8:]
        if n.endswith('.py'): return ''
        if n.startswith('own/'):
            n = n[4:]
            if '/' in n and not n.startswith('lua64/'): return 'src/game/' + n                      # own/<subject>/...: a lane's folder
            for a, b in OWN.items():
                if n.startswith(a): return 'src/game/%s/%s' % (b, n)
            return 'src/game/replace/' + n
        if n.startswith('x64/'):
            for a, b in X64.items():
                if n[4:].startswith(a): return 'src/game/%s/%s' % (b, n[4:] if n.endswith('.cpp') else 'register_' + n[4:])
            return 'src/game/replace/x64/' + n[4:]
        return 'src/game/replace/' + n
    for a, b in RULES:
        if old.startswith(a): return b + old[len(a):] if b else ''
    return ''                                                                                       # tests, notes, tools of the lanes
