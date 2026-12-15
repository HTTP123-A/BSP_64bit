# Draws the pictures of docs/INSTALL_GUIDE.md and docs/HUONG_DAN_CAI_DAT.docx.
#   python tools/docs/install_images.py docs/img/install <folder of real game screenshots: G22_b00\in.jpg, B94_quit\main.jpg, G20_plain\late.jpg, G20_c01\pause.jpg>
# Writes <out>\*.png (English) and <out>\vi\*.png (Vietnamese labels).
import os, sys
from PIL import Image, ImageDraw, ImageFont

OUT, TOUR = sys.argv[1], sys.argv[2]
F = 'C:/Windows/Fonts/'
def font(n, s): return ImageFont.truetype(F + n, s)
RED = (208, 2, 27); BLUE = (0, 95, 184); GREY = (90, 90, 90); LIGHT = (243, 243, 243); WHITE = (255, 255, 255); BLACK = (20, 20, 20)
YEL = (255, 243, 160); GREEN = (16, 124, 16)
LANG = 'en'
def L(en, vi): return en if LANG == 'en' else vi

def fonts():
    return dict(t=font('segoeuib.ttf', 30), h=font('segoeuib.ttf', 22), b=font('segoeui.ttf', 20), s=font('segoeui.ttf', 17),
                bb=font('segoeuib.ttf', 20), m=font('consola.ttf', 19), mb=font('consolab.ttf', 19), n=font('segoeuib.ttf', 22))
FT = fonts()

def canvas(w, h, bg=WHITE):
    im = Image.new('RGB', (w, h), bg); return im, ImageDraw.Draw(im)

def tick(d, x, y, s=22):
    d.line([(x + s * 0.2, y + s * 0.5), (x + s * 0.42, y + s * 0.75), (x + s * 0.82, y + s * 0.25)], fill=WHITE, width=3)

def badge(d, x, y, n, r=17):
    d.ellipse((x - r, y - r, x + r, y + r), fill=RED, outline=WHITE, width=3)
    d.text((x, y), str(n), font=FT['n'], fill=WHITE, anchor='mm')

def redbox(d, box, n=None, w=4):
    d.rectangle(box, outline=RED, width=w)
    if n is not None: badge(d, box[0], box[1], n)

def arrow(d, p, q, w=5):
    import math
    d.line([p, q], fill=RED, width=w)
    a = math.atan2(q[1] - p[1], q[0] - p[0]); s = 20
    d.polygon([q, (q[0] - s * math.cos(a - 0.45), q[1] - s * math.sin(a - 0.45)), (q[0] - s * math.cos(a + 0.45), q[1] - s * math.sin(a + 0.45))], fill=RED)

