"""Build a private test host or check its session probes without running the game."""
from pathlib import Path
import json
import os
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
CLEAN = HERE.parent / 'clean'
OUT = ROOT / 'out' / 'solo'

# Insert at observations of the original decisions. Fail if the code changes.
PROBES = {
    'void Session_RouteMessage(': [
        ('    if (object_3 && object_3->field_5D4 >= 10) {',
         'session_record::Message route(addressOf(object));\n'
         '    route.log("route", addressOf(self), 0, arg2, -1, true);'),
        ('        if (value != 4u || object_32->field_1EF0.role == 1) {',
         'route.log("default", addressOf(self), 0, value);'),
        ('            if (g_E18DB7 != 0 && callVirtual<bool>(object, 3, {73})) object->field_1C = 1;',
         'route.log("effective", addressOf(self), 0, value);'),
        ('                exe::Session_EnqueueIncomingMessage(&g_E188A8->field_1EF0, object, self);',
         'route.log("local", addressOf(self), addressOf(&g_E188A8->field_1EF0), value);'),
    ],
    'void enter_76E520(': [
        ('    if (memory<u32>(esi + 0x258) != ebx) goto at76E5F5;',
         'session_record::Message(ebp).log("clone", edi, esi);'),
        ('    goto at76E6D6;', 'session_record::Message(ebp).log("append", 0, esi);'),
        ('at76E6D6:', 'session_record::Message(ebp).log("insert", 0, esi);'),
    ],
    'void Session_DispatchQueuedMessage(': [
        ('                exe::Session_DispatchEntityMessage(resolve, object, local2);',
         'session_record::Message(addressOf(object)).log("entity", object->field_18, addressOf(resolve));'),
        ('                exe::Session_DeliverEntitySyncMessage(resolve, object);',
         'session_record::Message(addressOf(object)).log("sync", object->field_18, addressOf(resolve));'),
        ('            exe::ReconDetection_SetLevelAndDetector(&resolve2->items_1E8[object->field_24], object->field_20, 0);',
         'session_record::Message(addressOf(object)).log("recon", object->field_18, addressOf(resolve2));'),
    ],
    'void Session_DrainMessageQueue(': [
        ('            bool leave = false;', 'session_record::Message observed(child_24C->field_0.address);'),
        ('            if (!leave) {', 'observed.log("drain", 0, addressOf(self), 0, local);'),
        ('                if (local == 2 && child_0) callVirtual(child_0, 0, {1});',
         'if (local == 2 && child_0) observed.log("release");'),
    ],
    's32 Session_ClearReceiveQueue(': [
        ('        if (child_0) callVirtual(child_0, 0, {1});',
         'if (child_0) session_record::Message(addressOf(child_0)).log("clear");'),
    ],
    'void Session_PurgeNetEntityMessages(': [
        ('            callVirtual(child_0, 0, {1});',
         'session_record::Message(addressOf(child_0)).log("purge");'),
    ],
    's32 deliver(Session* self, SessionMessage* message)': [
        ('    const auto is = [&](s32 type) { return callVirtual<bool>(message, 3 /* IsType */, {type}); };',
         'session_record::Message control(addressOf(message));'),
    ],
    'void Session_PumpReceiveQueue(': [
        ('        self->nextInQueue.address = addressOf(place + 1);',
         'session_record::Message observed(addressOf(message));'),
        ('                    ++place;', 'observed.log("pump", 0, addressOf(self), 0, outcome);'),
        ('        for (Ref<SessionMessage>* p = place; p != self->queue.get() + self->queueLength - 1; ++p) p[0] = p[1];',
         'observed.log("pump", 0, addressOf(self), 0, outcome);'),
        ('        if (outcome == 2 && message) callVirtual(message, 0 /* ScalarDelete */, {1});',
         'if (outcome == 2 && message) observed.log("release");'),
    ],
}


