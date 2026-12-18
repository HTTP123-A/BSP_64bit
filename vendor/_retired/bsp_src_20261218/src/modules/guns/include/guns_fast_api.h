// guns_fast_api.h - giao kèo giữa guns_game32.cpp (bản khớp bit, B5) và biến thể fast (MOD\migrate\guns\fast).
// Cờ ini (native-logic đọc, features\guns.cpp):
//   [guns]
//   fast=0          ; 1 = dùng biến thể fast cho các fn đã đăng ký (mặc định TẮT, xem FAST_MODE_TOLERANCE.md)
//   fast_mask=      ; tuỳ chọn, hex/thập phân: giới hạn fn được dùng fast; trống = mọi fn đã đăng ký
//   fast_check=64   ; tầng A: 1/N lần gọi chạy thêm bản khớp bit, so theo luật sai số, log FASTCHK; 0 = tắt
//
// Fast đăng ký từng hàm bằng guns_fast_register(fn, entry). entry PHẢI có đúng ABI của wrapper guns32_* cùng fn
// (bảng dưới). guns_game32 gọi thẳng entry khi bit fn của guns_fast_mask = 1 và entry != nullptr; không có entry thì
// chạy bản khớp bit như cũ. Fast gom lô (SoA/AVX nhiều súng một tick) cần điểm hook khác (vòng lặp thực thể); khi đó
// vẫn đăng ký theo fn để guns_game32 biết fn nào đã do fast lo và không chạy bản khớp bit lần 2.
//
// Luật (FAST_MODE_TOLERANCE.md): số thực so |a-b| <= max(atol, rtol*max(|a|,|b|)); giá trị rời rạc (bool bắn,
// id mục tiêu, số đạn, timer đếm tick, SỐ LẦN GỌI RNG và thứ tự của chúng) phải bằng tuyệt đối.
#pragma once
#include <cstdint>

extern "C" {
// ---- ABI từng fn (giống hệt wrapper guns32_* trong guns_game32.cpp) ----
typedef float(__stdcall* guns_fast_ff_t)(float, float);                            // fn 2, 34
typedef float(__stdcall* guns_fast_interp_t)(float, float, float, float, float);   // fn 3
typedef void(__fastcall* guns_fast_wrap_t)(uint32_t p, uint32_t);                  // fn 1
typedef uint32_t(__fastcall* guns_fast_itime_t)(uint32_t, uint32_t, float, uint32_t, uint32_t, uint32_t);  // fn 30
typedef bool(__fastcall* guns_fast_ipoint_t)(uint32_t, uint32_t, float, uint32_t, uint32_t);               // fn 31
typedef void(__fastcall* guns_fast_isol_t)(uint32_t, uint32_t, float, uint32_t, uint32_t, uint32_t);       // fn 32
typedef void(__fastcall* guns_fast_dt_t)(uint32_t self, uint32_t, float dt);       // fn 4,5,6,9,10,11,40
typedef bool(__fastcall* guns_fast_ready_t)(uint32_t self, uint32_t);              // fn 7, 8
typedef void(__fastcall* guns_fast_fire_t)(uint32_t self, uint32_t, uint32_t forced, uint32_t a, uint32_t b);  // fn 20
typedef void(__fastcall* guns_fast_det_t)(uint32_t self, uint32_t, uint32_t);      // fn 41
typedef uint32_t(__fastcall* guns_fast_lead_t)(uint32_t self, uint32_t, float dt); // fn 33

void guns_fast_register(int fn, void* entry);   // gọi trước khi native-logic đặt hook (hoặc trong lúc khởi tạo DLL)
extern volatile unsigned long long guns_fast_mask;   // bit fn = 1 -> dùng fast (native-logic đặt từ ini)
extern volatile long guns_fast_check;               // 1/N lần gọi tầng A so fast với bản khớp bit; 0 = tắt
extern void* guns_fast_fn[64];
unsigned long long guns_fast_registered_mask();     // fn đã có entry (native-logic: fast_mask &= cái này, log)
}
