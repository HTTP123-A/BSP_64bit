# tools/save: hồ sơ thử "mở hết" (chỉ cho máy thử / gói thử)

`python -B make_all_unlocked.py [--data <stage>\overlay] [--out DIR] [--name Tester] [--plain] [--check] [--plant]`

- Tạo `DIR\save\0\player` (+ `valid` rỗng, + `player.txt` bản chữ để đọc): mọi nhiệm vụ đơn trong menu hoàn thành (cả 3 ô độ khó), huy chương vàng/bạc/đồng của mọi nhiệm vụ, mọi chữ huy chương/thưởng có trong Lua của game, mọi thành tích ở mức cao nhất (RANK = bậc cuối).
- `--data` đọc overlay của bản sắp phát hành trước; mặc định `D:\BSP_work\b2010\data_B2010b\overlay` (missiontree có đủ nhóm 0..6, cả Training 5 và Post-War 6). Không có overlay thì dừng (không dựng từ cây cũ).
- Mặc định `DIR` = `tools\save\out\all_unlocked`. Chép cả thư mục `save` vào `<gói thử>\user\user_folders\csidl_5\Battlestations-Pacific\` (game 64-bit để save trong thư mục của nó).
- KHÔNG BAO GIỜ ghi vào save thật: các chỗ save của chủ dự án (thư mục user của game, Documents\Battlestations-Pacific, MOD\hybrid profiles) bị từ chối. Save thật trên máy chính do `tools/mod/bsptool/save_guard.py` sao lưu, không đụng.
- Dạng tệp (src/x64/clean/own/mission/storage.cpp): các khối [4 byte độ dài][zlib của <= 64 KB chữ], 6 byte đầu mỗi khối XOR C7 04 0F 48 FE 4C. `--plain` ghi chữ thuần (tệp bắt đầu bằng "Play" được game đọc như chữ).
- Kiểm: đọc lại ra đúng chữ, ngoặc cân, mỗi id hoàn thành + đủ 3 huy chương, mọi thành tích ở mức cao nhất; và `game_read`: đọc tệp như Profile::read / MissionProgress::read / ScoreRecord::read (phần game mở mà không hỏi has() phải là bảng; mọi id nhiệm vụ phải có trong missiontree của overlay, mọi id của cây phải có). 7 lỗi cài sẵn (thiếu 1 nhiệm vụ, 1 thành tích thấp, id không có trong cây, sum thiếu trace, nhiệm vụ thiếu sum, thiếu Unlocks, sai mask) đều bắt.
- Lỗi 23.12 (game STOP khi đọc hồ sơ, MissionProgress::read "attempt to index a nil value"): không phải id lạ, mà mỗi `sum` thiếu phần `trace` - ScoreRecord::read mở `trace` không hỏi has(). Nay tệp có `ScoreMaps`, `trace`, `objective` như ScoreRecord::write của game; và từ fix2311 game bỏ qua phần thiếu (score_archive.cpp: trace hỏi has(); mission_progress.cpp: nhiệm vụ thiếu `sum` bị bỏ với một dòng log).
- CHƯA THỬ trong game: ý nghĩa của `ranking` (đặt 3) và giá trị RANK lấy suy luận; không có khoá đơn vị nào đang bật trong dữ liệu (chỉ `IJN01_GOLD`, đã có).
