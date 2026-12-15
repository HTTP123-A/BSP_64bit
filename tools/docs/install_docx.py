# Builds docs\HUONG_DAN_CAI_DAT.docx (Vietnamese picture guide). python mkdocx.py <docs folder>
import os, sys
from docx import Document
from docx.shared import Pt, Cm, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_BREAK
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.oxml.ns import qn
from docx.oxml import OxmlElement

DOCS = sys.argv[1]; IMG = os.path.join(DOCS, 'img', 'install', 'vi')
doc = Document()
sec = doc.sections[0]; sec.page_width, sec.page_height = Cm(21), Cm(29.7)
for a in ('left_margin', 'right_margin'): setattr(sec, a, Cm(2))
sec.top_margin = sec.bottom_margin = Cm(2)
W = Cm(17)
st = doc.styles['Normal']; st.font.name = 'Calibri'; st.font.size = Pt(11)
st.element.rPr.rFonts.set(qn('w:eastAsia'), 'Calibri')
for name, size, col in (('Title', 26, (0, 70, 140)), ('Heading 1', 18, (0, 95, 184)), ('Heading 2', 14, (0, 95, 184))):
    s = doc.styles[name]; s.font.name = 'Calibri'; s.font.size = Pt(size); s.font.bold = True; s.font.color.rgb = RGBColor(*col)
    rpr = s.element.get_or_add_rPr(); rf = rpr.find(qn('w:rFonts'))
    if rf is None: rf = OxmlElement('w:rFonts'); rpr.append(rf)
    for k in ('w:ascii', 'w:hAnsi', 'w:eastAsia', 'w:cs'): rf.set(qn(k), 'Calibri')
    s.paragraph_format.space_before = Pt(14 if name != 'Title' else 0); s.paragraph_format.space_after = Pt(6); s.paragraph_format.keep_with_next = True

def runs(p, text):
    # **bold** and `code` inline
    import re
    for part in re.split(r'(\*\*[^*]+\*\*|`[^`]+`)', text):
        if not part: continue
        if part.startswith('**'): r = p.add_run(part[2:-2].replace('`', '')); r.bold = True
        elif part.startswith('`'): r = p.add_run(part[1:-1]); r.font.name = 'Consolas'; r.font.size = Pt(10); r._element.rPr.rFonts.set(qn('w:eastAsia'), 'Consolas')
        else: p.add_run(part)
    return p
def P(text, style=None): return runs(doc.add_paragraph(style=style), text)
def H1(t): doc.add_heading(t, 1)
def H2(t): doc.add_heading(t, 2)
def B(t): return P(t, 'List Bullet')
NS = {'n': 0, 'el': None}
def N(t, k=None):
    last = doc.element.body[-2] if len(doc.element.body) > 1 else None
    NS['n'] = NS['n'] + 1 if (NS['el'] is not None and last is NS['el']) else 1
    p = doc.add_paragraph(); p.paragraph_format.left_indent = Cm(0.8); p.paragraph_format.first_line_indent = Cm(-0.6)
    if k: NS['n'] = k
    r = p.add_run('%d.  ' % NS['n']); r.bold = True; runs(p, t); NS['el'] = p._p; return p
def code(t):
    p = doc.add_paragraph(); p.paragraph_format.left_indent = Cm(0.6)
    sh = OxmlElement('w:shd'); sh.set(qn('w:val'), 'clear'); sh.set(qn('w:fill'), 'F2F2F2'); p._p.get_or_add_pPr().append(sh)
    for i, l in enumerate(t.split('\n')):
        r = p.add_run(l); r.font.name = 'Consolas'; r.font.size = Pt(9.5)
        if i < len(t.split('\n')) - 1: r.add_break()
def note(t):
    p = P(t); p.paragraph_format.left_indent = Cm(0.4)
    sh = OxmlElement('w:shd'); sh.set(qn('w:val'), 'clear'); sh.set(qn('w:fill'), 'FFF4CC'); p._p.get_or_add_pPr().append(sh)
FIG = [0]
def pic(name, cap):
    import re
    FIG[0] += 1; cap = 'Hình %d. ' % FIG[0] + re.sub(r'^Hình \d+\. ', '', cap)
    p = doc.add_paragraph(); p.alignment = WD_ALIGN_PARAGRAPH.CENTER; p.paragraph_format.keep_with_next = True
    p.add_run().add_picture(os.path.join(IMG, name), width=W)
    c = doc.add_paragraph(); c.alignment = WD_ALIGN_PARAGRAPH.CENTER; r = c.add_run(cap); r.italic = True; r.font.size = Pt(9); r.font.color.rgb = RGBColor(90, 90, 90)
def table(rows, widths):
    t = doc.add_table(rows=len(rows), cols=len(rows[0])); t.style = 'Table Grid'; t.alignment = WD_TABLE_ALIGNMENT.CENTER
    for i, row in enumerate(rows):
        for j, v in enumerate(row):
            c = t.cell(i, j); c.width = Cm(widths[j]); c.text = ''
            runs(c.paragraphs[0], v)
            for r in c.paragraphs[0].runs: r.font.size = Pt(9.5); r.bold = r.bold or i == 0
            if i == 0:
                sh = OxmlElement('w:shd'); sh.set(qn('w:val'), 'clear'); sh.set(qn('w:fill'), 'DCE9F7'); c._tc.get_or_add_tcPr().append(sh)
    doc.add_paragraph()
def brk(): doc.add_paragraph().add_run().add_break(WD_BREAK.PAGE)

XN = ' **(cần xác nhận)**'
# ------------------------------------------------------------------ content
doc.add_heading('Battlestations: Pacific x64', 0)
P('**Hướng dẫn cài đặt bằng hình** (Windows). Dành cho người chơi và người muốn tự build. Không cần biết lập trình.')
P('Ảnh có ghi “ảnh chụp thật” là ảnh game thật. Cửa sổ bộ cài và hộp thoại là hình vẽ lại, có nhãn “HÌNH MINH HOẠ”. '
  'Ô đỏ, mũi tên đỏ và số trong vòng tròn đỏ chỉ chỗ cần bấm, chọn hoặc đặt file, theo thứ tự.')
