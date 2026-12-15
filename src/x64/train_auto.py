# train_auto.py --name T4 [--to STEP] [--skip BRANCH=reason] [--redo STEP] : the common build without a human. Steps: merge, build, check, link, gate, compare, package, report.
# The same command again goes on where it stopped (after a restart of the PC, after a pause). Folder: obj/trains/NAME (state.json, log.txt, REPORT.txt). Rules and files: autotrain/README.txt
import argparse, os, re, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'autotrain'))
import common
from common import Stop, Train


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--name', required=True)
    p.add_argument('--to', default='report', help='last step')
    p.add_argument('--redo', default='', help='forget this step and all behind it')
    p.add_argument('--keep-heads', action='store_true', help='with --redo merge: the pinned heads of the state, not the newest ones')
    p.add_argument('--skip', action='append', default=[], help='BRANCH=reason')
    p.add_argument('--only', default='', help='this branch alone, on the last proven train (newest tag auto-T*)')
    p.add_argument('--no-wait', action='store_true', help='PC in use: end with exit code 2 instead of waiting')
    p.add_argument('--lg', action='store_true', help='runs on the test machine LG, hidden and without picture: a trial of the gate, no proof for the package')
    a = p.parse_args()
    if re.fullmatch(r'T\d+', a.name):                                        # the common build: its own compiler slots (boot/run_lock.py), not those of the lanes; trials use the lanes' slots
        os.environ['LEAD'] = '1'
    if a.no_wait:
        os.environ['TRAIN_NO_WAIT'] = '1'
    import game, remote, steps
    if a.only:
        steps.only(a.name, a.only)
    if a.lg:
        game.play = remote.play
    return steps.drive(Train(a.name), a)


if __name__ == '__main__':
    lock = common.only_one()
    sys.exit(main())
