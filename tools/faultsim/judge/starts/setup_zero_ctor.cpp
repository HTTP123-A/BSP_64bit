#include "exe_call.h"
// zerocase1219 19.12 (ZEROCASE2): GUI-MODEL / GLOBAL-SINGLETON rows that ran 0 real cases because 'this' was a made-up pool object: child lists whose nodes are other pool
// objects (cycles: 'runs too long' at the list walks AA7E00 / AA8400 / 5470FD ...), vectors with begin behind end, managers at 0.
// Start here = the object as the EXE builds it: operator new (BF681B) of the class size, then the class constructor of the exe (the function that stores the class's vtable,
// recipes K line -> 'mov [reg], vtable'; size from the 'push size; call BF681B' before its call sites, else the largest field offset of the class + 0x100), with the
// constructor's own stack arguments 0 (no parent / owner). When the constructor does not return normally the made-up 'this' stays (nothing is invented by hand).
// Kept only for the rows where it gives real cases (the plant: without this file, judge 'before' on the same tree, all 6 are nocase again). Tried and NOT kept (no real case
// or worse): the other 24 constructor rows (a bare constructor is not enough: World / UnitGameObject / screens need the game's init + layout load after it, e.g. World_Destruct
// faults on [this+8] that World_Construct leaves 0), 00689310 (equal 24 -> nocase with the constructed menu), and the InputManager getter 4BEC00 for the 4 HUD update rows
// (the getter builds [F8BBF8] fine, the rows still fault on the HUD manager E198C4 path).
namespace ori {
namespace zc {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
struct Ctor { u32 row, ctor, size, nargs; bool asArg; };
static const Ctor T[] = {
    {0x004E1A50, 0x004E18E0, 0xA0, 0, false},
    {0x00590600, 0x005902E0, 0x578, 0, false},
    {0x0066FB00, 0x006735D0, 0x480, 0, false},
    {0x00784D60, 0x00785B80, 0x1C4, 1, false},
    {0x00AAFEF0, 0x00AAFE20, 0x22C, 0, false},
    {0x00ABDE90, 0x00ABE030, 0x23C, 0, false},
};
static const Ctor* of(u32 va) { for (const Ctor& t : T) if (t.row == va) return &t; return nullptr; }
static u32 build(const Ctor& t) {
    const u32 o = exe_new(t.size); bool ok = false;
    if (t.nargs == 0) exe_call(t.ctor, o, 0, {}, &ok); else if (t.nargs == 1) exe_call(t.ctor, o, 0, {0u}, &ok); else exe_call(t.ctor, o, 0, {0u, 0u}, &ok);
    return ok ? o : 0;
}
static u32 g_row = 0;   // set by the per-row stubs below
static void constructed(x32::Cpu& c, u32) { const Ctor* t = of(g_row); if (!t) return; const u32 o = build(*t); if (!o) return; if (t->asArg) arg(1) = o; else c.ecx = o; }
template <u32 V> static void row(x32::Cpu& c, u32 s) { g_row = V; constructed(c, s); }
static Many m1({0x004E1A50}, row<0x004E1A50>), m2({0x00590600}, row<0x00590600>), m3({0x0066FB00}, row<0x0066FB00>), m4({0x00784D60}, row<0x00784D60>), m5({0x00AAFEF0}, row<0x00AAFEF0>), m6({0x00ABDE90}, row<0x00ABDE90>);
}
}
