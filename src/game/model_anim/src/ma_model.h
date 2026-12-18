// port_model_anim_1211 (claude3, 11/12/2026): exe functions of the model/animation cluster (REMAINING_32BIT.md),
// ported from the vanilla bsp.exe disassembly (capstone, addresses in each comment). Portable C++17:
//   x86 game DLL (hybrid hook): regions = nullptr / 0, a guest address is the pointer, child calls go to the exe
//                               through MaCalls::call (bind it to CallGuest / CallGuestF of shadow_rec.h);
//   x64 harness / native64:     regions map 32-bit guest addresses to host memory (ad::Mem of anim_drive.h, reused).
// Every port has the SAME signature (MaFn): ecx + the raw stack dwords of the exe call -> EAX (and ST0 for float
// returns). A hook entry therefore only needs the table below (address, stack bytes popped, return kind).
// Checked with thresholds (harness\malab.py, BSPCHECK line), not bit for bit. CHUA THU trong game.
#pragma once
#include <stdint.h>
#include "reuse/anim_drive.h"   // ad::Region / ad::Mem (hybrid\modules\anim\drive, unchanged copy)

struct MaCalls {
    void* ctx;
    // Child call into the exe (or its native port): thiscall/stdcall/cdecl, ECX/EDX + nargs stack dwords.
    // ret_st0 = 1: callee returns a float in ST0 (written to *st0); EAX is returned in every case.
    uint32_t (*call)(void* ctx, uint32_t target, uint32_t ecx, uint32_t edx, const uint32_t* args, int nargs,
                     int ret_st0, float* st0);
    // Guest scratch "stack" for out-params the exe passes to children (&local). Game: 0 -> host stack locals
    // (their address IS the guest address on x86). Harness/native: a mapped region [stack_lo, stack_lo+size).
    uint32_t stack_lo, stack_size;
    uint32_t stack_used;   // bump pointer, restored by each port on return
};

typedef uint32_t (*MaFn)(const ad::Region* r, int nreg, MaCalls* c, uint32_t ecx, const uint32_t* a, float* st0);

enum MaRet : uint8_t { MA_EAX = 0, MA_ST0 = 1, MA_AL = 2, MA_VOID = 3 };

struct MaEntry {
    uint32_t addr;      // exe function
    const char* name;   // REMAINING_32BIT.md name
    MaFn fn;
    uint16_t pop;       // bytes the exe function pops (ret n); cdecl = 0
    uint8_t nargs;      // stack dwords it reads
    uint8_t ret;        // MaRet
};

#ifdef MA_DLL
#define MA_API extern "C" __declspec(dllexport)
#else
#define MA_API extern "C"
#endif

MA_API const MaEntry* ma_table(int* n);
MA_API uint32_t ma_call(uint32_t addr, const ad::Region* r, int nreg, MaCalls* c, uint32_t ecx, const uint32_t* a,
                        float* st0);
