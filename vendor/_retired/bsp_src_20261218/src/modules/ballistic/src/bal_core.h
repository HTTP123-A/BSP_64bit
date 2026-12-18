// P4 đạn đạo: lõi C++ khớp bit với bsp.exe (Battlestations Pacific), header-only.
// Dịch từ listing asm (không theo thứ tự float của decompile). Mỗi hàm ghi địa chỉ exe.
//
// x87: kiểu trung gian R
//   F24    = giá trị trong ST ở PC24 (CW 0x007F, luồng device): mỗi phép làm tròn 24 bit, mũ rộng (giữ trong double)
//   double = PC53 (CW 0x027F, luồng worker)
// Giá trị được fstp dword -> float. Phép SSE (movss/comiss/subss) dùng float.
// Bản gọi theo CW lúc chạy: bal_pc53_now() đọc fnstcw (chỉ x86); xem bsp_ballistic.h.
//
// Gọi ra ngoài (hàm exe khác, vcall, fsin/fcos, atan2/asin của CRT) đi qua BalHost với id = địa chỉ hàm exe
// (hoặc BAL_V|slot cho vcall, BAL_FSIN/BAL_FCOS). Đối số con trỏ tới biến cục bộ: args[] giữ giá trị con trỏ
// (đúng trên x86), dump/out mô tả nội dung để harness so được trên x64.
#pragma once
// logic-64 09/12 (REMOTE64 P4): the m_* / tick / sweep templates take the memory type M (deduced: bal::Mem everywhere
// here; the 64-bit worker passes its remote M with rf/ru/ri/rb/wf/wu/wb/rd/wr/p). Bit-exact code unchanged.
#include <cstdint>
#include <cstring>
#include <cmath>

extern "C" {
typedef uint32_t (*bal_callu_fn)(void* ctx, uint32_t id, uint32_t ecx, uint32_t edx, const uint32_t* args,
                                 uint32_t nargs, const void* dump, uint32_t ndump, void* out, uint32_t nout);
typedef float (*bal_callf_fn)(void* ctx, uint32_t id, uint32_t ecx, uint32_t edx, const uint32_t* args,
                              uint32_t nargs);
struct BalHost {
    void* ctx;
    bal_callu_fn callu;
    bal_callf_fn callf;
};
}

namespace bal {

enum : uint32_t {
    V = 0x80000000u,          // vcall: id = V | slot, ecx = đối tượng
    FSIN = 0xF5100001u,       // fsin x87 (đối số float, kết quả fstp dword)
    FCOS = 0xF5100002u,
    ATAN2 = ::game::exe::fn::libcrt::atan2,      // _CIatan2: atan2(ST1 = y, ST0 = x)
    ASIN = ::game::exe::fn::other::BSP_Geometry_AsinClamped,       // asin có kẹp (stdcall float)
    G_WORLD_FIELD = ::game::exe::var::nowhere // hằng đẩy vào 0x84C430
};

// ------------------------------------------------------------------ kiểu x87
struct F24 {
    double v;
    F24() : v(0) {}
    F24(float f) : v(f) {}
    explicit F24(double d, int) : v(d) {}   // nạp qword (fld qword không làm tròn theo PC)
    static double r24(double x) {
        uint64_t b;
        std::memcpy(&b, &x, 8);
        if (((b >> 52) & 0x7FF) == 0x7FF) return x;          // inf/NaN
        uint64_t lsb = (b >> 29) & 1;
        b += 0x0FFFFFFFull + lsb;
        b &= ~0x1FFFFFFFull;
        double r;
        std::memcpy(&r, &b, 8);
        return r;
    }
    static F24 mk(double x) { return F24(r24(x), 0); }
    friend F24 operator+(F24 a, F24 b) { return mk(a.v + b.v); }
    friend F24 operator-(F24 a, F24 b) { return mk(a.v - b.v); }
    friend F24 operator*(F24 a, F24 b) { return mk(a.v * b.v); }
    friend F24 operator/(F24 a, F24 b) { return mk(a.v / b.v); }
    F24 operator-() const { return F24(-v, 0); }
    friend bool operator<(F24 a, F24 b) { return a.v < b.v; }
    friend bool operator>(F24 a, F24 b) { return a.v > b.v; }
    friend bool operator<=(F24 a, F24 b) { return a.v <= b.v; }
    friend bool operator>=(F24 a, F24 b) { return a.v >= b.v; }
    float f() const { return (float)v; }
};
inline F24 rsqrt_(F24 a) { return F24::mk(std::sqrt(a.v)); }
inline double rsqrt_(double a) { return std::sqrt(a); }
inline float st(F24 a) { return (float)a.v; }
inline float st(double a) { return (float)a; }
template <class R> inline R K(double c);                     // hằng qword
template <> inline F24 K<F24>(double c) { return F24(c, 0); }
template <> inline double K<double>(double c) { return c; }
template <class R> inline R L(float f) { return R(f); }      // fld dword
inline bool isnan_(F24 a) { return a.v != a.v; }
inline bool isnan_(double a) { return a != a; }

// fcomi a,b rồi ja/jae/jb/jbe: unordered => CF=ZF=PF=1
template <class R> inline bool ja_(R a, R b) { return a > b; }          // ja : CF=0 && ZF=0
template <class R> inline bool jbe_(R a, R b) { return !(a > b); }      // jbe
template <class R> inline bool jb_(R a, R b) { return !(a >= b); }      // jb  : CF=1 (a<b hoặc NaN)
template <class R> inline bool jae_(R a, R b) { return a >= b; }        // jae : CF=0
// comiss (SSE) cùng quy tắc cờ
inline bool f_ja(float a, float b) { return a > b; }
inline bool f_jbe(float a, float b) { return !(a > b); }
inline bool f_jb(float a, float b) { return !(a >= b); }

constexpr double G_D = 9.8100004196167;          // 0xCF9058 (= 9.81f)
constexpr double PI_D = 3.1415927410125732;      // 0xCE3D28
constexpr double NPI_D = -3.1415927410125732;    // 0xCE3D18
constexpr double TWOPI_D = 6.2831854820251465;   // 0xCE3828

// ------------------------------------------------------------------ bộ nhớ game
// MemOv (09/12, shadow_phys_new): vùng chép cho shadow trong game. Địa chỉ trong [lo, hi) -> host + (a - lo) (bản sao
// mà port ghi vào), địa chỉ khác -> base/lo như cũ (đọc bộ nhớ thật). nov = 0 (mặc định, harness, bal_api.cpp): như trước.
struct MemOv {
    uint32_t lo, hi;
    uint8_t* host;
};
struct Mem {
    uint8_t* base;     // trong game: nullptr, lo = 0 (địa chỉ thật)
    uint32_t lo;
    const MemOv* ov = nullptr;
    int nov = 0;
    uint8_t* p(uint32_t a) const {
        for (int i = 0; i < nov; ++i)
            if (a - ov[i].lo < ov[i].hi - ov[i].lo) return ov[i].host + (a - ov[i].lo);
        return reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(base) + (uintptr_t)(a - lo));
    }
    float rf(uint32_t a) const { float v; std::memcpy(&v, p(a), 4); return v; }
    uint32_t ru(uint32_t a) const { uint32_t v; std::memcpy(&v, p(a), 4); return v; }
    int32_t ri(uint32_t a) const { return (int32_t)ru(a); }
    uint8_t rb(uint32_t a) const { return *p(a); }
    void wf(uint32_t a, float v) const { std::memcpy(p(a), &v, 4); }
    void wu(uint32_t a, uint32_t v) const { std::memcpy(p(a), &v, 4); }
    void wb(uint32_t a, uint8_t v) const { *p(a) = v; }
    void rd(uint32_t a, void* d, uint32_t n) const { std::memcpy(d, p(a), n); }          // logic-64 REMOTE64 09/12: block
    void wr(uint32_t a, const void* s, uint32_t n) const { std::memcpy(p(a), s, n); }    // copies (M = bal::Mem or a remote M)
};