note('Mục ghi **(cần xác nhận)** là phần chưa kiểm được lúc viết hướng dẫn này; danh sách ở chương 11.')
P('**Mục lục**')
for t in ('1. Cần những gì', '2. Bước 1: bấm đúp setup.cmd', '3. Cách A: người chơi (gói đã build)', '4. Cách B: tự build từ mã nguồn', '5. Dữ liệu port (không có trên GitHub)',
          '6. Cài bằng tay (dự phòng)', '7. Các cài đặt được phép sửa', '8. Mod và model', '9. Xử lý sự cố', '10. Gỡ cài đặt', '11. Còn cần xác nhận'):
    B(t)
pic('01_two_ways.png', 'Hình 1. Hai cách cài: người chơi (trái) không phải cài chương trình nào.')
brk()

H1('1. Cần những gì')
P('**Dự án không kèm bất kỳ file nào của game**: không model, texture, âm thanh, địa hình, phim, dữ liệu màn chơi, không file chương trình của game. '
  'Bạn cần bản Battlestations: Pacific hợp pháp của riêng bạn.')
P('Các công cụ lấy từ `tools\\setup\\tools.json`, danh sách duy nhất mà `setup.cmd` đọc. Dung lượng và thời gian là ước lượng của file đó (mạng băng rộng, ổ SSD).')
table([['#', 'Thứ cần có', 'Phiên bản', 'Tải / chiếm ổ', 'Thời gian', 'Người chơi', 'Người build', 'Lấy ở đâu'],
       ['1', 'Windows', '10 hoặc 11, 64-bit', '', '', 'cần', 'cần', ''],
       ['2', 'Card màn hình Direct3D 11 + driver mới', '', '', '', 'cần', 'cần', 'hãng card (NVIDIA, AMD, Intel)'],
       ['3', 'Dữ liệu game từ bản Battlestations: Pacific của bạn', '', 'khoảng 25 GB', '', 'cần (thư mục game đã cài)', 'cần (trong `assets\\`, cùng dữ liệu port, chương 5)', 'bản bạn đã mua'],
       ['4', 'Gói x64 (thư mục `BSP64`)', 'bản build bạn nhận', 'khoảng 0,26 GB', '', 'cần', 'do bước build tạo', 'bản phát hành của dự án' + XN],
       ['5', 'Microsoft Visual C++ 2015-2022 Redistributable (x64)', '14.30 trở lên', '25 MB', '2 phút', 'tuỳ chọn, bản này không cần', '-', 'Microsoft (winget `Microsoft.VCRedist.2015+.x64`)'],
       ['6', 'Visual Studio 2022 bản nào cũng được (Build Tools, Community, Professional, ...) có C++ build tools v143 (x64/x86) + Windows 11 SDK 10.0.26100 trở lên (có `fxc.exe`)', '17.x (đã thử MSVC 14.44.35207)', '2.500 MB / 4.500 MB trên ổ cài + khoảng 3,5 GB luôn nằm ở C:', '30 phút', '-', 'cần', 'visualstudio.microsoft.com (winget `Microsoft.VisualStudio.2022.BuildTools`); Visual Studio 2022 đã cài chỉ được thêm thành phần còn thiếu'],
       ['7', 'Python 64-bit (không cần PATH: setup tìm qua py launcher, registry hoặc tìm thư mục)', '3.12 đến 3.15 (đã thử 3.12.10)', '26 MB / 110 MB', '3 phút', '-', 'cần', 'python.org (winget `Python.Python.3.12`)'],
       ['8', 'Gói Python `capstone` (`tools\\setup\\requirements.txt`)', '5.x (đã thử 5.0.7)', '3 MB', '1 phút', '-', 'cần', 'pypi.org, cài bằng pip'],
       ['9', 'Git for Windows', '2.30 trở lên', '70 MB / 350 MB', '3 phút', '-', 'cần', 'git-scm.com (winget `Git.Git`)'],
       ['10', 'Ổ trống', '', 'Người chơi 1 GB. Người build 40 GB trên ổ kho mã (NTFS; `assets\\` và `out\\game` cùng ổ), thêm cho công cụ còn thiếu: khoảng 8 GB ở C: nếu để thư mục mặc định, hoặc khoảng 3,5 GB ở C: + phần còn lại trên ổ chọn bằng `-InstallRoot`. Setup báo WARN khi còn dư dưới 20 %', '', 'cần', 'cần', ''],
       ['11', 'RAM', '', 'nên 16 GB (8 GB: đặt `"jobs": 2` trong `local.json`)', '', '', 'nên có', '']],
      [0.6, 3.6, 2, 2.4, 1.3, 1.9, 1.9, 3.3])
P('**Tổng cộng: 11 mục. Người chơi không cài gì** (mục 1–4: Windows, driver, dữ liệu game và gói x64; VC++ runtime ở mục 5 chỉ được kiểm và báo). '
  'Người build cài 4 công cụ (mục 6–9, tải khoảng 2,6 GB, khoảng 40 phút).')
P('Không ai cần:')
B('**DirectX redistributable**: Direct3D 11, `D3DCompiler_47.dll` và XInput 1.4 có sẵn trong Windows 10/11. Chương trình, bộ vẽ, bộ giải mã phim và trình khởi động được link với C runtime tĩnh, nên cũng không cần VC++ runtime.')
B('**Bink**: phim của game được phát bằng `bink64.dll`, bộ giải mã nhỏ của dự án build từ mã nguồn FFmpeg 8.1 (giấy phép LGPL 2.1), không phải thư viện Bink thương mại. '
  'Nó nằm sẵn trong gói ở `bin\\imports\\films\\bink64\\`, kèm giấy phép (`COPYING.LGPLv2.1`), mã nguồn (`source.zip`) và `README.txt`; trong cây nguồn là `src\\platform\\films\\bink64\\`. '
  'Khi chuyển gói cho người khác, giữ nguyên cả thư mục đó.')

