"""Build and run one standalone boundary test (tests/<name>/bounds.cpp, tests/feature_bounds.h) under the compiler lock; --plant: its planted faults too."""
import argparse
from contextlib import contextmanager, ExitStack
import os
from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[2]
CLEAN = ROOT / 'src/x64/clean'
TESTS = ('aitactics', 'helm', 'carrierproof', 'unitsel', 'dmgparts', 'deployzoom',
         'searchlight', 'flare', 'gpu_flags', 'missile_groups', 'hoses', 'flaps', 'arrest_wire', 'turret_turn')


def steering(out):
    # Compile the actual steering code without linking the game or its ABI.
    ai = CLEAN / 'own/ai'
    drive = (ai / 'ship_steering.cpp').read_text(encoding='utf8')
    law = (ai / 'helm_law.cpp').read_text(encoding='utf8')

    def function(text, signature):
        start = text.index(signature)
        return text[start:text.index('\n}', start) + 2]

    pieces = [function(drive, 'float rudderFor('),
              next(line for line in law.splitlines() if line.startswith('Point placeAhead(')),
              next(line for line in law.splitlines() if line.startswith('float lawRudder(')),
              next(line for line in law.splitlines() if line.startswith('float halfOf(')),
              function(law, 'float wayRound('), function(law, 'float rudder(')]
    (out / 'steering.inc').write_text('\n'.join(pieces), encoding='utf8')


def prepare(test, out):
    # Compile the production decisions embedded in game-facing translation units.
    own = CLEAN / 'own'

    def piece(path, first, stop='\n}'):
        source = (own / path).read_text(encoding='utf8')
        start = source.index(first)
        end = source.index(stop, start)
        return source[start:end + (len(stop) if stop == '\n}' else 0)]

    def emit(name, *parts):
        (out / (name + '.inc')).write_text('\n'.join(parts), encoding='utf8')

    night = 'fx/night_light.cpp'
    if test in ('searchlight', 'flare'):
        emit('actions', piece(night, 'constexpr u32 kStarShellAction', '\n'),
             piece(night, 'constexpr u32 kSearchlightAction', '\n'))
        emit('keys', piece(night, 'bool wantShell =', '    struct Fx'))
    if test == 'flare':
        emit('shot', piece(night, 'struct Shot {', '\n'))
        emit('launch', piece(night, 'const float hl = std::sqrt(forward[0]', '\n'),
             piece(night, 'if (wantShell)', '            const float lamp'))
        emit('burst', piece(night, 'for (int i = 0; i < st.inFlight;)', '        // the smoke'))
    elif test == 'gpu_flags':
        emit('velocity', piece('fx/flags.cpp', 'struct Track {', '// both tables are kept by address'))
        emit('wind', piece('fx/flags.cpp', 'const float a = cfg().windFrom', '    const float fade ='))
    elif test == 'missile_groups':
        groups = 'weapons/parts/weapon_groups'
        emit('rows', piece(groups + '.h', 'enum class UnitRule', '// ---- places'))
        emit('selection', piece(groups + '.h', 'template <class E> inline void selectGroup('),
             piece(groups + '.h', 'inline std::map<u32, s32>& chosenTypes('),
             piece(groups + '.h', 'template <class E> inline s32 nextType(', '// 954210 before'))
        emit('pick', piece('weapons/parts/target_pick.h', 'constexpr u32 kPickAction', '\n'), piece('weapons/parts/target_pick.h', 'enum class Why'))
        emit('dispatch', piece(groups + '.cpp', 'void missileKeys('),
             piece(groups + '.cpp', 'void pickKey('))

    elif test == 'turret_turn':
        emit('sectors', piece('weapons/sectors.h', 'inline bool isWithin(', 'inline bool sectorsAllow('), piece('weapons/sectors.h', 'inline Angles turnToMake('))


@contextmanager
def compiler_slot():
    import locks
    import msvcrt
    import time
    # The shared directory can be read-only in a worktree. Take the same
    # exclusive byte lock on an existing slot within even the "few" limit.
    slot = Path(locks.FOLDER) / 'cl0'
    with ExitStack() as stack:
        try:
            stack.enter_context(locks.compiler_slot())
        except PermissionError:
            if not slot.is_file():
                raise
        else:
            yield
            return
    with slot.open('rb') as handle:
        while True:
            if locks.game_runs():
                time.sleep(5)
                continue
            try:
                msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
                break
            except OSError:
                time.sleep(.2)
        yield


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('test', choices=TESTS)
    parser.add_argument('--plant', action='store_true')
    args = parser.parse_args()
    if shutil.disk_usage(ROOT).free < 16 * 1024**3:
        raise SystemExit('insufficient free space for tests')
    out = ROOT / 'out/feature_test' / args.test
    out.mkdir(parents=True, exist_ok=True)
    src = CLEAN / 'tests' / args.test / 'bounds.cpp'
    exe = out / 'bounds.exe'
    if args.test == 'helm':
        steering(out)
    prepare(args.test, out)
    if os.name == 'nt':
        import toolchain
        with compiler_slot():
            subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++17', '/EHsc',
                            '/W4', '/WX', '/utf-8', '/I.', src, '/Fe:bounds.exe'],
                           cwd=out, env=toolchain.env(), check=True)
    else:
        subprocess.run(['g++', '-std=c++17', '-Wall', '-Wextra', '-Werror', '-I.',
                        '-include', CLEAN / 'linux/native/compat_gcc.h', src, '-o', exe],
                       cwd=out, check=True)
    subprocess.run([exe] + (['--plant'] if args.plant else []), cwd=out, check=True)
    print(args.test, 'OK')


if __name__ == '__main__':
    main()