def instrument(clean, dest):
    seen = set()
    changed = []
    for path in (clean / 'own').glob('*net*/*.cpp'):
        text = path.read_text(encoding='utf-8')
        found = [key for key in PROBES if key in text]
        if not found:
            continue
        for key in found:
            if key in seen or text.count(key) != 1:
                raise ValueError('duplicate ' + key)
            seen.add(key)
            start = text.index(key)
            end = text.index('\n}', start)
            body = text[start:end]
            for anchor, observation in PROBES[key]:
                if body.splitlines().count(anchor) != 1:
                    raise ValueError(f'{path}: check probe at {anchor}')
                indent = anchor[:len(anchor) - len(anchor.lstrip())]
                body = body.replace('\n' + anchor, '\n' + indent + observation + '\n' + anchor)
            if key.startswith('s32 deliver('):
                body = body.replace('return callVirtual<bool>(message, 3 /* IsType */, {type});',
                                    'const bool match = callVirtual<bool>(message, 3 /* IsType */, {type}); '
                                    'if (match) control.log("handler", 0, addressOf(self), 0, type); return match;')
            text = text[:start] + body + text[end:]
        pos = text.index('namespace game::')
        text = text[:pos] + '#include "session_record.h"\n' + text[pos:]
        target = dest / path.relative_to(clean)
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text, encoding='utf-8')
        changed.append((target, path.parent))
    if seen != PROBES.keys():
        raise ValueError('missing ' + str(PROBES.keys() - seen))
    shutil.copy2(HERE / 'session_record.h', dest / 'session_record.h')
    return changed


def check():
    dest = OUT / 'check'
    edits = instrument(CLEAN, dest)
    env = dict(os.environ, **json.loads((ROOT / 'out/env64.json').read_text()))
    cl = shutil.which('cl.exe', path=env.get('PATH') or env['Path'])
    if not cl:
        raise RuntimeError('MSVC missing from the build environment')
    for path, headers in edits:
        result = subprocess.run([cl, '/nologo', '/c', '/std:c++20', '/EHs', '/bigobj', '/O2', '/w',
                        '/DX64_PORT=1', '/DBSP_LIFT_PLAIN_COUNTER=1', '/DDCALL_ENABLE=0',
                        '/D_CRT_SECURE_NO_WARNINGS', '/FI' + str(CLEAN / 'pre_x64.h'),
                        '/I' + str(dest), '/I' + str(headers), '/I' + str(CLEAN),
                        '/Fo' + str(path.with_suffix('.obj')), str(path)], env=env,
                       capture_output=True, creationflags=subprocess.CREATE_NO_WINDOW | subprocess.IDLE_PRIORITY_CLASS)

        print((result.stdout + result.stderr).decode(errors="replace"), flush=True)
        result.check_returncode()


def build():
    sys.path.insert(0, str(ROOT / 'tools/build'))
    sys.argv = ['player.py', '--jobs', '1', '--experiment', 'stage', 'overlay', 'modules', 'runtime', 'lib', 'link']
    import player
    if Path(player.TREE).resolve() != HERE.parent:
        raise ValueError('Use the current source tree for the test host')
    player.OUT = OUT.as_posix()
    player.FREEZE = player.OUT + '/test'
    player.T = (player.OUT + '/tree').ljust(len(player.REF_TREE), '_')
    player.helper_config = lambda: []
    OUT.mkdir(parents=True, exist_ok=True)
    player.wait_owner_stops(player.STEPS)
    player.heavy_lock()
    player.stage()
    instrument(Path(player.T) / 'clean', Path(player.T) / 'clean')
    port = player.port_module()
    port.overlay()
    player.modules(port)
    player.runtime()
    player.lib(port)
    player.link()


if __name__ == '__main__':
    if sys.argv[1:] == ['check']:
        check()
    elif sys.argv[1:] == ['build']:
        build()
    else:
        sys.exit('usage: python -B src/x64/test/session_record.py check|build')
