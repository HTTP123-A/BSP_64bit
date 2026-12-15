// bsp_ship.h - loi C++ vat ly tau (P3), thay 0x9329C0 UnitController_ApplyHydroForces
// cua exe DANG CAI (gom ban va HEEL 0xCE1220 va WAVEROLL 0xCE19C0) va 0x74F930 / 0x74F2E0.
// Khop tung bit voi byte exe o x87 PC24 (fldcw 0x007F) - xem MOD\migrate\physics\README.md.
// Khong con tro exe; chi so lieu. Do cao nuoc qua callback (thay 0x78CF20).
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BSPS_MAX_ELEM 64
#define BSPS_MAX_LEAK 64

#pragma pack(push, 4)
typedef struct BspsElement {      // class+52Ch, 24h byte, nguyen van
    float coeff;                  // +00
    float waterline;              // +04
    float deck;                   // +08
    float keel;                   // +0C
    float height;                 // +10 (khong doc)
    float draught;                // +14 (khong doc)
    float pos[3];                 // +18 diem trong he than
} BspsElement;

// BspsPatch.flags (truoc 11/12 la byte pad = 0, nen 0 = hanh vi cu, khop bit exe):
#define BSPS_PATCH_HEEL_OFF   1u  // bo so hang HEEL cu (cave 0xCE1220); WAVEROLL van chay neu waveroll = 1
#define BSPS_PATCH_WR_SUBFADE 2u  // WAVEROLL cua tau ngam giam theo do lan (bsps_sub_fraction), lan han = 0
typedef struct BspsPatch {        // HEEL + WAVEROLL (ban va exe cua minh), hang so doc tu exe
    uint8_t heel, waveroll, is_rain, flags;
    float heel_k, heel_amax, heel_amin, heel_lim, heel_one;     // 0xCE1200..0xCE1210
    float wr_kh, wr_kc, wr_rain, wr_base, wr_min, wr_max;        // 0xCE1980..0xCE1994
    float wr_roll, wr_pitch, wr_p1, wr_p2;                       // 0xCE1998/9C, 0xCE19B0/B4
    double wr_k1, wr_k2;                                         // 0xCE19A0/A8
    float wave_height, choppy;                                   // 0x109FF00/04
    uint64_t interrupt_time;                                     // [0x7FFE0008]
    uint32_t phase;                                              // (ctrl >> 6) & 255
} BspsPatch;

typedef struct BspsHydroIn {
    float dt;
    uint8_t disabled;             // ctrl+14h
    uint8_t out_of_action;        // unit+5Dh
    uint8_t is_sub;               // unit->vt[5Ch](8)
    uint8_t pad0;
    float materials[3][14];       // settings+4E0h, stride 38h
    float leak_cap_factor;        // settings+404h
    float mass, length, width;    // class+B0h, +A0h, +A4h
    float health;                 // unit->vt[110h]() (chi doc khi can)
    float unit_pose[12];          // unit+CCh r0, +DCh r1, +ECh r2, +FCh pos
    float body[12];               // B+08h: r0 r1 r2 pos (3x4)
    float v[3], w[3];             // M+00h, M+0Ch
    uint32_t n_elem;
    BspsElement elem[BSPS_MAX_ELEM];
    // leak manager unit+10D4h (tong nuoc +28h la unit+10FCh)
    float leak_ceiling, leak_capacity;   // +08h, +0Ch
    uint8_t leak_flag, pad1[3];          // +24h
    float leak_total, leak_total_rate;   // +28h, +2Ch
    uint32_t n_leak;
    float leak_rate[BSPS_MAX_LEAK];
    float leak_water[BSPS_MAX_LEAK];
    float leak_point[BSPS_MAX_LEAK][3];
    BspsPatch patch;
} BspsHydroIn;

