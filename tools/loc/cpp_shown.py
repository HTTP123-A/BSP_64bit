"""cpp_shown.py - the English texts of our C++ that reach the screen, traced from the calls that draw them (twin of lua_shown.py).

The game draws a text only through a few functions (SINK: a widget's text source, the options page's rows, the narrative list, MissionNarrative of
the scripts). A C++ file that names one of them, or puts a text together for it (playerText, src/shared/player_text.h), is a file with player texts:
every literal in it with a word is a text of the player, unless
  - it stands in a call that is no text (NOT_TEXT: the log, ini keys, names of widgets, files, exe rows), or
  - it is a key of the tables ("ingame.warning_stall"), a path, a file or widget name (NAME).
Files that only hand their texts to such a file (tables, a function that returns the text) are named in SOURCES, with the way they go.
What is left and is still no text of the player is listed one by one in data/loc/hardcoded_allow.tsv with its reason (tools/checks/hardcoded_text.py).

shown(repo) -> [Shown(file, line, text, call)]; playerText formats keep their %1 .. %9: the table is asked for the format.
"""
import os, re

ROOTS = ('src/shared', 'src/x64/clean/own', 'src/game/ui', 'src/game/camera', 'src/game/script', 'src/game/features', 'src/x64/d3d9')
SKIP = re.compile(r'/(generated_[^/]*|lanec[^/]*|exe|auto|auto_lanef|lua64|_retired|tests?|proto|lift)(/|$)')   # machine-made code (the exe's own texts), tests
SOURCES = {'src/x64/clean/own/planes/airgroup.h': 'airgroup.cpp -> menu/airgroup_panel.cpp write()',
           'src/x64/clean/own/planes/airgroup_data.inc': 'names and loadouts of airgroup.h -> the panel',
           'src/x64/clean/own/planes/loadout_text.h': 'the line of a weapon set -> menu/loadout_line.cpp',
           'src/x64/clean/own/planes/loadout_weapons.inc': 'names of the weapons of loadout_text.h',
           'src/x64/clean/own/menu/options/video_model.h': 'labels, help and values -> menu/options/video_page.cpp',
           'src/x64/clean/own/weapons/parts/weapon_line.h': 'xeffects60abd0f_01.cpp -> the narrative list',
           'src/x64/clean/own/weapons/parts/weapon_groups.h': 'names of the missile groups -> the weapon line of the HUD (00648C20)',
           'src/x64/clean/own/weapons/missiles/target_rule.h': 'why a missile was not fired -> missile_flight.cpp MissionNarrative',
           'src/x64/clean/own/weapons/shell_kinds.h': 'kind names -> the artillery line of the HUD'}
NOT_PLAYER = {'src/x64/clean/own/script/binding_text.inc': 'names and error lines of the script functions: the log',
              'src/shared/msl_dryhost.h': 'the comparison of the C++ and Lua missile steps: the log'}
SINK = re.compile(r'setTextSource|TextSetSource|SetRowValueText|BuildSettingsPage|narrativeList::\w+|"MissionNarrative\w*"|\bplayerText\s*\(|\bNarrative\s*\(|'
                  r'"(?:DisplayScores|Countdown|DisplayUnitHP|SetGuiName)"|widget::setText\b')
NOT_TEXT = re.compile(r'^(?:.*[lL]ogf?|glog|log|Trace|\w*TraceWrite|AamFlightLog|AamDep|Record|static_assert|__declspec|Ini(?:Int|Float|String)|\w*ROW|EXE_ROW|MEMBER|ROW|Get|Num|Has|Truthy|Set\w*Nil|\w*PrivateProfile\w*|\w*[nN]ote|Uncomparable|logOnce|logEnd|gui_register|rfind|put\w+|'
                      r'findChild|child|childOf|widget|strcmp|strncmp|_stricmp|stricmp|memcmp|sameName|GetProcAddress|GetModuleHandle\w*|getenv|GetEnvironmentVariable\w*|gstop|'
                      r'_?w?fopen|rep_on|planted|find|getglobal|getfield|setfield|Effect|sscanf_s|sscanf|is|isStructName|parse|stop|fail|kText\w*)$')
