"""loctext_patch.py - the Lua texts that are put together at run time ("FC 2/2 - NO CHANNEL"), as format and values, so that every language can say them.

The game looks a whole text up; one with a name or a number in it is in no table and stayed English. luaLocText("FC %1/%2 - NO CHANNEL", used, limit)
hands the format and the values over apart: the same bytes as text::playerText of the C++ (src/shared/player_text.h: format \\2 value \\2 value, a '|' in
a value as \\3); own/menu/localization_resolve_key.cpp looks the format up and puts the values in. A text made of whole parts with '|' between
("Allied carriers sunk:| " .. n) needs none of this: the game looks every part up by itself.

It also takes out two messages a mission's author left for himself ("Trash" just before "mission failed" of PRCP 11, "hello new mission" at the start of two missions that are in no menu):
REMOVED stands in the place of the call, and such a file gets no function.

EDITS = file -> [(the line's expression as it stands, the new one)]; each must be there as often as it says (another layer changed the line: stop and look).
Every file with a luaLocText gets the function at its top (no order of loading to depend on). A step of the data stage after samfx (the last writer of
smartweapons.lua) and before loc, which reads the formats from the scripts:
  python -B loctext_patch.py apply --stage STAGE [--game GAME]     patches STAGE/overlay in place (a file only the game has is copied there first)
  python -B loctext_patch.py check --stage STAGE [--plant]         every edit is in, none of the old expressions is left; plants: an edit undone, no function, an author's message back
"""
import argparse, os, sys

GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
MARK = '-- loctext_patch.py: '
FUNCTION = '''%sa text with values, as src/shared/player_text.h makes it (the format is looked up in the language's table, then the values go in)
function luaLocText(format, a, b, c, d, e)
	local text = format
	local function add(value)
		if value ~= nil then text = text .. "\\2" .. string.gsub(tostring(value), "|", "\\3") end
	end
	add(a) add(b) add(c) add(d) add(e)
	return text
end
''' % MARK
SW = 'scripts/global/smartweapons.lua'
JM16 = [('"Carriers remaining: "..tostring(Mission.CVAlive)', 'luaLocText("Carriers remaining: %1", Mission.CVAlive)'),
        ('"Landing ships remaining: "..tostring(Mission.LandShipsAlive)', 'luaLocText("Landing ships remaining: %1", Mission.LandShipsAlive)')]
REMOVED = MARK + "an author's test message stood here"
EDITS = {
    SW: [
        ('MissionNarrative("FC " .. tostring(used) .. "/" .. tostring(limit) .. " - NO CHANNEL")', 'MissionNarrative(luaLocText("FC %1/%2 - NO CHANNEL", used, limit))'),
        ('pcall(MissionNarrativeUrgent, "AAM " .. text)) then MissionNarrative("AAM " .. text) end', 'pcall(MissionNarrativeUrgent, text)) then MissionNarrative(text) end'),
        ('luaAamSay(spec.name .. " STANDBY - SHIFT TO AIM")', 'luaAamSay(luaLocText("AAM %1 STANDBY - SHIFT TO AIM", spec.name))'),
        ('luaAamSay(spec.name .. " " .. status)', 'luaAamSay(luaLocText("AAM %1 %2", spec.name, status))'),
        ('MissionNarrative(spec.name .. " - NO LOCK")', 'MissionNarrative(luaLocText("%1 - NO LOCK", spec.name))'),
        ('MissionNarrative(spec.name .. " TARGET LOST")', 'MissionNarrative(luaLocText("%1 TARGET LOST", spec.name))'),
        ('MissionNarrative(spec.name .. " MISS")', 'MissionNarrative(luaLocText("%1 MISS", spec.name))'),
        ('MissionNarrative(spec.name .. " HIT")', 'MissionNarrative(luaLocText("%1 HIT", spec.name))'),
        ('text = name .. " - NO MISSILES"', 'text = luaLocText("%1 - NO MISSILES", name)'),
        ('text = name .. " x" .. n .. ": " .. tostring(target.Name) .. " " .. km .. " km - CLICK TO RELEASE"',
         'text = luaLocText("%1 x%2: %3 %4 km - CLICK TO RELEASE", name, n, target.Name, km)'),
        ('text = name .. " x" .. n .. " - SELECT A SHIP TARGET"', 'text = luaLocText("%1 x%2 - SELECT A SHIP TARGET", name, n)')],
    'scripts/missions/cotp-ijn/jm16.lua': JM16,
    'scripts/missions/cotp-ijn/prcpijn/jm16.lua': JM16,
    'scripts/missions/ijn/esmp/05_philippine_sea.lua': [('"Carriers lost: "..tostring(totalcv-alivecv)', 'luaLocText("Carriers lost: %1", totalcv-alivecv)')],
    'scripts/missions/ijn/esmp/06_sibuyan_dash.lua': [('"Ships lost: "..tostring(Mission.FleetShipsSunk)', 'luaLocText("Ships lost: %1", Mission.FleetShipsSunk)')],
}
TRASH = [('MissionNarrative("Trash")', REMOVED)]
HELLO = [('MissionNarrative("hello new mission")', REMOVED)]
PRCP11 = 'scripts/missions/cotp-usn/prcpus/prcp_11_patrol.lua'            # the one a player can see; the others are in no row of missiontree.lua
EDITS.update({PRCP11: TRASH, 'scripts/missions/cotp-usn/prcpus/usn_11_protecting_iowa.lua': TRASH, 'scripts/missions/cotp-usn/usn_11_protecting_iowa.lua': TRASH,
              'scripts/missions/ijn/ijn_25_def_port.lua': HELLO, 'scripts/missions/traininggrounds/grounds.lua': HELLO})


