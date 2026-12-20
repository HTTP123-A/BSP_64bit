"""bsptool - one CLI for the BSP mod work (README.md).

  bsptool list                                   packages in packages\\*.json
  bsptool install   <pkg> [--target main|laptop|local:<dir>] [--dry-run] [--force] [--lock-owner NAME]
  bsptool uninstall <pkg> [--target ...] [--dry-run] [--force] [--lock-owner NAME]
  bsptool status    <pkg>|all [--target ...]
  bsptool verify    <pkg>|all [--target ...] [--offline]   read-only check before install
  bsptool hosts diff [main laptop] [--md5 REGEX|--deep]  what differs between the two test machines (read only)
  bsptool dash [--no-laptop] [--no-verify]               static page MOD\\analysis\\dash\\index.html (read only)
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
try:
    sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    sys.stderr.reconfigure(encoding='utf-8', errors='replace')
except AttributeError:
    pass

import bspinstall as I   # noqa: E402


def cmd_list(a):
    rows = I.list_packages()
    if not rows:
        print(f'no packages in {I.PKG_DIR}')
    for name, st, desc, n, fn in rows:
        print(f'{name:22s} {st:28s} {n:2d} file(s)  {desc[:90]}')
    return 0


def cmd_install(a):
    return I.install(a.pkg, a.target, a.dry_run, a.force, a.lock_owner)


def cmd_uninstall(a):
    return I.uninstall(a.pkg, a.target, a.dry_run, a.force, a.lock_owner)


def cmd_status(a):
    if a.pkg.lower() == 'all':
        rc = 0
        for name, *_ in I.list_packages():
            try:
                I.status(name, a.target)
            except Exception as e:   # keep going over the other packages
                print(f'{name}: {e}'); rc = 1
        return rc
    return I.status(a.pkg, a.target)


def cmd_verify(a):
    names = [n for n, *_ in I.list_packages()] if a.pkg.lower() == 'all' else [a.pkg]
    rc = 0
    for n in names:
        try:
            rc |= I.verify(n, a.target, a.offline)
        except Exception as e:   # keep going over the other packages
            print(f'{n}: error: {e}'); rc = 1
    return rc


def build_parser():
    p = argparse.ArgumentParser(prog='bsptool', description='BSP mod tool (install/uninstall/status, ...). README.md')
    sub = p.add_subparsers(dest='cmd', required=True)

    sub.add_parser('list', help='list packages').set_defaults(fn=cmd_list)

    def pkg_cmd(name, fn, hlp, write=True):
        s = sub.add_parser(name, help=hlp)
        s.add_argument('pkg', help='package name or manifest .json')
        s.add_argument('--target', default='main', help='main (default) | laptop | local:<folder> (tests)')
        if write:
            s.add_argument('--dry-run', action='store_true', help='check everything, write nothing')
            s.add_argument('--force', action='store_true', help='ignore base MD5 / changed-since-install checks')
            s.add_argument('--lock-owner', help='accept a held GAME_LOCK.txt whose text contains this name')
        s.set_defaults(fn=fn)

    pkg_cmd('install', cmd_install, 'install a package (backup, 2 install_logs, rollback row)')
    pkg_cmd('uninstall', cmd_uninstall, 'restore the files from the backup of the last install')
    pkg_cmd('status', cmd_status, 'installed / original / other, per file', write=False)
    pkg_cmd('verify', cmd_verify, 'read-only check before install: LuaCheck, 28591, EOL, MD5 vs base and backup', write=False)
    sub.choices['verify'].add_argument('--offline', action='store_true', help='package files only, no game copy')

    for mod in ('bspbackup', 'bspclassdb', 'bspwrap', 'bsphosts', 'bspdash', 'bspfreeze', 'bsptrace', 'bsppipeline', 'bspprogress'):   # each module adds its own subcommands
        try:
            m = __import__(mod)
        except ModuleNotFoundError as e:
            if e.name != mod:
                raise
            continue
        m.register(sub)
    return p


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    try:
        if len(argv) > 1 and argv[0] == 'trace' and argv[1].startswith('-'):
            import bsptrace
            return bsptrace.legacy_trace(argv[1:])
        a = build_parser().parse_args(argv)
        return a.fn(a) or 0
    except I.Blocked as e:
        print(f'BLOCKED: {e}', file=sys.stderr)
        return 2
    except (FileNotFoundError, ValueError, RuntimeError) as e:
        print(f'error: {e}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