typedef struct BspsHydroOut {
    uint8_t disabled_path;        // 1: v = w = 0, B+50h |= 4, khong co luc
    uint8_t ran_planing;
    uint16_t submerged;
    float force[3];               // ctrl+378h truoc khi xoa = doi so AddForce
    float torque[3];              // ctrl+384h = doi so AddTorque
    float scratch[6];             // ctrl+68h..+7Ch
    uint8_t leak_flag, pad[3];
    float leak_total, leak_total_rate;
    float leak_rate[BSPS_MAX_LEAK];
    float leak_water[BSPS_MAX_LEAK];
} BspsHydroOut;
#pragma pack(pop)

typedef float (*BspsWaterFn)(void* ctx, float x, float z);

// 0 = ok, -1 = vuot gioi han mang (de hook chay byte goc)
int bsps_hydro(const BspsHydroIn* in, BspsWaterFn water, void* ctx, BspsHydroOut* out);
// ---- P3c: lai 0x92E8C0 va toc do doc 0x92D300 (khop bit PC24) ----
#pragma pack(push, 4)
typedef struct BspsSteerIn {
    float dt, to_turn;            // doi so cua 0x92E8C0 (to_turn = unit+984h)
    float rudder;                 // ctrl+80h truoc khi slew
    float body[12];               // B+08h
    float w[3];                   // M+0Ch
    uint8_t kind0e, pad[3];       // unit->vt[5Ch](0Eh): bat bo chong lat +/-15 do
    float unit_1030;              // 0x825DE0: he so bu yaw rate
    float g220, g224;             // ShipGlobals +220h, +224h
} BspsSteerIn;
typedef struct BspsSteerOut { float rudder; float w[3]; float yaw_rate, yaw_target; } BspsSteerOut;

typedef struct BspsAxialIn {
    float dt, target;             // doi so cua 0x92D300
    float body[12];               // B+08h
    float v[3];                   // M+00h
    float accel, retard;          // class+504h, +508h
    float unit_1038, g228;        // 0x825EC0
} BspsAxialIn;
typedef struct BspsAxialOut { float v[3]; float speed_fwd, accel_used; } BspsAxialOut;
#pragma pack(pop)

// yaw: 0x811890(unit, rudder) cua exe (gom RUDDER_LAG); atan: CRT 0xBF8490 (NULL -> atan double -> float)
typedef float (*BspsYawFn)(void* ctx, float rudder);
typedef float (*BspsAtanFn)(void* ctx, float x);
void bsps_steer(const BspsSteerIn* in, BspsYawFn yaw, BspsAtanFn atanf_, void* ctx, BspsSteerOut* out);
void bsps_axial(const BspsAxialIn* in, BspsAxialOut* out);
uint32_t bsps_version(void);
uint32_t bsps_sizeof_in(void);
uint32_t bsps_sizeof_out(void);

// ---- HEEL2 (11/12, ship_heel.cpp): do nghieng khi quay tro theo vat ly, [heel] model=1 ----
// tan(phi) = (V^2/(g R)) * (KG - T/2) / GM, R = R/L(loai tau) * L / |lai|, V^2/R <= V * yaw rate cua game.
// Tau ngam: noi -> GM nho, lan -> BG (cap 0.5 do), chuyen muot theo bsps_sub_fraction.
// Chi dung + - * / sqrt tren float (khong ham CRT): ket qua khong phu thuoc PC24/PC53 khi build SSE2/x64.
// Loai tau = id cua 0x746B90 (unit+C4h / IsKindOf): Destroyer 7, Submarine 8, MotherShip 9, Cruiser 0Ah,
// Cargo 0Bh, LandingShip 0Ch, BattleShip 0Dh, TorpedoBoat 0Eh. Bang tham so: BSPS_HT_*.
enum { BSPS_HT_BB, BSPS_HT_CA, BSPS_HT_CL, BSPS_HT_DD, BSPS_HT_CV, BSPS_HT_AP, BSPS_HT_LS, BSPS_HT_PT,
       BSPS_HT_SS, BSPS_HT_SSDIVE, BSPS_HT_COUNT };