inline uint32_t fb(float f) { uint32_t u; std::memcpy(&u, &f, 4); return u; }
inline float bf(uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }
inline uint32_t pu(const void* p) { return (uint32_t)reinterpret_cast<uintptr_t>(p); }

struct Host {
    const BalHost* h;
    uint32_t u(uint32_t id, uint32_t ecx = 0, uint32_t edx = 0, const uint32_t* a = nullptr, uint32_t n = 0,
               const void* dump = nullptr, uint32_t nd = 0, void* out = nullptr, uint32_t no = 0) const {
        return h->callu(h->ctx, id, ecx, edx, a, n, dump, nd, out, no);
    }
    float f(uint32_t id, uint32_t ecx = 0, uint32_t edx = 0, const uint32_t* a = nullptr, uint32_t n = 0) const {
        return h->callf(h->ctx, id, ecx, edx, a, n);
    }
    template <class M> void refresh(const M& m, uint32_t ent) const {            // if (!ent[C8]) 0x414DB0(ent)
        if (m.rb(ent + 0xC8) == 0) u(::game::exe::fn::entity::refreshWorld, ent);
    }
    float fsin(float x) const { uint32_t a = fb(x); return f(FSIN, 0, 0, &a, 1); }
    float fcos(float x) const { uint32_t a = fb(x); return f(FCOS, 0, 0, &a, 1); }
    float asin_(float x) const { uint32_t a = fb(x); return f(ASIN, 0, 0, &a, 1); }
    float atan2_(float y, float x) const { uint32_t a[2] = {fb(y), fb(x)}; return f(ATAN2, 0, 0, a, 2); }
    uint8_t vflag(uint32_t obj, uint32_t slot, uint32_t arg) const {
        return (uint8_t)u(V | slot, obj, 0, &arg, 1);
    }
};

// ================================================================== vector lá
// 0x419440 |v|: x², y², z² được fstp float; (x²+y²) nằm trong ST
template <class R> inline float vlen_419440(const float v[3]) {
    float x = v[0], y = v[1], z = v[2];
    float x2 = st(L<R>(x) * L<R>(x));
    float y2 = st(L<R>(y) * L<R>(y));
    R s = L<R>(x2) + L<R>(y2);
    float z2 = st(L<R>(z) * L<R>(z));
    float q = st(s + L<R>(z2));
    return st(rsqrt_(L<R>(q)));                                   // CRT 0xBF7030 = fsqrt ở PC hiện tại
}
// 0x4193E0 |v|²
template <class R> inline float vlensq_4193e0(const float v[3]) {
    float x = v[0], y = v[1], z = v[2];
    float x2 = st(L<R>(x) * L<R>(x));
    float y2 = st(L<R>(y) * L<R>(y));
    R s = L<R>(x2) + L<R>(y2);
    float z2 = st(L<R>(z) * L<R>(z));
    return st(s + L<R>(z2));
}
// |v|² tính hết trong ST rồi fstp: (y²+x²)+z² (0x84C0E8, 0x85C49C)
template <class R> inline float lensq_st(float x, float y, float z) {
    return st((L<R>(y) * L<R>(y) + L<R>(x) * L<R>(x)) + L<R>(z) * L<R>(z));
}
// nghịch đảo độ dài: l > 0 ? 1/l : 0 (fcomi l,0 ; jbe)
template <class R> inline float inv_len(float l) {
    if (ja_(L<R>(l), R(0.0f))) return st(R(1.0f) / L<R>(l));
    return 0.0f;
}
// 0x419510 out = normalize(v) (fastcall ecx=out, edx=v)
template <class R> inline void vnorm_419510(float out[3], const float v[3]) {
    float inv = inv_len<R>(vlen_419440<R>(v));
    float a = v[0], b = v[1], c = v[2];
    out[0] = st(L<R>(a) * L<R>(inv));
    out[1] = st(L<R>(b) * L<R>(inv));
    out[2] = st(L<R>(inv) * L<R>(c));
}
// 0x4F9B30 out = a × b
template <class R> inline void cross_4f9b30(float out[3], const float a[3], const float b[3]) {
    float ax = a[0], ay = a[1], az = a[2], bx = b[0], by = b[1], bz = b[2];
    out[0] = st(L<R>(ay) * L<R>(bz) - L<R>(az) * L<R>(by));
    out[1] = st(L<R>(az) * L<R>(bx) - L<R>(bz) * L<R>(ax));
    out[2] = st(L<R>(ax) * L<R>(by) - L<R>(ay) * L<R>(bx));
}
// 0x438B10 wrap(a - b) vào (-π, π]
template <class R> inline float wrap_438b10(float a, float b) {
    float e = st(L<R>(a) - L<R>(b));
    R npi = K<R>(NPI_D), pi = K<R>(PI_D), tp = K<R>(TWOPI_D);
    if (!jb_(npi, L<R>(e))) {                                    // -π >= e (hoặc NaN)
        do { e = st(L<R>(e) + tp); } while (jae_(npi, L<R>(e)));
        return e;
    }
    if (jbe_(L<R>(e), pi)) return e;
    do { e = st(L<R>(e) - tp); } while (ja_(L<R>(e), pi));
    return e;
}

// ================================================================== ma trận (hàng 16 byte: R +0, U +10h, F +20h, T +30h)
// 0x85DC80 trực chuẩn hoá quanh hàng F
template <class R> inline void ortho_85dc80(float* m) {
    float* Rw = m;
    float* U = m + 4;
    float* F = m + 8;
    float inv = inv_len<R>(vlen_419440<R>(F));
    float t0 = st(L<R>(F[0]) * L<R>(inv));
    float t1 = st(L<R>(F[1]) * L<R>(inv));
    float t2 = st(L<R>(inv) * L<R>(F[2]));
    F[0] = t0; F[1] = t1; F[2] = t2;
    float d = st((L<R>(U[1]) * L<R>(F[1]) + L<R>(U[0]) * L<R>(F[0])) + L<R>(U[2]) * L<R>(F[2]));
    float ad = std::fabs(d);
    float tmp[3];
    if (ja_(L<R>(ad), K<R>(0.9990000128746033))) {
        float d2 = st((L<R>(F[1]) * L<R>(Rw[1]) + L<R>(F[0]) * L<R>(Rw[0])) + L<R>(F[2]) * L<R>(Rw[2]));
        float s0 = st(L<R>(F[0]) * L<R>(d2));
        float s1 = st(L<R>(F[1]) * L<R>(d2));
        float s2 = st(L<R>(d2) * L<R>(F[2]));
        Rw[0] = st(L<R>(Rw[0]) - L<R>(s0));
        Rw[1] = st(L<R>(Rw[1]) - L<R>(s1));
        Rw[2] = st(L<R>(Rw[2]) - L<R>(s2));
        vnorm_419510<R>(tmp, Rw);
        Rw[0] = tmp[0]; Rw[1] = tmp[1]; Rw[2] = tmp[2];
        cross_4f9b30<R>(tmp, Rw, F);
        U[0] = -0.0f - tmp[0]; U[1] = -0.0f - tmp[1]; U[2] = -0.0f - tmp[2];   // subss từ -0.0
        vnorm_419510<R>(tmp, U);
        U[0] = tmp[0]; U[1] = tmp[1]; U[2] = tmp[2];
    } else {
        float s0 = st(L<R>(d) * L<R>(F[0]));
        float s1 = st(L<R>(F[1]) * L<R>(d));
        float s2 = st(L<R>(d) * L<R>(F[2]));
        U[0] = st(L<R>(U[0]) - L<R>(s0));
        U[1] = st(L<R>(U[1]) - L<R>(s1));
        U[2] = st(L<R>(U[2]) - L<R>(s2));
        vnorm_419510<R>(tmp, U);
        U[0] = tmp[0]; U[1] = tmp[1]; U[2] = tmp[2];
        cross_4f9b30<R>(tmp, U, F);
        Rw[0] = tmp[0]; Rw[1] = tmp[1]; Rw[2] = tmp[2];
        vnorm_419510<R>(tmp, Rw);
        Rw[0] = tmp[0]; Rw[1] = tmp[1]; Rw[2] = tmp[2];
    }
}