def label(d, x, y, text, n=None, maxw=None, f=None):
    f = f or FT['b']; lines = text.split('\n')
    w = max(d.textlength(l, font=f) for l in lines) + 24 + (26 if n else 0); h = len(lines) * 27 + 14
    d.rounded_rectangle((x, y, x + w, y + h), 8, fill=WHITE, outline=RED, width=3)
    tx = x + 12 + (26 if n else 0)
    for i, l in enumerate(lines): d.text((tx, y + 7 + i * 27), l, font=f, fill=BLACK)
    if n: badge(d, x + 22, y + h // 2, n, 14)
    return (x, y, x + w, y + h)

ST = [0, 0]
def note_row(d, pos, name, n, t):
    b = pos[name]
    if b[1] < ST[1]: ST[0] = 0
    ST[1] = b[1]; badge(d, b[0], b[1], n)
    r = label(d, 860, max(b[1] - 8, ST[0] + 10), t, n, f=FT['s']); ST[0] = r[3]
    arrow(d, (r[0], (r[1] + r[3]) // 2), (b[2] + 6, (b[1] + b[3]) // 2))

def window(d, box, title, illus=False):
    x0, y0, x1, y1 = box
    d.rectangle(box, fill=WHITE, outline=(160, 160, 160), width=2)
    d.rectangle((x0, y0, x1, y0 + 40), fill=(232, 236, 242))
    d.text((x0 + 14, y0 + 20), title, font=FT['bb'], fill=BLACK, anchor='lm')
    for i, c in enumerate(('x', '□', '–')): d.text((x1 - 28 - i * 46, y0 + 20), c, font=FT['b'], fill=GREY, anchor='mm')
    if illus: illustration(d, x1, y1)

def illustration(d, x1, y1):
    t = L('ILLUSTRATION - not a real screenshot', 'HÌNH MINH HOẠ - không phải ảnh chụp thật')
    w = d.textlength(t, font=FT['s']) + 20
    d.rectangle((x1 - w - 8, y1 - 34, x1 - 8, y1 - 8), fill=(255, 235, 200), outline=(200, 120, 0))
    d.text((x1 - w + 2, y1 - 21), t, font=FT['s'], fill=(140, 70, 0), anchor='lm')

def title(d, text, y=18):
    d.text((30, y), text, font=FT['t'], fill=BLUE)

FOLDER = (232, 182, 60); FILE = (250, 250, 250)
def icon(d, x, y, kind):
    if kind == 'd':
        d.rectangle((x, y + 4, x + 22, y + 18), fill=FOLDER, outline=(190, 140, 30)); d.rectangle((x, y + 1, x + 9, y + 5), fill=FOLDER)
    elif kind == 'x':
        d.rectangle((x + 2, y, x + 20, y + 20), fill=(60, 90, 160), outline=(30, 50, 100)); d.polygon([(x + 8, y + 5), (x + 8, y + 15), (x + 16, y + 10)], fill=WHITE)
    else:
        d.rectangle((x + 3, y, x + 19, y + 20), fill=FILE, outline=GREY); d.line((x + 6, y + 7, x + 16, y + 7), fill=GREY); d.line((x + 6, y + 12, x + 16, y + 12), fill=GREY)

def tree(d, x, y, items, step=34):
    """items: (indent, name, kind d/f/x, mark) -> dict name->(row box)"""
    pos = {}
    for i, (ind, name, kind, mark) in enumerate(items):
        yy = y + i * step; xx = x + ind * 30
        if ind: d.line((xx - 16, yy + 10, xx - 4, yy + 10), fill=(180, 180, 180))
        icon(d, xx, yy, kind)
        f = FT['bb'] if mark else FT['b']
        d.text((xx + 30, yy + 10), name, font=f, fill=BLACK, anchor='lm')
        w = d.textlength(name, font=f)
        box = (xx - 6, yy - 6, xx + 36 + w, yy + 27)
        if mark: d.rectangle(box, outline=RED, width=3)
        pos[name] = box
    return pos

def explorer(d, box, path, illus=True):
    window(d, box, L('File Explorer', 'File Explorer'), illus)
    x0, y0, x1, _ = box
    d.rectangle((x0 + 12, y0 + 52, x1 - 12, y0 + 86), fill=LIGHT, outline=(200, 200, 200))
    d.text((x0 + 22, y0 + 69), path, font=FT['m'], fill=BLACK, anchor='lm')

def notepad(d, box, name, lines, hl=(), illus=True, f=None):
    window(d, box, name + ' - Notepad', illus)
    f = f or FT['m']; x0, y0 = box[0], box[1]; rows = {}
    for i, l in enumerate(lines):
        yy = y0 + 56 + i * 28
        if i in hl: d.rectangle((x0 + 8, yy - 3, box[2] - 8, yy + 25), fill=YEL)
        col = (0, 128, 0) if l.startswith(';') else (BLUE if l.startswith('[') else BLACK)
        d.text((x0 + 16, yy), l, font=f, fill=col); rows[i] = (x0 + 8, yy - 3, box[2] - 8, yy + 25)
    return rows

def save(im, name):
    p = os.path.join(OUT, name) if LANG == 'en' else os.path.join(OUT, 'vi', name)
    os.makedirs(os.path.dirname(p), exist_ok=True); im.save(p, optimize=True)

def shot(rel, w=1280):
    im = Image.open(os.path.join(TOUR, rel)).convert('RGB')
    if im.width != w: im = im.resize((w, round(im.height * w / im.width)), Image.LANCZOS)
    pad = Image.new('RGB', (im.width, im.height + 70), WHITE); pad.paste(im, (0, 70)); return pad, ImageDraw.Draw(pad)

# ---------------------------------------------------------------- pictures
def p01_flow():
    im, d = canvas(1400, 760); title(d, L('Two ways to install', 'Hai cách cài'))
    def node(x, y, w, t, col=BLUE, h=74):
        d.rounded_rectangle((x, y, x + w, y + h), 12, fill=(235, 243, 252) if col == BLUE else (255, 240, 236), outline=col, width=3)
        for i, l in enumerate(t.split('\n')): d.text((x + w / 2, y + h / 2 + (i - (len(t.split('\n')) - 1) / 2) * 25), l, font=FT['b'], fill=BLACK, anchor='mm')
        return (x, y, x + w, y + h)
    node(520, 80, 360, L('Your own copy of the game\n(game data, about 25 GB)', 'Bản game của bạn\n(dữ liệu game, khoảng 25 GB)'), RED)
    d.text((300, 200), L('A  PLAYER', 'A  NGƯỜI CHƠI'), font=FT['h'], fill=BLUE, anchor='mm')
    d.text((1100, 200), L('B  BUILD FROM SOURCE', 'B  TỰ BUILD TỪ MÃ NGUỒN'), font=FT['h'], fill=BLUE, anchor='mm')
    a = [L('1  Unpack the BSP64 folder\n(e.g. C:\\Games\\BSP64)', '1  Giải nén thư mục BSP64\n(ví dụ C:\\Games\\BSP64)'),
         L('2  setup.cmd, choice 1 Player:\nchecks the PC, writes game=', '2  setup.cmd, chọn 1 Player:\nkiểm máy, tự ghi game='),
         L('3  Double-click\n"Battlestations Pacific x64.exe"', '3  Bấm đúp\n"Battlestations Pacific x64.exe"')]
    b = [L('1  git clone + copy assets\\\n(game data + port data)', '1  git clone + chép assets\\\n(dữ liệu game + dữ liệu port)'),
         L('2  setup.cmd, choice 2 Builder:\ninstalls the tools', '2  setup.cmd, chọn 2 Builder:\ncài công cụ'),
         L('3  build_game.ps1\n(build, an hour or more)', '3  build_game.ps1\n(build, một giờ trở lên)'),
         L('4  Play out\\game\\\n"Battlestations Pacific x64.exe"', '4  Chơi out\\game\\\n"Battlestations Pacific x64.exe"')]
    d.line([(520, 117), (300, 117)], fill=RED, width=5); arrow(d, (300, 117), (300, 180)); d.line([(880, 117), (1100, 117)], fill=RED, width=5); arrow(d, (1100, 117), (1100, 180))
    prev = None
    for i, t in enumerate(a):
        r = node(140, 240 + i * 130, 320, t)
        arrow(d, (300, prev[3] if prev else 216), (300, r[1])); prev = r
    prev = None
    for i, t in enumerate(b):
        r = node(940, 240 + i * 115, 320, t, h=78)
        arrow(d, (1100, prev[3] if prev else 216), (1100, r[1])); prev = r
    d.text((300, 650), L('Nothing to install', 'Không phải cài gì'), font=FT['bb'], fill=GREEN, anchor='mm')
    d.text((300, 680), L('(only a current graphics driver)', '(chỉ cần driver card màn hình mới)'), font=FT['s'], fill=GREY, anchor='mm')
    d.text((1100, 720), L('4 tools to install, 40 GB free', 'Cài 4 công cụ, trống 40 GB'), font=FT['bb'], fill=RED, anchor='mm')
    save(im, '01_two_ways.png')

MENU = ['', ' Battlestations Pacific x64 - setup', '',
        '   1  Player   : check this PC for PLAYING a built package (installs nothing that is not needed)',
        '   2  Builder  : install everything to BUILD from source (Visual Studio Build Tools, Python, Git), then build',
        '   3  Check only (Builder list, changes nothing)',
        '   4  Dry run   (Builder: show what would be downloaded and installed, changes nothing)', '',
        'Choose 1, 2, 3 or 4: ']

def cmdwin(d, box, title_, lines, size=16, gap=10):
    window(d, box, title_); x0, y0, x1, y1 = box
    d.rectangle((x0 + 10, y0 + 46, x1 - 10, y1 - 10), fill=(12, 12, 12)); rows = {}
    f = font('consola.ttf', size)
    for i, l in enumerate(lines):
        y = y0 + 58 + i * (size + gap)
        col = (120, 230, 120) if 'PASS' in l else ((255, 220, 90) if ('WARN' in l or 'after:' in l) else (225, 225, 225))
        d.text((x0 + 22, y), l, font=f, fill=col); rows[i] = (x0 + 14, y - 4, x1 - 14, y + size + 5)
    return rows

def p02_setup_cmd():
    im, d = canvas(1400, 1020); title(d, L('Step 1: double-click setup.cmd and choose', 'Bước 1: bấm đúp setup.cmd rồi chọn'))
    explorer(d, (30, 70, 600, 330), '<source folder>\\tools\\setup', illus=False)
    pos = tree(d, 70, 180, [(0, 'setup.cmd', 'x', True), (0, 'setup.ps1', 'f', False), (0, 'tools.json', 'f', False)])
    badge(d, pos['setup.cmd'][0], pos['setup.cmd'][1], 1)
    label(d, 330, 170, L('Double-click', 'Bấm đúp'))
    rows = cmdwin(d, (30, 350, 1370, 790), 'setup.cmd', MENU, gap=22)
    redbox(d, rows[3], 2); redbox(d, rows[4], 3); redbox(d, rows[5], 4); redbox(d, rows[6], 5)
    illustration(d, 1370, 790)
    label(d, 30, 810, L('2  Player: you only want to PLAY a built package. Installs nothing; finds your game and writes game= in boot.ini\n'
                        '3  Builder: you want to BUILD from source. Installs Visual Studio Build Tools, Python, capstone, Git, then offers to build\n'
                        '4  Check only: the Builder checks, changes nothing\n'
                        '5  Dry run: shows what the Builder would download and install (size, time), changes nothing\n'
                        'Press the number key. At the end: "Finished (code 0)". The log is in %LOCALAPPDATA%\\BSP64',
                        '2  Player: chỉ muốn CHƠI gói đã build. Không cài gì; tự tìm game và ghi game= vào boot.ini\n'
                        '3  Builder: muốn BUILD từ mã nguồn. Cài Visual Studio Build Tools, Python, capstone, Git, rồi hỏi có build không\n'
                        '4  Check only: chỉ kiểm như Builder, không đổi gì\n'
                        '5  Dry run: cho xem Builder sẽ tải và cài gì (dung lượng, thời gian), không đổi gì\n'
                        'Bấm phím số. Cuối cùng hiện "Finished (code 0)". Log nằm ở %LOCALAPPDATA%\\BSP64'), f=FT['s'])
    save(im, '02_setup_cmd.png')

def p02b_player_mode():
    im, d = canvas(1400, 860); title(d, L('Player mode: game folder and boot.ini', 'Chế độ Player: thư mục game và boot.ini'))
    lines = ['BSP64 setup, mode Player', '', '== 1. Checking this PC', '  game folder found: <game folder>',
             '   (not found: "Folder of the installed game (the one with movies, sound, models); Enter to skip")', '',
             '== Package: game= in boot.ini', 'Folder of the unpacked BSP64 package (with boot.ini); Enter to skip: C:\\Games\\BSP64', '  package: C:\\Games\\BSP64', '  boot.ini game= now:   (empty)', '  boot.ini game= after: <game folder>',
             'Write game=<game folder> into C:\\Games\\BSP64\\boot.ini? [y/N] y', '',
             '== Check results', '  PASS  Windows              ... 64-bit', '  PASS  Direct3D 11          feature level ...',
             '  PASS  Game data            <game folder> (only read, never changed)', '  PASS  Disk (target)        ... about 1 GB needed',
             '  Nothing to install: every needed tool is already present.']
    rows = cmdwin(d, (30, 70, 1370, 660), 'setup.cmd - Player', lines)
    redbox(d, rows[3], 1); redbox(d, rows[7], 2); redbox(d, rows[11], 3)
    illustration(d, 1370, 660)
    label(d, 30, 680, L('1  It looks in the usual Steam / retail folders. Not found: type the folder that has movies, sound, models, then Enter\n'
                        '2  It asks for the folder of the unpacked package: type it (e.g. C:\\Games\\BSP64), then Enter\n'
                        '3  Press y and Enter: it writes game= and keeps the old file as boot.ini.bak_<time>\n'
                        'The texts are those of setup.ps1; the run shown is put together for this picture.',
                        '1  Nó tìm ở các thư mục Steam / bản bán lẻ thường gặp. Không thấy: gõ thư mục có movies, sound, models rồi Enter\n'
                        '2  Nó hỏi thư mục gói đã giải nén: gõ vào (ví dụ C:\\Games\\BSP64) rồi Enter\n'
                        '3  Bấm y rồi Enter: nó ghi game= và giữ file cũ thành boot.ini.bak_<thời gian>\n'
                        'Chữ lấy đúng từ setup.ps1; lần chạy trong hình được ghép lại để minh hoạ.'), f=FT['s'])
    save(im, '02b_player_mode.png')

def p03_package():
    im, d = canvas(1400, 860); title(d, L('What is inside the BSP64 package', 'Bên trong gói BSP64'))
    explorer(d, (30, 70, 780, 840), 'C:\\Games\\BSP64', illus=False)
    items = [(0, 'Battlestations Pacific x64.exe', 'x', True), (0, 'boot.ini', 'f', True), (0, 'README.txt', 'f', False), (0, 'bin', 'd', True),
             (1, 'boot.exe', 'f', False), (1, 'bsp_guest.exe', 'f', False), (1, 'build.txt', 'f', False), (1, 'clean', 'd', False), (2, 'replace.ini', 'f', False),
             (1, 'renderer', 'd', False), (2, 'bsp_r4.dll', 'f', False), (2, 'analysis', 'd', False), (1, 'imports', 'd', False), (2, 'films\\bink64', 'd', False),
             (0, 'user', 'd', True), (1, 'user_folders\\csidl_5\\Battlestations-Pacific', 'd', False), (1, 'xlive_stub.ini', 'f', False)]
    pos = tree(d, 70, 180, items, step=37)
    notes = [('Battlestations Pacific x64.exe', 1, L('The only file you open', 'File duy nhất bạn mở')),
             ('boot.ini', 2, L('Settings (Notepad)', 'Cài đặt (sửa bằng Notepad)')),
             ('bin', 3, L('The program. Replaced on every update', 'Chương trình. Thay mới mỗi lần cập nhật')),
             ('user', 4, L('Your saves and options. Keep it!', 'Save và tuỳ chọn của bạn. Giữ lại!'))]
    for name, n, t in notes:
        b = pos[name]; badge(d, b[0], b[1], n)
        r = label(d, 860, b[1] - 6, t, n); arrow(d, (r[0], (r[1] + r[3]) // 2), (b[2] + 6, (b[1] + b[3]) // 2))
    label(d, 860, 770, L('logs\\ appears after the first start.\nThe package is about 260 MB.', 'logs\\ xuất hiện sau lần chạy đầu.\nGói nặng khoảng 260 MB.'), f=FT['s'])
    save(im, '03_package_tree.png')

def p04_place():
    im, d = canvas(1400, 720); title(d, L('Where the two folders go', 'Hai thư mục đặt ở đâu'))
    explorer(d, (30, 70, 680, 680), '<game folder>', illus=False)
    d.text((50, 160), L('Your own game (read only)', 'Game gốc của bạn (chỉ đọc)'), font=FT['bb'], fill=BLUE)
    gp = tree(d, 70, 210, [(0, 'movies', 'd', True), (0, 'sound', 'd', True), (0, 'models', 'd', False), (0, 'terrain', 'd', False), (0, 'scripts', 'd', False),
                           (0, 'universe', 'd', False), (0, '...', 'd', False)])
    explorer(d, (720, 70, 1370, 680), 'C:\\Games\\BSP64', illus=False)
    d.text((740, 160), L('The x64 package (writable)', 'Gói x64 (phải ghi được)'), font=FT['bb'], fill=BLUE)
    pp = tree(d, 760, 210, [(0, 'Battlestations Pacific x64.exe', 'x', False), (0, 'boot.ini', 'f', True), (0, 'bin', 'd', False), (0, 'user', 'd', False)])
    b = pp['boot.ini']; badge(d, b[0], b[1], 1)
    arrow(d, (b[0] - 4, (b[1] + b[3]) // 2), (gp['movies'][2] + 140, 225))
    label(d, 240, 300, L('game= must point here:\nthe folder that has movies\\ and sound\\', 'game= phải trỏ vào đây:\nthư mục có movies\\ và sound\\'), 1, f=FT['s'])
    label(d, 760, 380, L('Not inside "Program Files".\nPath with plain letters only\n(no accents).', 'Không đặt trong "Program Files".\nĐường dẫn chỉ chữ không dấu.'), 2, f=FT['s'])
    save(im, '04_where_folders_go.png')

def p05_bootini():
    im, d = canvas(1400, 640); title(d, L('Set the line game= in boot.ini', 'Sửa dòng game= trong boot.ini'))
    lines = ['; Settings of "Battlestations Pacific x64.exe". Edit with Notepad, then start the game again.',
             '; Folder of the installed game (only read, never written)', 'game=C:\\Games\\Battlestations Pacific', '; 1 = on, 0 = off',
             'window=1', 'input=1', 'pad=1', 'sound=1', 'films=1', '; 2 = Direct3D 11 renderer. sync: ... msaa: anti-aliasing 1, 2, 4', 'renderer=2', 'sync=1', 'msaa=4']
    rows = notepad(d, (30, 70, 1370, 520), 'boot.ini', lines, hl=(2,), f=font('consola.ttf', 18))
    redbox(d, rows[2], 1)
    label(d, 120, 540, L('1  After game= write the folder of YOUR game data (example shown). Save with Ctrl+S, close Notepad.',
                         '1  Sau game= ghi thư mục dữ liệu game CỦA BẠN (đây là ví dụ). Lưu bằng Ctrl+S, đóng Notepad.'), f=FT['s'])
    save(im, '05_boot_ini_game.png')

def p06_first_start():
    im, d = shot('G22_b00/in.jpg'); title(d, L('First start: the loading screen (real screenshot)', 'Lần chạy đầu: màn hình chờ (ảnh chụp thật)'), 12)
    redbox(d, (852, 74, 1278, 100), 1)
    label(d, 760, 120, L('Line of numbers: build, FPS, CPU, GPU.\nScroll Lock hides it (boot.ini overlay=0).', 'Dòng số: bản build, FPS, CPU, GPU.\nScroll Lock để ẩn (boot.ini overlay=0).'), 1, f=FT['s'])
    save(im, '06_first_start.png')

def p07_menu():
    im, d = shot('B94_quit/main.jpg'); title(d, L('Main menu (real screenshot)', 'Menu chính (ảnh chụp thật)'), 12)
    redbox(d, (503, 288, 794, 320), 1); redbox(d, (600, 386, 700, 418), 2); redbox(d, (620, 510, 680, 540), 3)
    label(d, 30, 330, L('1  Campaigns, skirmish', '1  Chiến dịch, đánh lẻ'), f=FT['s'])
    label(d, 900, 380, L('2  Options: picture, sound, keys', '2  Tuỳ chọn: hình, tiếng, phím'), f=FT['s'])
    label(d, 900, 510, L('3  Quit (or Alt+F4)', '3  Thoát (hoặc Alt+F4)'), f=FT['s'])
    save(im, '07_main_menu.png')

def p08_ingame():
    im, d = shot('G20_plain/late.jpg'); title(d, L('In battle: the overlay line (real screenshot)', 'Trong trận: dòng thông số (ảnh chụp thật)'), 12)
    redbox(d, (852, 74, 1278, 100), 1)
    label(d, 540, 120, L('B10.13 = build   FPS = frames per second   16.7 ms = time per frame\nCPU / GPU = load. Scroll Lock: off / on',
                         'B10.13 = bản build   FPS = khung hình/giây   16.7 ms = thời gian 1 khung\nCPU / GPU = mức tải. Scroll Lock: tắt / bật'), 1, f=FT['s'])
    save(im, '08_in_battle_overlay.png')

def p09_pause():
    im, d = shot('G20_c01/pause.jpg'); title(d, L('Leaving a mission: Esc, then Exit program (real screenshot)', 'Rời trận: Esc, rồi Exit program (ảnh chụp thật)'), 12)
    redbox(d, (576, 506, 706, 534), 1); redbox(d, (566, 534, 716, 562), 2)
    label(d, 790, 470, L('1  Quit mission: back to the menu', '1  Quit mission: về menu'), f=FT['s']); label(d, 790, 540, L('2  Exit program: close the game', '2  Exit program: đóng game'), f=FT['s'])
    save(im, '09_pause_exit.png')

def p10_userlogs():
    im, d = canvas(1400, 780); title(d, L('Where saves, settings and logs are', 'Save, cài đặt và log nằm ở đâu'))
    explorer(d, (30, 70, 760, 760), 'C:\\Games\\BSP64', illus=False)
    pos = tree(d, 70, 180, [(0, 'boot.ini', 'f', True), (0, 'user', 'd', True), (1, 'user_folders', 'd', False), (2, 'csidl_5', 'd', False),
                            (3, 'Battlestations-Pacific', 'd', False), (4, 'save', 'd', True), (4, 'options.txt', 'f', True), (0, 'logs', 'd', True),
                            (1, 'guest64.log', 'f', False), (1, 'engine.log', 'f', False), (1, 'out.txt', 'f', False), (1, '*.previous', 'f', False),
                            (0, 'bin', 'd', False), (1, 'bsp_r4lib.log', 'f', True)], step=37)
    for name, n, t in [('boot.ini', 1, L('Settings of the launcher', 'Cài đặt của trình khởi động')),
                       ('save', 2, L('Your saves', 'Các save của bạn')),
                       ('options.txt', 3, L('Game options. Resolution is set\nto the desktop size at every start', 'Tuỳ chọn game. Độ phân giải đặt\ntheo màn hình mỗi lần chạy')),
                       ('logs', 4, L('Last run + the run before (.previous)', 'Lần chạy cuối + lần trước (.previous)')),
                       ('bsp_r4lib.log', 5, L('Log of the Direct3D 11 renderer', 'Log của bộ vẽ Direct3D 11'))]:
        note_row(d, pos, name, n, t)
    save(im, '10_saves_logs.png')

def p11_update():
    im, d = canvas(1400, 700); title(d, L('Update to a newer build, keeping your saves', 'Cập nhật bản mới mà vẫn giữ save'))
    explorer(d, (30, 70, 640, 520), L('New package BSP64', 'Gói mới BSP64'), illus=False)
    np = tree(d, 70, 180, [(0, 'Battlestations Pacific x64.exe', 'x', True), (0, 'README.txt', 'f', True), (0, 'bin', 'd', True), (0, 'boot.ini', 'f', False), (0, 'user', 'd', False)], step=44)
    explorer(d, (760, 70, 1370, 520), 'C:\\Games\\BSP64', illus=False)
    op = tree(d, 800, 180, [(0, 'Battlestations Pacific x64.exe', 'x', False), (0, 'README.txt', 'f', False), (0, 'bin', 'd', False), (0, 'boot.ini', 'f', False), (0, 'user', 'd', False)], step=44)
    for k in ('Battlestations Pacific x64.exe', 'README.txt', 'bin'):
        arrow(d, (np[k][2] + 4, (np[k][1] + np[k][3]) // 2), (op[k][0] - 4, (op[k][1] + op[k][3]) // 2), 4)
    for k in ('boot.ini', 'user'):
        b = op[k]; d.rectangle(b, outline=GREEN, width=3); d.text((b[2] + 12, (b[1] + b[3]) // 2), L('KEEP', 'GIỮ'), font=FT['bb'], fill=GREEN, anchor='lm')
    badge(d, np['bin'][0], np['bin'][1], 2)
    label(d, 40, 545, L('1  Close the game. Copy the whole old folder C:\\Games\\BSP64 to e.g. C:\\Games\\BSP64_old (backup).',
                        '1  Đóng game. Chép nguyên thư mục cũ C:\\Games\\BSP64 sang ví dụ C:\\Games\\BSP64_old (sao lưu).'), 1, f=FT['s'])
    label(d, 40, 600, L('2  Delete the old bin\\, then copy the new launcher, README.txt and bin\\. Do not copy boot.ini and user\\.',
                        '2  Xoá bin\\ cũ, rồi chép launcher mới, README.txt và bin\\. KHÔNG chép boot.ini và user\\.'), 2, f=FT['s'])
    save(im, '11_update.png')

def p12_vs():
    im, d = canvas(1400, 860); title(d, L('Build Tools for Visual Studio 2022: what to tick', 'Build Tools for Visual Studio 2022: tick những gì'))
    window(d, (30, 70, 1370, 840), 'Visual Studio Installer - Build Tools 2022', illus=True)
    d.text((60, 130), 'Workloads', font=FT['h'], fill=BLUE); d.line((60, 162, 300, 162), fill=BLUE, width=3)
    d.text((330, 130), 'Individual components', font=FT['h'], fill=GREY); d.text((640, 130), 'Installation locations', font=FT['h'], fill=GREY)
    d.rectangle((60, 190, 700, 290), outline=(180, 180, 180), width=2); d.rectangle((80, 222, 104, 246), fill=BLUE); tick(d, 81, 223)
    d.text((125, 212), 'Desktop development with C++', font=FT['bb'], fill=BLACK); d.text((125, 245), 'Build Windows applications using MSVC ...', font=FT['s'], fill=GREY)
    redbox(d, (56, 186, 704, 294), 1)
    d.rectangle((900, 120, 1350, 760), fill=LIGHT); d.text((920, 135), 'Installation details', font=FT['bb'], fill=BLACK)
    comps = [('MSVC v143 - VS 2022 C++ x64/x86 build tools', True), ('Windows 11 SDK (10.0.26100.0)', True), ('C++ CMake tools for Windows', False), ('C++ AddressSanitizer', False)]
    for i, (c, on) in enumerate(comps):
        y = 185 + i * 48; d.rectangle((920, y, 942, y + 22), fill=BLUE if on else WHITE, outline=GREY)
        if on: tick(d, 920, y)
        d.text((954, y + 11), c, font=font('segoeui.ttf', 16), fill=BLACK, anchor='lm')
    redbox(d, (912, 178, 1346, 278), 2)
    d.text((84, 334), 'Location', font=FT['bb'], fill=BLACK)
    d.rectangle((60, 372, 840, 406), outline=GREY); d.text((70, 389), 'C:\\Program Files (x86)\\Microsoft Visual Studio\\2022\\BuildTools', font=font('consola.ttf', 17), fill=BLACK, anchor='lm')
    redbox(d, (56, 368, 844, 410), 3)
    d.rounded_rectangle((1180, 700, 1340, 740), 6, fill=BLUE); d.text((1260, 720), 'Install', font=FT['bb'], fill=WHITE, anchor='mm'); redbox(d, (1176, 696, 1344, 744), 4)
    label(d, 60, 450, L('1  Tick the workload "Desktop development with C++"\n2  On the right keep MSVC v143 and Windows 11 SDK 10.0.26100 (or newer) ticked\n3  Any folder is fine (setup finds every Visual Studio 2022)\n4  Install',
                        '1  Tick workload "Desktop development with C++"\n2  Bên phải giữ tick MSVC v143 và Windows 11 SDK 10.0.26100 (hoặc mới hơn)\n3  Thư mục nào cũng được (setup tìm mọi Visual Studio 2022)\n4  Bấm Install'), f=FT['s'])
    label(d, 60, 600, L('Any edition of Visual Studio 2022 (Build Tools, Community,\nProfessional, ...) works when it has these components.', 'Bản Visual Studio 2022 nào cũng được (Build Tools, Community,\nProfessional, ...) miễn có các thành phần này.'), f=FT['s'])
    save(im, '12_vs_build_tools.png')

def p13_python():
    im, d = canvas(1400, 640); title(d, L('Python 3.12 to 3.15 installer (only when installing by hand)', 'Bộ cài Python 3.12 đến 3.15 (chỉ khi cài bằng tay)'))
    window(d, (180, 70, 1220, 620), 'Python 3.12 (64-bit) Setup', illus=True)
    d.text((230, 130), 'Install Python 3.12 (64-bit)', font=FT['t'], fill=BLACK)
    d.rounded_rectangle((230, 210, 760, 290), 8, fill=(235, 243, 252), outline=BLUE, width=2)
    d.text((260, 235), '→  Install Now', font=FT['h'], fill=BLUE); d.text((300, 265), 'C:\\Users\\<you>\\AppData\\Local\\Programs\\Python\\Python312', font=font('segoeui.ttf', 14), fill=GREY)
    d.text((260, 320), '→  Customize installation', font=FT['h'], fill=BLUE)
    for i, (t, on) in enumerate([('Use admin privileges when installing py.exe', True), ('Add python.exe to PATH', True)]):
        y = 430 + i * 50; d.rectangle((240, y, 264, y + 24), fill=BLUE if on else WHITE, outline=GREY)
        tick(d, 241, y + 1); d.text((280, y + 12), t, font=FT['b'], fill=BLACK, anchor='lm')
    redbox(d, (230, 472, 560, 512), 1); redbox(d, (226, 206, 764, 294), 2)
    label(d, 800, 474, L('1  Optional: setup also finds\n    Python without PATH', '1  Tuỳ chọn: setup vẫn tìm thấy\n    Python khi không có PATH'), f=FT['s']); label(d, 800, 230, L('2  Then Install Now', '2  Rồi bấm Install Now'), f=FT['s'])
    save(im, '13_python_installer.png')

def p14_source_tree():
    im, d = canvas(1400, 860); title(d, L('The source folder after clone + assets\\ copy', 'Thư mục nguồn sau khi clone + chép assets\\'))
    explorer(d, (30, 70, 760, 840), '<source folder>', illus=False)
    pos = tree(d, 70, 180, [(0, 'assets', 'd', True), (1, 'layout.tsv', 'f', False), (1, 'ref\\bsp_hybrid.exe', 'f', True), (1, 'models, sounds, terrains, ...', 'd', False),
                            (0, 'config', 'd', False), (0, 'docs', 'd', False), (0, 'src', 'd', False), (0, 'tools', 'd', False), (1, 'setup\\build_game.ps1', 'f', True),
                            (0, 'out', 'd', True), (1, 'bin', 'd', False), (1, 'game', 'd', True), (0, 'build.py', 'f', False), (0, 'local.json', 'f', True), (0, 'README.md', 'f', False)], step=38)
    for name, n, t in [('assets', 1, L('Game data + port data, ~25 GB.\nNot in git: you copy it in', 'Dữ liệu game + dữ liệu port, ~25 GB.\nKhông có trong git: tự chép vào')),
                       ('ref\\bsp_hybrid.exe', 2, L('Port data: the patched game program\nthe build translates (only read)', 'Dữ liệu port: chương trình game đã vá\nmà bước build dịch (chỉ đọc)')),
                       ('setup\\build_game.ps1', 3, L('Checks, builds, makes out\\game', 'Kiểm tra, build, dựng out\\game')),
                       ('game', 4, L('The result: the game you play', 'Kết quả: bản game để chơi')),
                       ('local.json', 5, L('Written by setup for this PC', 'Do setup viết cho máy này'))]:
        note_row(d, pos, name, n, t)
    save(im, '14_source_tree.png')

def console(d, box, title_, lines, marks=()):
    window(d, box, title_); x0, y0, x1, y1 = box
    d.rectangle((x0 + 10, y0 + 46, x1 - 10, y1 - 10), fill=(1, 36, 86)); rows = {}
    for i, l in enumerate(lines):
        y = y0 + 60 + i * 30; col = (255, 255, 120) if l.startswith('PS') else ((120, 230, 120) if ('OK' in l or 'ready' in l) else (230, 230, 230))
        d.text((x0 + 24, y), l, font=font('consola.ttf', 18), fill=col); rows[i] = (x0 + 16, y - 4, x1 - 16, y + 26)
    for i, n in marks: redbox(d, rows[i], n)
    illustration(d, x1, y1)

def p15_build():
    im, d = canvas(1400, 760); title(d, L('Build by hand (fallback): commands in PowerShell', 'Build bằng tay (dự phòng): lệnh trong PowerShell'))
    lines = ['PS> cd <source folder>', 'PS> powershell -ExecutionPolicy Bypass -File tools\\setup\\build_game.ps1 -CheckOnly', '== 1. Checking this PC', '  OK   folder path is plain ASCII',
             '  OK   NTFS drive', '  ...', 'PS> powershell -ExecutionPolicy Bypass -File tools\\setup\\build_game.ps1', '  ... (first build: an hour or more)', '',
             'PS> python -B build.py', 'ready: out/bin', 'PS> python -B tools\\package.py --to out\\game', 'PS> python -B tools\\build\\assets.py check', 'check: 0 problems']
    console(d, (30, 70, 1370, 560), 'Windows PowerShell', lines, marks=[(1, 1), (6, 2), (11, 3)])
    label(d, 40, 580, L('1  Only checks, changes nothing: fix every ERROR it prints\n2  Everything: check, build, game data, out\\game\n3  Later, after you changed code: build, then install into out\\game',
                        '1  Chỉ kiểm tra, không đổi gì: sửa hết các dòng ERROR\n2  Làm tất cả: kiểm, build, dữ liệu game, out\\game\n3  Về sau, khi đã sửa code: build, rồi cài vào out\\game'), f=FT['s'])
    save(im, '15_build_commands.png')

def p16_replace():
    im, d = canvas(1400, 700); title(d, L('Turn a feature off in bin\\clean\\replace.ini', 'Tắt một tính năng trong bin\\clean\\replace.ini'))
    lines = ['; ... 0 = the translated function runs, no new build needed.', '; The strongest line wins: ADDRESS, then part, then all.', 'all=0', 'ai_ships=1', 'ballistic=1',
             '...', '[ship_wake]', 'enabled=1      <- 0 = no new ship wake', '[turnloss]', 'enabled=1      <- 0 = no speed loss in turns']
    rows = notepad(d, (30, 70, 1370, 460), 'replace.ini', lines, hl=(3, 7, 9), f=font('consola.ttf', 18))
    illustration(d, 1370, 460)
    redbox(d, rows[3], 1); redbox(d, rows[7], 2); redbox(d, rows[9], 3)
    label(d, 40, 490, L('1  A module switch: 1 = our C++ runs, 0 = the translated code of the original game runs\n2  [ship_wake] enabled=1: the new wake behind ships\n3  [turnloss] enabled=1: ships lose speed in turns\nSave, then start the game again. An update replaces bin\\: write your changes down.',
                        '1  Công tắc module: 1 = chạy C++ của dự án, 0 = chạy mã dịch của game gốc\n2  [ship_wake] enabled=1: vệt sóng mới sau tàu\n3  [turnloss] enabled=1: tàu mất tốc khi quay\nLưu, rồi mở lại game. Cập nhật sẽ thay bin\\: hãy ghi lại các thay đổi.'), f=FT['s'])
    save(im, '16_replace_ini.png')

def p17_crash():
    im, d = canvas(1400, 700); title(d, L('The crash message and what to send', 'Hộp báo lỗi và cần gửi gì'))
    window(d, (40, 80, 760, 420), 'Battlestations Pacific x64', illus=False)
    d.ellipse((70, 150, 118, 198), fill=RED); d.text((94, 174), 'x', font=FT['h'], fill=WHITE, anchor='mm')
    msg = ['The game stopped because of an error (code 0x3).', '', 'STOP: ...', '', 'Please send the logs folder:', 'C:\\Games\\BSP64\\logs']
    for i, l in enumerate(msg): d.text((140, 145 + i * 30), l, font=FT['s'], fill=BLACK)
    d.rounded_rectangle((640, 326, 740, 366), 4, fill=LIGHT, outline=GREY); d.text((690, 346), 'OK', font=FT['b'], fill=BLACK, anchor='mm')
    redbox(d, (134, 290, 500, 330), 1); illustration(d, 760, 420)
    explorer(d, (820, 80, 1370, 520), 'C:\\Games\\BSP64\\logs', illus=False)
    pos = tree(d, 860, 190, [(0, 'guest64.log', 'f', True), (0, 'engine.log', 'f', True), (0, 'out.txt', 'f', True), (0, 'guest64.log.previous', 'f', False), (0, 'clean', 'd', False)])
    arrow(d, (500, 310), (pos['guest64.log'][0] - 6, 200))
    label(d, 40, 450, L('1  The folder named here is the one to send (zip the whole logs folder right away:\n    the next start moves these files to *.previous and the run before that is gone).\n2  Add: mission name and what you were doing. A screenshot if the picture looked wrong.',
                        '1  Thư mục ghi ở đây là thứ cần gửi (nén cả thư mục logs ngay:\n    lần chạy sau sẽ đổi các file này thành *.previous và lần trước nữa bị mất).\n2  Kèm: tên màn chơi và bạn đang làm gì. Ảnh chụp nếu hình bị lỗi.'), f=FT['s'])
    save(im, '17_crash_dialog.png')

def p18_models():
    im, d = canvas(1400, 700); title(d, L('Models: one file, two names (hard link)', 'Model: một file, hai tên (hard link)'))
    explorer(d, (30, 70, 660, 470), '<source folder>\\assets\\models', illus=False)
    a = tree(d, 70, 190, [(0, 'ships', 'd', False), (1, 'example_ship.mmod', 'f', True), (0, 'planes', 'd', False)], step=44)
    explorer(d, (740, 70, 1370, 470), '<source folder>\\out\\game\\models', illus=False)
    b = tree(d, 780, 190, [(0, 'ships', 'd', False), (1, 'example_ship.mmod', 'f', True), (0, 'planes', 'd', False)], step=44)
    ka = a['example_ship.mmod']; kb = b['example_ship.mmod']
    d.line((ka[2] + 6, (ka[1] + ka[3]) // 2, kb[0] - 6, (kb[1] + kb[3]) // 2), fill=RED, width=4)
    d.text(((ka[2] + kb[0]) // 2, ka[1] - 30), L('same file', 'cùng một file'), font=FT['bb'], fill=RED, anchor='mm')
    label(d, 40, 500, L('1  Back up first: copy (not move) the original file to a backup folder.\n2  Put the new model into out\\game\\models\\..., then take it into assets\\:\n    python -B tools\\build\\assets.py adopt <file in out\\game>    (or: assets.py sync)\n3  Check: python -B tools\\build\\assets.py check  ->  check: 0 problems',
                        '1  Sao lưu trước: CHÉP (không chuyển) file gốc ra thư mục sao lưu.\n2  Đặt model mới vào out\\game\\models\\..., rồi đưa vào assets\\:\n    python -B tools\\build\\assets.py adopt <file trong out\\game>    (hoặc: assets.py sync)\n3  Kiểm: python -B tools\\build\\assets.py check  ->  check: 0 problems'), f=FT['s'])
    save(im, '18_models_hardlink.png')

def p19_uninstall():
    im, d = canvas(1400, 560); title(d, L('Uninstall', 'Gỡ cài đặt'))
    explorer(d, (30, 70, 700, 420), 'C:\\Games', illus=False)
    pos = tree(d, 70, 180, [(0, 'Battlestations Pacific', 'd', False), (0, 'BSP64', 'd', True), (0, 'BSP64_saves_backup', 'd', False)], step=50)
    badge(d, pos['BSP64'][0], pos['BSP64'][1], 2); badge(d, pos['BSP64_saves_backup'][0], pos['BSP64_saves_backup'][1], 1)
    d.text((pos['Battlestations Pacific'][2] + 14, 192), L('original game: untouched', 'game gốc: không bị đổi'), font=FT['s'], fill=GREEN, anchor='lm')
    label(d, 760, 160, L('1  Want the saves? Copy BSP64\\user\\ elsewhere\n    first.', '1  Muốn giữ save? Chép BSP64\\user\\ ra\n    chỗ khác trước.'), 1, f=FT['s'])
    label(d, 760, 280, L('2  Close the game, delete the BSP64 folder.\n    Nothing else was installed.', '2  Đóng game, xoá thư mục BSP64.\n    Không có gì khác được cài.'), 2, f=FT['s'])
    save(im, '19_uninstall.png')


def p20_port_data():
    im, d = canvas(1400, 820); title(d, L('Port data: the folder BSP_port_data (private, not on GitHub)', 'Dữ liệu port: thư mục BSP_port_data (riêng, không có trên GitHub)'))
    explorer(d, (30, 70, 680, 640), '<USB drive>\\BSP_port_data', illus=False)
    a = tree(d, 70, 180, [(0, 'HUONG_DAN.txt', 'f', False), (0, 'copy_vao_repo.cmd', 'x', True), (0, 'assets', 'd', True), (1, 'ref', 'd', False),
                          (2, 'bsp_hybrid.exe', 'f', False), (2, 'bsp.exe', 'f', False), (1, 'shaders', 'd', False), (2, 'shaders_sm5', 'd', False),
                          (2, 'shaders_bin', 'd', False), (2, 'shader_overlays', 'd', False), (2, 'shfx_report.csv', 'f', False)], step=37)
    explorer(d, (760, 70, 1370, 640), '<source folder>', illus=False)
    b = tree(d, 800, 180, [(0, 'assets', 'd', True), (1, 'layout.tsv', 'f', False), (1, 'ref', 'd', False), (1, 'shaders', 'd', False), (1, 'models, sounds, ...', 'd', False),
                           (0, 'tools\\setup\\setup.cmd', 'x', False)], step=37)
    badge(d, a['copy_vao_repo.cmd'][0], a['copy_vao_repo.cmd'][1], 1); badge(d, a['assets'][0], a['assets'][1], 2)
    arrow(d, (a['assets'][2] + 6, (a['assets'][1] + a['assets'][3]) // 2), (b['assets'][0] - 6, (b['assets'][1] + b['assets'][3]) // 2))
    d.text((560, 236), L('only missing files', 'chỉ file còn thiếu'), font=FT['bb'], fill=RED, anchor='mm')
    illustration(d, 1370, 640)
    label(d, 30, 660, L('1  Double-click copy_vao_repo.cmd (or copy by hand: assets\\ref and assets\\shaders into <source folder>\\assets\\)\n'
                        '2  Port data: 1,628 .hlsl, 814 .pso/.vso, the shader cache, bsp_hybrid.exe. Not in the game install, not in git.\n'
                        'PRIVATE: keep it for yourself, never upload or publish it.',
                        '1  Bấm đúp copy_vao_repo.cmd (hoặc chép tay: assets\\ref và assets\\shaders vào <thư mục nguồn>\\assets\\)\n'
                        '2  Dữ liệu port: 1.628 .hlsl, 814 .pso/.vso, cache shader, bsp_hybrid.exe. Không có trong game cài, không có trong git.\n'
                        'RIÊNG TƯ: chỉ dùng cho mình, không bao giờ tải lên hay đăng công khai.'), f=FT['s'])
    save(im, '20_port_data.png')

def p21_copy_script():
    im, d = canvas(1400, 620); title(d, L('copy_vao_repo.cmd: type the source folder', 'copy_vao_repo.cmd: gõ thư mục mã nguồn'))
    lines = ['Thu muc ma nguon (vi du ...): <source folder>', '',
             '   ROBOCOPY  ::  Robust File Copy for Windows', '   Source : ...\\BSP_port_data\\assets\\', '     Dest : <source folder>\\assets\\',
             '   ...  (only files that are missing are copied; existing files are kept)', '',
             'Xong. Chay lai "<source folder>\\tools\\setup\\setup.cmd" de kiem.', 'Press any key to continue . . .']
    rows = cmdwin(d, (30, 70, 1370, 400), 'copy_vao_repo.cmd', lines)
    redbox(d, rows[0], 1); redbox(d, rows[7], 2)
    illustration(d, 1370, 400)
    label(d, 30, 420, L('1  Type the folder of the source (the one with tools\\setup\\setup.cmd), then Enter.\n'
                        '    Wrong folder: "Khong thay ...\\tools\\setup\\setup.cmd - sai thu muc ma nguon" and nothing is copied.\n'
                        '2  "Done. Run setup.cmd again to check." Run it: the line "Game data (assets\\)" must be PASS.',
                        '1  Gõ thư mục mã nguồn (thư mục có tools\\setup\\setup.cmd), rồi Enter.\n'
                        '    Sai thư mục: "Khong thay ...\\tools\\setup\\setup.cmd - sai thu muc ma nguon" và không chép gì.\n'
                        '2  "Xong. Chạy lại setup.cmd để kiểm." Chạy lại: dòng "Game data (assets\\)" phải là PASS.'), f=FT['s'])
    save(im, '21_copy_script.png')

ALL = [p01_flow, p02_setup_cmd, p02b_player_mode, p03_package, p04_place, p05_bootini, p06_first_start, p07_menu, p08_ingame, p09_pause, p10_userlogs, p11_update,
       p12_vs, p13_python, p14_source_tree, p15_build, p16_replace, p17_crash, p18_models, p19_uninstall, p20_port_data, p21_copy_script]
for LANG in ('en', 'vi'):
    for f in ALL: f()
print('ok')
