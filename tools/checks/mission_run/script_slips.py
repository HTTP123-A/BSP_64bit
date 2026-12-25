r"""script_slips.py - slips of the pen in the mission scripts that Lua takes without a word (24.12, task mislogic). Only code that is called somewhere.
  python -B script_slips.py [OVERLAY ..] GAME
  S1 a field Mission.x is used that nothing ever sets (Mission.Kinguasa: the cruiser was never found, the function stopped)
  S2 "not a == b": always false, "not" binds first (none of the ships was told to keep clear of the land)
  S3 an order used as a question: "if not luaObj_Completed(..)" completes the objective (JM13: landing ships "taken out" at 3 km); luaObj_GetSuccess asks
  S4 a number with a comma: "x = 0,5" is 0 (siege08: damage to the headquarters cost nothing)
  S5 waiting for less health than SetInvincible lets a unit lose: never true (ESMP03: could not be won)
  S6 the same unit put into one list twice in a row of inserts (USDA: "Troop1" twice, "Troop2" never: lost with a transport afloat)
  S7 a listener waits for a weapon by a name no hit ever carries: PLANEGUN and BOMBPLATFORM are devices, ARTILLERY becomes LIGHT-, MEDIUM- or HEAVYARTILLERY (JM06: silent for shells)
KNOWN: looked at and left, with the reason."""
import collections, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mission_run as X

KNOWN = {
    ('prcp_11_patrol.lua', 'S3', 'luaObj_Completed'): 'the first of the two endings, which the script never chooses (the other one is mended in mislogic_edits.txt)',
    ('prcp_11_patrol.lua', 'S1', 'SkillLevel'): 'these squadrons get the crew of their class, a matter of balance',
    ('us_southpac.lua', 'S1', 'HornetShips'): 'the last line of the step: only the choice of the first ship is left to the player',
    ('06_sibuyan_dash.lua', 'S6', 'Mission.DDs Urakaze'): 'a list to pick one destroyer at random from',
    ('ijn_13_yorktown.lua', 'S6', 'Mission.Bonk Balt2'): 'a list to pick one target at random from',
    ('us_osumi.lua', 'S6', 'Mission.Forts Capture Post 04'): 'only asked whether all are gone',
    ('islandcapture01.lua', 'S6', '*'): 'a boat looks for the nearest shipyard, twice the same one changes nothing',
    ('islandcapture14.lua', 'S6', '*'): 'a boat looks for the nearest shipyard, twice the same one changes nothing',
    ('bsm_04_vengance_at_luzon.lua', 'S1', 'AttackePhase'): 'one line of dialogue that never comes',
    ('usn_12_indochina.lua', 'S1', 'B29Group'): 'the function is started only by a line that is commented out',
    ('usn_05_guadalcanal_1st_battle.lua', 'S1', 'JapDestroyers'): 'the hunt for the Hiei takes the other branch',
    ('usn_05_guadalcanal_1st_battle.lua', 'S1', 'JapCruisers'): 'the hunt for the Hiei takes the other branch',
    ('chg_1_monster.lua', 'S2', 'Mission.WaveLimit'): 'the wave limit of the challenge is not used',
    ('prcpjm12.lua', 'S2', 'Mission.Difficulty'): 'planes left over from the last phase fly on; nothing counts them',
    ('ijn_24_def_gaud.lua', 'S2', 'unit.Name'): 'the cruisers begin with less damage than meant, a matter of balance',
    ('competitive11.lua', 'S2', 'unit.Class.Type'): 'the height of an attack',
    ('competitive03.lua', 'S1', 'SpawnPoint'): 'a plane for the last picture starts at its place in the scene',
    ('09_samar.lua', 'S7', 'Kamikaze'): 'written in small letters; when the film is over the script calls the same function itself',
    ('jm06.lua', 'S7', 'ARTILLERY'): 'mislogic leaves it, the layer after it (waitfor) cures it; there the case jm06_hospital_shells fails without the cure',
    ('*', 'S1', 'Dialogues'): 'these scripts have no dialogue, nobody calls the function',
    ('*', 'S1', 'Digit4'): 'the start value of a score line, set before it is shown',
    ('*', 'S1', 'Phase'): 'sea ranges: a branch for the planes of the air ranges',
    ('*', 'S1', 'IC4v4'): 'the menu does not offer 4 against 4 on these maps',
    ('chg_3_hunt.lua', 'S1', 'Dialogues'): 'the mission has no dialogue',
    ('us_southpac.lua', 'S1', 'SelUnit'): 'asked for with "and" before it is used',
    ('competitive04.lua', 'S1', '*'): 'the counters of an older rule; the function is not started',
    ('competitive07.lua', 'S1', 'EscapePoint'): 'only with the Yorktown sunk, inside "if the Yorktown is afloat"',
    ('competitive09.lua', 'S1', '*'): 'torpedo boats of an older rule; the functions are not started',
    ('escort01.lua', 'S2', '*'): 'the destroyers get their route where they are made',
    ('escort03.lua', 'S1', 'Players'): 'always the branch with four bombers',
    ('escort05.lua', 'S1', 'Event6'): 'there are five events',
    ('escort08.lua', 'S1', 'AkagiHPPercent'): 'the start value of a score line',
    ('islandcapture04.lua', 'S1', 'CP8'): 'a nil at the end of a list',
    ('islandcapture04.lua', 'S1', 'CP9'): 'a nil at the end of a list',
    ('siege05.lua', 'S1', 'ResourceJapDestroyer'): 'nobody pays for a destroyer',
    ('siege08.lua', 'S1', '*'): 'the fortresses cost nothing, the lines that would ask are commented out',
    ('siege905.lua', 'S1', 'CVSpawnPositions'): 'luaCheckForts ends the match earlier in the same step',
}
SET = re.compile(r'\b(?:Mission|this|MissionGlobals)\.(\w+)\s*(?:=(?!=)|,[^=\n]*=(?!=))'); QUOTED = re.compile(r'\b(?:Mission|this)\[?["\'](\w+)["\']\]?')
HEARD = set('NONE BULLET MACHINEGUN AAMACHINEGUN LIGHTARTILLERY MEDIUMARTILLERY HEAVYARTILLERY EXTRAPOLATED BOMB TORPEDO DEPTHCHARGE DUMMYTARGET DUMMYKAMIKAZEPLANE DUMMYSUBMARINE PARATROOPER FLAK KAMIKAZE ROCKET WATERMINE MISSILE'.split())   # the table of the engine (0xE08E58) and our own
START = {'luaStageInit', 'luaStageInitMulti', 'luaPrecacheUnits', 'luaEngineMovieInit'}


