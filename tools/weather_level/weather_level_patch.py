# weather_level_patch.py - the rain / storm of a mission ends with the mission: scripts/global/smartweapons.lua of the assets.
# 17 missions set the global SmartWeatherLevel (1 rough sea, 2 storm) before luaSmartBoot. The Lua state lives on from mission to mission and nobody
# took the level back, so the next mission without a line of its own kept it: Savo Island flown after Komandorski had the storm's recon x 0.65 (flown
# on the A40, 25.12; alone it has x 1), the storm's sonar cut, torpedo errors and gun crews. Now luaSmartStart hands the level to the Mission table and
# clears the global: a mission has the weather its own script sets, or none.
#   python -B tools/weather_level/weather_level_patch.py stage ASSETS OUT   OUT/scripts/global/smartweapons.lua (assets not touched)
#   python -B tools/weather_level/weather_level_patch.py check [ASSETS] [--selftest]   the patch applies, is idempotent, and the plants are caught
import os, re, sys
ASSETS = r'C:\BSP\BSP_Source\assets'
FILE = os.path.join('scripts', 'global', 'smartweapons.lua')
MARK = '-- WXLEVEL 25.12 (weather_level_patch.py)'
TAKE = 'Mission.SmartWeatherLevel, SmartWeatherLevel = SmartWeatherLevel or Mission.SmartWeatherLevel, nil'
STEPS = (('\t\tSmartMission = Mission\n', '\t\tSmartMission = Mission\n\t\t' + TAKE + '\t' + MARK + ': the weather of this mission only\n'),
         ('\tlocal lvl = SmartWeatherLevel or 0\n', '\tlocal lvl = Mission and Mission.SmartWeatherLevel or 0\n'),
         ('\tif SmartWeatherLevel and (now >= SmartWxNext', '\tif Mission and Mission.SmartWeatherLevel and (now >= SmartWxNext'))

def patch(text):
    if MARK in text: return text
    n = '\r\n' if '\r\n' in text else '\n'
    for old, new in STEPS:
        old, new = old.replace('\n', n), new.replace('\n', n)
        if text.count(old) != 1: sys.exit('weather_level_patch: smartweapons.lua: found %d times, not once: %r' % (text.count(old), old))
        text = text.replace(old, new)
    return text

def problems(text):
    code = re.sub(r'--[^\n]*', '', text); out = []
    start = re.search(r'function luaSmartStart\(\)(.*?)\nend\b', code, re.S)
    new = start and re.search(r'SmartMission ~= Mission then(.*?)SmartScripts = \{\}', start.group(1), re.S)
    if not new or TAKE not in new.group(1): out.append('luaSmartStart does not hand the level to a new mission and clear the global')
    if re.search(r'(?<![\w.])SmartWeatherLevel\b', code.replace(TAKE, '')): out.append('the global SmartWeatherLevel is still read: it may be the level of the mission before')
    if len(re.findall(r'Mission\.SmartWeatherLevel\b', code.replace(TAKE, ''))) != 2: out.append('the weather tick does not ask the level of its mission in both places')
    return out

def read(path): return open(path, 'rb').read().decode('latin1')

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not args or args[0] not in ('stage', 'check') or (args[0] == 'stage' and len(args) < 3): sys.exit('usage: weather_level_patch.py stage ASSETS OUT | check [ASSETS] [--selftest]')
    before = read(os.path.join(args[1] if len(args) > 1 else ASSETS, FILE)); after = patch(before)
    bad = problems(after)
    if bad: sys.exit('weather_level_patch: FAIL\n  ' + '\n  '.join(bad))
    if patch(after) != after: sys.exit('weather_level_patch: FAIL the patch is not idempotent')
    if args[0] == 'stage':
        path = os.path.join(args[2], FILE); os.makedirs(os.path.dirname(path), exist_ok=True)
        open(path, 'wb').write(after.encode('latin1'))
        print('weather_level_patch: staged %s (%s)' % (path, 'changed' if after != before else 'already patched')); return
    msg = 'weather_level_check: rain and storm end with their mission (%s)' % ('assets patched' if MARK in before else 'assets not patched yet')
    if '--selftest' in sys.argv:
        plants = [after.replace(', nil\t' + MARK, ', SmartWeatherLevel\t' + MARK), after.replace(TAKE, ''), after.replace('Mission and Mission.SmartWeatherLevel or 0', 'SmartWeatherLevel or 0')]
        if MARK not in before: plants.append(before)
        for k, plant in enumerate(plants):
            if plant == after or not problems(plant): sys.exit('weather_level_check: FAIL plant %d was not caught' % (k + 1))
        msg += '; %d plants caught' % len(plants)
    print(msg)

if __name__ == '__main__':
    main()
