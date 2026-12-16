# inputs_check.py - the input action numbers of tables\Inputs.lua (assets) are each used once, and the actions our C++ reads exist there.
#   python -B tools/build/inputs_check.py [Inputs.lua]      (player.py runs it in the step "names")
# Fails when: two IC_/MP_ names share a number (outside comments), or a C++ line "= N;  // Inputs.lua IC_NAME" in src/x64/clean/own does not
# match a line "IC_NAME = N" or has no row [IC_NAME] (then the key is bound to nothing). Background: IC_PICK_TARGET was 278 = IC_SM_CHANGE_WEAPON (17/12).
import os, re, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OWN = os.path.join(REPO, 'src', 'x64', 'clean', 'own')
def inputs_file():
    if len(sys.argv) > 1: return sys.argv[1]
    for a in (os.environ.get('BSP_ASSETS'), os.path.join(REPO, 'assets'), r'C:\BSP\BSP_Source\assets'):
        if a and os.path.exists(os.path.join(a, 'tables', 'Inputs.lua')): return os.path.join(a, 'tables', 'Inputs.lua')
    sys.exit('inputs_check: tables\\Inputs.lua not found (set BSP_ASSETS)')
def code(text):                                                              # Lua without comments
    text = re.sub(r'--\[(=*)\[.*?\]\1\]', '', text, flags=re.S)
    return re.sub(r'--[^\n]*', '', text)
def main():
    path = inputs_file(); lua = code(open(path, encoding='latin1').read())
    names = {}; by_number = {}
    for name, number in re.findall(r'^[ \t]*((?:IC|MP)_\w+)[ \t]*=[ \t]*(\d+)', lua, re.M):
        names[name] = int(number); by_number.setdefault(int(number), []).append(name)
    errors = ['%d used by %s' % (n, ', '.join(v)) for n, v in sorted(by_number.items()) if len(v) > 1]
    rows = set(re.findall(r'\[\s*((?:IC|MP)_\w+)\s*\]\s*=', lua))
    ours = 0
    for root, _, files in os.walk(OWN):
        for f in files:
            if not f.endswith(('.h', '.cpp')): continue
            p = os.path.join(root, f)
            for number, name in re.findall(r'=\s*(\d+)\s*;\s*//\s*Inputs\.lua\s+((?:IC|MP)_\w+)', open(p, encoding='utf-8', errors='replace').read()):
                ours += 1; rel = os.path.relpath(p, REPO)
                if names.get(name) != int(number): errors.append('%s: %s = %s, Inputs.lua has %s' % (rel, name, number, names.get(name, 'no such name')))
                elif name not in rows: errors.append('%s: %s has no row [%s] in Inputs.lua (no key)' % (rel, name, name))
    if errors: sys.exit('inputs_check: %s\n  ' % path + '\n  '.join(errors))
    print('inputs_check: %d actions, numbers unique, %d of ours match (%s)' % (len(names), ours, path))
if __name__ == '__main__':
    main()
