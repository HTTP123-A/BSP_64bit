// Clean C++ bodies of render_rest functions (owner's rule 12/12, agents\clean_cpp\RULES_CLEAN.md). Logic: rr_draw_sort.h, rr_native_sort.h, rr_draw_entries.h
// (Codex jobs m + p, golden against the exe x86 + x64, equal-entry order included). Here only the 32-bit ABI: arguments, callee clean-up, and all xmm
// registers kept as in the lifted stubs (exe callers may hold values there). Switches: [clean_cpp] draw_sort=1, draw_entries=1 (default 0 = lifted body). CHUA THU.
#include "rr_draw_sort32.h"
#include "rr_draw_entries32.h"

extern "C" {
void __stdcall rr32_l_b1dce0(unsigned, unsigned);   // lifted body: any other comparator
volatile long rr_clean_calls[3];                    // sort, append, initialize (statistics, plain adds)

// comparator known: 0xB51B00 (key) or 0xB51AB0 (material)
void __fastcall rr_clean_sort(render_sort::Address* first, render_sort::Address* end, int budget, render_sort::Address comparator) {
    if (comparator == 0xB51B00u) render_sort::sortEntries<false>(first, end, budget, render_sort::GameMemory{});
    else render_sort::sortEntries<true>(first, end, budget, render_sort::GameMemory{});
}
unsigned __fastcall rr_clean_append(char* owner, unsigned edx, unsigned entry) { return render_entries::append32(owner, edx, entry); }
void __fastcall rr_clean_initialize(render_entries::DrawEntry* entry, unsigned edx, render_entries::EntryArgs args) { render_entries::initialize32(entry, edx, args); }
}

#define KEEP_XMM_BEGIN \
    __asm push ebp \
    __asm mov ebp, esp \
    __asm sub esp, 128 \
    __asm movups [esp], xmm0 \
    __asm movups [esp + 16], xmm1 \
    __asm movups [esp + 32], xmm2 \
    __asm movups [esp + 48], xmm3 \
    __asm movups [esp + 64], xmm4 \
    __asm movups [esp + 80], xmm5 \
    __asm movups [esp + 96], xmm6 \
    __asm movups [esp + 112], xmm7
#define KEEP_XMM_END \
    __asm movups xmm0, [esp] \
    __asm movups xmm1, [esp + 16] \
    __asm movups xmm2, [esp + 32] \
    __asm movups xmm3, [esp + 48] \
    __asm movups xmm4, [esp + 64] \
    __asm movups xmm5, [esp + 80] \
    __asm movups xmm6, [esp + 96] \
    __asm movups xmm7, [esp + 112] \
    __asm mov esp, ebp \
    __asm pop ebp

// 0xB1DCE0: ecx = first, edx = end, [budget][comparator], ret 8
static __declspec(naked) void SortStub() {
    __asm {
        cmp dword ptr [esp + 8], 0xB51B00
        je known
        cmp dword ptr [esp + 8], 0xB51AB0
        je known
        jmp rr32_l_b1dce0
    known:
        inc dword ptr [rr_clean_calls]
    }
    KEEP_XMM_BEGIN
    __asm {
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        call rr_clean_sort
    }
    KEEP_XMM_END
    __asm ret 8
}

// 0xB51CB0: ecx = owner, [entry], ret 4, eax = slot
static __declspec(naked) void AppendStub() {
    __asm inc dword ptr [rr_clean_calls + 4]
    KEEP_XMM_BEGIN
    __asm {
        push dword ptr [ebp + 8]
        call rr_clean_append
    }
    KEEP_XMM_END
    __asm ret 4
}

// 0xB51A20: ecx = entry, 8 stack words, ret 32
static __declspec(naked) void InitializeStub() {
    __asm inc dword ptr [rr_clean_calls + 8]
    KEEP_XMM_BEGIN
    __asm {
        push dword ptr [ebp + 36]
        push dword ptr [ebp + 32]
        push dword ptr [ebp + 28]
        push dword ptr [ebp + 24]
        push dword ptr [ebp + 20]
        push dword ptr [ebp + 16]
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        call rr_clean_initialize
    }
    KEEP_XMM_END
    __asm ret 32
}

extern "C" void* rr_clean_wave_entry(unsigned va, volatile long** counter);

// Batches: bit 0 draw_sort, bit 1 draw_entries, bit 2 wave_scene_water.
extern "C" void* rr_clean_entry(unsigned va, unsigned batches, volatile long** counter) {
    if ((batches & 1) && va == 0xB1DCE0) { *counter = &rr_clean_calls[0]; return reinterpret_cast<void*>(&SortStub); }
    if ((batches & 2) && va == 0xB51CB0) { *counter = &rr_clean_calls[1]; return reinterpret_cast<void*>(&AppendStub); }
    if ((batches & 2) && va == 0xB51A20) { *counter = &rr_clean_calls[2]; return reinterpret_cast<void*>(&InitializeStub); }
    return (batches & 4u) ? rr_clean_wave_entry(va, counter) : nullptr;
}
