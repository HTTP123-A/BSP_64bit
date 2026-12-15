# Lộ trình (chủ dự án, 15/12/2026)

1. Làm nốt lên 100% C++ (B10 -> B10.x): sửa và bật các hàm còn tắt, gỡ phần dịch máy.
2. Dọn mã nguồn, thư mục, dự án: C:\BSP chỉ còn BSP_Source; assets theo loại; đồ lạnh ở E:\BSP_cold.
3. Đưa một phần mã lên git: kho ngay tại BSP_Source, .gitignore bỏ dữ liệu nặng và riêng tư (model, texture, terrain, phim, âm thanh, exe gốc, save, khoá, đường dẫn máy).
4. Sửa model: các model còn lỗi hình / xấu (theo kế hoạch đã bàn với "Claude 1"). Giao Claude 1 (hồi hạn mức tối 15/12); điều phối viên soạn prompt và bối cảnh trong C:\BSP\CONTEXT.
5. Tối ưu: nạp được màn lớn, texture đẹp mà không giật.
6. Tính năng: tên lửa thành phím khác, vũ khí mới, rẽ sóng nước, vật lý đẹp, ...

## Ghi thêm (chủ dự án, 15/12)
- Gộp còn MỘT file exe: bệ khởi động `Battlestations Pacific x64.exe` + `bin\boot.exe` + `bin\bsp_guest.exe` thành một chương trình duy nhất (đọc boot.ini/replace.ini bên trong). Làm ở bước dọn mã nguồn (mục 2), sau khi bỏ hẳn phần dịch máy thì không còn cần bộ chuyển hàm qua replace.ini.

## Việc sau khi lên 100% (ghi 15/12)
- Chuột lọt sang màn hình phụ: khi rê chuột hết mép trái/phải, con trỏ ra màn phụ, bấm trúng app khác (có từ bản gốc, không do biên dịch). Hướng sửa: khi cửa sổ game đang được chọn thì giam con trỏ trong cửa sổ (ClipCursor theo vùng client, gọi lại khi đổi cỡ/di chuyển cửa sổ, thả ra khi mất focus, Alt+Tab, menu tạm dừng); cân nhắc dùng chuột raw input cho camera.
- Vệt sáng dưới nước (Trân Châu Cảng, phe Mỹ): xem C:\BSP\CONTEXT\reference\underwater_streaks.
- (15/12) Mạng: hiện thay lớp socket/phiên bằng hàm giả chạy offline (src/net/offline_stub.cpp). Sau này tự làm module mạng riêng để chơi online giữa chủ dự án và bạn.
- (15/12) Độ chính xác số thực đo được: luồng chính (vẽ, HUD, menu, khung hình) x87 24 bit = float; ~17 luồng việc của trận (vật lý, AI, bộ phận tàu) 53 bit = double. Bước tối ưu: viết lại bằng float/double tương ứng, SSE/AVX, -ffp-contract=off, không fast-math; hàm gọi từ cả hai loại luồng thì theo control word.
