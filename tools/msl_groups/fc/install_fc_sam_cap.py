# install_fc_sam_cap.py - MSLFCSAM_1217: a Burke guides at most 2 SAMs at once (owner 17/12 on B10.50). One number for both limits:
# SmartFc.ships[969].midcourse (smartweapons.lua, the FC channels of luaFcManualOk / Ultra.FcCan) is also what gun_fire.h's gate reads
# (missile_host.h samCapOf); it was 12 (an estimate, MOD\FEATURE_FC_SUB_2026-12-08.md). Data, in place, like install_vls_fx.py:
#   python -B tools/msl_groups/fc/install_fc_sam_cap.py stage <empty dir> | install | uninstall   (install / uninstall only when playing.py says 1)
import datetime, os, shutil, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'fx'))
import install_vls_fx as vls

TAG = 'MSLFCSAM_1217'
REL = os.path.join('scripts', 'global', 'smartweapons.lua')
OLD = b'[969] = { ["terminal"] = 3, ["midcourse"] = 12, ["budget"] = 4 },\t-- Arleigh Burke: 3 SPG-62'
NEW = b'[969] = { ["terminal"] = 3, ["midcourse"] = 2, ["budget"] = 4 },\t-- Arleigh Burke: 3 SPG-62; 2 SAMs guided at once (owner 17/12, MSLFCSAM_1217)'
BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_MSLFCSAM_20261217'

def changed(old):
    if NEW in old:
        return None
    if old.count(OLD) != 1:
        sys.exit('%s: the Burke row of SmartFc is not as expected in %s: nothing written' % (TAG, REL))
    return old.replace(OLD, NEW)

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    src = os.path.join(vls.GAME, REL)
    if what == 'stage' and len(sys.argv) == 3:
        new = changed(open(src, 'rb').read())
        dst = os.path.join(sys.argv[2], REL)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        open(dst, 'wb').write(new if new is not None else open(src, 'rb').read())
        return print('staged', REL, '(already installed)' if new is None else '')
    if what not in ('install', 'uninstall'):
        sys.exit('usage: install_fc_sam_cap.py stage <dir> | install | uninstall')
    if not vls.closed():
        sys.exit('%s: the game runs (playing.py is not 1): nothing written' % TAG)
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    b = os.path.join(BACKUP, REL)
    if what == 'uninstall':
        if not os.path.exists(b):
            return vls.log(['%s %s uninstall: no backup of %s, left as it is' % (stamp, TAG, REL)])
        vls.write_in_place(src, open(b, 'rb').read())
        return vls.log(['%s %s uninstall: %s back from %s' % (stamp, TAG, REL, b)])
    old = open(src, 'rb').read()
    new = changed(old)
    if new is None:
        return vls.log(['%s %s: %s already installed, not written' % (stamp, TAG, REL)])
    os.makedirs(os.path.dirname(b), exist_ok=True)
    if not os.path.exists(b):
        shutil.copy2(src, b)
    vls.write_in_place(src, new)
    vls.log(['%s %s (CHUA THU): %s: SmartFc.ships[969].midcourse 12 -> 2 (Burke: 2 SAMs guided at once; FC and the gun gate read it). '
             '%s -> %s. Backup %s. Undo: install_fc_sam_cap.py uninstall.' % (stamp, TAG, REL, vls.md5(old), vls.md5(new), b)])

if __name__ == '__main__':
    main()