// 0x85C3F0 out = quay v quanh trục a (đơn vị) góc ang; sin/cos là fsin/fcos x87 (qua host)
template <class R> inline void rotate_85c3f0(const Host& H, float out[3], const float v[3], const float a[3], float ang) {
    float vx = v[0], vy = v[1], vz = v[2], ax = a[0], ay = a[1], az = a[2];
    float d = st((L<R>(vx) * L<R>(ax) + L<R>(vy) * L<R>(ay)) + L<R>(az) * L<R>(vz));
    float px = st(L<R>(ax) * L<R>(d));
    float py = st(L<R>(ay) * L<R>(d));
    float pz = st(L<R>(az) * L<R>(d));
    float q[3];
    q[0] = st(L<R>(vx) - L<R>(px));
    q[1] = st(L<R>(vy) - L<R>(py));
    q[2] = st(L<R>(vz) - L<R>(pz));
    float q2 = lensq_st<R>(q[0], q[1], q[2]);
    if (!jbe_(K<R>(9.999999747378752e-05), L<R>(q2))) {           // 1e-4 > |q|²: giữ nguyên
        out[0] = vx; out[1] = vy; out[2] = vz;
        return;
    }
    float w[3];
    cross_4f9b30<R>(w, a, q);
    float s = H.fsin(ang);
    float wx = st(L<R>(w[0]) * L<R>(s));
    float wy = st(L<R>(w[1]) * L<R>(s));
    float wz = st(L<R>(s) * L<R>(w[2]));
    float c = H.fcos(ang);
    float qx = st(L<R>(q[0]) * L<R>(c));
    float qy = st(L<R>(q[1]) * L<R>(c));
    float qz = st(L<R>(c) * L<R>(q[2]));
    float r0 = st(L<R>(qx) + L<R>(px));
    float r1 = st(L<R>(qy) + L<R>(py));
    float r2 = st(L<R>(qz) + L<R>(pz));
    out[0] = st(L<R>(r0) + L<R>(wx));
    out[1] = st(L<R>(r1) + L<R>(wy));
    out[2] = st(L<R>(r2) + L<R>(wz));
}

// 0x85E880 quay hai hàng F, U của ma trận src quanh trục axis rồi ghi vào dst; trực chuẩn dst
template <class R> inline void rotbasis_85e880(const Host& H, float* dst, const float* src, const float* axis, float ang) {
    float o[3];
    rotate_85c3f0<R>(H, o, src + 8, axis, ang);
    dst[8] = o[0]; dst[9] = o[1]; dst[10] = o[2];
    rotate_85c3f0<R>(H, o, src + 4, axis, ang);
    dst[4] = o[0]; dst[5] = o[1]; dst[6] = o[2];
    ortho_85dc80<R>(dst);
}
// 0x521370 hướng -> (pitch, yaw): pitch = asin(kẹp(row.y)) (0x42CF10), yaw = atan2(row.x, row.z) (CRT)
template <class R> inline void topy_521370(const Host& H, const float row[3], float& pitch, float& yaw) {
    float y = row[1];
    float c;
    if (ja_(K<R>(-1.0), L<R>(y))) c = -1.0f;
    else if (!jbe_(L<R>(y), R(1.0f))) c = 1.0f;
    else c = y;
    pitch = H.asin_(c);
    yaw = H.atan2_(row[0], row[2]);
}

// ================================================================== đạn (MBullet / MArtilleryBullet / Flak)
// Bản ghi: +170h shot interface, +174h classDesc, +178h..180h v, +1C4h thời gian bay, +1C8h extra,
// +1D0h..1D8h snapshot hiện tại, +1DCh..1E4h snapshot trước, +238h chủ, +23Ch entity (pose), +244h tick element.
namespace BR {
enum : uint32_t { SHOT = 0x170, CLS = 0x174, V = 0x178, FT = 0x1C4, EXTRA = 0x1C8, SNAP = 0x1D0, PREV = 0x1DC,
                  OWNER = 0x238, ENT = 0x23C };
}
// classDesc: +20h NoGravity (byte), +54h FlyTime, +5Ch TimeScale, +8h sub-type, +ACh/+B0h khoảng ngẫu nhiên, +74h

// 0x6E65C0 v.y -= dt·g (khi NoGravity = 0)
template <class R> inline void bullet_gravity_6e65c0(float& vy, float dt, bool noGravity) {
    if (noGravity) return;
    vy = st(L<R>(vy) - L<R>(dt) * K<R>(G_D));
}
// 0x6E65F0 v += (-v)·dt (cản dưới nước)
template <class R> inline void bullet_drag_6e65f0(float v[3], float dt) {
    float n0 = -v[0], n1 = -v[1], n2 = -v[2];
    float c0 = st(L<R>(n0) * L<R>(dt));
    float c1 = st(L<R>(n1) * L<R>(dt));
    float c2 = st(L<R>(dt) * L<R>(n2));
    v[0] = st(L<R>(v[0]) + L<R>(c0));
    v[1] = st(L<R>(c1) + L<R>(v[1]));
    v[2] = st(L<R>(v[2]) + L<R>(c2));
}
// 0x6E7670 pos = snap + v·dt − ½·g·dt²·ŷ  /  0x6E7760 (thẳng): pos = snap + v·dt
template <class R> inline void bullet_pos_6e7670(float pos[3], const float snap[3], const float v[3], float dt, bool noGravity) {
    float l0 = st(L<R>(v[0]) * L<R>(dt));
    float l1 = st(L<R>(v[1]) * L<R>(dt));
    float l2 = st(L<R>(v[2]) * L<R>(dt));
    if (!noGravity) l1 = st(L<R>(l1) - ((L<R>(dt) * K<R>(G_D)) * L<R>(dt)) * K<R>(0.5));
    pos[0] = st(L<R>(snap[0]) + L<R>(l0));
    pos[1] = st(L<R>(l1) + L<R>(snap[1]));
    pos[2] = st(L<R>(snap[2]) + L<R>(l2));
}
template <class R> inline void bullet_pos_6e7760(float pos[3], const float snap[3], const float v[3], float dt) {
    float l0 = st(L<R>(v[0]) * L<R>(dt));
    float l1 = st(L<R>(v[1]) * L<R>(dt));
    float l2 = st(L<R>(dt) * L<R>(v[2]));
    pos[0] = st(L<R>(snap[0]) + L<R>(l0));
    pos[1] = st(L<R>(snap[1]) + L<R>(l1));
    pos[2] = st(L<R>(snap[2]) + L<R>(l2));
}

