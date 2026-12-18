// dyn_fast.h - bien the FAST cua lop va cham Dyn (dync, src\dyn_collide.h), 09/12/2026. KHONG can khop bit voi dync.
// Luat so: MOD\migrate\FAST_MODE_TOLERANCE.md. Doi chieu: fast\fast_cmp.cpp. Ban khop bit (dync) giu lam chuan.
//
// Cung kieu du lieu (dync::Scene / Stats / Options) de thay the truc tiep trong worker 64-bit (lg_dyn_ops.cpp).
//   broadphase : SAP tren mang SoA float, kiem chong y/z 8 lan (AVX) hoac 4 lan (SSE); cap ra giong het dync.
//   narrowphase: cache bien doi body/shape/nghich dao + dinh hull the gioi (SoA double) moi buoc; support/GJK/truc ung
//                vien chay tren cache (AVX 4 double, SSE2 2 double). Phep tinh tung lan giu thu tu cua dync -> quyet dinh
//                roi rac (cap, so diem) va gia tri giong dync tren cung trinh bien dich. Khong cap phat trong vong lap.
//                Nhieu luong: moi cap body tinh tren ban sao manifold rieng, gop tuan tu theo thu tu cap -> tat dinh.
//   solver     : CreateGroups nhu dync (bo vong O(nhom x body)), hang dung bang double nhu dync, vong lap Gauss-Seidel
//                10 vong, warm start nhu dync. Hai che do (Config::exact_solver): "exact" = AVX 4 double tai tao dung thu tu
//                lam tron float/double cua dync; "float" = SIMD float thuan (AVX 8 lan: v|w mot body mot thanh ghi).
//                Nhieu luong: cac nhom doc lap giai song song (khong chung body dong) -> tat dinh.
// Co: [dyn64] fast=1 (mac dinh 0) - xem fast\README.md "Ghep".
#pragma once
#include "dyn_collide.h"

namespace dynf {

struct Config {
    int threads = 1;        // 1 = mot luong (luong goi); >1 = pool rieng
    bool sat_pretest = true;    // thu tach SAT tren hop bao co huong truoc GJK (chi bo cap chac chan cach > margin + 1 mm)
    bool exact_solver = true;   // true: vong lap SIMD giu thu tu lam tron cua dync (xung/van toc trung bit);
                                // false: SIMD float thuan (nhanh hon chut, sai so theo luat, xem REPORT)
};

class Engine {
public:
    explicit Engine(const Config& c = Config{});
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    void collide(dync::Scene& s, dync::Stats& st, const dync::Options& o);   // = dync::collide (broad + update + narrow)
    void solve(dync::Scene& s, dync::Stats& st);                              // = dync::solve (CreateGroups + LCP mode 0)
    void step(dync::Scene& s, dync::Stats& st, const dync::Options& o) { collide(s, st, o); solve(s, st); }
    int threads() const;
    static const char* isa();                                                  // "avx2" / "avx" / "sse2" / "scalar"

private:
    struct Impl;
    Impl* p_;
};

}  // namespace dynf
