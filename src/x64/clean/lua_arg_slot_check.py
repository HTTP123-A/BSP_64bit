#!/usr/bin/env python3
# lua_arg_slot_check.py - a LuaObject the game hands over BY VALUE must be built in the argument slot of the call (OnGameStack + *_placed),
# never in a C++ local whose five words are then copied onto the game's stack.
# Why: the engine lists every LuaObject by its ADDRESS in the slot list of its Lua stack place (B66FA0 / B66DE0). The called function
# (MSVC x86: the callee destroys a by-value argument) takes the copy out of the list, which is not in it; the local stays listed after its
# frame is gone. The next slot shift writes into dead stack memory -> USN06 on Linux (23.12): StationaryClass_ReadLuaFields (851580)
# copied the class table into a local, LuaReader_Construct got its 5 words; the tree props of USN06 faulted in B66DE0 a few calls later.
# Windows had the same stale entry; its dead stack held harmless values (luck, not a fix).
#   python lua_arg_slot_check.py [ROOT]        -> "LUA ARG SLOT OK: N files" or one line per finding + "LUA ARG SLOT FAIL: N"
#   python lua_arg_slot_check.py [ROOT] --plant -> a planted by-value call must be caught: "LUA ARG SLOT PLANT CAUGHT"
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
# functions whose LuaObject result goes into the object behind their pointer argument (their out-parameter is a LuaObject)
PRODUCERS = ('LuaObject_CopyConstruct', 'LuaObject_GetByName', 'LuaObject_GetByNativeString', 'LuaStateOwner_GetGlobals',
             'SEntity_GetSavedEntityLuaData', 'LuaObject_GetByIndex', 'LuaObject_GetMetaTable')
# game functions that take a LuaObject by value (their by-value form must not be called; use the _placed form)
TAKES_BY_VALUE = ('LuaReader_Construct', 'SpawnRequest_ReadExcludeRadius')

SPREAD = re.compile(r'\b([A-Za-z_]\w*)\.(\w+), \1\.(\w+), \1\.(\w+), \1\.(\w+), \1\.(\w+)\s*\)')
CALL = re.compile(r'\bexe::(\w+)\(')
PLANT = '''
void planted(Object_9* self) {
    Object_9 local{};
    exe::SEntity_GetSavedEntityLuaData(self, &local);
    exe::Planted_TakesLuaObject(self, local.field_0, local.field_4, local.field_8, local.field_C, local.field_10);
}
'''

def functions(text):
    """(name line, body) of every top-level function body: a line ending in '{' at column 0 up to the '}' at column 0"""
    out, start = [], None
    lines = text.split('\n')
    for i, l in enumerate(lines):
        if start is None and l.endswith('{') and l[:1] not in ' \t#/}' and '(' in l: start = i
        elif start is not None and l.startswith('}'):
            out.append((start + 1, '\n'.join(lines[start:i + 1]))); start = None
    return out

def scan(path, text):
    found = []
    for first, body in functions(text):
        lua = set(re.findall(r'\bLuaObject (\w+)\{\}', body))
        for p in PRODUCERS:
            lua |= set(re.findall(r'\bexe::%s\([^;]*?&(\w+)\s*[,)]' % p, body))
        for k, line in enumerate(body.split('\n')):
            for m in SPREAD.finditer(line):
                var, fields = m.group(1), set(m.groups()[1:])
                callee = [c for c in CALL.findall(line[:m.start()])]
                callee = callee[-1] if callee else '?'
                if var in lua or {'kind', 'tracked'} <= fields or callee in TAKES_BY_VALUE:
                    found.append('%s:%d: %s gets the 5 words of LuaObject %s (by value, a copy): build it with OnGameStack and call %s_placed'
                                 % (path, first + k, callee, var, callee))
    return found

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    root = args[0] if args else os.path.join(HERE, 'own')
    found, n = [], 0
    for d, _, files in os.walk(root):
        for f in sorted(files):
            if f.endswith('.cpp'):
                p = os.path.join(d, f); n += 1
                found += scan(os.path.relpath(p, root), open(p, encoding='utf-8', errors='replace').read())
    if '--plant' in sys.argv:
        caught = scan('plant.cpp', PLANT)
        print('LUA ARG SLOT PLANT CAUGHT' if caught else 'LUA ARG SLOT PLANT MISSED'); return 0 if caught else 1
    for f in found: print(f)
    print('LUA ARG SLOT %s: %d files%s' % ('OK' if not found else 'FAIL', n, '' if not found else ', %d by-value LuaObject call(s)' % len(found)))
    return 1 if found else 0

if __name__ == '__main__':
    sys.exit(main())