H1('2. Bước 1: bấm đúp setup.cmd')
pic('02_setup_cmd.png', 'Bấm đúp setup.cmd (1), rồi bấm phím số: (2) Player, (3) Builder, (4) chỉ kiểm, (5) chạy thử. Hình minh hoạ, chữ đúng như setup.cmd hiện.')
N('Mở thư mục `<thư mục nguồn>\\tools\\setup`, bấm đúp **`setup.cmd`**. (Gói người chơi không có `setup.cmd`; nó nằm trong bản tải mã nguồn. Không có nó thì người chơi làm theo mục 6.1.)')
N('Bấm một phím số:')
table([['Phím', 'Chế độ', 'Làm gì'],
       ['1', 'Player', 'kiểm máy để **chơi** gói đã build: Windows 64-bit, card màn hình, driver và Direct3D 11, RAM, ổ trống, thư mục game. Không cài gì. Tự tìm thư mục game và ghi dòng `game=` vào `boot.ini` của gói (mục 3.3)'],
       ['2', 'Builder', 'cài những gì còn thiếu để **build** từ mã nguồn (Visual Studio Build Tools, Python, capstone, Git), rồi hỏi có build không (`tools\\setup\\build_game.ps1`)'],
       ['3', 'Check only', 'kiểm như Builder, không đổi gì'],
       ['4', 'Dry run', 'cho xem Builder sẽ tải và cài gì, kèm dung lượng và thời gian, không đổi gì']], [1.3, 2.2, 13.5])
P('Trước khi cài, script cho xem tổng dung lượng tải và thời gian rồi hỏi. Bộ cài nào cần quyền quản trị sẽ hỏi qua Windows (UAC). Công cụ đã có thì bỏ qua; '
  'script không bao giờ gỡ hay hạ phiên bản, không đổi phần mềm diệt virus hay cài đặt hệ thống. Cuối cùng in bảng PASS / WARN / FAIL / INFO và “Finished (code 0)”; log ở `%LOCALAPPDATA%\\BSP64\\setup_<thời gian>.log`.')
P('Từ cửa sổ PowerShell, script nhận thêm tuỳ chọn, ví dụ:')
code('powershell -ExecutionPolicy Bypass -File tools\\setup\\setup.ps1 -Mode Player -Target C:\\Games\\BSP64 -GameDir "<thư mục game>"\npowershell -ExecutionPolicy Bypass -File tools\\setup\\setup.ps1 -Mode Builder -DryRun')
P('`-CheckOnly` chỉ báo cáo; `-DryRun` in kế hoạch; `-Yes` không hỏi (việc này cũng chấp nhận giấy phép của các công cụ thay bạn); `-IncludeOptional` cài cả công cụ tuỳ chọn; `-NoBuild` dừng sau khi cài công cụ. Thêm ở `tools\\setup\\README.md`.')
P('Thêm: `-GameDir PATH` thư mục game đã cài (Player); `-InstallRoot PATH` chỗ cài công cụ còn thiếu, ví dụ `D:\\Tools` (`default` = thư mục riêng của từng công cụ).')
P('Khi chạy, mỗi bước kiểm hiện `[n/N] checking ...` và kết quả ngay; bước chậm hiện phần trăm hoặc thời gian đã chạy. Mỗi công cụ cho biết tìm thấy ở đâu (PATH, py launcher, registry, tìm thư mục); '
  'công cụ nằm ngoài PATH được dùng bằng đường dẫn đầy đủ và ghi vào `tools\\setup\\found_tools.json` (bước build đọc file này; PATH không bao giờ bị đổi). '
  'Trước khi cài, chế độ Builder cho xem dung lượng trống của từng ổ và mỗi ổ cần bao nhiêu, gợi ý một ổ rồi hỏi.')
brk()

H1('3. Cách A: người chơi (gói đã build)')
H2('3.1 Trong gói có gì')
pic('03_package_tree.png', 'Hình 3. Gói BSP64: (1) file để mở, (2) cài đặt, (3) chương trình, (4) save của bạn.')
table([['Mục', 'Là gì'],
       ['`Battlestations Pacific x64.exe`', 'trình khởi động: file duy nhất bạn mở'],
       ['`boot.ini`', 'cài đặt của bạn (mở bằng Notepad)'],
       ['`README.txt`', 'trợ giúp ngắn'],
       ['`bin\\boot.exe`', 'chương trình game 64-bit'],
       ['`bin\\bsp_guest.exe`', 'ảnh chương trình game mà `boot.exe` nạp (chỉ đọc)'],
       ['`bin\\renderer\\bsp_r4.dll`, `bin\\renderer\\analysis\\`', 'bộ vẽ Direct3D 11 và dữ liệu shader'],
       ['`bin\\clean\\replace.ini`', 'công tắc: hàm C++ nào của dự án được chạy (mục 7.2)'],
       ['`bin\\imports\\films\\bink64\\`', 'bộ giải mã phim `bink64.dll` kèm giấy phép và mã nguồn'],
       ['`bin\\build.txt`', 'tên bản build'],
       ['`user\\`', 'save và tuỳ chọn của bạn; `xlive_stub.ini` (đăng nhập offline; `name=` là tên hiện trong game, để trống = tên người dùng Windows)'],
       ['`logs\\`', 'tạo ra ở lần chạy đầu: log lần chạy cuối và lần trước']], [6, 11])