def calls(rel):
    """does a text of this file go through luaLocText (else it only loses a message)"""
    return any('luaLocText(' in new for _, new in EDITS[rel])


def patch(rel, text):
    """the file with its edits; SystemExit when a line is not as expected. A patched file comes back as it is"""
    if MARK in text:
        return text
    nl = '\r\n' if '\r\n' in text else '\n'
    for old, new in EDITS[rel]:
        n = text.count(old)
        if not n:
            sys.exit('loctext_patch: %s: not there: %s' % (rel, old))
        text = text.replace(old, new)
    return FUNCTION.replace('\n', nl) + text if calls(rel) else text


def problems(rel, text):
    out = [] if text.count('function luaLocText(') == calls(rel) else ['%s: luaLocText is not defined once where it is used' % rel]
    for old, new in EDITS[rel]:
        if old in text or new not in text:
            out.append('%s: %s: %s' % (rel, "an author's test message is shown" if new == REMOVED else 'a text is put together without luaLocText', old))
    return out


def read(p):
    return open(p, 'rb').read().decode('latin-1')


def find(stage, game, rel):
    """the path of a script of the stage, else of the game (Windows and Linux: the case of the names can differ)"""
    for root in (os.path.join(stage, 'overlay'), game):
        p = root
        for part in rel.split('/'):
            names = {n.lower(): n for n in os.listdir(p)} if os.path.isdir(p) else {}
            p = os.path.join(p, names.get(part.lower(), part))
        if os.path.isfile(p):
            return p
    sys.exit('loctext_patch: no %s in the stage or the game' % rel)


def apply(stage, game):
    rows = os.path.join(stage, 'files.tsv')
    lines = open(rows, encoding='utf-8').read().split('\n') if os.path.isfile(rows) else []
    for rel in EDITS:
        src = find(stage, game, rel)
        inside = os.path.normcase(os.path.abspath(src)).startswith(os.path.normcase(os.path.abspath(stage)))
        to = src if inside else os.path.join(stage, 'overlay', os.path.relpath(src, game))          # the game's own spelling: on Linux COTP-IJN and cotp-ijn are two folders
        os.makedirs(os.path.dirname(to), exist_ok=True)
        text = patch(rel, read(src))
        with open(to, 'wb') as f:
            f.write(text.encode('latin-1'))
        k = next((i for i, l in enumerate(lines) if l.split('\t')[0].lower() == rel), None)
        if k is None:
            if lines:
                width = len(lines[0].split('\t'))
                lines.insert(len(lines) - (lines[-1] == ''), '\t'.join(([rel, 'loctext', 'True'] + [''] * width)[:width]))      # the game has the file: replaced
        elif 'loctext' not in lines[k].split('\t')[1].split('+'):
            c = lines[k].split('\t')
            c[1] += '+loctext'
            lines[k] = '\t'.join(c)
        print('loctext: %s: %d edits' % (rel, len(EDITS[rel])))
    if lines:
        with open(rows, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(lines))


def check(stage, plant):
    texts = {rel: read(find(stage, stage, rel)) for rel in EDITS}
    bad = [b for rel, t in texts.items() for b in problems(rel, t)]
    for b in bad:
        print('FAIL', b)
    if bad:
        return 1
    print('loctext: %d texts of %d files go through luaLocText or are taken out' % (sum(map(len, EDITS.values())), len(EDITS)))
    if plant:
        old, new = EDITS[SW][0]
        for name, rel, t in (('edit_undone', SW, texts[SW].replace(new, old)), ('no_function', SW, texts[SW].replace('function luaLocText(', 'function luaOther(')),
                             ('message_back', PRCP11, texts[PRCP11].replace(REMOVED, EDITS[PRCP11][0][0]))):
            caught = problems(rel, t)
            print('  plant %-12s %s' % (name, 'caught' if caught else 'NOT CAUGHT'))
            if not caught:
                return 1
    return 0


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('what', choices=('apply', 'check'))
    ap.add_argument('--stage', required=True)
    ap.add_argument('--game', default=GAME)
    ap.add_argument('--plant', action='store_true')
    a = ap.parse_args()
    if a.what == 'apply':
        apply(a.stage, a.game)
    sys.exit(check(a.stage, a.plant))
