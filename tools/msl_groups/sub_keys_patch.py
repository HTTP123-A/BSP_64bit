# sub_keys_patch.py - the missile key 5 on a missile submarine (msl groups 23.12): scripts/global/smartweapons.lua of the assets.
# A missile submarine (SmartSub: Typhoon 974, Akula 986, Kilo 987) launches its missiles by script, not through a gun of group 6, so the C++ key 5
# (weapon_groups.cpp) finds no group there. Before: key 1 (IC_GUNC_AAFLAK, the AA weapon key of every ship) fired one missile on such a submarine
# (listener SmartSubMissileKey, 28.11) while it also chose the AA / decoy weapon - the "key 1" question of the design. Now key 5 (IC_MSL_ASM, the
# anti-ship missile key of every ship; Inputs.lua puts it in IG_SUBMARINE, tools/keys/keys_patch.py) fires that one missile, and key 1 is only the
# weapon key again. The single missile key of the menu (IC_SUB_MISSILE) and the salvo key stay as they are.
#   python -B tools/msl_groups/sub_keys_patch.py stage [ASSETS] [OUT]   OUT/before|after/scripts/global/smartweapons.lua (assets not touched)
#   python -B tools/msl_groups/sub_keys_patch.py check [ASSETS] [--selftest]   the patch applies, is idempotent, and the plants are caught
import os, re, sys
ASSETS = r'C:\BSP\BSP_Source\assets'
FILE = os.path.join('scripts', 'global', 'smartweapons.lua')
MARK = '-- MSLGRP 23.12 (sub_keys_patch.py)'
OLD = re.compile(r'(?P<i>[ \t]*)-- weapon-select keys of the AA weapon / depth charges: free on a missile submarine \(it has neither\)\r?\n'
                 r'[ \t]*if not IsListenerActive\("input", "SmartSubMissileKey"\) then\r?\n'
                 r'[ \t]*AddListener\("input", "SmartSubMissileKey", \{\r?\n'
                 r'[ \t]*\["callback"\] = "luaSubMissileKey",\r?\n'
                 r'[ \t]*\["inputID"\] = \{ IC_GUNC_AAFLAK \},\r?\n'
                 r'[ \t]*\}\)\r?\n'
                 r'[ \t]*end\r?\n')

def new_block(i, n):
    t = '\t'
    return (i + MARK + ': key 5 (IC_MSL_ASM) = one missile of a missile submarine; key 1 (IC_GUNC_AAFLAK) no longer fires one' + n +
            i + '-- (it is the AA / decoy weapon key, as on every ship). A save of a mission from before still has the old listener: off.' + n +
            i + 'if IsListenerActive("input", "SmartSubMissileKey") then' + n +
            i + t + 'RemoveListener("input", "SmartSubMissileKey")' + n +
            i + 'end' + n +
            i + 'if IC_MSL_ASM and not IsListenerActive("input", "SmartSubMissileKey5") then' + n +
            i + t + 'AddListener("input", "SmartSubMissileKey5", {' + n +
            i + t + t + '["callback"] = "luaSubMissileKey",' + n +
            i + t + t + '["inputID"] = { IC_MSL_ASM },' + n +
            i + t + '})' + n +
            i + 'end' + n +
            i + '-- depth charge key: a decoy (free on a missile submarine, it has no depth charges)' + n)

def patch(text):
    if MARK in text: return text
    m = OLD.search(text)
    if not m: sys.exit('sub_keys_patch: smartweapons.lua: the key-1 listener block (SmartSubMissileKey, IC_GUNC_AAFLAK) is not there')
    n = '\r\n' if '\r\n' in m.group(0) else '\n'
    return text[:m.start()] + new_block(m.group('i'), n) + text[m.end():]

def problems(text):
    out = []
    if re.search(r'"SmartSubMissileKey", \{\s*\["callback"\] = "luaSubMissileKey",\s*\["inputID"\] = \{ IC_GUNC_AAFLAK \}', text):
        out.append('key 1 (IC_GUNC_AAFLAK) still fires a submarine missile')
    if not re.search(r'AddListener\("input", "SmartSubMissileKey5", \{\s*\["callback"\] = "luaSubMissileKey",\s*\["inputID"\] = \{ IC_MSL_ASM \}', text):
        out.append('no listener of key 5 (IC_MSL_ASM) -> luaSubMissileKey')
    if 'RemoveListener("input", "SmartSubMissileKey")' not in text:
        out.append('the old key-1 listener of a saved mission is not removed')
    if text.count('function luaSubMissileKey()') != 1:
        out.append('luaSubMissileKey is not defined once')
    return out

def read(path): return open(path, 'rb').read().decode('latin1')
def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(text.encode('latin1'))

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not args or args[0] not in ('stage', 'check'): sys.exit('usage: sub_keys_patch.py stage|check [ASSETS] [OUT] [--selftest]')
    assets = args[1] if len(args) > 1 else ASSETS
    before = read(os.path.join(assets, FILE)); after = patch(before)
    bad = problems(after)
    if bad: sys.exit('sub_keys_patch: FAIL\n  ' + '\n  '.join(bad))
    if patch(after) != after: sys.exit('sub_keys_patch: FAIL the patch is not idempotent')
    if args[0] == 'stage':
        out = args[2] if len(args) > 2 else os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'out', 'sub_keys_stage')
        write(os.path.join(out, 'before', FILE), before); write(os.path.join(out, 'after', FILE), after)
        print('sub_keys_patch: staged %s (%s; copy after\\scripts over the assets scripts)' % (out, 'changed' if after != before else 'already patched'))
        return
    msg = 'sub_keys_check: key 5 fires the submarine missile, key 1 does not (%s)' % ('assets patched' if MARK in before else 'assets not patched yet')
    if '--selftest' in sys.argv:
        plant = after.replace('["inputID"] = { IC_MSL_ASM },', '["inputID"] = { IC_GUNC_AAFLAK },', 1)
        if not problems(plant): sys.exit('sub_keys_check: FAIL the plant (listener back on key 1) was not caught')
        plant = after.replace('RemoveListener("input", "SmartSubMissileKey")', '', 1)
        if not problems(plant): sys.exit('sub_keys_check: FAIL the plant (old listener kept) was not caught')
        msg += '; 2 plants caught'
    print(msg)

if __name__ == '__main__':
    main()