H2('3.2 Đặt thư mục')
pic('04_where_folders_go.png', 'Hình 4. Bên trái: dữ liệu game gốc (chỉ đọc). Bên phải: gói x64. Dòng game= trong boot.ini trỏ sang bên trái.')
N('Giải nén thư mục `BSP64` vào chỗ ghi được file, ví dụ `C:\\Games\\BSP64`.')
B('**Không** đặt trong `C:\\Program Files` hay `C:\\Program Files (x86)`: trình khởi động ghi vào thư mục của nó và sẽ dừng với báo “Cannot write the file ... not into Program Files”.')
B('Đường dẫn chỉ được có chữ không dấu (không tiếng Việt có dấu, không ký tự lạ).')
N('Dữ liệu game của bạn để nguyên chỗ cũ (`<thư mục game>`). Bản x64 chỉ **đọc**, không bao giờ ghi vào đó. '
  '`<thư mục game>` là thư mục có các thư mục con `movies`, `sound`, `models`, `terrain`, `scripts`, `universe`, ...', 2)
note('`setup.cmd` (Player) nhận thư mục game Steam hoặc bản bán lẻ đã cài nếu có đủ `movies`, `sound`, `models`, `interface`, `universe`, `scripts`. '
     'Chơi trọn game trên bản cài gốc chưa sửa có chạy được không' + XN + ': các bản build được thử với bộ dữ liệu riêng của dự án.')

H2('3.3 Chế độ Player tự ghi thư mục game')
pic('02b_player_mode.png', 'Chế độ Player (hình minh hoạ, chữ lấy từ setup.ps1): (1) tìm thấy game, (2) thư mục gói, (3) bấm y để ghi game=.')
P('`boot.ini` của gói có dòng `game=` để trống. Để `setup.cmd` điền vào:')
N('Bấm đúp `setup.cmd`, bấm **1** (Player).')
N('Nó tìm game ở các thư mục Steam và bản bán lẻ thường gặp (cả mọi thư viện Steam). Không thấy thì nó hỏi “Folder of the installed game (the one with movies, sound, models); Enter to skip”: gõ thư mục rồi Enter.')
N('Nó hỏi “Folder of the unpacked BSP64 package (with boot.ini)”: gõ ví dụ `C:\\Games\\BSP64` rồi Enter.')
N('Nó hiện `boot.ini game= now:` và `boot.ini game= after:`, rồi hỏi “Write game=... into ...\\boot.ini? [y/N]”: bấm **y** rồi Enter. File cũ được giữ thành `boot.ini.bak_<thời gian>`, chỉ dòng đó thay đổi. Nó không bao giờ ghi vào thư mục game.')
P('Không có `setup.cmd`: sửa dòng này bằng tay (mục 6.1).')
P('Trình khởi động chỉ đọc đúng dòng `game=`. Nó kiểm thư mục có tồn tại và có thư mục con `movies` và `sound`; nếu không sẽ báo “Game folder not found: (empty)” (hoặc đường dẫn nó đọc được) và chỉ chỗ cần sửa. '
  'Đường dẫn này cũng phải không dấu.')

H2('3.4 Chạy lần đầu')
N('Bấm đúp **`Battlestations Pacific x64.exe`**.')
N('Mỗi lần chạy, trình khởi động: kiểm gói đủ file (`bin\\boot.exe`, `bin\\bsp_guest.exe`, bộ vẽ, `bink64.dll`, dữ liệu shader); ghi độ phân giải màn hình và chế độ toàn màn hình vào '
  '`user\\user_folders\\csidl_5\\Battlestations-Pacific\\options.txt` (game luôn chạy theo cỡ màn hình); đổi log lần trước thành `*.previous`; chạy `bin\\boot.exe` không có cửa sổ console và chờ.')
N('Mỗi lúc chỉ chạy được một bản (“The game is already running”).')
pic('06_first_start.png', 'Hình 6. Màn hình chờ lúc khởi động (ảnh chụp thật). (1) dòng thông số.')
P('Dòng số nhỏ ở góc phải trên là overlay: tên bản build, khung hình/giây, thời gian mỗi khung, mức tải CPU và GPU. Phím **Scroll Lock** để ẩn/hiện; `overlay=0` trong `boot.ini` để tắt hẳn.')
pic('07_main_menu.png', 'Hình 7. Menu chính (ảnh chụp thật): (1) chơi, (2) tuỳ chọn, (3) thoát.')
pic('08_in_battle_overlay.png', 'Hình 8. Trong trận (ảnh chụp thật): (1) dòng thông số.')
P('**Thoát**: Quit ở menu chính, hoặc Esc trong trận rồi Exit program, hoặc Alt+F4. Nếu sau 10 giây game chưa đóng: mở Task Manager, kết thúc `boot.exe`, rồi báo lỗi (chương 9).')
pic('09_pause_exit.png', 'Hình 9. Menu tạm dừng (ảnh chụp thật): (1) về menu, (2) đóng game.')
P('Game không kết nối Internet.')

H2('3.5 Save, cài đặt và log nằm ở đâu')
pic('10_saves_logs.png', 'Hình 10. Mọi thứ của bạn nằm trong thư mục gói.')
table([['Thứ', 'Ở đâu (trong thư mục gói)'],
       ['Cài đặt trình khởi động', '`boot.ini`'],
       ['Save', '`user\\user_folders\\csidl_5\\Battlestations-Pacific\\save\\`'],
       ['Tuỳ chọn game (hình, tiếng, phím)', '`user\\user_folders\\csidl_5\\Battlestations-Pacific\\options.txt`'],
       ['Log lần chạy cuối', '`logs\\guest64.log`, `logs\\engine.log`, `logs\\out.txt` (lần trước: `*.previous`)'],
       ['Log bộ vẽ', '`bin\\bsp_r4lib.log`']], [5.5, 11.5])
P('Bản x64 có save riêng. Chơi bản này không đổi save của game gốc, và ngược lại.')