def clean(t):
    """without comments, the line numbers stay"""
    t = re.sub(r'--\[\[.*?\]\]', lambda m: '\n' * m[0].count('\n'), t.replace('\r', ''), flags=re.S); return re.sub(r'--[^\n]*', '', t)


def live(lines):
    """for each line: is the function it stands in called from code that is itself called"""
    fn, now = [], None
    for l in lines:
        m = re.match(r'function (\w+)', l); now = m[1] if m else now; fn.append(now)
    dead = set()
    while True:
        words = collections.Counter(re.findall(r'\w+', '\n'.join(l for l, f in zip(lines, fn) if f not in dead)))
        new = {f for f in set(fn) if f and f not in dead and f not in START and words[f] < 2}
        if not new: return [f not in dead for f in fn]
        dead |= new


def slips(text, shared=frozenset()):
    """[(rule, word, line, text)]"""
    t = clean(text); lines = t.split('\n'); alive = live(lines); out = []
    have = set(SET.findall(t)) | set(QUOTED.findall(t)) | set(re.findall(r'\["?(\w+)"?\]\s*=', t)) | set(re.findall(r'(?m)(?:^|[{,])\s*(\w+)\s*=(?!=)', t)) | set(shared) | {'Debug'}
    have |= {w for line in re.findall(r'(?m)^\s*((?:Mission\.\w+\s*,\s*)+Mission\.\w+)\s*=(?!=)', t) for w in re.findall(r'Mission\.(\w+)', line)}      # A, B = 1, 2
    if re.search(r'Mission\[[^"\']', t): have |= set(re.findall(r'"(\w+)"', t))
    floors = collections.defaultdict(list)
    for i, l in enumerate(lines):
        for who, v in re.findall(r'SetInvincible\(\s*(Mission\.\w+)\s*,\s*(0?\.\d+)\s*\)', l):
            if alive[i]: floors[who].append(float(v))
    for i, l in enumerate(lines):
        if not alive[i] or 'AddWatch' in l: continue
        s = l.strip()[:110]
        if 'luaObj_Add(' not in l:                                                                                     # in a list of targets a nil is only left out
            for m in re.finditer(r'\bMission\.(\w+)', l):
                asked = re.search(r'\b(?:if|elseif|and|or|not|while)[\s(]*$', l[:m.start()]) and re.match(r'\s*(?:\)|then\b|and\b|or\b|do\b)', l[m.end():])      # "if Mission.x then": nil is an answer
                if m[1] not in have and not asked: out.append(('S1', m[1], i + 1, s))
        for m in re.finditer(r'\bnot\s+([\w.]+(?:\[[^\]]*\])?)\s*==\s*(\S+)', l):
            if m[2] != 'true': out.append(('S2', m[1], i + 1, s))                                                    # "not a == true" comes out right for true and nil
        for m in re.finditer(r'\b(?:if|elseif|while|and|or|not)\s+(?:not\s+)?(luaObj_(?:Completed|Failed|Add))\s*\(', l): out.append(('S3', m[1], i + 1, s))
        m = re.match(r'\s*([\w.]+)\s*=\s*\d+,\d+\s*$', l)
        if m: out.append(('S4', m[1], i + 1, s))
        for m in re.finditer(r'\battackType"?\]?\s*=\s*\{([^}]*)\}', l): out += [('S7', w, i + 1, s) for w in re.findall(r'"(\w+)"', m[1]) if w not in HEARD]
        for who, v in re.findall(r'GetHpPercentage\(\s*(Mission\.\w+)\s*\)\s*<\s*(0?\.\d+)', l):
            if floors.get(who) and min(floors[who]) >= float(v): out.append(('S5', who, i + 1, s))
    seen, now = {}, None
    for i, l in enumerate(lines):
        if re.match(r'function ', l) or re.search(r'=\s*\{\s*\}|\belse', l): seen = {}
        m = re.match(r'\s*table\.insert\((Mission\.\w+),\s*(FindEntity|luaFindHidden|GenerateObject)\("([^"]+)"\)\)', l)
        if m and alive[i]:
            if m[0].strip() in seen and m[2] != 'GenerateObject': out.append(('S6', m[1] + ' ' + m[3], i + 1, l.strip()[:110]))
            seen[m[0].strip()] = i
    return out


