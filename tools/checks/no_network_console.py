"""N1 5d. Check the active solo readers without needing a flight log in the build."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
OWN = ROOT / 'src/x64/clean/own'
# Rows with zero hits in both IJN12 and Duel. A39500 runs in net/offline_stub.cpp.
COLD = set('A3E000 772EC0 7850E0 A39120 A39160 A39900 A39D40 A39DC0 A39E30 A39F70 '
           'A3B210 A41400 A41440 A41470 A414A0 A41BA0 A41BD0 A41C00'.split())
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
TARGET = re.compile(r'NetworkConsoleSend_(?:Construct|(?:Send|Receive)ThreadEntry)|NetworkPacketStatistics_Construct\b|'
                    r'0x(?:00)?(?:A3D060|A3CEC0|A3CEE0|78C400)u?\b|k3_00(?:A3D060|A3CEC0|A3CEE0|78C400)\s*\(', re.I)
GLOBAL = re.compile(r'F8ABDC|16296924', re.I)
ROW = re.compile(r'^// ([0-9A-F]{6})\b|^void enter_([0-9A-F]{6})\(', re.M)
GUARD = 'if (!g_F8ABDC || !g_F871B4) return -1;'


def faults(path, source):
    bad = []
    # Keep the row markers until after splitting the generated units.
    if path == 'src/game/core/b8/b8_patched.cpp' and re.search(
            r'XOnlineStartup|XWSAStartup|XNetSetSystemLinkPort', COMMENT.sub('', source)):
        bad.append(f'{path}: network library startup')
    marks = list(ROW.finditer(source))
    start = 0
    row = ''
    for mark in marks + [None]:
        end = mark.start() if mark else len(source)
        code = COMMENT.sub('', source[start:end])
        if row == 'A47EE0' and re.search(r'XLive(?:Session|Voice|Matchmaking|HostQos)_Construct', code):
            bad.append(f'{path}: online object construction')
        for line in code.splitlines():
            if not TARGET.search(line):
                continue
            if re.match(r'^\s*(?:\{EXE_ROW\(|extern "C" const x32::Fn k3a_|(?:NetworkConsoleSend\*|NetworkPacketStatistics\*|s32) \w+\([^;]*\) \{\s*$)', line):
                continue
            bad.append(f'{path}: console construction or thread start: {line.strip()}')
        if row not in COLD and (row != 'A39500' or path != 'generated_network/xnetworka39500o_01.cpp'):
            if row in ('A3C5E0', 'A3CAF0') and code.partition('{')[2].lstrip().startswith(GUARD):
                code = code.replace(GUARD, '', 1)
                code = code.replace('at<float>(g_F8ABDC, networkConsoleChannel->field_494 * 20 + 16)', '')
            # The two singleton adapters bind a template address, without reading the slot.
            code = re.sub(r'^extern "C" const x32::Fn k3a_00A3CF(?:00|A0) = .*?}[ \t]*$', '', code, flags=re.M)
            if GLOBAL.search(code):
                bad.append(f'{path} {row}: unchecked console reader')
        if mark:
            start = end
            row = mark[1] or mark[2]
    return bad


def check():
    bad = []
    switches = (ROOT / 'config/game/replace.ini').read_text(encoding='utf-8').splitlines()
    if '00A39500:auto_network=0' not in switches or '00A39500:net_offline=1' not in switches:
        bad.append('A39500: expected the offline socket closer')
    clean = OWN.parent
    # tests/core_twin runs the exe's translation offline and sets the console's place itself; nothing of it is in the game
    twin = clean / 'tests/core_twin'
    files = [p for p in clean.rglob('*.cpp') if twin not in p.parents] + list((ROOT / 'src/game/core').rglob('*.cpp'))
    files.append(ROOT / 'src/game/hard_lift/src/app/app.h')
    for path in files:
        data = path.read_bytes()
        if not any(token in data for token in (b'NetworkConsoleSend', b'NetworkPacketStatistics', b'F8ABDC',
                                               b'XLiveSystem_Construct', b'XOnlineStartup', b'XWSAStartup', b'XNetSetSystemLinkPort',
                                               b'16296924', b'A3D060', b'A3CEC0', b'A3CEE0', b'78C400',
                                               b'f8abdc', b'a3d060', b'a3cec0', b'a3cee0')):
            continue
        name = path.relative_to(OWN) if OWN in path.parents else path.relative_to(ROOT)
        bad.extend(faults(name.as_posix(), data.decode('utf-8', errors='replace')))
    return bad


def selftest():
    bad = check()
    for name, path, anchor, plant in (
        ('network startup', 'src/game/core/b8/b8_patched.cpp',
         '    XLiveIpcCall(0xA40F5E, m + 0x3AC);',
         'Std(::game::exe::fn::network::XOnlineStartup);'),
        ('winsock startup', 'src/game/core/b8/b8_patched.cpp',
         '    XLiveIpcCall(0xA40F5E, m + 0x3AC);',
         'Std(::game::exe::fn::network::XWSAStartup, 0x202u, 0u);'),
        ('thread start', 'generated_network/xnetworka3b870m_01.cpp',
         'void NetworkConsoleSend_ResetForSocket(NetworkConsoleSend* self, s32 arg1, u32) {',   # the constructor is retired (6b)
         'call<s32>(u32(g_CE2238), 0, {0, 0, kFunction_NetworkConsoleSend_SendThreadEntry, self, 0, 0});'),
        ('online member', 'generated_network/xnetworka47b80e_01.cpp',
         'XLiveSystem* XLiveSystem_Construct(XLiveSystem* self) {',
         'exe::XLiveVoice_Construct(&self->field_1C24);'),
        ('construct', 'auto_lanef/other.cpp', 'void enter_73DC70(Cpu& c) {',
         'enter(c, esp, 0xA3D060u, 0x73DCC4u);'),
        ('reader', 'generated_network/xnetwork783f20e_01.cpp',
         'void MNetworkServer_KickTimedOutPeers(MNetworkServer* self, float seconds) {',
         'g_F8ABDC->field_150 = 1;'),
    ):
        source = ((ROOT if path.startswith('src/') else OWN) / path).read_text(encoding='utf-8')
        if source.count(anchor) != 1 or not faults(path, source.replace(anchor, anchor + '\n    ' + plant)):
            bad.append('missed plant: ' + name)
    return bad


if __name__ == '__main__':
    test = '--selftest' in sys.argv
    errors = selftest() if test else check()
    print('\n'.join(errors) or ('no_network_console: ok' + (' (6 plants caught)' if test else '')))
    sys.exit(bool(errors))