H2('3.6 Cập nhật bản mới mà vẫn giữ save')
pic('11_update.png', 'Hình 11. Chỉ chép launcher, README.txt và bin\\ (mũi tên đỏ). Giữ boot.ini và user\\ (khung xanh).')
N('Đóng game.')
N('Sao lưu: chép nguyên thư mục, ví dụ `C:\\Games\\BSP64` sang `C:\\Games\\BSP64_old`.')
N('Xoá thư mục `bin\\` cũ, rồi chép từ gói mới: `Battlestations Pacific x64.exe`, `README.txt` và `bin\\`.')
N('**Không chép** `boot.ini` và `user\\` của gói mới: giữ của bạn (cài đặt và save).')
N('Chạy game. `bin\\build.txt` cho biết tên bản.')
P('Những gì bạn đã sửa trong `bin\\clean\\replace.ini` sẽ bị file của bản mới thay: ghi lại trước rồi sửa lại. '
  'Nếu bản mới thêm dòng vào `boot.ini`, so bằng mắt với `boot.ini` của gói mới và chép thêm các dòng mới.')

H2('3.7 Quay lại bản cũ')
P('Đóng game, xoá `bin\\` và launcher, chép `bin\\` và `Battlestations Pacific x64.exe` từ bản sao lưu (`C:\\Games\\BSP64_old`) về. Nếu save hỏng, chép cả `user\\` từ bản sao lưu về.')
P('Muốn chơi lại game gốc 32-bit: mở nó từ thư mục của nó như trước. Bản x64 không đổi gì ở đó.')
brk()

H1('4. Cách B: tự build từ mã nguồn')
P('Mất khoảng hai giờ, phần lớn là lần build đầu. Cần các công cụ mục 6–10 ở chương 1; `setup.cmd` chế độ Builder cài giúp (chương 2), hoặc cài bằng tay (chương 6).')
pic('14_source_tree.png', 'Thư mục nguồn: (1) assets\\ là dữ liệu game + dữ liệu port, (4) out\\game là bản để chơi.')
N('**Clone** kho mã về đường dẫn không dấu, ví dụ `C:\\BSP\\BSP_Source`:')
code('git clone <địa chỉ kho mã> C:\\BSP\\BSP_Source')
N('**`assets\\`** (khoảng 25 GB, không có trong git trừ `assets\\layout.tsv`). Có hai loại file: **dữ liệu game** (model, texture, âm thanh, địa hình, ...) từ bản game của bạn; '
  'và **dữ liệu port**: `assets\\shaders\\` và `assets\\ref\\bsp_hybrid.exe`, không có trong game cài và không có trong git, đi kèm thư mục riêng `BSP_port_data` (chương 5). '
  'Cách đã ghi trong tài liệu là chép `assets\\` từ máy đã có (robocopy chỉ chép phần còn thiếu, chạy lại được), ví dụ:', 2)
code('robocopy <máy cũ>\\assets E:\\assets /E /R:1 /W:1 /MT:8\nrobocopy E:\\assets C:\\BSP\\BSP_Source\\assets /E /R:1 /W:1 /MT:8')
P('`python -B tools\\build\\assets.py scan <thư mục game>` xếp file của thư mục game vào `assets\\` (bằng hard link, nên thư mục game phải cùng ổ), nhưng **không** tạo `assets\\shaders\\` hay `assets\\ref\\`: hai thư mục đó luôn lấy từ dữ liệu port.')
note('Bản game cài thường có đủ mọi file game trong `layout.tsv` không' + XN + ' (danh sách có cả file của bản mod 32-bit).')
N('**Công cụ và build**: bấm đúp `tools\\setup\\setup.cmd`, bấm **2** (Builder). Nó cài phần còn thiếu rồi hỏi có build bằng `tools\\setup\\build_game.ps1` không. Tự chạy bước đó (ví dụ sau khi cài công cụ bằng tay) trong PowerShell:', 3)
code('cd C:\\BSP\\BSP_Source\npowershell -ExecutionPolicy Bypass -File tools\\setup\\build_game.ps1')
P('`build_game.ps1` kiểm Python, capstone, Visual Studio, Windows SDK, Git, ổ trống và `assets\\` (gặp lỗi thì in **ERROR** màu đỏ và dừng trước khi đổi gì), viết `local.json` cho máy này, build '
  '(`python -B build.py`, lần đầu một giờ trở lên), đặt dữ liệu game vào `out\\game` (`tools\\build\\assets.py place`, hard link: không tốn thêm chỗ), dựng chương trình cho người chơi trong `out\\game` '
  '(`tools\\package.py`), đặt dòng `game=` của `out\\game\\boot.ini` và kiểm kết quả. Tuỳ chọn: `-CheckOnly` chỉ kiểm, không đổi gì; `-SkipBuild` không build, chỉ dựng lại `out\\game`; `-Jobs N` số trình biên dịch chạy cùng lúc.')
N('**Chơi**: mở `out\\game\\Battlestations Pacific x64.exe`. Cài đặt ở `out\\game\\boot.ini`; save ở `out\\game\\user\\`.', 4)
pic('15_build_commands.png', 'Hình 13. Lệnh build: (1) chỉ kiểm, (2) làm tất cả, (3) về sau sau khi sửa code. Hình minh hoạ.')
P('**Cập nhật**: `git pull`, rồi chạy lại `tools\\setup\\build_game.ps1`. Chỉ phần thay đổi được build lại; `boot.ini` và save trong `out\\game\\user` được giữ.')
P('**Làm bằng tay** (trong thư mục kho mã; đóng game trước):')
table([['Lệnh', 'Làm gì'],
       ['`python -B build.py`', 'build; kết thúc bằng `ready: out/bin`. Ra `out\\bin\\bsp64.exe` (= `boot.exe` trong gói), `out\\bin\\renderer\\bsp_r4.dll`, `out\\bin\\bink64.dll`'],
       ['`python -B build.py --jobs 4`', 'ít trình biên dịch cùng lúc hơn (đỡ tốn RAM)'],
       ['`python -B build.py --translate`', 'dịch lại mã game'],
       ['`python -B tools\\package.py`', 'dựng thư mục cho người chơi `out\\package\\BSP64`'],
       ['`python -B tools\\package.py --to out\\game`', 'cài gói vào `out\\game`; thay `bin\\`, giữ `boot.ini` và `user\\`'],
       ['`python -B tools\\build\\assets.py check`', 'ra `check: 0 problems` khi `out\\game` dùng đúng file của `assets\\`'],
       ['`type out\\stamps\\built`', 'commit git mà bản build được tạo từ đó']], [6.5, 10.5])