// đánh dấu pose bẩn: ent[C8] = ent[10C] = 0, gọi 0x42ED50 cho từng con (+48h, nối +44h)
template <class M> inline void pose_dirty(const M& m, const Host& H, uint32_t ent) {
    uint32_t c = m.ru(ent + 0x48);
    m.wb(ent + 0xC8, 0);
    m.wb(ent + 0x10C, 0);
    while (c) { H.u(::game::exe::fn::entity::forgetWorld, c); c = m.ru(c + 0x44); }
}

// bản trên bộ nhớ game (rec = địa chỉ bản ghi; con trỏ 32 bit)
template <class R, class M> inline void m_bullet_gravity(const M& m, uint32_t rec, float dt) {
    float vy = m.rf(rec + BR::V + 4);
    if (m.rb(m.ru(rec + BR::CLS) + 0x20)) return;
    bullet_gravity_6e65c0<R>(vy, dt, false);
    m.wf(rec + BR::V + 4, vy);
}
template <class R, class M> inline void m_bullet_drag(const M& m, uint32_t rec, float dt) {
    float v[3] = {m.rf(rec + BR::V), m.rf(rec + BR::V + 4), m.rf(rec + BR::V + 8)};
    bullet_drag_6e65f0<R>(v, dt);
    m.wf(rec + BR::V, v[0]); m.wf(rec + BR::V + 4, v[1]); m.wf(rec + BR::V + 8, v[2]);
}
template <class R, class M> inline void m_bullet_pos_6e7670(const M& m, const Host& H, uint32_t rec, float dt) {
    uint32_t ent = m.ru(rec + BR::ENT);
    pose_dirty(m, H, ent);
    float snap[3] = {m.rf(rec + BR::SNAP), m.rf(rec + BR::SNAP + 4), m.rf(rec + BR::SNAP + 8)};
    m.wf(ent + 0xA4, snap[0]); m.wf(ent + 0xA8, snap[1]); m.wf(ent + 0xAC, snap[2]);
    float v[3] = {m.rf(rec + BR::V), m.rf(rec + BR::V + 4), m.rf(rec + BR::V + 8)};
    bool ng = m.rb(m.ru(rec + BR::CLS) + 0x20) != 0;
    float p[3];
    bullet_pos_6e7670<R>(p, snap, v, dt, ng);
    m.wf(ent + 0xA4, p[0]); m.wf(ent + 0xA8, p[1]); m.wf(ent + 0xAC, p[2]);
}
template <class R, class M> inline void m_bullet_pos_6e7760(const M& m, const Host& H, uint32_t rec, float dt) {
    uint32_t ent = m.ru(rec + BR::ENT);
    float snap[3] = {m.rf(rec + BR::SNAP), m.rf(rec + BR::SNAP + 4), m.rf(rec + BR::SNAP + 8)};
    float v[3] = {m.rf(rec + BR::V), m.rf(rec + BR::V + 4), m.rf(rec + BR::V + 8)};
    float p[3];
    bullet_pos_6e7760<R>(p, snap, v, dt);
    m.wf(ent + 0xA4, p[0]); m.wf(ent + 0xA8, p[1]); m.wf(ent + 0xAC, p[2]);
    pose_dirty(m, H, ent);
}

// 0x6E6490 tick của đạn (this = rec+244h). world_mode = [[E188A8]+1FE4h].
// Vận tốc: vt[11Ch] / vt[120h] của bản ghi; nếu là 0x6E65C0 / 0x6E65F0 thì chạy bản C++, khác thì gọi host.
template <class R, class M> inline void bullet_tick_6e6490(const M& m, const Host& H, uint32_t rec, float step, int32_t world_mode) {
    uint32_t cls = m.ru(rec + BR::CLS);
    float dt = st(L<R>(m.rf(cls + 0x5C)) * L<R>(step));
    m.wf(rec + BR::FT, st(L<R>(m.rf(rec + BR::FT)) + L<R>(dt)));
    uint32_t mode = H.u(V | 0x2C, rec + BR::SHOT);
    uint32_t slot = mode ? 0x120 : 0x11C;
    uint32_t fn = m.ru(m.ru(rec) + slot);
    if (fn == ::game::exe::fn::other::BSP_Projectile_ApplyDragToVelocity) m_bullet_drag<R>(m, rec, dt);
    else if (fn == ::game::exe::fn::other::BSP_Projectile_ApplyGravityToVelocity) m_bullet_gravity<R>(m, rec, dt);
    else { uint32_t a = fb(dt); H.u(V | slot, rec, 0, &a, 1); }
    uint32_t ent = m.ru(rec + BR::ENT);
    if (m.rb(ent + 0x5C)) {
        uint32_t flagA = world_mode == 2 ? 0 : 1;
        uint32_t shot = rec ? rec + BR::SHOT : 0;
        uint32_t owner = m.ru(rec + BR::OWNER);
        H.refresh(m, ent);
        uint32_t a[11] = {m.ru(rec + BR::PREV), m.ru(rec + BR::PREV + 4), m.ru(rec + BR::PREV + 8),
                          m.ru(ent + 0xFC), m.ru(ent + 0x100), m.ru(ent + 0x104),
                          shot, owner, cls, G_WORLD_FIELD, rec + BR::EXTRA};
        H.u(::game::exe::fn::hit::testHit, flagA, 1, a, 11);
    }
    if (ja_(L<R>(m.rf(rec + BR::FT)), L<R>(m.rf(cls + 0x54)))) {
        uint32_t z = 0, two = 2;
        H.u(::game::exe::fn::entity::runsOut, ent, 0, &z, 1);
        H.u(::game::exe::fn::entity::remove, ent, 0, &two, 1);
    }
}

// ================================================================== họ bom (MBomb, MDepthCharge, MRocket, MTorpedo)
// Bản ghi = bản ghi đạn chèn 1A0h: +310h shot, +314h classDesc, +318h..320h v, +348h..350h gia tốc,
// +364h thời gian bay, +368h extra, +37Ch..384h snapshot trước, +3D8h chủ, +3E4h tick element,
// +410h trễ thả, +448h..450h vị trí cache, +458h active, +45Ch hẹn giờ kích nổ. Pose ở chính bản ghi (+74h ma trận local,
// +A4h tịnh tiến local, +CCh ma trận world, +ECh hàng F world, +FCh vị trí world).
namespace BB {
enum : uint32_t { SHOT = 0x310, CLS = 0x314, V = 0x318, ACC = 0x348, FT = 0x364, EXTRA = 0x368, PREV = 0x37C,
                  OWNER = 0x3D8, TE = 0x3E4, DELAY = 0x410, CACHE = 0x448, ACTIVE = 0x458, ARM = 0x45C };
}