#pragma pack(push, 4)
typedef struct BspsHeelType {     // tham so theo loai tau (ti so khong thu nguyen, xem REPORT)
    float gm_b;                   // GM / B (noi) ; voi SSDIVE: khong dung
    float arm_b;                  // (KG - KB_lat) / B, KB_lat ~ T/2 ; am = nghieng vao trong (xuong luot)
    float r_l;                    // ban kinh quay vong on dinh / L o lai toi da
    float cap_deg;                // goc nghieng toi da do quay tro
    float t_roll;                 // chu ky lac (s); <= 0: tinh theo IMO T = 2 C B / sqrt(GM)
} BspsHeelType;

typedef struct BspsHeelParams {   // doc tu ini [heel], mot ban cho ca game
    float scale;                  // nhan tan(phi) (1)
    float inward;                 // nhan so hang nghieng vao trong luc moi be lai (1)
    float speed_loss;             // V_quay = V (1 - speed_loss |lai|) (0.25); game khong giam toc khi quay
    float zeta_cmd;               // giam chan cua bo loc goc lenh (0.5)
    float zeta_body;              // giam chan them cho than tau quanh goc lenh (0.2)
    float fb;                     // he so phan hoi them cho tau noi (0); tau ngam lan luon co phan hoi BG
    uint32_t turn_limit;          // 1: yaw rate dung cho nghieng <= V |lai| / (R/L * L)
    BspsHeelType type[BSPS_HT_COUNT];
} BspsHeelParams;

typedef struct BspsHeelIn {       // them vao BspsHydroIn cung lan goi
    float rudder;                 // ctrl+80h, lai da lam muot, -1..1
    float inv_inertia[3];         // M+54h..+5Ch (1/I truc than r0 r1 r2); <= 0 -> uoc theo hop
    uint32_t unit_type;           // 7..0Eh (khac -> tu doan theo kich thuoc)
    uint32_t step;                // bo dem buoc co dinh 0xF876B0 (nhay buoc -> reset trang thai)
} BspsHeelIn;

typedef struct BspsHeelState {    // mot ban cho moi tau, nguoi goi giu (hook: bang theo ctrl)
    uint32_t valid, last_step, ht;
    float phi_c, phi_c_rate;      // goc lenh (rad) va toc do
    float r_prev, rdot;           // yaw rate dung cho nghieng, dao ham da loc
    float s_eq, t_roll;           // do cung lac cua luc noi game (N m / rad, don vi game), chu ky lac
} BspsHeelState;

typedef struct BspsHeelOut {
    float torque[3];              // cong vao mo-men cua bsps_hydro (the gioi)
    float phi_ss, phi_c, phi_meas;// goc on dinh muc tieu, goc lenh, goc hien tai (rad, + = cung dau voi V*r)
    float a_lat, f_sub, s_eq;     // gia toc huong tam dung cho nghieng, ti le lan, do cung
    uint32_t ht;                  // loai tau trong bang
} BspsHeelOut;
#pragma pack(pop)

// ti le lan cua tau ngam tu do cao boong trung binh tren mat nuoc (am = duoi nuoc) va chieu cao than
static inline float bsps_sub_fraction(float mean_above, float mean_depth) {
    float d = mean_depth > 0.5f ? mean_depth : 0.5f;
    float x = -mean_above / (0.5f * d);
    if (!(x > 0.0f)) return 0.0f;
    if (x >= 1.0f) return 1.0f;
    return x * x * (3.0f - 2.0f * x);
}

void bsps_heel_defaults(BspsHeelParams* p);
uint32_t bsps_heel_type(uint32_t unit_type, uint8_t is_sub, float length, float mass);
// water_h: do cao nuoc tai n_elem diem (thu tu cua bsps_hydro); NULL -> goi water(ctx, x, z).
// 0 = co mo-men; 1 = khong ap (disabled / thieu du lieu), out->torque = 0.
int bsps_heel(const BspsHydroIn* in, const BspsHeelIn* h, const BspsHeelParams* p, const float* water_h,
              BspsWaterFn water, void* ctx, BspsHeelState* st, BspsHeelOut* out);
// so hang HEEL cu (cave 0xCE1220) dung cong thuc trong bsps_hydro - cho che do shadow tinh hieu so
void bsps_heel_legacy(const BspsHydroIn* in, float torque[3]);

#ifdef __cplusplus
}
#endif