P('Các lệnh này cũng có trong một công cụ chung `tools\\bspx\\bspx.cmd` (`bspx build`, `bspx pack`, `bspx assets check`), xem `tools\\bspx\\README.md`. '
  'Lệnh `install` của nó dành cho máy của dự án; người chơi không cần.')
P('Xoá được (bước build sau tạo lại): `out\\obj`, `out\\gen`, `out\\wrap`, `out\\image`, `out\\shaders`, `out\\stamps`, `out\\bin`, `out\\package`, `out\\run`. '
  '**Giữ**: `out\\game` (game đã cài, save của bạn), `assets\\` và `local.json`. Xoá `out\\obj` hay `out\\gen` thì lần build sau lại mất một giờ.')
brk()

H1('5. Dữ liệu port (không có trên GitHub)')
P('`assets\\shaders\\` (1.628 shader `.hlsl` đã dịch, 814 file shader `.pso`/`.vso` của game, `shfx_report.csv`, lớp thay thế cho tuỳ chọn hình và cache `.cso` đã biên dịch) '
  'và `assets\\ref\\bsp_hybrid.exe` (chương trình game đã vá mà bước build dịch) là **dữ liệu riêng của bản port**. Chúng không có trong game cài và không có trong git.')
note('**RIÊNG TƯ: chỉ dùng cho mình. Không tải lên, không đăng công khai dữ liệu port.**')
P('Dữ liệu này đi kèm một thư mục riêng `BSP_port_data` (ví dụ trên USB):')
pic('20_port_data.png', 'Thư mục BSP_port_data (hình minh hoạ): (1) script chép, (2) dữ liệu port; mũi tên: chỉ chép file còn thiếu vào <thư mục nguồn>\\assets.')
N('Chép cả thư mục `BSP_port_data` sang máy mới (hoặc cắm ổ). File `HUONG_DAN.txt` trong đó ghi lại các bước này.')
N('Bấm đúp **`copy_vao_repo.cmd`**. Nó hỏi “Thu muc ma nguon”: gõ thư mục mã nguồn, ví dụ `C:\\BSP\\BSP_Source`, rồi Enter. Nó kiểm thư mục có `tools\\setup\\setup.cmd`, rồi dùng robocopy chép **chỉ những file còn thiếu** vào `<thư mục nguồn>\\assets\\`; file đã có không bị ghi đè.')
pic('21_copy_script.png', 'copy_vao_repo.cmd (hình minh hoạ): (1) gõ thư mục mã nguồn, (2) xong thì chạy lại setup.cmd.')
N('Chạy lại `tools\\setup\\setup.cmd` (Builder, hoặc 3 Check only). Dòng “Game data (assets\\)” phải là PASS.')
P('Chép bằng tay: `BSP_port_data\\assets\\shaders\\` vào `<thư mục nguồn>\\assets\\shaders\\` và `BSP_port_data\\assets\\ref\\` vào `<thư mục nguồn>\\assets\\ref\\`. '
  'Cache shader `.cso` là tuỳ chọn: thiếu thì bộ vẽ biên dịch mỗi shader ở lần đầu dùng (vài trận đầu có thể hơi giật); setup báo INFO.')
brk()

H1('6. Cài bằng tay (dự phòng)')
P('Dùng khi `setup.cmd` không chạy được.')
H2('6.1 Người chơi')
P('Không phải cài gì. Cập nhật driver card màn hình, làm theo mục 3.1 và 3.2, rồi tự ghi thư mục game:')
pic('05_boot_ini_game.png', 'Sửa dòng game= (1) thành thư mục dữ liệu game của bạn (hình minh hoạ).')
N('Mở `boot.ini` của gói bằng Notepad (chuột phải, Open with, Notepad).')
N('Sau `game=` ghi thư mục game của bạn (thư mục có `movies`, `sound`, `models`), ví dụ `game=C:\\Games\\Battlestations Pacific`.')
N('Lưu (Ctrl+S), đóng Notepad. Rồi làm tiếp mục 3.4.')
H2('6.2 Người build')
P('**Bước 1. Build Tools for Visual Studio 2022** (visualstudio.microsoft.com, “Tools for Visual Studio”, “Build Tools for Visual Studio 2022”):')
pic('12_vs_build_tools.png', 'Hình 14. Bộ cài Visual Studio (hình minh hoạ): tick theo số 1 đến 4.')
N('Tick workload **Desktop development with C++**.')
N('Cột bên phải giữ tick **MSVC v143 - VS 2022 C++ x64/x86 build tools** và **Windows 11 SDK 10.0.26100** (hoặc mới hơn).')
N('Thư mục nào cũng được; setup tìm mọi bản Visual Studio 2022 đã cài.')
N('Bấm Install. Visual Studio 2022 bản nào cũng được (Build Tools, Community, Professional, ...) miễn có hai thành phần này.')
P('**Bước 2. Python 3.12 đến 3.15, 64-bit** (python.org):')
pic('13_python_installer.png', 'Bộ cài Python (hình minh hoạ): (1) Add python.exe to PATH là tuỳ chọn, (2) Install Now.')
N('“Add python.exe to PATH” là tuỳ chọn: setup vẫn tìm thấy Python khi không tick.')
N('Bấm Install Now.')
N('Mở cửa sổ PowerShell mới, chạy `py -3 -m pip install capstone` (hoặc để `setup.cmd`, Builder, cài giúp).')
P('**Bước 3. Git for Windows** (git-scm.com): để các lựa chọn mặc định.')
P('**Bước 4. Kiểm tra**: trong thư mục kho mã chạy `powershell -ExecutionPolicy Bypass -File tools\\setup\\setup.ps1 -Mode Builder -CheckOnly`; không được còn dòng FAIL (`tools\\setup\\build_game.ps1 -CheckOnly` kiểm `assets\\` và công cụ build theo cùng cách). Rồi làm tiếp chương 4.')
brk()