// 0x6E1510 bay trong không khí: trọng lực + gia tốc, rồi nghiêng hàng F theo hướng vận tốc, trực chuẩn
template <class R, class M> inline void bomb_air_6e1510(const M& m, uint32_t rec, float dt) {
    uint32_t cls = m.ru(rec + BB::CLS);
    if (m.rb(cls + 0x20) == 0) {
        float vy = st(L<R>(m.rf(rec + BB::V + 4)) - K<R>(G_D) * L<R>(dt));
        m.wf(rec + BB::V + 4, vy);
        float a0 = st(L<R>(m.rf(rec + BB::ACC)) * L<R>(dt));
        float a1 = st(L<R>(m.rf(rec + BB::ACC + 4)) * L<R>(dt));
        float a2 = st(L<R>(dt) * L<R>(m.rf(rec + BB::ACC + 8)));
        m.wf(rec + BB::V, st(L<R>(m.rf(rec + BB::V)) + L<R>(a0)));
        m.wf(rec + BB::V + 4, st(L<R>(a1) + L<R>(m.rf(rec + BB::V + 4))));
        m.wf(rec + BB::V + 8, st(L<R>(m.rf(rec + BB::V + 8)) + L<R>(a2)));
    }
    float v[3] = {m.rf(rec + BB::V), m.rf(rec + BB::V + 4), m.rf(rec + BB::V + 8)};
    float inv = inv_len<R>(vlen_419440<R>(v));
    float t = st(L<R>(inv) * L<R>(v[1]));
    float fy = st(L<R>(m.rf(rec + 0x98)) * K<R>(0.8999999761581421) + L<R>(t) * K<R>(0.10000000149011612));
    m.wf(rec + 0x98, fy);
    float mat[16];
    m.rd(rec + 0x74, mat, 64);
    ortho_85dc80<R>(mat);
    m.wr(rec + 0x74, mat, 48);
}
// 0x6E2220 vị trí bom: tịnh tiến local = cache + v·dt, đánh dấu pose bẩn
template <class R, class M> inline void bomb_pos_6e2220(const M& m, const Host& H, uint32_t rec, float dt) {
    float l0 = st(L<R>(m.rf(rec + BB::V)) * L<R>(dt));
    float l1 = st(L<R>(m.rf(rec + BB::V + 4)) * L<R>(dt));
    float l2 = st(L<R>(dt) * L<R>(m.rf(rec + BB::V + 8)));
    float p0 = st(L<R>(m.rf(rec + BB::CACHE)) + L<R>(l0));
    float p1 = st(L<R>(m.rf(rec + BB::CACHE + 4)) + L<R>(l1));
    float p2 = st(L<R>(m.rf(rec + BB::CACHE + 8)) + L<R>(l2));
    m.wf(rec + 0xA4, p0); m.wf(rec + 0xA8, p1); m.wf(rec + 0xAC, p2);
    pose_dirty(m, H, rec);
}

template <class R, class M> void torpedo_swim_857480(const M& m, const Host& H, uint32_t rec, float dt, uint32_t ocean,
                                            bool gate130, bool gate13c);

// 0x6E6900 trừ thời gian miễn bắn nhầm của shot
template <class R, class M> inline void shot_grace_6e6900(const M& m, const Host& H, uint32_t shot, float dt) {
    float t = st(L<R>(m.rf(shot + 0x94)) - L<R>(dt));
    m.wf(shot + 0x94, t);
    if (ja_(R(0.0f), L<R>(t))) {
        uint32_t s = shot + 0xB4;
        uint32_t c = m.ru(s + 0x14);
        if (c) { H.u(::game::exe::fn::entity::watchEnds, c, s); m.wu(s + 0x14, 0); }
    }
}

// 0x6E1300 tick họ bom (this = rec+3E4h). Vận tốc: vt[19Ch] (không khí) / vt[1A0h] (nước); 0x6E1510, 0x6E27F0 (rỗng),
// 0x857480 (ngư lôi) chạy bản C++, khác thì gọi host. vt[1A4h] = 0x6E2800 (cờ = 1, 1) ở cả 4 loại.
template <class R, class M> inline void bomb_tick_6e1300(const M& m, const Host& H, uint32_t rec, float step, int32_t world_mode,
                                                uint32_t ocean, bool gate130, bool gate13c) {
    uint32_t te = rec + BB::TE;
    float delay = m.rf(te + 0x2C);
    if (f_ja(0.0f, delay)) { m.wf(te + 0x2C, st(L<R>(delay) + L<R>(step))); return; }
    if (m.rb(te + 0x74) == 0) return;
    uint32_t cls = m.ru(rec + BB::CLS);
    float dt = st(L<R>(m.rf(cls + 0x5C)) * L<R>(step));
    uint32_t shotp = rec + BB::SHOT;
    uint32_t mode = H.u(V | 0x2C, shotp);
    uint32_t slot = mode ? 0x1A0 : 0x19C;
    uint32_t fn = m.ru(m.ru(rec) + slot);
    if (fn == ::game::exe::fn::units::fallOn) bomb_air_6e1510<R>(m, rec, dt);
    else if (fn == ::game::exe::fn::ships::function_6E27F0) {}
    else if (fn == ::game::exe::fn::weapons::BSP_TorpedoProjectile_StepMotion) torpedo_swim_857480<R>(m, H, rec, dt, ocean, gate130, gate13c);
    else { uint32_t a = fb(dt); H.u(V | slot, rec, 0, &a, 1); }
    if (m.rb(rec + 0x5C)) {
        float arm = m.rf(te + 0x78);
        if (!f_jb(arm, 0.0f)) {
            m.wf(te + 0x78, st(L<R>(arm) - L<R>(dt)));
        } else {
            uint8_t fa = 1, fbb = 1;                              // 0x6E2800
            uint32_t f14 = m.ru(m.ru(rec) + 0x1A4);
            if (f14 != ::game::exe::fn::ai::BombProjectile_VSlot1A4_SetBothTrue) {
                uint8_t o[2] = {0, 0};
                H.u(V | 0x1A4, rec, 0, nullptr, 0, nullptr, 0, o, 2);
                fa = o[0]; fbb = o[1];
            }
            if (world_mode == 2) { fa = 0; fbb = 0; }
            uint32_t shot = rec ? shotp : 0;
            uint32_t owner = m.ru(rec + BB::OWNER);
            H.refresh(m, rec);
            uint32_t a[11] = {m.ru(rec + BB::PREV), m.ru(rec + BB::PREV + 4), m.ru(rec + BB::PREV + 8),
                              m.ru(rec + 0xFC), m.ru(rec + 0x100), m.ru(rec + 0x104),
                              shot, owner, cls, G_WORLD_FIELD, rec + BB::EXTRA};
            H.u(::game::exe::fn::hit::testHit, fa, fbb, a, 11);
        }
    }
    if (world_mode != 2) {
        float ft = st(L<R>(dt) + L<R>(m.rf(rec + BB::FT)));
        m.wf(rec + BB::FT, ft);
        if (ja_(L<R>(ft), L<R>(m.rf(cls + 0x54)))) {
            if (m.ru(cls + 0xD4)) {
                // review_bullet_step 09/12: dword đẩy ở 0x6E14B7 (trước call 0x427EB0) là đối số của 0x84B6F0 (RET 4,
                // đọc [esp+4] = con trỏ hướng, hàng F world); 0x427EB0 không đọc stack (RET) và trả con trỏ vị trí.
                uint32_t dir = H.u(::game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, rec) + 0x20;
                uint32_t pos = H.u(::game::exe::fn::entity::worldPosition, rec);
                H.u(::game::exe::fn::shot::endEffect, cls + 0xD4, pos, &dir, 1);
            }
            uint32_t z = 0, two = 2;
            H.u(::game::exe::fn::entity::runsOut, rec, 0, &z, 1);
            H.u(::game::exe::fn::entity::remove, rec, 0, &two, 1);
            return;
        }
    }
    shot_grace_6e6900<R>(m, H, shotp, dt);
}

