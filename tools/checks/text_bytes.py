# text_bytes.py - check: installed Lua text has no UTF-8 multibyte sequences and no U+FFFD (owner 18/12: "we're" showed as "we" + weapon icons).
# The game reads Lua strings one byte per glyph and its font maps bytes 0x80..0x9F to icons, so a curly quote (E2 80 99) shows as "a-circumflex" +
# two icons. Allowed: plain ASCII and single Latin-1 bytes 0xA0..0xFF. A lone 0x80..0x9F byte is reported too (a deliberate icon code must be
# listed in ICON_OK as "relative/path:line").
# 18/12: the game now decodes valid UTF-8 where it widens text (own/text/widen_text.cpp, 4C5E60), so a UTF-8 sequence is only a WARN (exit stays 0);
# a lone 0x80..0x9F byte in the listed tables is still a FAIL. Keep the data fix (install_text_fix.py) until the decode is tested in the game.
#   python -B tools/checks/text_bytes.py [game dir]      exit 0 = clean or only UTF-8 warnings, 1 = failures (printed), 2 = bad usage
# Fix: python -B tools/mod/text_fix/install_text_fix.py install
import os, re, sys
GAME = r'C:\BSP\BSP_Source\out\game'
SKIP_FILES = {'scripts/global/smartweapons.lua', 'scripts/global/commandhelpers.lua'}   # UTF-8 only inside comments / never shown (user 18/12)
ICON_OK = set()
ICON_SCOPE = ('scripts/datatables/', 'shipnames.lua')     # where a lone 0x80..0x9F byte is a bug; elsewhere (luamw_init icon codes, mission object names) it is deliberate
UTF8 = re.compile(rb'[\xC2-\xDF][\x80-\xBF]|[\xE0-\xEF][\x80-\xBF]{2}|[\xF0-\xF4][\x80-\xBF]{3}')
ICON = re.compile(rb'[\x80-\x9F]')

def lua_files(game):
    for root, dirs, files in os.walk(game):
        dirs[:] = [d for d in dirs if not d.startswith('_') and d not in ('models', 'lockit')]
        for f in files:
            if f.lower().endswith('.lua'):
                p = os.path.join(root, f)
                rel = os.path.relpath(p, game).replace('\\', '/')
                if rel not in SKIP_FILES:
                    yield p, rel

def scan(game):
    out = []
    for p, rel in lua_files(game):
        data = open(p, 'rb').read()
        for n, line in enumerate(data.split(b'\n'), 1):
            code = line.split(b'--', 1)[0] if b'--' in line else line      # text after -- is a Lua comment: never shown
            icon = ICON if rel.startswith(ICON_SCOPE) else re.compile(rb'(?!)')
            if UTF8.search(code) or icon.search(code):
                if '%s:%d' % (rel, n) in ICON_OK:
                    continue
                m = icon.search(code) or UTF8.search(code)
                kind = 'FAIL' if icon.search(code) else 'WARN'                  # UTF-8 is decoded by the game now; a lone icon byte in a table is still a bug
                out.append((kind, '%s:%d: bytes %s near "%s"' % (rel, n, m.group().hex(), line[max(0, m.start() - 20):m.end() + 10].decode('latin-1').replace('\r', ''))))
    return out

if __name__ == '__main__':
    game = sys.argv[1] if len(sys.argv) > 1 else GAME
    if not os.path.isdir(game):
        print('no game dir', game); sys.exit(2)
    found = scan(game)
    bad = [m for k, m in found if k == 'FAIL']
    for k, m in found[:60]:
        print(k, ascii(m))
    print('text_bytes: %d failure(s), %d UTF-8 warning(s)' % (len(bad), len(found) - len(bad)))
    sys.exit(1 if bad else 0)