H1('7. Các cài đặt được phép sửa')
H2('7.1 boot.ini (trình khởi động)')
P('Sửa bằng Notepad, lưu, mở lại game. `1` = bật, `0` = tắt.')
table([['Dòng', 'Ý nghĩa'],
       ['`game=`', 'thư mục dữ liệu game (chỉ đọc). Phải có `movies` và `sound`'],
       ['`window=1`', 'cửa sổ game'],
       ['`input=1`', 'bàn phím và chuột'],
       ['`pad=1`', 'tay cầm (XInput)'],
       ['`sound=1`', 'âm thanh. `0`: dữ liệu tiếng vẫn được nạp (game cần) nhưng không phát ra'],
       ['`films=1`', 'phim'],
       ['`renderer=2`', '`2` = bộ vẽ Direct3D 11'],
       ['`sync=1`', '`1` = chờ màn hình (không xé hình); `0` = không chờ'],
       ['`msaa=4`', 'khử răng cưa `1`, `2` hoặc `4` (thấp = nhanh hơn)'],
       ['`render_thread=1`', '`1` = vẽ trên luồng riêng (nhanh hơn); thử `0` nếu hình lạ'],
       ['`overlay=1`', 'dòng số ở góc phải trên (Scroll Lock tắt/bật)'],
       ['`box=0`', '(dùng khi thử) lỗi ghi vào `logs\\start.txt` thay vì hiện hộp thoại']], [4, 13])
note('Một số `boot.ini` đã cài có dòng `less_draws=1` (“vẽ bóng ở xa thưa hơn”); mã nguồn trình khởi động không đọc dòng này' + XN + '.')

H2('7.2 bin\\clean\\replace.ini (công tắc)')
pic('16_replace_ini.png', 'Hình 16. replace.ini (hình minh hoạ): (1) công tắc module, (2) vệt sóng tàu, (3) mất tốc khi quay.')
P('Mã của game có hai bản trong chương trình này: bản **dịch tự động** từ chương trình game gốc, và một phần **viết lại bằng tay bằng C++**. `replace.ini` quyết định bản nào chạy.')
B('`tên=1`: phần C++ của dự án chạy. `tên=0`: mã dịch của game gốc chạy (hành vi gốc). Không cần build lại.')
B('Dòng có địa chỉ (`00BD30E0=0`, `0041F870:scene_untested=0`) bật/tắt từng hàm. Dòng mạnh nhất thắng: địa chỉ, rồi phần, rồi `all`.')
B('`[ship_wake]` `enabled=1`: vệt sóng mới sau tàu. `0` = tắt.')
B('`[turnloss]` `enabled=1`: tàu mất tốc khi quay. `0` = tắt. (Cần `[shipphys] mode=replace` trong `bsp_ultra.ini`.)')
P('Sửa file `bin\\clean\\replace.ini` (mỗi lần chạy trình khởi động chép nó sang `logs\\clean\\`; sửa bản chép không có tác dụng). Mỗi lần chỉ đổi một dòng; cập nhật sẽ thay file này.')

H2('7.3 bsp_ultra.ini (nâng cao)')
P('Cài đặt của các phần C++ (mục như `[shipphys]`, `[speed]`, `[perf]`). Trong cây nguồn là `config\\game\\bsp_ultra.ini`; chương trình ghi file nó dùng vào `logs\\guest64.log` (dòng `settings: ...`). '
  'Gói người chơi không có file này. Người chơi đặt bản riêng ở đâu' + XN + ' (chương trình tìm `bsp_ultra.ini` qua bảng đường dẫn của game trước, rồi tới `bin\\config\\game\\bsp_ultra.ini`). '
  'Đừng sửa trừ khi người phát triển nhờ.')
H2('7.4 Tuỳ chọn bộ vẽ')
P('Tuỳ chọn bộ vẽ là các dòng `renderer`, `sync`, `msaa`, `render_thread`, `overlay` của `boot.ini` (mục 7.1); mỗi lần chạy trình khởi động ghi chúng vào `bin\\boot\\d3d9.ini`, nên đừng sửa file đó. '
  'Tuỳ chọn hình trong game (menu Options) nằm ở `options.txt`.')
brk()

H1('8. Mod và model')
note('**Sao lưu trước**: trước khi thay bất kỳ file game nào, CHÉP (không chuyển) file gốc ra thư mục sao lưu.')
P('**Bản tự build**: dữ liệu game trong `out\\game` là hard link của file trong `assets\\` (một file, hai tên). Model nằm ở `assets\\models\\...` = `out\\game\\models\\...`.')
pic('18_models_hardlink.png', 'Hình 17. Một file model có hai tên: assets\\models và out\\game\\models.')
N('Sao lưu file model gốc (chép ra chỗ khác).')
N('Đặt model mới vào `out\\game\\models\\...` (cùng tên, cùng thư mục con).')
N('Đưa vào `assets\\`: `python -B tools\\build\\assets.py adopt <file trong out\\game>` (hoặc `python -B tools\\build\\assets.py sync` sau khi script mod ghi nhiều file; file cũ giữ thành `.__pre_sync`).')
N('Kiểm: `python -B tools\\build\\assets.py check` ra `check: 0 problems`.')
P('`assets.py place` đưa mọi file game về lại hard link của file trong `assets\\`; file khác tìm thấy trong game được giữ thành `<tên>.__pre_assets`.')
P('**Gói người chơi**: model được đọc từ `<thư mục game>\\models\\...`. Sao lưu file gốc trước khi thay. Model đặt trong `user\\` của gói có thay được bản trong thư mục game không' + XN + '.')
brk()