// ================================================================== ngư lôi
// Đuôi bản ghi: +46Ch hướng lệnh (10000 = chưa có), +470h lực đẩy, +474h cản dọc, +478h cản ngang, +47Ch độ sâu,
// +480h/+484h hệ số sâu/mặt sóng, +488h thời gian chạy, +4FCh observer, +510h mục tiêu, +514h/+518h chu kỳ/đếm quét.
// classDesc: +E8h HeadingTurn (độ/s), +F0h HomingHorzTurnSpeed, +F4h HomingVertTurnSpeed.

// 0x856BB0 lái: quét mục tiêu, bám mục tiêu, giữ độ sâu, giữ hướng
template <class R, class M> inline void torpedo_steer_856bb0(const M& m, const Host& H, uint32_t rec, float dt, uint32_t ocean,
                                                    bool gate13c) {
    uint32_t cls = m.ru(rec + 0x314);
    float* mat = reinterpret_cast<float*>(m.p(rec + 0x74));    // con trỏ thật vào bản ghi
    if (f_ja(m.rf(cls + 0xF0), 0.0f)) {
        float t = m.rf(rec + 0x518);
        if (jb_(L<R>(dt), L<R>(t))) {
            m.wf(rec + 0x518, st(L<R>(t) - L<R>(dt)));
        } else {
            m.wf(rec + 0x518, st(L<R>(t) + (L<R>(m.rf(rec + 0x514)) - L<R>(dt))));
            if (m.ru(rec + 0x3BC)) {
                uint32_t slot = rec + 0x4FC;
                uint32_t cur = m.ru(rec + 0x510);
                if (cur) { H.u(::game::exe::fn::entity::watchEnds, cur, slot); m.wu(slot + 0x14, 0); }
                uint32_t obj = H.u(::game::exe::fn::entity::knowledgeOf, m.ru(m.ru(rec + 0x3BC) + 0x54));
                uint32_t node = m.ru(obj + 0xDE8);
                while (node) {
                    uint32_t cand = m.ru(m.ru(node + 8) + 4);
                    if (H.vflag(cand, 0x5C, 8)) {
                        bool take = false;
                        if (m.ru(rec + 0x510) == 0) take = true;
                        else {
                            H.refresh(m, rec);
                            uint32_t best = m.ru(rec + 0x510);
                            H.refresh(m, best);
                            float d1[3], d2[3];
                            bool rr = m.rb(rec + 0xC8) == 0;
                            for (int i = 0; i < 3; i++) d1[i] = st(L<R>(m.rf(best + 0xFC + 4 * i)) - L<R>(m.rf(rec + 0xFC + 4 * i)));
                            if (rr) H.u(::game::exe::fn::entity::refreshWorld, rec);
                            H.refresh(m, cand);
                            for (int i = 0; i < 3; i++) d2[i] = st(L<R>(m.rf(cand + 0xFC + 4 * i)) - L<R>(m.rf(rec + 0xFC + 4 * i)));
                            float l1 = vlensq_4193e0<R>(d1);
                            float l2 = vlensq_4193e0<R>(d2);
                            take = ja_(L<R>(l1), L<R>(l2));
                        }
                        if (take) {
                            uint32_t c = m.ru(slot + 0x14);
                            if (c != cand) {
                                if (c) H.u(::game::exe::fn::entity::watchEnds, c, slot);
                                m.wu(slot + 0x14, cand);
                                H.u(::game::exe::fn::entity::watch, cand, slot);
                            }
                        }
                    }
                    node = m.ru(node + 4);
                }
            }
        }
        if (m.ru(rec + 0x510)) {
            float oPitch, oYaw, tPitch, tYaw;
            H.refresh(m, rec);
            float row[3] = {m.rf(rec + 0xEC), m.rf(rec + 0xF0), m.rf(rec + 0xF4)};
            topy_521370<R>(H, row, oPitch, oYaw);
            H.refresh(m, rec);
            uint32_t tg = m.ru(rec + 0x510);
            H.refresh(m, tg);
            float d[3], n[3];
            for (int i = 0; i < 3; i++) d[i] = st(L<R>(m.rf(tg + 0xFC + 4 * i)) - L<R>(m.rf(rec + 0xFC + 4 * i)));
            vnorm_419510<R>(n, d);
            topy_521370<R>(H, n, tPitch, tYaw);
            m.wf(rec + 0x46C, tYaw);
            if (f_ja(m.rf(cls + 0xF4), 0.0f) && H.vflag(m.ru(rec + 0x510), 0x5C, 8) &&
                !(H.u(::game::exe::fn::entity::isAtTorpedoDepth, m.ru(rec + 0x510)) & 0xFF)) {
                float e = wrap_438b10<R>(oPitch, tPitch);
                float lim = st(L<R>(m.rf(cls + 0xF4)) * L<R>(dt));
                if (ja_(L<R>(e), L<R>(lim))) e = lim;
                float nl = -lim;
                if (ja_(L<R>(nl), L<R>(e))) e = nl;
                rotbasis_85e880<R>(H, mat, mat, mat, e);
                float e2 = -wrap_438b10<R>(oYaw, tYaw);
                float lim2 = st(L<R>(m.rf(cls + 0xF0)) * L<R>(dt));
                if (ja_(L<R>(e2), L<R>(lim2))) e2 = lim2;
                float nl2 = -lim2;
                if (ja_(L<R>(nl2), L<R>(e2))) e2 = nl2;
                rotbasis_85e880<R>(H, mat, mat, mat + 4, e2);
                return;
            }
            rotbasis_85e880<R>(H, mat, mat, mat, oPitch);
        }
    }
    // giữ độ sâu
    H.refresh(m, rec);
    H.refresh(m, rec);
    uint32_t wa[2] = {m.ru(rec + 0xFC), m.ru(rec + 0x104)};
    float h = H.f(::game::exe::fn::sea::waveHeight, ocean, 0, wa, 2);
    H.refresh(m, rec);
    float t = st(L<R>(m.rf(rec + 0x100)) - L<R>(m.rf(rec + 0x47C)));
    float a = st(-(L<R>(t) * L<R>(m.rf(rec + 0x480)) - L<R>(m.rf(rec + 0x484)) * L<R>(h)));
    float vy = st(L<R>(a) * L<R>(dt) + L<R>(m.rf(rec + 0x31C)));
    m.wf(rec + 0x31C, vy);
    if (f_jb(vy, 0.0f)) { if (f_ja(-5.0f, vy)) m.wf(rec + 0x31C, -5.0f); }
    else { if (f_ja(vy, 5.0f)) m.wf(rec + 0x31C, 5.0f); }
    // giữ hướng
    H.refresh(m, rec);
    float yaw = H.atan2_(m.rf(rec + 0xEC), m.rf(rec + 0xF4));
    float e = -wrap_438b10<R>(yaw, m.rf(rec + 0x46C));
    float k = 1.0f;
    if (gate13c) { uint32_t ka[2] = {0xF, rec}; k = H.f(::game::exe::fn::sea::modifierProduct, 0, 0, ka, 2); }
    float rate = st(((L<R>(m.rf(cls + 0xE8)) * K<R>(PI_D)) / K<R>(180.0)) * L<R>(k));
    if (ja_(L<R>(e), L<R>(rate))) e = rate;
    float nr = -rate;
    if (ja_(L<R>(nr), L<R>(e))) e = nr;
    float ang = st(L<R>(e) * L<R>(dt));
    rotbasis_85e880<R>(H, mat, mat, mat + 4, ang);
}

