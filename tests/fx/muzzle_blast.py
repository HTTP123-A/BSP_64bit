"""Run offline with Python and the repository MSVC toolchain."""
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
OWN = ROOT / 'src/x64/clean/own'
sys.path[:0] = [str(ROOT / 'tools/build'), str(ROOT / 'tools/scale_release_stage')]
import toolchain
from muzzle_blast import stage, FX


def counts(layer, kept):
    first, last = map(int, re.search(r'kFeatureEffectFirst = (\d+), kFeatureEffectLast = (\d+)', kept).groups())
    assert '{1150, 1159, "fx/muzzle_blast.h"}' in kept
    rows = re.findall(r'^Effects\[(\d+)\] = \{(.*?)^\}', (layer / FX).read_text(), re.M | re.S)
    assert [int(n) for n, _ in rows] == list(range(1150, 1160))
    result = []
    for number, row in rows:
        name = 'MuzzleBlast'+number
        assert first <= int(number) <= last and '{"'+name+'",' in kept
        assert '["Name"] = "'+name+'"' in row
        files = re.findall(r'\["Particle"\] = "(.*?)"', row)
        assert len(files) == 3
        total = 0
        for file in files:
            text = (layer / 'particles' / file).read_text()
            def value(key):
                return float(re.search(r'Param '+key+r' 0.0000 Const ([\d.]+)', text)[1])
            assert value('MaxEmitters') == 1 and 'Param Looping 0' in text
            assert value('EmitterEmission') == 0 and value('Lifetime') < .04
            assert value('TerminateAfter') + value('Lifetime') < .75
            assert 1 <= value('Lifetime') * value('FrameRate') < 2
            assert value('MaxParticles') == value('ParticleEmission') / 30
            total += int(value('MaxParticles'))
        assert total <= (10 if int(number) < 1155 else 19)
        result.append(total)
    return result


def check_stock(source):
    # Strip only the short-circuited hook and compare the remaining Gun_Fire
    # body byte for byte against B20.10 (581ee6558), normalizing line endings.
    body = source[source.index('inline void __fastcall fire('):].split('\n}', 1)[0]
    start = body.index('    if (const ShotClass* const fired = fx::blast::mode() && hasMuzzles ?')
    end = body.index('\n    }', start) + 7
    assert 'fx::blast::fire(' in body[start:end]
    import hashlib
    assert hashlib.sha256((body[:start]+body[end:]).encode('latin1')).hexdigest() == 'e4f65e313cd5183118b7d68073def33354c847cd5f4ee9e702885409a68cd4de'


def main(tmp):
    gun = (OWN / 'weapons/gun_fire.h').read_text(encoding='latin1')
    check_stock(gun)
    try:
        check_stock(gun.replace('weapon_cpp::spawnShot(', 'changedShot('))
    except AssertionError:
        pass
    else:
        raise RuntimeError('stock path plant survived')
    layer = tmp / 'layer'
    stage(layer)
    kept = (OWN / 'effects/kept_effects.h').read_text()
    sizes = counts(layer, kept)
    print('Particle ceilings:', sizes, flush=True)
    for fault in [kept.replace('MuzzleBlast1151', 'missing'), kept.replace('kFeatureEffectLast = 1179', 'kFeatureEffectLast = 1158')]:
        try:
            counts(layer, fault)
        except AssertionError:
            continue
        raise RuntimeError('registration fault survived')
    original = (OWN / 'fx/muzzle_blast.h').read_text()
    env = dict(os.environ)
    env.update(toolchain.env())
    for old, new, expected in [('', '', 0), ('if (!level) return;', 'if (!level) level = 1;', 2),
                               ('mm >= 127', 'mm >= 126', 3), ('? 6 : 9', '? 7 : 9', 4)]:
        assert old in original
        (tmp / 'muzzle_blast.h').write_text(original.replace(old, new))
        exe = tmp / 'bench.exe'
        subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/EHsc', '/std:c++17', '/O2',
                        '/I'+str(tmp), '/I'+str(OWN / 'weapons/aa'), str(Path(__file__).with_suffix('.cpp').resolve()),
                        '/Fe:'+str(exe)], cwd=tmp, env=env, check=True, creationflags=subprocess.IDLE_PRIORITY_CLASS)
        code = subprocess.run([exe, *map(str, sizes)], cwd=tmp, creationflags=subprocess.IDLE_PRIORITY_CLASS).returncode
        assert code == expected, (old, code)
    print('PASS: off, threshold, bands, burst, expiry, rollback, assets and six rejected plants')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=ROOT / 'out') as folder:
        main(Path(folder))