H1('9. Xử lý sự cố')
H2('9.1 Hộp báo lỗi')
pic('17_crash_dialog.png', 'Hình 18. Hộp báo lỗi (hình minh hoạ, chữ đúng như game hiện) và các file cần gửi.')
P('“The game stopped because of an error (code 0x3). ... Please send the logs folder: ...\\logs”')
N('Chép ngay cả thư mục `logs` (nén zip). Nó chỉ giữ lần chạy cuối và lần trước; lần chạy sau đổi các file thành `*.previous`.')
N('Gửi: thư mục `logs` (quan trọng nhất là `guest64.log`, `engine.log`, `out.txt`; lỗi hình thì gửi thêm `bin\\bsp_r4lib.log`), tên màn chơi và bạn đang làm gì (ví dụ: IJN11, vừa phóng ngư lôi), ảnh chụp nếu hình hoặc chữ bị lỗi.')
H2('9.2 Thông báo của trình khởi động')
table([['Thông báo', 'Cần làm'],
       ['Game folder not found ... set the line game=', '`game=` trong `boot.ini` trống hoặc sai: chạy `setup.cmd` (Player, mục 3.3) hoặc sửa bằng tay (mục 6.1)'],
       ['File missing ... / Folder missing ...', 'gói chép chưa đủ: chép lại cả thư mục'],
       ['The path of this folder has accented or non-English characters', 'chuyển thư mục sang đường dẫn không dấu, ví dụ `C:\\Games\\BSP64`'],
       ['The game folder path has accented or non-English characters', 'chuyển hoặc đổi tên thư mục dữ liệu game'],
       ['Cannot write the file ...', 'thư mục chỉ đọc (ví dụ trong Program Files): chuyển sang `C:\\Games`'],
       ['Cannot start bin\\boot.exe (error N). An antivirus program may be blocking it', 'cho phép thư mục gói trong phần mềm diệt virus, hoặc lấy file ra khỏi khu cách ly'],
       ['Cannot start the renderer (Direct3D 11)', 'cập nhật driver card màn hình; chi tiết trong `bin\\bsp_r4lib.log`'],
       ['The game is already running', 'đóng bản đang chạy (Task Manager: `boot.exe`)'],
       ['The game has not closed completely. Save your work and restart the PC.', 'khởi động lại Windows']], [7.5, 9.5])
H2('9.3 Lỗi thường gặp')
table([['Hiện tượng', 'Cần làm'],
       ['Màn hình đen', 'chờ (lần đầu lâu hơn), rồi cập nhật driver; thử `render_thread=0` trong `boot.ini`; gửi `bin\\bsp_r4lib.log`'],
       ['FPS thấp', '`msaa=2` hoặc `msaa=1`; giữ `render_thread=1`; tắt chương trình nặng khác. Overlay cho thấy FPS và mức tải CPU, GPU'],
       ['Hình bị xé', '`sync=1`'],
       ['Không có tiếng', 'kiểm `sound=1`; thiết bị âm thanh của Windows'],
       ['Diệt virus xoá hoặc chặn `boot.exe`', 'chương trình mới, chưa ký số: cho phép thư mục gói'],
       ['Tính năng mới chạy sai', 'tắt bằng công tắc trong `bin\\clean\\replace.ini`, ví dụ `[ship_wake]` `enabled=0`, hoặc dòng module `tên=0` (mục 7.2)'],
       ['Người build: “Game data (assets\\)” FAIL ở shader hoặc `ref\\bsp_hybrid.exe`', 'thiếu dữ liệu port: chương 5'],
       ['Người build: setup in FAIL hoặc ERROR', 'làm theo dòng đó: cài công cụ thiếu (`setup.cmd`, phím 2), chép lại `assets\\`, hoặc chuyển kho mã sang đường dẫn không dấu'],
       ['Người build: `link ...` hoặc `N files do not compile`', 'thông báo ghi tên file; chạy lại `python -B build.py` chỉ build phần còn lại']], [5.5, 11.5])

H1('10. Gỡ cài đặt')
pic('19_uninstall.png', 'Hình 19. (1) sao lưu save nếu muốn, (2) xoá thư mục gói. Game gốc không bị đổi.')
P('**Người chơi**')
N('Muốn giữ save? Chép `user\\` của thư mục gói ra chỗ khác trước.')
N('Đóng game, xoá thư mục gói (ví dụ `C:\\Games\\BSP64`). Không có gì khác được cài: trình khởi động chỉ ghi trong thư mục của nó và game giữ save, tuỳ chọn trong `user\\`. Thư mục dữ liệu game chỉ được đọc, không đổi.')
P('**Người build**')
N('Chép `out\\game\\user\\` ra chỗ khác nếu muốn giữ save.')
N('Xoá thư mục kho mã (`out\\game` là hard link của `assets\\`; xoá cả hai là xoá bản dữ liệu game của cây này, thư mục game gốc của bạn không bị đụng tới).')
N('Nếu không cần nữa: gỡ Build Tools for Visual Studio 2022 (Visual Studio Installer, Uninstall), Python và Git trong Windows Settings, Apps.')

H1('11. Còn cần xác nhận')
for t in ('Phần cài thật của `setup.cmd` (bước UAC, PowerShell 7) và menu của nó chưa chạy thật; mới thử phần kiểm và chạy thử (dry run).',
          'Gói người chơi được phát hành ở đâu, và các gói sau có kèm `setup.cmd` không.',
          'Chơi trọn game với `game=` trỏ vào bản cài gốc chưa sửa (bán lẻ / Steam) có chạy được không.',
          'Bản game cài thường có đủ mọi file game của `assets\\layout.tsv` không (dữ liệu port luôn lấy từ `BSP_port_data`).',
          'Người chơi đặt `bsp_ultra.ini` riêng ở đâu.', 'Dòng `less_draws` trong `boot.ini`.', 'Model đặt trong `user\\` có thay được bản trong thư mục game không.'):
    N(t)

out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(DOCS, 'HUONG_DAN_CAI_DAT.docx'); doc.save(out); print(out)