// 0x857480 chạy dưới nước (vt[1A0h] của MTorpedo). gate130/13c = byte [E0C978] && [[F88C30]+130h/13Ch]
template <class R, class M> void torpedo_swim_857480(const M& m, const Host& H, uint32_t rec, float dt, uint32_t ocean,
                                            bool gate130, bool gate13c) {
    m.wf(rec + 0x488, st(L<R>(dt) + L<R>(m.rf(rec + 0x488))));
    float loc[16];
    m.rd(rec + 0x74, loc, 64);
    if (m.rf(rec + 0x46C) == 10000.0f) {
        H.refresh(m, rec);
        float row[3] = {m.rf(rec + 0xEC), m.rf(rec + 0xF0), m.rf(rec + 0xF4)};
        float p, y;
        topy_521370<R>(H, row, p, y);
        m.wf(rec + 0x46C, y);
    }
    float fy = loc[9];
    loc[9] = st(L<R>(fy) + (R(0.0f) - L<R>(fy)) * (L<R>(dt) * K<R>(3.0)));
    ortho_85dc80<R>(loc);
    m.wr(rec + 0x74, loc, 64);                                       // 0x4134F0
    torpedo_steer_856bb0<R>(m, H, rec, dt, ocean, gate13c);
    m.rd(rec + 0x74, loc, 64);
    float Fx = loc[8], Fy = loc[9], Fz = loc[10];
    float vx = m.rf(rec + 0x318), vy = m.rf(rec + 0x31C), vz = m.rf(rec + 0x320);
    float d = st((L<R>(Fx) * L<R>(vx) + L<R>(Fy) * L<R>(vy)) + L<R>(Fz) * L<R>(vz));
    float p0 = st(L<R>(d) * L<R>(Fx));
    float p1 = st(L<R>(Fy) * L<R>(d));
    float p2 = st(L<R>(d) * L<R>(Fz));
    float q0 = st(L<R>(vx) - L<R>(p0));
    float q1 = st(L<R>(vy) - L<R>(p1));
    float q2 = st(L<R>(vz) - L<R>(p2));
    float kl = st(R(1.0f) - L<R>(m.rf(rec + 0x478)) * L<R>(dt));
    float r0 = st(L<R>(q0) * L<R>(kl));
    float r1 = st(L<R>(q1) * L<R>(kl));
    float r2 = st(L<R>(kl) * L<R>(q2));
    float ka = st(R(1.0f) - L<R>(m.rf(rec + 0x474)) * L<R>(dt));
    float s0 = st(L<R>(p0) * L<R>(ka));
    float s1 = st(L<R>(p1) * L<R>(ka));
    float s2 = st(L<R>(ka) * L<R>(p2));
    m.wf(rec + 0x318, st(L<R>(s0) + L<R>(r0)));
    m.wf(rec + 0x31C, st(L<R>(s1) + L<R>(r1)));
    m.wf(rec + 0x320, st(L<R>(s2) + L<R>(r2)));
    float k = 1.0f;
    if (gate130) { uint32_t ka2[2] = {0xE, rec}; k = H.f(::game::exe::fn::sea::modifierProduct, 0, 0, ka2, 2); }
    float w = m.rf(rec + 0x470);
    float t0 = st(L<R>(Fx) * L<R>(w));
    float t1 = st(L<R>(Fy) * L<R>(w));
    float t2 = st(L<R>(w) * L<R>(Fz));
    float u0 = st(L<R>(t0) * L<R>(k));
    float u1 = st(L<R>(t1) * L<R>(k));
    float u2 = st(L<R>(k) * L<R>(t2));
    float g0 = st(L<R>(u0) * L<R>(dt));
    float g1 = st(L<R>(u1) * L<R>(dt));
    float g2 = st(L<R>(dt) * L<R>(u2));
    m.wf(rec + 0x318, st(L<R>(m.rf(rec + 0x318)) + L<R>(g0)));
    m.wf(rec + 0x31C, st(L<R>(m.rf(rec + 0x31C)) + L<R>(g1)));
    m.wf(rec + 0x320, st(L<R>(m.rf(rec + 0x320)) + L<R>(g2)));
}

// ================================================================== sweep một bước (0x84C430 -> 0x84BF00)
struct Segs {            // khối 0xC4 byte: tối đa 8 đoạn {start3, end3}, đếm ở +C0h
    float s[48];
    uint32_t count;
};
// 0x84B380 trace mặt nước: lấy mẫu độ cao tại (end.x, end.y) (lỗi trục của exe, giữ nguyên)
template <class R> inline bool water_trace_84b380(const Host& H, const Segs& sg, uint32_t ocean, float out[3]) {
    for (uint32_t i = 0; i < sg.count; i++) {
        const float* q = sg.s + 6 * i;
        uint32_t wa[2] = {fb(q[3]), fb(q[4])};
        float h = H.f(::game::exe::fn::sea::waveHeight, ocean, 0, wa, 2);
        if (jbe_(L<R>(q[4]), L<R>(h))) {
            float o[3];
            uint32_t a[7] = {pu(o), fb(q[0]), fb(q[1]), fb(q[2]), fb(q[3]), fb(q[4]), fb(q[5])};
            H.u(::game::exe::fn::sea::meetWave, ocean, 0, a, 7, nullptr, 0, o, 3);
            out[0] = o[0]; out[1] = o[1]; out[2] = o[2];
            return true;
        }
    }
    return false;
}