KEY = re.compile(r'^[\^.]*[A-Za-z0-9_]+\.[A-Za-z0-9_]+$')
NAME = re.compile(r'\.(?:h|hpp|inl|inc|cpp|lua|tga|dds|ini|txt|tsv|cfg|exe|dll|log|bin)$|^\S*[A-Za-z]\S*[\\/]\w+[\\/]|_(?:Text|Icon|Group|plate|Button|Frame|Meter|Bar)$|^\w+_\w+$')
TOK = re.compile(r'//[^\n]*|/\*.*?\*/|#[ \t]*(?:include|error|pragma)[^\n]*|R"(\w*)\((.*?)\)\1"|(?:u8|L|u)?"((?:[^"\\\n]|\\.)*)"|\'(?:[^\'\\\n]|\\.)+\'|([A-Za-z_]\w*)|\n|\S', re.S)
ESCAPE = re.compile(r'\\(x[0-9a-fA-F]+|[0-7]{1,3}|.)', re.S)
ESC = {'n': '\n', 't': '\t', 'r': '\r', '"': '"', "'": "'", '\\': '\\'}


class Shown:
    __slots__ = ('file', 'line', 'text', 'call')

    def __init__(self, file, line, text, call):
        self.file, self.line, self.text, self.call = file, line, text, call


def unescape(t):
    return ESCAPE.sub(lambda m: chr(int(m.group(1)[1:], 16) & 255) if m.group(1)[0] == 'x' and len(m.group(1)) > 1 else
                      chr(int(m.group(1), 8) & 255) if m.group(1)[0].isdigit() else ESC.get(m.group(1), m.group(1)), t)


def literals(source):
    """[(line, text, names of the calls around it, innermost last)]; adjacent literals are one text, as in C++"""
    out, stack, line, prev, joined = [], [], 1, '', False
    for m in TOK.finditer(source):
        t = m.group(0)
        if t == '\n':
            line += 1
            continue
        if t.startswith(('//', '/*', '#')) and len(t) > 1:
            line += t.count('\n')
            continue
        body = m.group(3) if m.group(3) is not None else m.group(2)
        if body is not None:
            text = unescape(body) if m.group(3) is not None else body
            if joined:
                out[-1] = (out[-1][0], out[-1][1] + text, out[-1][2])
            else:
                out.append((line, text, [s for s in stack if s]))
            line += t.count('\n')
            joined, prev = True, '"'
            continue
        joined = False
        if t == '(':
            stack.append(prev if re.match(r'\w', prev) else '')
        elif t == '{':
            stack.append('')
        elif t in ')}' and stack:
            stack.pop()
        prev = t
    return out


