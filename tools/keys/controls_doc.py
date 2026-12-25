"""Generate the PC controls reference. Run with --check for read-only validation."""
import argparse
from itertools import combinations
from pathlib import Path
import re

import keys_patch as layer

ROOT = Path(__file__).resolve().parents[2]
OVERLAY = Path("D:/BSP_work/b2011/data_B2011/overlay")
GAME = Path("C:/BSP/BSP_Source/out/game")
HEADINGS = ["Ship|Tàu chiến", "Plane|Máy bay", "Submarine|Tàu ngầm",
            "Map|Bản đồ", "Menu|Trình đơn", "Camera|Góc nhìn"]

# Section index(es), mode, then Controls row and player-facing labels.
# Modes distinguish mutually exclusive uses of e.g. W in flight and bomber view.
LAYOUT = """
@02 Steering|Điều khiển tàu
speedup|Increase speed|Tăng tốc
slowdownreverse|Slow down or reverse|Giảm tốc hoặc lùi
steerleft|Steer left|Rẽ trái
steerright|Steer right|Rẽ phải
repair|Repair|Sửa chữa
launchcarriedunits|Deploy carried units|Triển khai đơn vị trên tàu
@2 Depth|Độ sâu
emerge|Surface|Nổi lên
dive|Dive|Lặn xuống
@02 Weapons, if equipped|Vũ khí nếu có trang bị
fire|Fire|Khai hỏa
waa|Anti-aircraft guns|Pháo phòng không
wartillery|Artillery|Pháo chính
wtorpedo|Torpedoes|Ngư lôi
wdc|Depth charges|Bom chìm
nextweapon|Next weapon|Vũ khí tiếp theo
prevweapon|Previous weapon|Vũ khí trước
Smokescreen / Sub missile salvo|Smoke screen or submarine missile salvo|Thả màn khói hoặc bắn loạt tên lửa từ tàu ngầm
@2 Weapons|Vũ khí
Sub missile (single)|Fire one missile|Bắn một tên lửa
Sub decoy|Deploy decoy|Thả mồi bẫy
@0 Ship weapons|Vũ khí trên tàu
Searchlight|Searchlight|Đèn pha
Star shell|Flare (star shell)|Pháo sáng
Next shell kind|Next shell type|Đổi loại đạn pháo
Target lock (crosshair)|Lock target under crosshair|Khóa mục tiêu trong tâm ngắm
@012 Missiles, if equipped|Tên lửa nếu có trang bị
Anti-ship missiles|Anti-ship missile group|Nhóm tên lửa chống hạm
SAM missiles|Anti-air missile group|Nhóm tên lửa phòng không
Next missile type|Change missile type|Đổi loại tên lửa
@0 Carrier air group panel|Bảng phi đội tàu sân bay
Air group preset 1|Load air group preset 1|Nạp cấu hình phi đội 1
Air group preset 2|Load air group preset 2|Nạp cấu hình phi đội 2
Air group preset 3|Load air group preset 3|Nạp cấu hình phi đội 3
IC_AG_SAVE_1|Save air group preset 1|Lưu cấu hình phi đội 1
IC_AG_SAVE_2|Save air group preset 2|Lưu cấu hình phi đội 2
IC_AG_SAVE_3|Save air group preset 3|Lưu cấu hình phi đội 3
Air group launch all|Launch all air groups|Cho tất cả phi đội cất cánh
@03 Fleet orders|Lệnh hạm đội
Fleet merge|Merge fleets|Gộp hạm đội
Fleet split|Split fleet|Tách hạm đội
@1 Flight|Bay
pitchup|Pitch up|Ngóc mũi
pitchdown|Pitch down|Chúi mũi
rollleft|Roll left|Nghiêng trái
rollright|Roll right|Nghiêng phải
speedup|Increase speed|Tăng tốc
slowdown|Reduce speed|Giảm tốc
turbo|Boost|Tăng lực
rudderleft|Yaw left|Xoay mũi trái
rudderright|Yaw right|Xoay mũi phải
fire|Fire or drop bombs|Bắn hoặc thả bom
bombmode|Bomb mode|Chế độ ném bom
togglezoomaamode|Toggle zoom or gunner role|Đổi mức thu phóng hoặc vai trò xạ thủ
mouselook|Free look|Nhìn tự do
@1 Free look|Nhìn tự do
mouselookup|Look up|Nhìn lên
mouselookdown|Look down|Nhìn xuống
mouselookleft|Look left|Nhìn trái
mouselookright|Look right|Nhìn phải
@1 Bomber controls|Điều khiển máy bay ném bom
aapitchup|Pitch up|Ngóc mũi
aapitchdown|Pitch down|Chúi mũi
aarollleft|Roll left|Nghiêng trái
aarollright|Roll right|Nghiêng phải
@5 Ship and submarine view|Góc nhìn trên tàu chiến và tàu ngầm
lookup|Look up|Nhìn lên
lookdown|Look down|Nhìn xuống
lookleft|Look left|Nhìn trái
lookright|Look right|Nhìn phải
zoomtoggle|Toggle zoom|Bật hoặc tắt thu phóng
zoomin|Zoom in|Phóng to
zoomout|Zoom out|Thu nhỏ
@3 Tactical map|Bản đồ chiến thuật
showmap|Open or close map|Mở hoặc đóng bản đồ
cursorup|Move cursor up|Di chuyển con trỏ lên
cursordown|Move cursor down|Di chuyển con trỏ xuống
cursorleft|Move cursor left|Di chuyển con trỏ sang trái
cursorright|Move cursor right|Di chuyển con trỏ sang phải
mapzoomin|Zoom in|Phóng to
mapzoomout|Zoom out|Thu nhỏ
mapjumpin|Take control of unit|Điều khiển đơn vị
maptargetjoin|Target, move or join|Chọn mục tiêu, di chuyển hoặc gia nhập
mapcleartarget|Clear target|Bỏ mục tiêu
maptoggleobjectives|Show or hide objectives|Hiện hoặc ẩn mục tiêu
mapfilter|Filter map|Lọc bản đồ
@3 Formation editor|Chỉnh đội hình
Formation zoom in|Zoom in|Phóng to
Formation zoom out|Zoom out|Thu nhỏ
Formation pan (hold)|Pan (hold)|Di chuyển góc nhìn (giữ)
@4 In game and in menus|Trong trận và trong trình đơn
Screenshot|Take screenshot|Chụp màn hình
@4 Navigation|Điều hướng
menuup|Move up|Lên
menudown|Move down|Xuống
menuleft|Move left|Trái
menuright|Move right|Phải
apply|Confirm|Xác nhận
back|Go back|Quay lại
@4 In game|Trong trận
pause|Pause|Tạm dừng
chat|Chat|Trò chuyện
commandmenu|Open command menu|Mở trình đơn lệnh
powerups_toggle|Toggle power-ups|Bật hoặc tắt vật phẩm hỗ trợ
@4 Unit selection|Chọn đơn vị
previousunit|Previous unit|Đơn vị trước
nextunit|Next unit|Đơn vị tiếp theo
previousformation|Previous formation|Đội hình trước
nextformation|Next formation|Đội hình tiếp theo
@4 Repair panel|Bảng sửa chữa
overlayup|Move up|Lên
overlaydown|Move down|Xuống
overlayleft|Move left|Trái
overlayright|Move right|Phải
@4 Orders|Ra lệnh
jumpin|Take control|Trực tiếp điều khiển
targetjoin|Target or join|Chọn mục tiêu hoặc gia nhập
cleartarget|Clear target|Bỏ mục tiêu
@4 Support manager|Bảng hỗ trợ
secondary_target|Secondary target|Mục tiêu phụ
launch|Launch attack|Phát động tấn công
change_weapon|Change weapon|Đổi vũ khí
jump_in|Take control|Trực tiếp điều khiển
land|Land|Hạ cánh
"""

