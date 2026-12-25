"""Audit retained HUD units. Report candidates separately from definite regressions."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
GUI = ROOT / 'src/game/ui/gui'
OWN = ROOT / 'src/x64/clean/own'
FIELD = re.compile(r'\b(?:(?:Ptr32|Ref)<\s*(?:Unit|Squadron|Entity)\s*>|(?:Unit|Squadron|Entity)\s*\*|UnitList)\s*(\w+)\s*(?:\[.*?\])?\s*(?:[;={])')


def retained(text):
    for n, line in enumerate(text.splitlines(), 1):
        for m in FIELD.finditer(line.split('//')[0]):
            name = m[1]
            if not re.search(r'\b' + name + r'\s*=\s*(?:nullptr|0)\b|clearList\(&\w+->' + name + r'\)', text):
                yield n, name


def defects(text):
    if 'void noteLosses(' in text:
        body = text.split('void noteLosses(', 1)[1].split('\n}', 1)[0]
        if not re.search(r'if\s*\(!::units::alive\(last\)\)\s*continue;[^{}]*anyInList', body):
            yield 'previous ring unit used without owner check'
    if 'void placeMarkers(' in text:
        body = text.split('void placeMarkers(', 1)[1].split('\n}', 1)[0]
        loop = body.split('game::hudSupportManagerSyncCursorIterators')[0]
        if loop.count('.next()') != 1 or not 0 <= loop.find('it.next();') < loop.find('game::eraseUnitMarker('):
            yield 'marker successor'
        if not re.search(r'selectedNode != self->newUnits.head\s*&&\s*node->unit == self->selectedNode->unit', body):
            yield 'empty selection'


def main():
    rings = GUI / 'support_rings/contents.h'
    markers = GUI / 'hud_frame/support_map.h'
    files = {rings, markers}
    for root in (GUI, OWN / 'menu', OWN / 'hud', OWN / 'map'):
        files.update(p for p in root.rglob('*') if p.suffix in ('.h', '.cpp', '.inc')
                     and not any(s.lower().startswith(('gen_', 'generated', 'asm', 'dlss', 'private')) for s in p.parts))
    errors = []
    if 'void noteLosses(' not in rings.read_text(encoding='utf-8') or 'void placeMarkers(' not in markers.read_text(encoding='utf-8'):
        errors.append('support entry point missing')
    candidates = []
    for p in sorted(files):
        text = p.read_text(encoding='utf-8')
        errors.extend(f'{p.name}: {msg}' for msg in defects(text))
        for n, name in retained(text):
            item = f'{p.relative_to(ROOT)}:{n} {name}'
            candidates.append(item)
            if re.search(r'\b(?:static|thread_local)\b', text.splitlines()[n-1]):
                errors.append(item)
    if '--audit' in sys.argv:
        print(*candidates, sep='\n')
    if '--selftest' in sys.argv:
        for p, old, new in [(rings, 'if (!::units::alive(last)) continue;', ''),
                            (markers, 'map->head;) {', 'map->head; it.next()) {'),
                            (markers, 'self->selectedNode != self->newUnits.head && ', '')]:
            if not list(defects(p.read_text(encoding='utf-8').replace(old, new))):
                errors.append('missed plant ' + old)
        for decl in ('static Unit* chosen;', 'struct Map { Ptr32<Unit> focus; };', 'UnitList previous;', 'Ref<Unit> watched;'):
            if not list(retained(decl)):
                errors.append('missed plant ' + decl)
        if list(retained('Unit* chosen;\nself->chosen = nullptr;')):
            errors.append('missed clear')
    print(f'HUD lifetime: {len(files)} files, {len(candidates)} review candidates (--audit), {len(errors)} errors')
    for error in errors:
        print(error)
    return int(bool(errors))


if __name__ == '__main__':
    sys.exit(main())
