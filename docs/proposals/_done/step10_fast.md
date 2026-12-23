<!-- status: done (archived 2026-12-22, finished work) -->
# Bước 10 rút gọn còn khoảng 1 tuần (15/12/2026, theo yêu cầu của chủ dự án)

Kế hoạch gốc: `step10_plan.md` (G0 đến G7, khoảng 1,5–3 tháng). Bản này chạy song song những gì làm được cùng lúc, và thay cách "đếm trước rồi mới xoá" bằng **xoá mạnh tay nhưng có lưới an toàn**.

## Ý chính: xoá một lần thật lớn, nhưng có lưới an toàn
Không xoá mù ngay. Mỗi thân hàm bị "xoá" được thay bằng một **bẫy** nhỏ:
1. Ghi `LIFTED_HIT <địa chỉ>` vào log.
2. Gọi bản cũ của hàm đó, lúc này nằm trong `cold_lifted.dll`, một DLL riêng chứa các thân hàm đã chuyển ra.

Như vậy game không văng, và log của 30 phút chơi trên Lenovo cho biết chính xác hàm nào còn được gọi.

- Vòng 1 (bản K1): chuyển cùng lúc khoảng 39.900 hàm "không ai gọi" và khoảng 24.500 thân hàm đã có C++ thay ra `cold_lifted.dll`.
- Chạy thử 30 phút trên Lenovo: màn thường, Truk, 2 trận đánh, vào và thoát màn 6 lần, đứng yên ở menu.
- Hàm nào xuất hiện trong `LIFTED_HIT` thì **giữ lại**: đưa về exe, hoặc viết C++ cho nó.
- Vòng 2 (bản K2): **xoá thật** những hàm không bị gọi lần nào, bỏ hẳn `cold_lifted.dll`. Thử 30 phút lần nữa. Văng thì lùi về K1. Log của K1 cho biết phải trả lại hàm nào.
- Bản chơi (player build) của chủ dự án chỉ nhận K2 sau khi K2 qua bài thử trên Lenovo.

So với kế hoạch gốc: gộp G0 + G1 + G3 thành 2 vòng, khoảng 2 ngày thay vì 2 tuần.

## Lịch 7 ngày (các dòng cùng ngày chạy song song)
| Ngày | Luồng A: xoá phần dịch máy | Luồng B: một cây nguồn + 1 exe | Luồng C: C++ cho phần còn lại | Luồng D: công cụ |
|---|---|---|---|---|
| 1 | Bộ sinh bẫy + `cold_lifted.dll`; dựng K1 | BSP_Source dựng được boot.exe giống autotrain_x (G2 bắt đầu) | Viết C++ cho các hàm trong `reachable_lifted.txt`, xếp theo số lần gọi | Thiết kế `bspx` (xem dưới) |
| 2 | K1 chạy 30 phút trên Lenovo, rồi có danh sách LIFTED_HIT | G2: chuyển các module | Tiếp, theo farm (a40, tối đa 100 luồng) | `bspx` bản 1: build, pack, install, gate |
| 3 | Dựng K2 (xoá thật), chạy 30 phút | G2 xong: một cây nguồn | Tiếp; gỡ 4 đảo mã nhúng | `bspx` cho Linux (farm) |
| 4 | K2 vào bản chơi nếu qua bài thử | G6: launcher gộp vào boot.exe, bsp_guest thành tài nguyên nhúng, renderer link tĩnh | Tiếp | Chuyển các script cũ sang `bspx` |
| 5 | Vòng K3: bỏ bộ điều phối địa chỉ ở các chỗ C++ gọi C++ (78.951 dòng) | 1 exe + bink64.dll, thử trên Lenovo | Tiếp | |
| 6–7 | Thử 30 phút mỗi bản, sửa lỗi | | | |

Kết quả sau 1 tuần:
- phần dịch máy giảm mạnh, chỉ còn các hàm thật sự chạy mà chưa có C++;
- một cây nguồn duy nhất;
- 1 exe (cộng bink64.dll, bắt buộc tách riêng vì giấy phép LGPL).

**Còn lại sau 1 tuần** (không rút gọn được an toàn):
- G5: bỏ phần giả lập CPU và x87, 3–6 tuần, vì 102 nghìn chỗ `m32(` phải sửa từng chỗ;
- G7: bố cục 64-bit thật, tuỳ chọn.

## Công cụ gộp: `bspx`
Hiện có hàng trăm script: Python, PowerShell, bash, các thư mục tools_mmod, bsptool, autotrain, farm. Gộp chúng thành **một chương trình duy nhất có nhiều lệnh con**.
- **Windows:** `bspx.exe` (Python, đóng gói một file bằng PyInstaller hoặc zipapp + embeddable Python có sẵn trong repo).
- **Ubuntu:** `bspx` (cùng mã nguồn, zipapp chạy bằng python3 có sẵn; không cần sudo hay pip).

Lệnh con:
- `bspx build`
- `bspx pack`
- `bspx install`: thay `install_pkg.sh`; có snapshot, sao lưu save và kiểm file đang bị khoá.
- `bspx gate lenovo <kịch bản>`
- `bspx farm replay|judge`
- `bspx lift`: dịch ngược hoặc sinh lại hàm dịch máy
- `bspx ini on|off`
- `bspx progress`
- `bspx model ...`

Điều khiển đa luồng và có kiểm soát qua tham số chung:
- `--threads N` và `--priority idle`;
- `--host a40|big|win4060` (tôn trọng giới hạn của từng máy: win4060 tối đa 6 luồng và 8 GB; a40 tối đa 100 luồng);
- `--dry-run`;
- mọi lệnh ghi log vào `logs/bspx/`;
- tự từ chối ghi khi game đang chạy.

Ngày 1–4 của luồng D. Script cũ vẫn giữ lại, `bspx` gọi chúng cho tới khi chuyển xong.

## Rủi ro
- **Đường gọi gián tiếp:** hàm chỉ chạy trong trận hiếm hoặc màn đặc biệt sẽ không lộ ra trong 30 phút chơi thử. Vì vậy K1 giữ lưới `cold_lifted.dll` thêm vài ngày trong bản chơi, rồi mới tới K2.
- **Bản cài bị lỗi:** lùi bằng bản sao lưu mà `install_pkg` tạo ra.
