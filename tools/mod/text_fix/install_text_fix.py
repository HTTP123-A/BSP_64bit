# install_text_fix.py - TEXTFIX_1218: UTF-8 punctuation in Lua text -> bytes the game font can draw (owner 18/12: "we're" showed as "we" + gun icons).
# The community mod's missiontree.lua has curly quotes (E2 80 99), en/em dashes and a few U+FFFD; the game draws one byte per glyph and its font
# maps 0x80..0x9F to weapon/ammo icons. Not our re-encoding (the original mod has the same bytes). Fixed in the data:
#   ' " quotes -> ASCII apostrophe (a double quote would end the Lua string)   dash -> "-"   ellipsis -> "..."   U+FFFD between letters -> "'"   letters in Latin-1 -> the single Latin-1 byte
#   other letters (o-macron ...) -> ASCII base letter
# Not touched: scripts/global/smartweapons.lua, commandhelpers.lua (comments only), boot.ini, lockit.
#   python -B tools/mod/text_fix/install_text_fix.py status|install|uninstall    install/uninstall only when playing.py exits 1 (game closed)
# Backup: _backup_KK_original\pre_TEXTFIX_20261218 (every file as it was, relative path kept). Files are written r+b + truncate.
# A source fix (decode UTF-8 where the exe widens strings, 4C5E60 / A3A0C0 ...) was looked at and not done: the widen loop is exe code, not ported.
import os, re, shutil, subprocess, sys, unicodedata
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'checks'))
import text_bytes
GAME = r'C:\BSP\BSP_Source\out\game'
BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_TEXTFIX_20261218'
PLAYING = r'C:\BSP\Battlestation Pacifics\MOD\tools\autotest\helpers\playing.py'
FIXED = {'\u2018': "'", '\u2019': "'", '\u201a': ',', '\u201c': "'", '\u201d': "'", '\u2013': '-', '\u2014': '-', '\u2026': '...', '\u00a0': ' ', '\ufffd': "'"}

def conv_char(ch):
    if ch in FIXED:
        return FIXED[ch].encode('ascii')
    if ord(ch) < 0x100:
        return ch.encode('latin-1')
    base = unicodedata.normalize('NFKD', ch).encode('ascii', 'ignore')
    return base or b'?'

def fix_bytes(data):
    out = []
    for line in data.split(b'\n'):
        pos = line.find(b'--')
        cut = pos if pos >= 0 else len(line)                         # leave Lua comments as they are
        head, tail = line[:cut], line[cut:]
        head = text_bytes.UTF8.sub(lambda m: conv_char(m.group().decode('utf-8', 'replace')), head)
        out.append(head + tail)
    return b'\n'.join(out)

def changed(game):
    res = []
    for p, rel in text_bytes.lua_files(game):
        data = open(p, 'rb').read()
        new = fix_bytes(data)
        if new != data:
            res.append((p, rel, new))
    return res

def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'status'
    todo = changed(GAME)
    if cmd == 'status':
        print('%d file(s) would change' % len(todo), [r for _, r, _ in todo]); return
    if subprocess.run([sys.executable, PLAYING]).returncode != 1:
        sys.exit('the game runs (playing.py is not 1): nothing written')
    if cmd == 'install':
        for p, rel, new in todo:
            b = os.path.join(BACKUP, rel)
            if not os.path.exists(b):
                os.makedirs(os.path.dirname(b), exist_ok=True); shutil.copy2(p, b)
            with open(p, 'r+b') as f:                                   # in place: hard links of out\game <-> assets stay one file
                f.seek(0); f.write(new); f.truncate()
            print('fixed', rel)
        print('TEXTFIX installed:', len(todo), 'file(s); backup', BACKUP)
    elif cmd == 'uninstall':
        n = 0
        for root, _, files in os.walk(BACKUP):
            for f in files:
                b = os.path.join(root, f); rel = os.path.relpath(b, BACKUP)
                with open(b, 'rb') as s, open(os.path.join(GAME, rel), 'r+b') as d:
                    data = s.read(); d.seek(0); d.write(data); d.truncate(); n += 1
        print('TEXTFIX uninstalled:', n, 'file(s) restored')
    else:
        sys.exit('usage: status|install|uninstall')

if __name__ == '__main__':
    main()