def check(game):
    rels = sorted({m['script'] if m.get('script') else game.script(X.mk.parse_scene(m['scene'], game.data.text(m['scene']))) for m in game.missions() + game.multi() if m['scene'] in game.data.files} - {None})
    shared = {w for r in game.data.files if r.startswith('scripts/global/') and r.endswith('.lua') for f in (SET, QUOTED) for w in f.findall(clean(game.data.text(r)))}
    out = collections.OrderedDict()
    for rel in rels:
        for rule, word, line, text in slips(game.data.text(rel), shared): out.setdefault((rel, rule, word), []).append((line, text))
    return rels, out


def main(dirs):
    rels, got = check(X.Game(dirs[:-1], dirs[-1])); bad = {k: v for k, v in got.items() if not any((f, k[1], w) in KNOWN for f in (k[0].split('/')[-1], '*') for w in (k[2], '*'))}
    for (rel, rule, word), at in bad.items(): print('FAIL %s %s:%s %s: %s' % (rule, rel, ','.join(str(n) for n, _ in at[:5]), word, at[0][1]))
    print('script_slips: %s (%d scripts, %d slips, %d known)' % ('FAIL' if bad else 'PASS', len(rels), len(bad), len(got) - len(bad))); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]) if len(sys.argv) > 1 else __doc__)
