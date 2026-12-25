// bsp_sensor.h - B14 cam bien: port 0x8048A0 BSP_Recon_EvaluateSensors (khop bit x87 PC24, harness Unicorn).
// fastcall ECX = observer, EDX = target, stack: uint32 kindMask, float rangeScale, float* outBest; RET 0Ch; tra AL.
// Du lieu (repo docs SENSOR_TABLES / RECON_SENSOR_PASS, kiem tren byte exe):
//   bang cam bien [[observer+538h]+B4h]: 7x8 danh sach {Entry* begin, int count, cap} o +8h + (catObs*8 + catTgt)*0Ch
//   Entry 1Ch: +0 Dist (khong doc) +4 RangeSq +8 RangeFactor +0Ch Cap +10h KindBit +14h HalfArc +18h HasArc(byte)
//   catX = [X+1E4h]->vt[1]() (0 air, 1 surface, 6 unclassified, sub 3 trang thai, underwater)
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(push, 4)
typedef struct BsrEntry {        // ban ghi 1Ch nguyen van
    float dist, rangeSq, rangeFactor, cap;
    int32_t kindBit;
    float halfArc;
    uint8_t hasArc, pad[3];
} BsrEntry;

typedef struct BsrIn {
    uint8_t hasTable;            // [[obs+538h]+B4h] != 0
    uint8_t tgtKind5;            // target->vt[5Ch](5)
    uint8_t envOn;               // byte [0xE0C978] && [[0xF88C30]+118h] != 0
    uint8_t tgtKind8;            // target->vt[5Ch](8)
    uint8_t tgtFlag922;          // 0x922DC0(target) (chi doc khi tgtKind8)
    uint8_t pad[3];
    float tgtSig;                // [[target+538h]+B8h] (chi dung khi tgtKind5)
    float env;                   // 0x8E6430(0Ch, observer) (chi dung khi envOn)
    float w74, w78;              // [[0xE188A8]+21C4h] +74h, +78h
    float tx, tz, ox, oz;        // target/observer +FCh, +104h
    float obsHeading;            // observer->vt[50h]()
    float tgtSlot;               // [target + obs+54h*34h + 1F4h]
    uint32_t mask;               // doi so 1
    float scale;                 // doi so 2
} BsrIn;
#pragma pack(pop)

typedef float (*BsrAtan2Fn)(void* ctx, float y, float x);   // NULL -> (float)atan2((double)y, (double)x)

// Tra found (AL); *outBest (neu khac NULL) = tam tot nhat. entries: danh sach (catObs, catTgt) da chon.
int bsr_evaluate(const BsrIn* in, const BsrEntry* entries, int n, BsrAtan2Fn atan2f_, void* ctx, float* outBest);

// ---- replace mode (claude2 replace_act_sensor 09/12). The exe calls observer->vt[50h]() once per entry that reaches the
// arc test (0x804AE4), just before atan2. heading != NULL: the cores call it there, in the exe's order (in->obsHeading unused).
typedef float (*BsrHeadingFn)(void* ctx);
// held (may be NULL): |= 1 << kindBit of every entry that holds the target (detection.h: which sense has it).
// x87 PC24 core: the same float arithmetic as bsr_evaluate (bsr_evaluate = bsr_evaluate_ex with heading NULL).
int bsr_evaluate_ex(const BsrIn* in, const BsrEntry* entries, int n, BsrAtan2Fn atan2f_, BsrHeadingFn heading, void* ctx,
                    float* outBest, uint32_t* held);
// 1 = for these inputs the float core above gives the bits of the exe at x87 PC24. 0 when an input it uses is NaN / inf,
// a product or quotient lands in the float denormal range (the exe rounds to 24 bits first, then denormalizes on fstp),
// or slot+r-cap overflows float in the exe's register (0x804B6D keeps it finite). Then use bsr_evaluate_x87(.., 24).
int bsr_plain_exact(const BsrIn* in, const BsrEntry* entries, int n);
// x87 emulation, bit-exact with the exe at precision pc = 24 or 53 for every input: each x87 operation is done in double
// and rounded to pc bits with an unbounded exponent (as the x87 register), every fstp is a float conversion, and two NaN
// operands pick the x87 way (larger significand, tie -> positive; a signaling NaN memory operand -> the register NaN).
int bsr_evaluate_x87(const BsrIn* in, const BsrEntry* entries, int n, BsrAtan2Fn atan2f_, BsrHeadingFn heading, void* ctx,
                     float* outBest, int pc, uint32_t* held);
// x87 PC53 core (CW 027F) = bsr_evaluate_x87(.., 53).
int bsr_evaluate_pc53(const BsrIn* in, const BsrEntry* entries, int n, BsrAtan2Fn atan2f_, BsrHeadingFn heading, void* ctx,
                      float* outBest, uint32_t* held);

#ifdef __cplusplus
}
#endif