KEYS = dict(SYSRQ="Print Screen", LMENU="Left Alt", LSHIFT="Left Shift",
            LCONTROL="Left Ctrl", PGUP="Page Up", PGDOWN="Page Down",
            BACK="Backspace", RETURN="Enter", SLASH="/", EQUALS="=", MINUS="-")
MOUSE = {0: "Left click|Chuột trái", 1: "Right click|Chuột phải",
         2: "Middle click|Chuột giữa", 8: "Mouse X|Chuột ngang",
         9: "Mouse Y|Chuột dọc", 10: "Wheel|Con lăn"}


def load():
    tables = {}
    for name in layer.FILES:
        path = Path("scripts/datatables") / name
        source = OVERLAY / path
        tables[name] = layer.read(source if source.is_file() else GAME / path)
    return layer.patched(tables)


def bindings(tables):
    inputs, setup, presets = (tables[f] for f in layer.FILES)
    if layer.default_preset(presets) != "FE_pc.cs_cp_keyboard":
        raise ValueError("Unexpected default preset")
    rows = layer.menu_rows(setup)
    defaults = layer.defaults(presets)
    names = {v: n[3:] for n, v in layer.constants(inputs).items() if n.startswith("KC_")}
    mods = {r[1] for r in layer.ROWS}
    code = layer.code(inputs)
    result = [[] for _ in HEADINGS]
    for line in LAYOUT.strip().splitlines():
        if line.startswith("@"):
            sections, mode = line[1:].split(" ", 1)
            continue
        name, label = line.split("|", 1)
        if name.startswith("IC_AG_SAVE_"):
            body = code[slice(*layer.row_span(code, name))]
            chords = re.findall(r'IDT_KEYBOARD, KC_(\w+).*?IDT_KEYBOARD, KC_([LR]SHIFT)', body)
            if len(chords) != 2 or chords[0][0] != chords[1][0]:
                raise ValueError(name)
            keys = ["Shift+" + chords[0][0]]
            row, mod = None, True
        else:
            section = "air" if sections == "1" else "command" if sections in ("3", "4") and name != "Screenshot" else "sealandaa"
            row = ("FE_pc.cs_" + section, "FE_pc.cs_" + name if name.islower() else name)
            mod = bool(mods.intersection(rows[row])) or name.startswith("Formation ")
            keys = []
            for device, number in defaults.get(row, []):
                if device == 0:
                    key = names[number]
                    keys.append(KEYS.get(key, key.title()))
                elif device == 1:
                    keys.append(MOUSE[number])
                else:
                    raise ValueError((row, device))
        for index in sections:
            result[int(index)].append((row, label, keys, mode, mod))
    covered = {r[0] for group in result for r in group}
    missing = {r for r, keys in defaults.items() if keys} - covered
    if missing:
        raise ValueError(f"Undocumented preset rows: {sorted(missing)}")
    return result

