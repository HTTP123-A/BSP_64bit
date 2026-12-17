# Kế hoạch sau khi port xong (chốt 17/12/2026)

Chủ dự án quyết định: **làm xong việc port trước** (bật hết hàm C++, bỏ lớp guest). Sau đó mới nghiên cứu ba mảng dưới đây. Trước khi làm thì đo, và chất lượng hình không được giảm.

## 1. Tối ưu hiệu năng

Hiện tại GPU chạy 80–100% trong trận nặng, tức là GPU đang là nút cổ chai. Vì vậy làm phía GPU trước, phía CPU sau.

**Bước 0: đo.** Gắn bộ hẹn giờ GPU vào từng lượt vẽ (biển, bọt, khói/hạt, bóng đổ, hậu kỳ, tàu, HUD) trong lớp DX11, và đo CPU theo từng khung hình bằng sampler.

**Phía GPU (khả thi cao):**
- Vẽ khói, lửa, bọt và hạt trong suốt ở nửa độ phân giải, rồi ghép lại, để giảm vẽ chồng.
- Gộp lệnh vẽ (instancing) cho tàu, máy bay và đạn cùng loại.
- Loại bỏ vật ngoài khung nhìn hoặc bị che; LOD và impostor cho tàu ở xa.
- Bóng đổ: cập nhật vật đứng yên thưa hơn, chọn cascade hợp lý.
- Upscale FSR (MIT) hoặc độ phân giải động.
- Nén texture BC7, mipmap đúng.

**Phía CPU (để hết giật):**
- Thay Lua 5.1 bằng LuaJIT (MIT, cùng API 5.1). Làm sau nấc 2, khi Lua giữ handle thay vì con trỏ.
- Chuyển vị trí súng, hoạt cảnh và thông số tàu thành bảng C++ (theo luật gom source sạch theo bảng).
- Dùng Rust cho phần dễ văng (bảng, bộ đệm, đa luồng). Mục đích là an toàn, không phải tốc độ.
- Bảng tra (LUT) chỉ dùng cho hàm nóng đã đo (đường đạn, bảng tầm bắn).
- Thay `std::map` (cây đỏ-đen) bằng mảng phẳng hoặc bảng băm sau nấc 2.
- Tách mô phỏng và vẽ ra các luồng riêng, dùng hệ thống job đa nhân. Đây là việc lớn nhất, làm sau cùng.

**Thứ tự:**
1. Đo.
2. FSR, gộp lệnh vẽ, giảm vẽ chồng hạt, loại vật bị che.
3. Tối ưu lưới, LOD, bóng đổ.
4. LuaJIT và dữ liệu tàu thành bảng.
5. Đa luồng.

Ước lượng chưa đo: bước 1–2 có thể tăng khoảng 20–40% fps trong trận nặng.

## 2. Làm đẹp model
- Xem docs/mod/TODO_MODEL_ENHANCE.md và MODEL_ISSUES_2026-12-07.md.
- Ảnh đại diện tàu và máy bay trên màn chọn: render lại từ model của mình. Bỏ ảnh có logo của game khác.
- Tối ưu lưới lúc nạp bằng meshoptimizer (MIT). Đổi sang glTF giúp công cụ nhập model, không tự làm game nhanh hơn.
- Chỉ dùng model CC BY/CC0. Ảnh tham khảo không bao giờ dùng làm texture.

## 3. Tính năng mới
- Nhóm vũ khí tên lửa 5/6, sóng đẹp hơn, vật lý đẹp hơn, vũ khí mới (xem ROADMAP mục 6).
- Thử ở bản lab trước, rồi gom thành bảng hoặc module sạch.
- Dashboard: làm đẹp và thêm tính năng đặc biệt khi mọi mục trên web đạt 100%.

## 4. Linux (ước tính 17/12, chưa đo)
- **Cách 1: chạy bản Windows qua Proton/Wine + DXVK.**
  - Khả thi cao, ít việc: kiểm âm thanh FMOD qua Wine, xlive tự viết, chuột/phím và đường dẫn save.
  - Hiệu năng ước tính khoảng 85–100% so với Windows. Dùng cache shader của DXVK để hết giật lúc đầu.
  - Đo trên một máy Linux có màn hình, cùng màn và cùng cảnh so với Windows. A40 chỉ dùng để thử logic (không màn hình, fps qua lớp giả lập không chuẩn).
- **Cách 2: bản Linux gốc (native).**
  - Cần xong nấc 2 (bỏ lớp guest) trước.
  - Phải làm: vẽ DX11 sang Vulkan/OpenGL, cửa sổ và phím bằng SDL2, FMOD bản Linux (xem giấy phép), nạp file, mạng.
  - Logic game đã chạy được trên Linux (harness).
  - Hiệu năng ngang hoặc hơn Windows. Việc tính bằng tuần, chỉ làm khi muốn có bản Linux chính thức.

## 5. Open-source references (checked 17/12; read only, no code or models copied unless the licence allows it)
- Late-Qing-Naval-Combat-Demo (MIT): armour penetration, damage and fleet tactics formulas. Use when rebalancing health, armour and damage.
- BoatAttack (Unity Companion License, Unity only): ideas only. Gerstner waves and multi-threaded buoyancy, for the optimisation section.
- LOTUSim (EPL-2.0): hydrodynamics ideas only. Copying its code would require open-sourcing that part under the EPL.
- Corsairs (MIT): third-person ship control and cannon aiming. Little value.
- Sinking the Bismarck and NavySimulation: no licence, so read only.
- wowsunpack / wows-depack: not used. The data they unpack belongs to World of Warships.
