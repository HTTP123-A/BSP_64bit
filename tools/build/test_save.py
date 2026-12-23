"""test_save.py - the game save a player package carries (user/user_folders/csidl_5/Battlestations-Pacific), one rule for every packer.

The owner keeps ONE save backup (22.12; it is on E: now, D:\\BSP_backup\\saves is empty). find() takes the newest backup by name from
D:\\BSP_backup\\saves\\* and E:\\BSP_backup\\saves\\* (a folder with documents\\save). Missing backup = no test save: the packers then
fail PLAYERCHECK with "no test save". Flights stalled at PRESS ENTER without one ("profile: 0 profiles").

Choice (env BSP_TEST_SAVE or pack_player.py --test-save):
  backup        (default) the newest backup
  all_unlocked  the backup's documents with save\\0 replaced by the all-unlocked test profile (every mission open, all achievements;
                menu / mission-list flights), C:\\BSP\\BSP_Source\\tools\\save\\out\\all_unlocked\\save\\0
  <folder>      a documents folder of its own (has save\\)

  python -B tools/build/test_save.py [--selftest]
"""
import glob, os, shutil, sys, tempfile

ROOTS = [r'D:\BSP_backup\saves', r'E:\BSP_backup\saves']
UNLOCKED = r'C:\BSP\BSP_Source\tools\save\out\all_unlocked\save\0'


def newest(roots=None):
    found = [d for r in (roots or ROOTS) for d in glob.glob(os.path.join(r, '*')) if os.path.isdir(os.path.join(d, 'documents', 'save'))]
    return max(found, key=os.path.basename) if found else None


def find(choice=None, roots=None, unlocked=UNLOCKED):
    """(documents folder, profile folder over save\\0 or None, label); documents None = no test save."""
    choice = choice or os.environ.get('BSP_TEST_SAVE', '') or 'backup'
    if choice not in ('backup', 'all_unlocked'):
        return (choice, None, choice) if os.path.isdir(os.path.join(choice, 'save')) else (None, None, 'no test save: %s has no save folder' % choice)
    b = newest(roots)
    if not b: return None, None, 'no test save: no backup with documents\\save in ' + ' or '.join(roots or ROOTS)
    if choice == 'all_unlocked':
        if not os.path.isfile(os.path.join(unlocked, 'player')): return None, None, 'no test save: %s has no player file' % unlocked
        return os.path.join(b, 'documents'), unlocked, b + ' + all_unlocked'
    return os.path.join(b, 'documents'), None, b


def copy(to, choice=None, roots=None, unlocked=UNLOCKED):
    """Copy the test save into to (the Battlestations-Pacific folder). Returns (ok, label)."""
    docs, profile, label = find(choice, roots, unlocked)
    if not docs: return False, label
    shutil.copytree(docs, to, dirs_exist_ok=True)
    if profile:
        p = os.path.join(to, 'save', '0'); shutil.rmtree(p, ignore_errors=True); shutil.copytree(profile, p)
    return True, label


def selftest():
    t = tempfile.mkdtemp(prefix='test_save_'); bad = []
    try:
        d, e, u = (os.path.join(t, n) for n in ('d', 'e', 'u')); [os.makedirs(x) for x in (d, e, u)]
        if find('backup', [d, e])[0]: bad.append('plant empty roots: a save was found')                                  # plant 1
        os.makedirs(os.path.join(e, '20261221_1', 'documents', 'save', '0')); open(os.path.join(e, '20261221_1', 'documents', 'options.txt'), 'w').close()
        os.makedirs(os.path.join(d, '20261201_1', 'documents', 'save'))
        os.makedirs(os.path.join(d, '20261230_x'))                                                                      # newer, no save: skipped
        if newest([d, e]) != os.path.join(e, '20261221_1'): bad.append('newest by name across D: and E: not taken: %s' % newest([d, e]))
        if find('all_unlocked', [d, e], u)[0]: bad.append('plant unlocked without player file: accepted')                # plant 2
        open(os.path.join(u, 'player'), 'w').write('PlayerProfile = {}'); open(os.path.join(u, 'valid'), 'w').close()
        to = os.path.join(t, 'out'); ok, _ = copy(to, 'all_unlocked', [d, e], u)
        if not ok or open(os.path.join(to, 'save', '0', 'player')).read() != 'PlayerProfile = {}' or not os.path.exists(os.path.join(to, 'options.txt')):
            bad.append('all_unlocked copy wrong')
        if find(os.path.join(t, 'nowhere'), [d, e])[0]: bad.append('plant folder without save: accepted')               # plant 3
    finally:
        shutil.rmtree(t, ignore_errors=True)
    for b in bad: print('test_save FAIL:', b)
    print('test_save selftest:', 'FAIL' if bad else 'ok (3 plants refused, newest across D: / E:, all_unlocked over save\\0)')
    return 1 if bad else 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    print(find()[2])
