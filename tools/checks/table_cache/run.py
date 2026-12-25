"""Run the game's Lua loader in a 32-bit process with local VM sentinels."""
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)

import os
from pathlib import Path
import shutil
import subprocess
import tempfile

here = Path(__file__).resolve().parent
repo = here.parents[2]
assets = Path(os.environ.get('BSP_GAME_EXE', repo / 'assets/ref/bsp_hybrid.exe')).resolve().parents[1]
vm = repo / 'src/x64/clean/own/lua64'
installer = Path(os.environ['ProgramFiles(x86)']) / 'Microsoft Visual Studio/Installer'
vs = subprocess.check_output([installer / 'vswhere.exe', '-latest', '-products', '*',
                              '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64',
                              '-property', 'installationPath'], text=True).strip()
dev = Path(vs) / 'Common7/Tools/VsDevCmd.bat'
(repo / 'out').mkdir(exist_ok=True)
with tempfile.TemporaryDirectory(dir=repo / 'out') as temp:
    work = Path(temp)
    (work / 'lua64').mkdir()
    for path in vm.iterdir():
        if path.suffix not in ('.h', '.c'):
            continue
        data = path.read_bytes()
        for macro, decl in [(b'luaO_nilobject', b'const TValue'), (b'dummynode', b'Node')]:
            prefix = b'#define ' + macro + b' '
            if path.name in ('ltable.c', 'lobject.h'):
                data = b''.join(b'static ' + decl + b' local_' + macro + b' = {};\n' +
                                prefix + b'(&local_' + macro + b')\n'
                                if line.replace(b'\t', b' ').startswith(prefix) else line
                                for line in data.splitlines(True))
        (work / 'lua64' / path.name).write_bytes(data)
    for source in ('scripts/fundamentals.lua', 'scripts/global/luamw_init.lua',
                   'scripts/_root/unlocks.lua', 'scripts/_root/gamemode.lua'):
        dest = work / source.replace('scripts/_root/', '')
        dest.parent.mkdir(exist_ok=True, parents=True)
        shutil.copyfile(assets / source, dest)
    for folder in ('autoload', 'classtables/arcade', 'classtables/realistic'):
        dest = work / 'scripts/datatables' / folder
        dest.mkdir(parents=True)
        for name in ('deviceclasses', 'bulletclasses', 'vehicleclasses', 'effects'):
            source = assets / 'tables' / folder / (name + '.lua')
            if source.exists():
                shutil.copyfile(source, dest / source.name)
    for source in (assets / 'tables/classtables').glob('*.lua'):               # the extra files deviceclasses.lua reads since layer iowa_abl
        shutil.copyfile(source, work / 'scripts/datatables/classtables' / source.name)
    env = dict(os.environ, TEMP=temp, TMP=temp, CL='', _CL_='',
               PATH=str(installer) + os.pathsep + os.environ['PATH'])
    flags = subprocess.IDLE_PRIORITY_CLASS | subprocess.CREATE_NO_WINDOW
    (work / 'build.cmd').write_text(
        f'@call "{dev}" -arch=x86 -host_arch=x64 >nul\n'
        f'@cl /nologo /std:c++20 /EHsc /O2 /fp:precise /w /I. "{here / "check.cpp"}" '
        'bcrypt.lib /link /STACK:8388608\n')
    for command in (['cmd', '/d', '/c', r'.\build.cmd'], [work / 'check.exe', work]):
        if command[0] != "cmd": env["LOCALAPPDATA"] = temp
        result = subprocess.run(command, cwd=work, env=env, creationflags=flags, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        print(result.stdout.decode(errors="replace"))
        result.check_returncode()
