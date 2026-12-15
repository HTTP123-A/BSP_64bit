// gui_call_test.cpp : one value through adapter -> readable C++ -> gui_game_call -> "translated" function and back (arguments, st0, 64-bit result, esp, kept registers)
#include "../clean.h"
#include "../entry.h"
#include <windows.h>
namespace gui { uint64_t gui_game_call(uint32_t, uint32_t, uint32_t, const uint32_t*, uint32_t, uint32_t); } using gui::gui_game_call;
namespace x32 {
__declspec(thread) u32 g_fs; static Cpu g_c; Cpu* cur() { return &g_c; }
static u32 seen[8], released; static bool fail;
void call(Cpu& c, u32 t) {                                                // stands for translated code: notes ecx and two arguments, answers, spoils the free registers
    seen[0] = t; seen[1] = c.ecx; seen[2] = c.edx; seen[3] = m32(c.esp + 4); seen[4] = m32(c.esp + 8); c.eax = 0x11223344; c.edx = 0x55667788; c.ecx = 0xBAD; c.ebx = 0xBAD;
    if (t == 0xBD1510) ++released;
    if (fail && t == 0xAA5840) { c.esp = 0x3000F000; c.eax = 0x77; c.ecx = 0x78; throw Resume{0x1234, 0x1000, 0x3000F000}; }
    if (t == 0x41DD40) { m32(c.esp - 0) = m32(c.esp); m32(seen[1]) = seen[3]; m32(seen[1] + 4) = 0x30001000; c.esp += 8; }
    if (t == 0xBD1510) c.esp += 12;
    if (t == 0x1001) { c.top = (c.top - 1) & 7; c.st[c.top] = 1.25; }
    c.esp += t == 0x1000 ? 12 : t == 0x528B00 ? 8 : 4;
}
void glog(const char*, ...) {} [[noreturn]] void gstop(Cpu*, const char* f, ...) { puts(f); exit(3); }
bool set_fn(u32, Fn, const char*) { return true; } double slow_add(double a, double b) { return a + b; } double slow_mul(double a, double b) { return a * b; } double slow_div(double a, double b) { return a / b; } double slow_sqrt(double a) { return sqrt(a); }
void hooks_to_table() {} Fn core_fn(u32) { return nullptr; } u32 gmalloc(u32, bool) { return 0; }
}
using namespace x32; static int bad; static void ok(bool b, const char* w) { if (!b) { ++bad; printf("WRONG %s\n", w); } }
static Fn row(u32 va) { for (Rep* r = rep_list(); r; r = r->next) if (r->va == va) return r->fn; return nullptr; }
int main() {
    Cpu& c = *cur(); u32* stack = (u32*)VirtualAlloc((void*)0x30000000, 0x20000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE); const u32 top = 0x30010000; c.esp = top; c.ebx = 7; c.top = 0; c.cw = 0x7F;
    u32 w[2] = {5, 6}; ok(gui_game_call(0x1000, 1, 2, w, 2, 0) == 0x5566778811223344ull, "64 bits"); ok(seen[1] == 1 && seen[2] == 2 && seen[3] == 5 && seen[4] == 6, "arguments"); ok(c.esp == top && c.ebx == 7, "esp, ebx");
    const u32 f = (u32)gui_game_call(0x1001, 0, 0, nullptr, 0, 1); ok(f == 0x3FA00000, "float"); const u64 d = gui_game_call(0x1001, 0, 0, nullptr, 0, 2); ok(d == 0x3FF4000000000000ull, "double"); ok(c.top == 0, "x87 stack");
    for (auto [x, y] : {std::pair{2.5f, 2.0f}, {3.6f, 4.0f}, {-1.4f, -1.0f}}) {        // HudDigitGauge_RoundValue, ret 4, answer in st0
        c.esp = top - 8; m32(c.esp) = 0xC0DE; memcpy(gp(c.esp + 4), &x, 4); row(0x4396F0)(c); ok(c.esp == top && c.st[c.top] == y && c.top == 7, "round"); c.top = 0; }
    u8* o = (u8*)0x30000000; memset(o, 0, 0x400); *(u32*)(o + 0x9C) = 2; o[0xA6] = 1; *(u32*)o = 0x30000800; *(u32*)(o + 0x800) = 0x30000900; *(u32*)(o + 0x938) = 0x2000;      // HudCounter_Tick, time, not visible, flag A6
    float s = 0.5f; c.esp = top - 8; c.ecx = 0x30000000; c.edx = 9; memcpy(gp(c.esp + 4), &s, 4); row(0x52B080)(c);
    ok(seen[0] == 0x528B00 && seen[1] == 0x30000000 && seen[3] == 0x3F000000, "nested call"); ok(c.esp == top && c.ecx == 0x30000000 && c.edx == 9 && c.ebx == 7, "registers kept"); // an error of the game inside LoadPage: the name of the page is given back on the way out, the registers of the landing place stay
    fail = true; bool out = false; released = 0; c.esp = top - 4; c.ecx = 0x30000000; m32(0x30000000 + 0x6C) = 0;
    try { row(0x67F080)(c); } catch (const Resume&) { out = true; } ok(out, "error passes"); ok(released == 1, "destructor ran"); ok(c.eax == 0x77 && c.ecx == 0x78 && c.esp == 0x3000F000, "registers of the landing place");
    puts(bad ? "FAILED" : "gui_call_test: all ok"); return bad;
}