def conflicts(tables, sections):
    live = layer.live_with(tables)
    # Some panels span tables (for example, fleet orders and map controls).
    keyboard = [(row, key) for row, slots in layer.defaults(tables["controlpresets.lua"]).items()
                for device, key in slots if device == 0]
    for (a, x), (b, y) in combinations(keyboard, 2):
        if x == y and a != b and live(a, b):
            yield f"DIK {x}: {a[1]} / {b[1]}"
    for heading, rows in zip(HEADINGS, sections):
        for a, b in combinations(rows, 2):
            for key in set(a[2]).intersection(b[2]):
                # Mouse axes represent both directions. Separate panels reuse buttons.
                if key in (MOUSE[8], MOUSE[9], MOUSE[10]):
                    continue
                if (a[3] == b[3] or heading.startswith(("Ship", "Submarine"))
                        or any(r[0] and r[0][1] == "Screenshot" for r in (a, b))
                        or (heading.startswith("Plane") and "Missiles" in (a[3] + b[3]))):
                    yield f"{heading.split('|')[0]}: {key} — {a[1].split('|')[0]} / {b[1].split('|')[0]}"


def render(sections, vi):
    def tr(value):
        return value.split("|")[vi] if "|" in value else value

    shot = next(keys[0] for row, _, keys, _, _ in sections[4] if row and row[1] == "Screenshot")
    lines = [tr("# Default PC controls|# Phím điều khiển mặc định trên PC"), "",
             tr(f"Press **{shot}** to take a screenshot in game or in menus.|Nhấn **{shot}** để chụp màn hình trong trận hoặc trong trình đơn."), "",
             tr("**★** marks mod controls. A dash means no preset binding. Keys can change function between panels. Either Shift key saves a preset.|**★** đánh dấu các phím của bản mod. Dấu gạch ngang nghĩa là chưa gán phím. Chức năng của phím tùy thuộc vào bảng đang mở. Có thể dùng Shift trái hoặc phải để lưu cấu hình."), "",
             tr("Generated by `python tools/keys/controls_doc.py` from `Inputs.lua`, `keyboardsetup.lua` and `controlpresets.lua` with `keys_patch.py` applied in memory. Saved profiles may differ.|Tạo bằng `python tools/keys/controls_doc.py` từ `Inputs.lua`, `keyboardsetup.lua` và `controlpresets.lua` sau khi áp dụng `keys_patch.py` trong bộ nhớ. Hồ sơ đã lưu có thể dùng phím khác."), ""]
    for title, rows in zip(HEADINGS, sections):
        lines.extend(["## " + tr(title), "",
                      "| " + tr("Action|Thao tác") + " | " + tr("Default key|Phím mặc định") + " | " + tr("Note|Ghi chú") + " |",
                      "|---|---|---|"])
        for _, label, keys, mode, mod in rows:
            key = " / ".join(tr(k) for k in keys) or "—"
            lines.append(f"| {'★ ' if mod else ''}{tr(label)} | {key} | {tr(mode)} |")
        lines.append("")
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="check conflicts, planted duplicate and generated files")
    args = parser.parse_args()
    tables = load()
    sections = bindings(tables)
    errors = list(conflicts(tables, sections))
    if errors:
        raise SystemExit("\n".join(errors))
    if args.check:
        plant = tables.copy()
        before = plant["controlpresets.lua"]
        start = before.index('["Target lock (crosshair)"] = {')
        searchlight = layer.defaults(before)[(layer.SEA, "Searchlight")][0][1]
        plant["controlpresets.lua"] = before[:start] + re.sub(
            r'("key"\] = )\d+', lambda m: m[1] + str(searchlight), before[start:], count=1)
        if not any("Searchlight" in error and "target" in error.lower()
                   for error in conflicts(plant, bindings(plant))):
            raise SystemExit("Missed planted ship duplicate")
    for vi, suffix in enumerate(("", "_vi")):
        path = ROOT / "docs" / f"controls_default{suffix}.md"
        content = render(sections, vi)
        if args.check:
            if not path.exists() or path.read_text(encoding="utf-8") != content:
                raise SystemExit(f"Regenerate {path.name}")
        else:
            path.write_text(content, encoding="utf-8", newline="\n")
    if args.check:
        print("Controls OK: six contexts, planted duplicate caught, both references current")


if __name__ == "__main__":
    main()
