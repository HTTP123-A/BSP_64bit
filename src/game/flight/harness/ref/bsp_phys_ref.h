// Ban C++ viet lai (tu disasm bsp_vanilla.exe) cac ham vat ly thuan, de harness Unicorn so.
// Quy uoc PC24: moi phep x87 cua exe lam tron 24 bit -> o day dung phep float (SSE, khong FMA,
// -ffp-contract=off / /fp:precise). Hang double trong exe ma bang dung float (9.81f, 3.0, 0.1f)
// thi viet dang float. Khac biet con lai chi o mien mu mo rong cua x87 (tran/denormal trung gian).
#pragma once
#include "corelaw_core.h"

#ifdef _WIN32
#define BSP_REF_API extern "C" __declspec(dllexport)
#else
#define BSP_REF_API extern "C" __attribute__((visibility("default")))
#endif

// 0x419010 Math_InterpolateClamped(x0, y0, x1, y1, x), stdcall RET 14h, tra ST0.
BSP_REF_API float bsp_interp_clamped_419010(float x0, float y0, float x1, float y1, float x);

// 0x7C6E10 Plane_StallWarningLevel, thiscall(plane). gate_eax = EAX cua vcall [plane+72Ch]->[38h]
// (chi AL co nghia), speed = ST0 cua vcall plane->[38h], stall_spd = class(+538h)+184h,
// t22c/t230 = tuning(0x42E740)+22Ch/+230h. Tra 0/1/2.
BSP_REF_API int32_t bsp_stall_warning_level_7c6e10(uint32_t gate_eax, float speed, float stall_spd,
                                                   float t22c, float t230);

// Khuc 0x7DB80D..0x7DBA32 cua PlaneFlight_CoreLaw 0x7DB680: lift ramp, luc nang, trong luc
// (+ trong luc phu khi ctl+94h). ESI = ctl. Vao/ra theo field (offset ghi o tung truong).





BSP_REF_API void bsp_corelaw_lift_7db80d(const BspCoreLawLiftIn* in, BspCoreLawLiftOut* out);



BSP_REF_API void bsp_corelaw_drag_7dba32(const BspCoreLawDragIn*, BspCoreLawDragOut*);
BSP_REF_API float bsp_corelaw_ceiling_7dbe2e(float altitude, float ceiling, float coefficient,
                                             uint32_t installed, uint32_t matches_vtable,
                                             uint32_t class_addr, uint32_t jet);

BSP_REF_API void bsp_corelaw_apply_ceiling(float force, float ratio, float* dyn2c, float* dyn0c);



BSP_REF_API void bsp_corelaw_start_7db680(const BspCoreLawStartIn*, BspCoreLawStartOut*);



BSP_REF_API void bsp_corelaw_post_7dc6eb(const BspCoreLawPostIn*, BspCoreLawPostOut*);



BSP_REF_API void bsp_corelaw_damping_7dbd37(const BspCoreLawDampingIn*, BspCoreLawDampingOut*);


BSP_REF_API float bsp_corelaw_timer(const CoreLawTimerIn* in, uint32_t* refresh);
BSP_REF_API uint32_t bsp_corelaw_ceiling_entry(uint32_t mode, uint32_t cached);
BSP_REF_API float bsp_corelaw_control_scale(float input, float floor_value, float scale);
typedef void (*CoreLawEndCall)(uint32_t site, uint32_t controller, uint32_t argument);
BSP_REF_API void bsp_corelaw_end(uint32_t controller, uint32_t step_bits, CoreLawEndCall call);

