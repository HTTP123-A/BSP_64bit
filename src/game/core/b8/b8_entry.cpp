// b8_entry.cpp (big8 13/12, class 6): functions that had a C++ body somewhere but no way in from the game. Written here as short plain C++,
// one per exe function, read from the exe. CHUA THU in game.
#include "b8.h"
using namespace b8;
namespace {
// ---- entity id tables
B8_FN(f4B4F40);
void __fastcall f4B4F40(u32 self, u32) {   // EntityIdTablePair_Reset: both tables
    B8_IN(f4B4F40);
    This<void>(0x951560u, self);
    This<void>(0x951560u, self + 0x54);
}
B8_FN(f9517C0);
u32 __fastcall f9517C0(u32 self, u32, u32 id, u32 entity) {   // EntityIdTable_Allocate(u16 wanted id or 0, entity) -> id in EAX
    B8_IN(f9517C0);
    if (!M(self + 0x50)) This<void>(0x951720u, self);   // no free entry: RebuildFreeList
    u32 e, ret = id;
    if (static_cast<u16>(id)) e = M(self + 0x4C) + ((id & 0xFFFF) - M(self + 4)) * 16;
    else { e = M(self + 0x10); ret = M<u16>(e + 8); }
    M(e + 0xC) = entity;
    const u32 next = M(e), prev = M(e + 4);
    M(next + 4) = prev; M(M(e + 4)) = M(e);             // out of the free list
    const u32 head = self + 0x3C;                       // into the used list
    M(e + 4) = head; M(e) = M(head); M(M(head) + 4) = e; M(M(e + 4)) = e;
    --M(self + 0x50);
    return ret;
}
B8_FN(f941250);
void __fastcall f941250(u8 other, u8 first) {   // GuiSound_RequestSelectionFlags(CL, DL)
    B8_IN(f941250);
    if (first) B(Cdecl(0x4C1B90u) + 0x1A) = 1;
    else if (other) B(Cdecl(0x4C1B90u) + 0x19) = 1;
}
B8_FN(f6CDC70);
void __fastcall f6CDC70(u32 ops, u32, float dt) {   // AirOps_Update
    B8_IN(f6CDC70);
    This<void>(0x6C58A0u, ops);
    This<void>(0x6C0DA0u, ops, dt);
    This<void>(0x6C77E0u, ops);
    if (M(M(0xE188A8) + 0x1FE4) == 2) return;           // client: the host decides the rest
    if (const u32 lead = M(ops + 0x3C)) Virt<void>(lead, 4, dt);
    This<void>(0x6C64B0u, ops, dt);
    This<void>(0x6C6540u, ops, dt);
    This<void>(0x6CD240u, ops, dt);
    if (!B(ops + 0x1C) && !B(ops + 0x1D))
        if (const u32 slot = M(ops + 0x7C); slot && !B(slot + 0x5D)) This<void>(0x6C5B70u, ops, dt);
    This<void>(0x6CD810u, ops, dt);
}
// call through a slot of the exe's import table (a Windows function)
template <class R = u32, class... X> inline R Iat(u32 slot, X... x) { return x32::fn_cast<x32::GuestFn<x32::CC_STDCALL, R(X...)>>(M(slot))(x...); }
constexpr u32 kGetCurrentProcess = 0xCE2228, kTerminateProcess = 0xCE2224, kSleep = 0xCE2230, kCloseHandle = 0xCE225C, kDeleteCriticalSection = 0xCE2214;
// ---- one-instruction jumps of the exe
B8_FN(f4A6B90);
u32 __fastcall f4A6B90(u32 self, u32) { B8_IN(f4A6B90); return This(0x48DBD0u, self); }      // SEntityInitBase, vtable slot +C4, no arguments
B8_FN(f4AB030);
u32 __fastcall f4AB030(u32 self, u32) { B8_IN(f4AB030); return This(0x48DBD0u, self); }
B8_FN(f6CDF30);
u32 __fastcall f6CDF30(u32 self, u32) { B8_IN(f6CDF30); return This(0x6CDD70u, self); }      // FollowObserverMember destructor
B8_FN(f9D66F0);
u32 __fastcall f9D66F0(u32 self, u32) { B8_IN(f9D66F0); return This(0x7293D0u, self); }      // ObserverTickSubnode destructor
B8_FN(f8DA170);
u32 __fastcall f8DA170(u32 self, u32, u32 a) { B8_IN(f8DA170); return Virt(self, 4, a); }    // objective: slot +4 of the object itself, ret 4
B8_FN(fC11C18);
void __cdecl fC11C18() { B8_IN(fC11C18); Cdecl<void>(0xC11B31u, 10u); }                      // CRT: unlock(10)
// ---- gun messages
B8_FN(f72D830);
u32 __fastcall f72D830(u32 gun, u32, u32 msg) {   // Gun_HandleNetworkMessage -> AL = handled
    B8_IN(f72D830);
    const u32 type = B(msg + 0x10) - 0x4Bu;
    switch (type <= 0x62 ? B(0x72D8B0 + type) : 5) {   // the exe's own case table
    case 0: return 1;
    case 1: Virt<void>(gun, 0x1C8, msg); return 1;
    case 2: Virt<void>(gun, 0x1CC, msg); return 1;
    case 3: This<void>(0x72D5B0u, gun, M(msg + 0x20), 0u); return 1;   // SelectFireMode
    case 4: Virt<void>(gun, 0x1DC); return 1;
    default: return This(0x43F860u, gun, msg);          // Entity_HandleMessages4B4C
    }
}
B8_FN(f84C7E0);
u32 __fastcall f84C7E0(u32 gun, u32, u32 msg) {   // RapidTurningGun_HandleNetworkMessage -> AL
    B8_IN(f84C7E0);
    if (B(msg + 0x10) != 0xB0) return This(0x72D830u, gun, msg);
    This<void>(0x84C6E0u, gun, msg);
    return 1;
}
B8_FN(f76C7B0);
void __fastcall f76C7B0(u32 self, u32, u32 msg, u32) {   // Session_ReceiveMyPlayer: player id + 64-bit session nonce (high word first in the message)
    B8_IN(f76C7B0);
    M(M(0xE188A8) + 0x18C8) = M(msg + 0x18);
    const u32 hi = M(msg + 0x1C), lo = M(msg + 0x20);
    M(self + 0x268) = lo; M(self + 0x26C) = hi;
    Cdecl<void>(0x4254B0u, 0xD038B4u, lo, hi);
    const u32 player = M(M(0xE188A8) + 0x207C);
    M(player + 0x9A8) = M(self + 0x268); M(player + 0x9AC) = M(self + 0x26C);
}
// ---- threads and diagnosis
B8_FN(f4258D0);
u32 __stdcall f4258D0(u32) {   // AutoTest_WatchdogThread: 900 s without E1AE75 -> "Timed out." in crash.log, end the process
    B8_IN(f4258D0);
    const auto waiting = [] {
        u32 delta[4] = {900, 0, 1, 0}, sum[4], now[4];
        const u32 clock = M(0x1090AB0);
        const u32 limit = This(0x4256F0u, 0xE08060u, A(sum), A(delta));
        return This<u8>(0x425780u, Virt(clock, 0x20, A(now)), limit) != 0;   // now < start + 900 s
    };
    while (waiting()) {
        Iat<void>(kSleep, 1000u);
        if (B(0xE1AE75)) return 0;
    }
    if (const u32 file = Cdecl(0xBF838Eu, 0xCE3A20u, 0xCE3A2Cu)) {
        Cdecl<void>(0xBF80FDu, file, 0xCE3A14u);
        Cdecl<void>(0xBF8081u, file);
    }
    Iat<void>(kTerminateProcess, Iat(kGetCurrentProcess), 3u);
    return 0;
}
B8_FN(fA4C000);
u32 __stdcall fA4C000(u32 ipc) {   // XLiveIpc_ThreadEntry: any end other than E_ABORT ends the process
    B8_IN(fA4C000);
    const u32 hr = This(0xA4BE50u, ipc);
    if (hr != 0x80004004u) Iat<void>(kTerminateProcess, Iat(kGetCurrentProcess), 0x8000FFFFu);
    return hr;
}
struct Builder {   // the exe's string builder, 18h bytes
    u32 w[6];
    Builder() { This(0x426500u, A(this)); }
    ~Builder() { This(0x425F80u, A(this)); }
};
inline void CopyStr(u32 dst, u32 src) {   // inlined string assignment of the exe: Resize(len) + len characters
    if (dst == src) return;
    This<void>(0x41DD40u, dst, M(src), 1u);
    if (M(src)) memcpy(reinterpret_cast<void*>(M(dst + 4)), reinterpret_cast<const void*>(M(src + 4)), M(dst));
}
B8_FN(f426F30);
void __stdcall f426F30(u32 nameStr, u32 valueStr) {   // AutoLog_Value: "LOG <name with _> <value>"
    B8_IN(f426F30);
    Str name;
    CopyStr(A(&name), nameStr);
    if (name.p) for (u32 i = 0; i < name.len; ++i) if (B(name.p + i) == ' ') B(name.p + i) = '_';
    Builder sb;
    u32 at = This(0xBD1A60u, A(&sb), 0xCE3A88u);
    at = This(0xBD1A20u, at, A(&name));
    at = This(0xBD1A60u, at, 0xCE3A90u);
    This(0xBD1A20u, at, valueStr);
}
B8_FN(f4C70C0);
u32 __cdecl f4C70C0(u32, u32, u32, u32, u32 fmt, u32 firstArg) {   // Diagnostic_FormatLargeBuffer(4 words, fmt, ...): the text is built and dropped
    B8_IN(f4C70C0);
    char text[0xFFC], line[0xFFC];
    Cdecl<void>(0xBF7289u, A(text), 0xFFCu, fmt, A(&firstArg));
    Cdecl<void>(0x4B8450u, A(line), 0xCE3A30u, A(text));
    return Cdecl(0x4C14C0u);
}
B8_FN(f4D7F90);
void __fastcall f4D7F90(u32 game, u32) {   // Game_RequestReturnToTitle
    B8_IN(f4D7F90);
    This<void>(0x4C88A0u, game);
    if (M(0xE198C4)) {
        u32 state = 0x10;
        This<void>(0x4D3ED0u, game + 0x5D8, A(&state));
        state = 2;
        This<void>(0x4D3ED0u, game + 0x5D8, A(&state));
    } else M(game + 0x5D4) = 2;
    if (!Cdecl<u8>(0x67C8F0u)) This<void>(0xA3E6A0u, M(0xF8ABE8));
}
// ---- objects
B8_FN(fB6F8D0);
u32 __fastcall fB6F8D0(u32 node, u32, u8 flags) {   // Node_ScalarDeletingDestructor
    B8_IN(fB6F8D0);
    This<void>(0xB6F440u, node);
    if (flags & 1) This<void>(0xB6E490u, 0x108FF58u, node);
    return node;
}
B8_FN(fC40FF0);
void __stdcall C40FF0(u32 tm) {   // TaskManager_Destroy
    B8_IN(fC40FF0);
    { const u32 a_[1] = {0}; u32 e_, d_; double s_; int l_; x32::asm_call(0xC37690, 0, 0, x32::Regs{0xC37690, 0, tm}, a_, 1, 1, e_, d_, s_, l_); }
    Iat<void>(kCloseHandle, M(tm + 0x354));
    Iat<void>(kCloseHandle, M(tm + 0x350));
    Cdecl<void>(0xBF6989u, M(tm));
    Iat<void>(kDeleteCriticalSection, tm + 0x18);
    if (const u32 p = M(tm + 0xC)) Cdecl<void>(0xBF6989u, p);
}
B8_FN(fCD9EC0);
void __cdecl fCD9EC0() {   // InputActionDeadlineMap: atexit destructor of the map at E18A7C
    B8_IN(fCD9EC0);
    const u32 map = 0xE18A7C, head = M(0xE18A80);
    u32 it[2];
    This<void>(0x4D2000u, map, A(it), map, M(head), map, head);
    Cdecl<void>(0xBF65ACu, M(0xE18A80));
    M(0xE18A80) = 0; M(0xE18A84) = 0;
}
B8_FN(f43AD80);
u32 __fastcall f43AD80(u32 mesh, u32) {   // QuadMesh_SetVertexHeights: 4 corners (x, y), y cut 1/12 off both ends... as the exe computes it
    B8_IN(f43AD80);
    const u32 vs = Virt(mesh, 0xA0);
    const u32 r = Virt(mesh, 0x9C, 0u) + 0xC;
    const float x0 = F(r), y0 = F(r + 4), x1 = F(r + 8), span = F(r + 0xC) - y0;
    Virt<void>(vs, 0x10, 0u, 0u, 0u);      // Lock
    const u32 step = M(vs + 0xC), base = M(vs + 8) + M(vs + 0x28);
    const float lo = static_cast<float>(span * 11.0 * M<double>(0xCE42C8) + y0), hi = static_cast<float>(span * 12.0 * M<double>(0xCE42C8) + y0);
    F(base) = x0; F(base + 4) = lo;
    F(base + step + 4) = lo; F(base + step) = x1;
    F(base + step * 3) = x1; F(base + step * 3 + 4) = hi;
    F(base + step * 2) = x0; F(base + step * 2 + 4) = hi;
    return Virt(vs, 0x14);                 // Unlock
}
B8_FN(f403CE0);
u32 __stdcall C403CE0(u32 shape, u32 world) {   // Shape_UpdateWorldAabb: local box -> world box, then the broad phase
    B8_IN(f403CE0);
    const u32 aabb = M(shape + 0x60) + 4;
    float c[3], h[3];
    for (u32 k = 0; k < 3; ++k) {
        const float lo = F(shape + 0x38 + 4 * k), ext = F(shape + 0x44 + 4 * k);
        c[k] = static_cast<float>(lo + ext) * 0.5f; h[k] = static_cast<float>(ext - lo) * 0.5f;
    }
    for (u32 k = 0; k < 3; ++k) {
        const u32 m = shape + 8 + 4 * k;
        const double x = F(m), y = F(m + 0xC), z = F(m + 0x18);
        const float mid = static_cast<float>(x * c[0] + y * c[1] + z * c[2] + F(m + 0x24));
        const float r = static_cast<float>((x < 0 ? -x : x) * h[0] + (y < 0 ? -y : y) * h[1] + (z < 0 ? -z : z) * h[2]);
        F(aabb + 4 * k) = mid - r; F(aabb + 0xC + 4 * k) = mid + r;
    }
    return Virt(M(world + 0xAC), 8, M(shape + 0x60));
}
void f403CE0() {}
static void g403CE0(x32::Cpu& c) { const u32 cx = c.ecx, dx = c.edx, sp = c.esp; c.eax = C403CE0(c.esi, M(sp + 4)); c.ecx = cx; c.edx = dx; c.esp = sp + 8; }
static const bool r403CE0 = (x32::reg_fn("b8", 0x403CE0, g403CE0, "DYN_Shape_UpdateWorldAabb"), true);
// ---- spawn member heap (std::push_heap / adjust_heap): {object, name string, word}, 16 bytes, smallest [object+B0] first
struct Member { u32 object, len, p, word; };
inline float Key(u32 member) { return F(M(member) + 0xB0); }
inline void Move16(u32 dst, u32 src) { M(dst) = M(src); CopyStr(dst + 4, src + 4); M(dst + 0xC) = M(src + 0xC); }
B8_FN(f944540);
void __fastcall f944540(u32 base, i32 hole, i32 top, Member v, u32) {   // v is ours to free
    B8_IN(f944540);
    for (i32 parent = (hole - 1) / 2; top < hole && Key(base + parent * 16) > F(v.object + 0xB0); parent = (hole - 1) / 2) {
        Move16(base + hole * 16, base + parent * 16);
        hole = parent;
    }
    Move16(base + hole * 16, A(&v));
    if (v.p) PoolReturn(v.p, v.len + 1);
}
B8_FN(f945EE0);
void __fastcall f945EE0(u32 base, i32 hole, i32 bottom, Member v, u32 pred) {
    B8_IN(f945EE0);
    const i32 top = hole;
    i32 child = 2 * hole + 2;
    for (; child < bottom; child = 2 * child + 2) {
        if (Key(base + child * 16) > Key(base + child * 16 - 16)) --child;
        Move16(base + hole * 16, base + child * 16);
        hole = child;
    }
    if (child == bottom) { Move16(base + hole * 16, base + bottom * 16 - 16); hole = bottom - 1; }
    Member w = {v.object, 0, 0, v.word};   // freed by 944540
    CopyStr(A(&w.len), A(&v.len));
    Fast<void>(0x944540u, base, static_cast<u32>(hole), top, w, pred);
    if (v.p) PoolReturn(v.p, v.len + 1);
}
// ---- Lua bindings
struct LuaObj { u32 w[5]; LuaObj() = default; LuaObj(const LuaObj&) = delete; ~LuaObj() { This<void>(0xB67700u, A(this)); } };
struct LuaArg : LuaObj { LuaArg(u32 frame, u32 n) { This<void>(0xB677E0u, frame, A(this), n); } };
struct LuaOwner { u32 w[0x4C8 / 4]; explicit LuaOwner(u32 L) { This<void>(0xB66C00u, A(this), L); } ~LuaOwner() { This<void>(0xB669A0u, A(this)); } };
struct LuaFrame : LuaObj { explicit LuaFrame(LuaOwner& o) { This<void>(0xB679B0u, A(&o), A(this)); } };
struct Name41 : Str { explicit Name41(u32 cstr) { This<void>(0x41E870u, A(this), cstr); } };       // 41E870 Assign(char*)
struct OptStr { Str s; u32 given = 0; };                                                            // {string, byte given}
void __stdcall GetOptionalString(u32 arg, OptStr* out) {                                             // 8C9350: ECX = argument, EBX = result
    { u32 e_, d_; double s_; int l_; x32::asm_call(0x8C9350, arg, 0, x32::Regs{0x8C9350, A(out)}, nullptr, 0, 1, e_, d_, s_, l_); }
}
void LuaErrorTexts(u32 failedText, u32 once) {   // the binding's error string and its once-only "luakod" string: built and dropped
    { Str s(failedText); }
    if (!(B(once + 4) & 1)) { M(once + 4) |= 1; Name41 s(0xD11294); M(once) = 0; }
}
u32 FinishTrigger(LuaFrame& f, u32 trigger) {    // arguments 1 / 2 = callback names, argument 0 = object whose trigger list gets it
    OptStr table;
    { LuaArg a(A(&f), 1); GetOptionalString(A(&a), &table); }
    struct Late { u32 w[2] = {0, 0}; ~Late() { if (w[1]) PoolReturn(w[1], w[0] + 1); } } func;
    { LuaArg a(A(&f), 2); This<void>(0x41E870u, A(&func), This(0xB662B0u, A(&a))); }
    This<void>(0x750790u, trigger, A(&table), A(&func));
    u32 obj;
    { LuaArg a(A(&f), 0); obj = This(0x888AA0u, A(&a)); }
    Fast<void>(0x74FAB0u, Virt(obj, 0x60), trigger);
    return This(0xB66400u, A(&f));
}
B8_FN(f8C9460);
u32 __fastcall f8C9460(u32 L, u32) {   // AddLineOfSightTrigger(object, table, function, target, distance)
    B8_IN(f8C9460);
    LuaErrorTexts(0xD15418, 0xF88804);
    LuaOwner o(L);
    LuaFrame f(o);
    u32 target; float dist;
    { LuaArg a(A(&f), 3); target = This(0x888AA0u, A(&a)); }
    { LuaArg a(A(&f), 4); dist = This<float>(0xB66270u, A(&a)); }
    return FinishTrigger(f, This(0x750550u, target, dist));
}
B8_FN(f8C9A10);
u32 __fastcall f8C9A10(u32 L, u32) {   // AddSquadOrdnanceDroppedTrigger(object, table, function)
    B8_IN(f8C9A10);
    LuaErrorTexts(0xD15460, 0xF88814);
    LuaOwner o(L);
    LuaFrame f(o);
    return FinishTrigger(f, Cdecl(0x750660u));
}
const Row kRows[] = {
    {0x4B4F40, 8, {0x56, 0x8B, 0xF1, 0xE8, 0x18, 0xC6, 0x49, 0x00}, B8_ENTRY(f4B4F40), &n_f4B4F40, "EntityIdTablePair_Reset"},
    {0x9517C0, 6, {0x83, 0x79, 0x50, 0x00, 0x75, 0x05}, B8_ENTRY(f9517C0), &n_f9517C0, "EntityIdTable_Allocate"},
    {0x941250, 9, {0x84, 0xD2, 0x74, 0x0A, 0xE8, 0x37, 0x09, 0xB8, 0xFF}, B8_ENTRY(f941250), &n_f941250, "GuiSound_RequestSelectionFlags"},
    {0x6CDC70, 8, {0x56, 0x8B, 0xF1, 0xE8, 0x28, 0x7C, 0xFF, 0xFF}, B8_ENTRY(f6CDC70), &n_f6CDC70, "AirOps_Update"},
    {0x4A6B90, 5, {0xE9, 0x3B, 0x70, 0xFE, 0xFF}, B8_ENTRY(f4A6B90), &n_f4A6B90, "ClassEntity37_SEntityInitBase"},
    {0x4AB030, 5, {0xE9, 0x9B, 0x2B, 0xFE, 0xFF}, B8_ENTRY(f4AB030), &n_f4AB030, "ClassEntity37_SEntityInitBase"},
    {0x6CDF30, 5, {0xE9, 0x3B, 0xFE, 0xFF, 0xFF}, B8_ENTRY(f6CDF30), &n_f6CDF30, "FollowObserverMember_Destruct_006cdf30"},
    {0x9D66F0, 5, {0xE9, 0xDB, 0x2C, 0xD5, 0xFF}, B8_ENTRY(f9D66F0), &n_f9D66F0, "ObserverTickSubnode_DestructThunk"},
    {0x8DA170, 5, {0x8B, 0x01, 0x8B, 0x40, 0x04}, B8_ENTRY(f8DA170), &n_f8DA170, "objective_forward_slot04_008da170"},
    {0xC11C18, 7, {0x6A, 0x0A, 0xE8, 0x12, 0xFF, 0xFF, 0xFF}, B8_ENTRY(fC11C18), &n_fC11C18, "LIBCRT_LockInitializer_UnlockLock10_00c11c18"},
    {0x72D830, 8, {0x8B, 0x44, 0x24, 0x04, 0x0F, 0xB6, 0x50, 0x10}, B8_ENTRY(f72D830), &n_f72D830, "Gun_HandleNetworkMessage"},
    {0x84C7E0, 8, {0x8B, 0x44, 0x24, 0x04, 0x80, 0x78, 0x10, 0xB0}, B8_ENTRY(f84C7E0), &n_f84C7E0, "RapidTurningGun_HandleNetworkMessage"},
    {0x76C7B0, 10, {0x8B, 0x44, 0x24, 0x04, 0x8B, 0x15, 0xA8, 0x88, 0xE1, 0x00}, B8_ENTRY(f76C7B0), &n_f76C7B0, "Session_ReceiveMyPlayer"},
    {0x4258D0, 5, {0x83, 0xEC, 0x30, 0x53, 0x56}, B8_ENTRY(f4258D0), &n_f4258D0, "AutoTest_WatchdogThread"},
    {0xA4C000, 5, {0x8B, 0x4C, 0x24, 0x04, 0x56}, B8_ENTRY(fA4C000), &n_fA4C000, "XLiveIpc_ThreadEntry"},
    {0x426F30, 7, {0x6A, 0xFF, 0x68, 0x30, 0xEA, 0xC5, 0x00}, B8_ENTRY(f426F30), &n_f426F30, "AutoLog_Value"},
    {0x4C70C0, 5, {0xB8, 0xF8, 0x1F, 0x00, 0x00}, B8_ENTRY(f4C70C0), &n_f4C70C0, "Diagnostic_FormatLargeBuffer"},
    {0x4D7F90, 9, {0x51, 0x56, 0x8B, 0xF1, 0xE8, 0x07, 0x09, 0xFF, 0xFF}, B8_ENTRY(f4D7F90), &n_f4D7F90, "Game_RequestReturnToTitle"},
    {0xB6F8D0, 8, {0x56, 0x8B, 0xF1, 0xE8, 0x68, 0xFB, 0xFF, 0xFF}, B8_ENTRY(fB6F8D0), &n_fB6F8D0, "Node_ScalarDeletingDestructor"},
    {0xC40FF0, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, B8_ENTRY(C40FF0), &n_fC40FF0, "DYN_TaskManager_Destroy_00C40FF0"},
    {0xCD9EC0, 5, {0xA1, 0x80, 0x8A, 0xE1, 0x00}, B8_ENTRY(fCD9EC0), &n_fCD9EC0, "InputActionDeadlineMap_StaticDestroy"},
    {0x43AD80, 5, {0x83, 0xEC, 0x14, 0x56, 0x57}, B8_ENTRY(f43AD80), &n_f43AD80, "Unknown_QuadMesh_SetVertexHeights_0043ad80"},
    {0x403CE0, 6, {0x83, 0xEC, 0x54, 0xD9, 0x46, 0x38}, B8_ENTRY(f403CE0), &n_f403CE0, "DYN_Shape_UpdateWorldAabb_00403CE0"},
    {0x944540, 7, {0x6A, 0xFF, 0x68, 0x28, 0x7E, 0xCA, 0x00}, B8_ENTRY(f944540), &n_f944540, "spawn_member_push_heap_00944540"},
    {0x945EE0, 7, {0x6A, 0xFF, 0x68, 0xC8, 0x81, 0xCA, 0x00}, B8_ENTRY(f945EE0), &n_f945EE0, "spawn_member_adjust_heap_00945ee0"},
    {0x8C9460, 7, {0x6A, 0xFF, 0x68, 0x01, 0x19, 0xCA, 0x00}, B8_ENTRY(f8C9460), &n_f8C9460, "LuaBinding_AddLineOfSightTrigger"},
    {0x8C9A10, 7, {0x6A, 0xFF, 0x68, 0xEB, 0x19, 0xCA, 0x00}, B8_ENTRY(f8C9A10), &n_f8C9A10, "LuaBinding_AddSquadOrdnanceDroppedTrigger"},
};
}
const Table b8::kEntryRows = {kRows, sizeof kRows / sizeof *kRows};
