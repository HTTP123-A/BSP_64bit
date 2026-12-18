# install_burke_dots.py - BURKEDOTS_1218: the Burke's missile platforms (Harpoon 676, SM-2 VLS 681, Tomahawk 678) stop being MainPlatform.
# Why: the HUD dots above the crosshair come from MainPlatform platforms whose gun category is in the group (Function: TORPEDO -> torpedo,
# LIGHTARTILLERY -> gun, FLAK -> AA). The missile platforms added a dot to each stock group (gun 2, torpedo 3, AA 2, one that cannot fire).
# The missiles are fired from groups 5/6/G/X (smartweapons.lua GunForceFireWithAngle on the slot), which does not read MainPlatform.
# Same pattern as install_twosided_aa.ps1 (small AA guns are not MainPlatform). CHUA THU in the game.
#   python -B tools/mod/burke_dots/install_burke_dots.py status|install|uninstall    install/uninstall only when playing.py exits 1
import os, shutil, subprocess, sys, re
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'checks'))
import hud_group_dots
GAME = r'C:\BSP\BSP_Source\out\game'
VC = os.path.join(GAME, 'scripts', 'datatables', 'autoload', 'vehicleclasses.lua')
BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_BURKEDOTS_20261218\vehicleclasses.lua'
PLAYING = r'C:\BSP\Battlestation Pacifics\MOD\tools\autotest\helpers\playing.py'
MISSILE_DEVICES = (676, 681, 678)

def fixed(text):
    s = text.index('VehicleClass[969]'); e = text.index('\nVehicleClass[', s + 10)
    blk = text[s:e]
    for p in re.finditer(r'\t\t\[(\d+)\] =\s*\n\t\t\{\s*\n((?:(?!\n\t\t\}).)*?)\n\t\t\}', blk, re.S):
        g = re.search(r'\["Gun"\] =\s*\{\s*\[1\] = (\d+)', p.group(2))
        if g and int(g.group(1)) in MISSILE_DEVICES:
            body = re.sub(r'\t\t\t\["MainPlatform"\] = true,\r?\n', '', p.group(2), count=1)
            blk = blk.replace(p.group(2), body, 1)
    return text[:s] + blk + text[e:]

def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'status'
    raw = open(VC, 'rb').read(); text = raw.decode('latin-1'); new = fixed(text)
    if cmd == 'status':
        print('would change' if new != text else 'already installed', '; check:', hud_group_dots.run(GAME)[0]); return
    if subprocess.run([sys.executable, PLAYING]).returncode != 1:
        sys.exit('the game runs (playing.py is not 1): nothing written')
    if cmd == 'install':
        if new == text: print('already installed'); return
        if not os.path.exists(BACKUP):
            os.makedirs(os.path.dirname(BACKUP), exist_ok=True); shutil.copy2(VC, BACKUP)
        with open(VC, 'r+b') as f:
            f.seek(0); f.write(new.encode('latin-1')); f.truncate()
        print('BURKEDOTS installed; backup', BACKUP)
    elif cmd == 'uninstall':
        with open(BACKUP, 'rb') as s, open(VC, 'r+b') as d:
            data = s.read(); d.seek(0); d.write(data); d.truncate()
        print('BURKEDOTS uninstalled')
    else:
        sys.exit('usage: status|install|uninstall')

if __name__ == '__main__':
    main()
