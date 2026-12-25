# M8: chạy thử bản Linux trên big (hướng dẫn cho chủ dự án)

Gói Linux là một thư mục, khoảng 163 MB, gồm:

- bộ khởi động `bsp.sh`;
- chương trình `bin/bsp_native`;
- các thư viện DXVK và Bink trong `lib/`;
- shader cache;
- các file riêng của bản port trong `game/`.

Gói **không** có dữ liệu game: model, địa hình và âm thanh vẫn nằm trong thư mục game của bạn. Gói chỉ đọc thư mục đó, không ghi vào.

Gói này đã chạy ẩn trên big: trận IJN11, điều khiển bằng bàn phím và chuột, lưu và tải. Nó cũng đã chạy trong một container Ubuntu 22.04.
Chưa ai thử bản có cửa sổ hiện trên màn hình và có tiếng: Claude không được phép mở cửa sổ hay phát tiếng. M8 là lần đầu bạn thử hai điều đó.

## 1. Chép gói ra chỗ riêng (trên big, đăng nhập desktop)

```bash
mkdir -p ~/BSP && cp -r ~/bsp_ci/agents/lxm1/pkg ~/BSP/bsp_linux
cd ~/BSP/bsp_linux
```

Khi đã có bản phát hành Linux (`release.py install L20.x --linux`), gói nằm sẵn ở `~/bsp_release/current` trên big. Bản trước đó vẫn giữ ở `~/bsp_release/previous`. Muốn quay về bản trước thì chạy `release.py rollback L20.x --linux`.

Muốn chạy trên máy khác thì chép nguyên thư mục `pkg` sang. Máy đó cần Ubuntu 22.04 trở lên. Trên pctest phải cài thêm SDL2 trước:

```bash
sudo apt install libsdl2-2.0-0
```

## 2. Chỉ cho gói biết thư mục game

Chọn một trong hai cách:

```bash
# cách 1: mỗi lần chạy
export BSP_GAME_DIR=~/bsp_ci/game_data_b20

# cách 2: ghi một lần, các lần sau tự đọc
mkdir -p ~/.local/share/bsp && echo "game_dir=$HOME/bsp_ci/game_data_b20" > ~/.local/share/bsp/bsp.conf
```

Thư mục game đúng là thư mục có `scripts/`, `models/`, `sound/`, …

## 3. Kiểm tra máy

```bash
./bsp.sh --selftest
```

Lệnh này phải in `BSP SELFTEST PASS`. Nếu có dòng `FAIL`, dòng đó ghi luôn gói apt cần cài.
Lần chạy đầu tiên, `bsp.sh` tự kiểm tra như vậy một lần. Nếu có lỗi thì nó dừng lại trước khi mở game.

## 4. Chạy game, có cửa sổ và có tiếng

```bash
./bsp.sh
```

- Từ 24.12 không cần biến `G64_LIVE_*` nào nữa: `bsp.sh` mở game toàn màn hình theo độ phân giải của desktop, có tiếng, có phim, bật VSync, như bản Windows. (CHƯA THỬ trên màn hình thật.)
- Muốn đổi thì sửa `~/.local/share/bsp/run/boot.ini`. File này có cùng các dòng với `boot.ini` của Windows (`sound=`, `films=`, `sync=`, `fps_cap=`, …) và được tạo ở lần chạy đầu tiên. Độ phân giải và chế độ cửa sổ thì chỉnh trong Options > Video của game.
- Bộ trộn đã có limiter nên tiếng không vượt quá mức tối đa. Nên vặn nhỏ loa ở lần đầu.
- Chạy ẩn để kiểm thử (không cửa sổ, không tiếng, không phim): `G64_LIVE_window=0 ./bsp.sh`.
- Muốn bỏ logo đầu game thì thêm tham số: `./bsp.sh skipLogos`.

Log, ảnh chụp và các file mà game ghi ra đều nằm trong thư mục chạy, không ghi vào gói. Nếu gói bị ghi vào, lần chạy sau bước tự kiểm tra sẽ báo lỗi.

Lưu game và hồ sơ nằm ở `~/.local/share/bsp/save`. Log và các file của lần chạy nằm ở `~/.local/share/bsp/run`.
Muốn chơi lại từ đầu như máy mới thì xoá thư mục `~/.local/share/bsp`.

## 5. Nên thử gì (theo thứ tự)

1. **Menu chính.** Bấm lên, xuống, Enter, Esc. Rê chuột và bấm chuột vào các nút. Hình phải giống bản Windows.
2. **Single Player → Japanese Campaign → Pearl Harbor.** Bấm qua briefing, mục tiêu, chọn đơn vị và độ khó. Phim mở đầu phải chạy và có tiếng.
3. **Lái máy bay Zero:**
   - W và S: tăng và giảm tốc;
   - A và D: bẻ lái;
   - chuột: nghiêng và ngóc/chúi;
   - chuột trái: bắn.
4. **Tiếng.** Phải nghe tiếng máy bay, tiếng súng, nhạc và tiếng nổ. Tiếng không được rè hay vỡ khi đánh nhau to.
5. **Esc mở menu tạm dừng.** Thử Options (Video, Sound), rồi QUIT MISSION → YES để về menu chính.
6. **Tay cầm.** Nếu có tay cầm Xbox hoặc PS: cắm vào, rồi thử trong menu và khi lái. Phần này đã thử bằng tay cầm ảo, chưa thử tay cầm thật.
7. **Lưu và tải.** Thử thêm một màn tàu (ví dụ IJN11 trong Tactical Library hoặc chiến dịch nếu đã mở). Chơi đến checkpoint, thoát, chạy lại, rồi Continue.
8. **Tốc độ khung hình.** Card 3080 chạy chạm giới hạn 60 khung/giây khi chạy ẩn.

## 6. Khi có lỗi

Gửi cho Claude các thứ sau:

- dòng cuối của cửa sổ terminal;
- các file `guest64.log`, `out.txt`, `engine.log`, `start.txt`, `bsp_r4lib.log` trong `~/.local/share/bsp/run`. Nếu đã mở lại game thì log của lần trước là file cùng tên có đuôi `.previous1`;
- lỗi đó xảy ra ở bước nào trong mục 5.

Một vài lưu ý:

- Game đứng ở màn hình "Press Start": bấm Enter. Sau đó là màn chọn hồ sơ như trên Windows; các bản lưu cũ nằm ở hồ sơ đầu tiên.
- Muốn tắt game ngay: Ctrl+C trong terminal. Game đóng theo đúng thứ tự (tiếng, phim, log).
- Game dừng vì lỗi thì có hộp thông báo ghi lý do và thư mục cần gửi. Không muốn hộp này thì ghi `box=0` vào `boot.ini`.
- Mở game lần thứ hai khi nó đang chạy thì `bsp.sh` từ chối và báo "already running".
- Đừng chép thư mục game vào trong gói. Bước kiểm tra của gói sẽ báo lỗi, vì model riêng không được nằm trong gói.