# parts of a table that are no text of the player, by their place in the row: {file: [(pattern, what it is)]}
CLASS_NAME = 'the name of a class of ship or plane (Lexington 1944, F6F Hellcat): the same in every language, as in the game\'s unit cards'
STRUCTURE = {
    'src/x64/clean/own/menu/options/video_model.h': [
        (r'\{"[a-z_0-9]+\.[a-z_0-9]+",\s*"[^"]*"\}|"[a-z_0-9]+\.[a-z_0-9]+",\s*"[^"]*"', 'ini key and value'),
        (r'\{"[a-z_0-9]+"(?=,\s*k(?:Graphics|Realism|Sea)\b)|itemById\("\w+"\)|strcmp\(item\.id, "\w+"\)', 'id of a row'),
        (r'for \(const char\* cut : \{[^}]*\}', 'maker names cut from the card\'s name')],
    'src/x64/clean/own/planes/airgroup_data.inc': [
        (r'AIRGROUP_CARRIER\(\d+, "\w+", "[^"]*"', 'preset family (a key); ' + CLASS_NAME), (r'AIRGROUP_PLANE\(\d+, \w+, "[^"]*"', CLASS_NAME)],
    'src/x64/clean/own/planes/airgroup.h': [(r'\{"\w+",\s*\{\{', 'preset family (a key)'), (r'AIRGROUP_PLANTED\("\w+"\)|\bplanted\("\w+"\)', 'plant of the test')],
    'src/x64/clean/own/planes/loadout_weapons.inc': [(r'LOADOUT_SHOT\(("(?:[^"\\]|\\.)*")(?=, ")', 'the Name of a row of the game\'s Bullets table')],
    'src/x64/clean/own/weapons/parts/weapon_groups.h': [(r'\{WeaponGroup::\w+, "\w+"', 'role name of the scripts (GetPlayerActWeapon)'),
                                                        (r'kScriptParts\[\] = \{[^}]*\}', 'DeviceClass names, compared with textIs()')],
}
# files whose single words are texts too ("ready", "Off"); elsewhere one word alone is a name of the code ("previousTarget") unless a DRAW call has it
WORDS = {'src/x64/clean/own/planes/airgroup.cpp', 'src/x64/clean/own/menu/options/video_page.cpp', 'src/x64/clean/own/menu/hud_readouts.cpp'} | set(SOURCES)
DRAW = re.compile(r'^(?:playerText|guestText|write|say\w*|Narrative|pushstring|slotLine|string|because|OwnedString|SetRowValueText)$')


def is_text(t):
    if not re.search(r'[A-Za-z]{2}', re.sub(r'%\d', '', t)):
        return False
    # a name of a file or widget has no blank in it: "F5/F6/F7 preset  F8 launch all" was taken for a path and stayed English in every language
    return not KEY.match(t) and (re.search(r'\s', t) is not None or not NAME.search(t))


def of_file(rel, source):
    if rel not in SOURCES and not SINK.search(source):
        return []
    if rel in NOT_PLAYER:
        return []
    for pattern, _ in STRUCTURE.get(rel, ()):
        source = re.sub(pattern, lambda m: re.sub(r'"[^"]*"', '""', m.group(0)), source)
    source = re.sub(r'\b(mission_end::Registered \w+)\("[^"]*"', r'\1(""', source)          # own/shared/mission_end.h: the name of the entry, only in the log
    out = []
    for line, text, calls in literals(source):
        if any(NOT_TEXT.match(c) for c in calls) or not is_text(text):
            continue
        if rel not in WORDS and re.fullmatch(r'\w+', text) and not (calls and DRAW.match(calls[-1])):
            continue
        for part in text.split('|'):                                        # the game's list of texts; ^ = in capitals: the lookup is without it
            if is_text(part):
                out.append(Shown(rel, line, part.lstrip('^'), calls[-1] if calls else ''))
    return out


def sources(repo):
    """{relative path: text} of the C++ files that can hold a player text"""
    out = {}
    for root in ROOTS:
        for folder, dirs, names in os.walk(os.path.join(repo, root)):
            rel = os.path.relpath(folder, repo).replace('\\', '/')
            dirs[:] = [d for d in dirs if not SKIP.search('/' + rel + '/' + d + '/')]
            for n in names:
                if n.endswith(('.cpp', '.h', '.inl', '.inc', '.hpp')) and n != 'addresses.h' and '_calls' not in n and '_types' not in n:
                    p = rel + '/' + n
                    with open(os.path.join(folder, n), encoding='utf-8', errors='replace') as f:
                        s = f.read()
                    if p in SOURCES or SINK.search(s):
                        out[p] = s
    return out


def shown(repo, files=None):
    out = []
    for rel, s in sorted((files if files is not None else sources(repo)).items()):
        out += of_file(rel, s)
    return out


if __name__ == '__main__':
    import sys
    sys.stdout.reconfigure(encoding='utf-8')
    for x in shown(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))):
        print('%s:%d [%s] %r' % (x.file, x.line, x.call, x.text))