// Trả EAX của 0x84BF00. blk = khối cục bộ L5C (0x70 byte) truyền cho 0x84BC60 / 0x98B370.
template <class R, class M> inline uint32_t sweep_84bf00(const M& m, const Host& H, uint8_t flagA, uint32_t edx_in, const Segs& sg,
                                               uint32_t shot, uint32_t owner, uint32_t cls, uint32_t arg5,
                                               int32_t world_mode, uint32_t ocean) {
    uint32_t ebp = 0, team = 0;
    uint8_t hasUnit = 0;
    {
        uint32_t u = shot ? m.ru(shot + 0xCC) : 0;
        if (shot && u && H.vflag(u, 0x5C, 0xF)) { team = m.ru(u + 0x9D4); ebp = u; hasUnit = 1; }
    }
    uint32_t blk[28];
    std::memset(blk, 0, sizeof blk);
    uint32_t* rec = blk + 7;
    float dx = st(L<R>(sg.s[3]) - L<R>(sg.s[0]));
    float dy = st(L<R>(sg.s[4]) - L<R>(sg.s[1]));
    float dz = st(L<R>(sg.s[5]) - L<R>(sg.s[2]));
    blk[0] = shot; blk[1] = owner; blk[2] = cls;
    float buf[4] = {dx, dy, dz, 0};                     // L2C: delta, rồi điểm trúng nước/đất
    float len = vlen_419440<R>(buf);
    float inv = inv_len<R>(len);
    float n0 = st(L<R>(dx) * L<R>(inv));
    float n1 = st(L<R>(dy) * L<R>(inv));
    float n2 = st(L<R>(inv) * L<R>(dz));
    blk[4] = fb(n0); blk[5] = fb(n1); blk[6] = fb(n2);
    {                                                   // 0x470350(rec, unit)
        uint32_t u = m.ru(shot + 0xCC);
        rec[1] = u;
        if (u) rec[5] = fb(H.f(V | 0x54, u));
    }
    uint32_t ret = 0;
    float q = lensq_st<R>(dx, dy, dz);
    if (!jbe_(L<R>(q), K<R>(1.0000000116860974e-07))) {
        uint8_t wHit = 0;
        uint32_t tr;
        if (H.u(V | 0x2C, shot) != 0 && m.rb(cls + 0x74) == 0) {
            uint32_t o[4];
            H.u(::game::exe::fn::hit::meetSeaFloor, pu(buf), pu(&sg), nullptr, 0, &sg, 6, o, 4);
            std::memcpy(buf, o, 16);
            tr = (uint8_t)o[3];
        } else {
            float o[3];
            tr = water_trace_84b380<R>(H, sg, ocean, o) ? 1 : 0;
            if (tr) { buf[0] = o[0]; buf[1] = o[1]; buf[2] = o[2]; }
        }
        if (tr) wHit = 1;
        uint32_t ra[2] = {m.ru(cls + 0xAC), m.ru(cls + 0xB0)};
        float r = H.f(::game::exe::fn::random::between, 1, 0, ra, 2);
        uint32_t rb_ = fb(r);
        H.u(::game::exe::fn::hit::widen, pu(&sg), 0, &rb_, 1, &sg, 6);
        uint32_t filt = owner ? H.u(V | 0xB0, owner) : 0;
        uint32_t idx = H.u(::game::exe::fn::hit::space);
        uint32_t sa[3] = {pu(&sg), filt, pu(rec)};
        uint8_t bl = (uint8_t)H.u(::game::exe::fn::hit::meetsObject, idx, 0, sa, 3, &sg, 6, rec, 4);
        uint32_t ent = rec[0];
        if (team && bl && ent) {
            if (H.vflag(ent, 0x5C, 0xF)) {
                ent = rec[0];
                if (m.ru(blk[2] + 8) == 0x11 && m.ru(ent + 0x9D4) == team) bl = 0;
            }
            if (f_ja(2.0f, m.rf(ebp + 0x908))) {
                uint32_t a = m.ru(ebp + 0xBF4);
                if (a && m.ri(ebp + 0xC18) > 0 && m.ru(m.ru(a + 4) + 0x7C) == ent) { bl = 0; m.wu(ebp + 0xC18, 5); }
            }
        } else if (ebp && m.ri(ebp + 0xC18) > 0) {
            if ((uint8_t)H.u(V | 0x38, ebp + 0x72C)) m.wu(ebp + 0xC18, m.ru(ebp + 0xC18) - 1);
        }
        uint8_t mp = 0;
        if (world_mode == 2 && blk[0] && m.ru(blk[0] + 0xCC) && H.vflag(m.ru(blk[0] + 0xCC), 0x5C, 0x2A)) mp = 1;
        uint32_t edx = edx_in;
        if (bl && !mp) {
            bl = flagA;
            if (bl && rec[0]) {
                uint32_t pr[2] = {1, m.ru(shot + 0xCC)};
                uint32_t a = pu(pr);
                H.u(::game::exe::fn::hit::tellHit, rec[0], 0, &a, 1, pr, 2);
            }
            uint32_t a[4] = {edx, pu(blk), 1, arg5};
            ret = H.u(::game::exe::fn::hit::shotHits, shot, (edx & 0xFFFFFF00u) | bl, a, 4, blk, 28);
        } else if (wHit) {
            if (hasUnit) {
                bl = 0;
                edx &= 0xFFFFFF00u;
                if (ebp && (m.rb(ebp + 0x60) || m.rb(ebp + 0x5D))) H.u(::game::exe::fn::hit::planeHitsWater, ebp);
            } else {
                bl = flagA;
            }
            if (H.u(V | 0x2C, shot) == 0 && (H.u(V | 0x30, shot) & 0xFF)) {
                blk[9] = fb(buf[0]); blk[10] = fb(buf[1]); blk[11] = fb(buf[2]);
                if (!mp) {
                    if (hasUnit) ret = 2;
                    else {
                        uint32_t a[4] = {edx, pu(blk), 2, arg5};
                        ret = H.u(::game::exe::fn::hit::shotHits, shot, (edx & 0xFFFFFF00u) | bl, a, 4, blk, 28);
                    }
                }
            } else {
                uint32_t one = 1;
                if (H.u(V | 0x2C, shot)) H.u(V | 0x24, shot, 0, &one, 1);
                else H.u(V | 0x28, shot, 0, &one, 1);
            }
        }
    }
    if (rec[15]) H.u(::game::exe::fn::hit::letGo, pu(rec));
    return ret;
}
// 0x84C430: một đoạn (start -> end) bằng giá trị, cờ CL/DL
template <class R, class M> inline uint32_t sweep_84c430(const M& m, const Host& H, uint8_t flagA, uint32_t edx, const float start[3],
                                               const float end[3], uint32_t shot, uint32_t owner, uint32_t cls,
                                               uint32_t arg5, int32_t world_mode, uint32_t ocean) {
    Segs sg;
    std::memset(&sg, 0, sizeof sg);
    for (int i = 0; i < 3; i++) { sg.s[i] = start[i]; sg.s[3 + i] = end[i]; }
    sg.count = 1;
    return sweep_84bf00<R>(m, H, flagA, edx, sg, shot, owner, cls, arg5, world_mode, ocean);
}

// ================================================================== lô SoA (P4a)
// Một mảng cho mỗi trường; i < n. Bước tick (vận tốc + thời gian bay + cờ hết giờ) và bước đặt vị trí (0x6E6750).
struct BulletSoA {
    float *vx, *vy, *vz;          // +178h
    float *sx, *sy, *sz;          // snapshot +1D0h
    float *px, *py, *pz;          // ra: tịnh tiến local của entity (+A4h)
    float* ft;                    // +1C4h
    const float* scale;           // classDesc+5Ch
    const float* fly;             // classDesc+54h
    const uint8_t* noGrav;        // classDesc+20h
    const uint8_t* water;         // shot->vt[2Ch]() != 0
    uint8_t* timeout;             // ra: ft > fly
};
template <class R> inline void soa_tick(BulletSoA& b, uint32_t n, float step) {
    for (uint32_t i = 0; i < n; i++) {
        float dt = st(L<R>(b.scale[i]) * L<R>(step));
        float ft = st(L<R>(b.ft[i]) + L<R>(dt));
        b.ft[i] = ft;
        if (b.water[i]) {
            float v[3] = {b.vx[i], b.vy[i], b.vz[i]};
            bullet_drag_6e65f0<R>(v, dt);
            b.vx[i] = v[0]; b.vy[i] = v[1]; b.vz[i] = v[2];
        } else {
            bullet_gravity_6e65c0<R>(b.vy[i], dt, b.noGrav[i] != 0);
        }
        b.timeout[i] = ja_(L<R>(ft), L<R>(b.fly[i])) ? 1 : 0;
    }
}
// 0x6E6750: dt = scale·step; nước -> vt[118h] = 0x6E7760 (thẳng), không khí -> vt[114h] = 0x6E7670
template <class R> inline void soa_place(BulletSoA& b, uint32_t n, float step) {
    for (uint32_t i = 0; i < n; i++) {
        float dt = st(L<R>(b.scale[i]) * L<R>(step));
        float s[3] = {b.sx[i], b.sy[i], b.sz[i]}, v[3] = {b.vx[i], b.vy[i], b.vz[i]}, p[3];
        if (b.water[i]) bullet_pos_6e7760<R>(p, s, v, dt);
        else bullet_pos_6e7670<R>(p, s, v, dt, b.noGrav[i] != 0);
        b.px[i] = p[0]; b.py[i] = p[1]; b.pz[i] = p[2];
    }
}

}  // namespace bal