// x87 PC53 (CW 027F, game worker threads) versions of the pieces above: same signatures, double between the asm's
// dword stores. Pieces without an ST chain (start, post, stall warning, ceiling force, ceiling entry, end) have no
// _pc53 version: the PC24 one gives the same bits at PC53 (bsp_corelaw_ceiling_7dbe2e_pc53 is kept as an alias).
BSP_REF_API float bsp_interp_clamped_419010_pc53(float x0, float y0, float x1, float y1, float x);
BSP_REF_API void bsp_corelaw_lift_7db80d_pc53(const BspCoreLawLiftIn* in, BspCoreLawLiftOut* out);
BSP_REF_API void bsp_corelaw_drag_7dba32_pc53(const BspCoreLawDragIn*, BspCoreLawDragOut*);
BSP_REF_API float bsp_corelaw_ceiling_7dbe2e_pc53(float altitude, float ceiling, float coefficient,
                                                  uint32_t installed, uint32_t matches_vtable,
                                                  uint32_t class_addr, uint32_t jet);
BSP_REF_API void bsp_corelaw_apply_ceiling_pc53(float force, float ratio, float* dyn2c, float* dyn0c);
BSP_REF_API void bsp_corelaw_damping_7dbd37_pc53(const BspCoreLawDampingIn*, BspCoreLawDampingOut*);
BSP_REF_API float bsp_corelaw_timer_pc53(const CoreLawTimerIn* in, uint32_t* refresh);
BSP_REF_API float bsp_corelaw_control_scale_pc53(float input, float floor_value, float scale);

// Guest addresses stay 32-bit. The caller supplies memory and call implementations.
// st[] is in logical top-first order, and depth counts live x87 registers.
struct CoreLawCtx {
    uint32_t eax, ebx, ecx, edx, esi, edi, ebp, esp;
    uint32_t xmm0, xmm1, flags, depth;
    double st[8];
    uint32_t start, low, high, exit_pc, ceiljet, fault;
    void* user;
};
typedef uint64_t (*CoreLawRead)(void*, uint32_t address, uint32_t size);
typedef void (*CoreLawWrite)(void*, uint32_t address, uint32_t size, uint64_t bits);
typedef void (*CoreLawInvoke)(CoreLawCtx*, uint32_t site, uint32_t target);
struct CoreLawCalls {
    CoreLawRead read;
    CoreLawWrite write;
    CoreLawInvoke invoke;
};
BSP_REF_API void bsp_corelaw_lifted(CoreLawCtx* ctx, const CoreLawCalls* calls);
BSP_REF_API void bsp_corelaw(CoreLawCtx* ctx, const CoreLawCalls* calls);
// Same at x87 PC53 (CW 027F, game worker threads): ST chains rounded to 53 bits, float only at dword stores.
BSP_REF_API void bsp_corelaw_lifted_pc53(CoreLawCtx* ctx, const CoreLawCalls* calls);
BSP_REF_API void bsp_corelaw_pc53(CoreLawCtx* ctx, const CoreLawCalls* calls);


// P2 (logic-64): plane dynamics integrator, d = PlaneDynamics object bytes (>= 0xD0)
BSP_REF_API void bsp_beginstep_7d7c00(uint8_t* d, const float* pos, const float* vel, const float* zero3);
BSP_REF_API void bsp_integrate_7d8470(uint8_t* d, float dt, const float* M, const float* Minv);
// Same at x87 PC53 (CW 027F, the game's worker threads): double intermediates, float at the asm's dword stores.
BSP_REF_API void bsp_integrate_7d8470_pc53(uint8_t* d, float dt, const float* M, const float* Minv);
// B3 (logic-64): pose refresh
BSP_REF_API void bsp_mat4mul_413920(const float* A, float* out, const float* B);
BSP_REF_API void bsp_refreshworld_414db0(uint8_t* nodes, int stride, const int* parent, int index);
// Same at x87 PC53: each element ((a0*b0 + a1*b4) + a2*b8) + a3*b12 in double, one dword store.
BSP_REF_API void bsp_mat4mul_413920_pc53(const float* A, float* out, const float* B);
BSP_REF_API void bsp_refreshworld_414db0_pc53(uint8_t* nodes, int stride, const int* parent, int index);
