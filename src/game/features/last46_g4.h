// last46 g4: note lookup, actuator channel / block, two Lua bindings, job pool dispatch, input defaults (claude2 last46_1312, 13/12/2026).
// CHUA THU trong game. Bodies follow the vanilla code (addresses in the comments). Rows: last46_g4_rows.inc, notes: work\g4_notes.md.
#pragma once
#include <cstring>

namespace l46 {
// exe std::string (MSVC 8 layout: +4 inline buffer or pointer when capacity +18h >= 16, size +14h)
__forceinline const char* G4StrData(u32 s) { return M<u32>(s + 0x18) >= 16 ? reinterpret_cast<const char*>(static_cast<uintptr_t>(M<u32>(s + 4))) : reinterpret_cast<const char*>(static_cast<uintptr_t>(s + 4)); }

// NativeString {u32 len; char* p} of the Lua bindings: 41DD40 Resize(n, keep), 41E870 ctor(const char*), freed through the small allocator
// (419CC0 singleton, BD1510 Free(p, size, 1)). Every binding builds "luaMW_<name> failed:" and frees it at once (no visible effect, kept:
// same allocator traffic as the exe).
__forceinline void G4FreeStr(u32 p, u32 size) {
    const u32 al = ExeCdecl<u32>(int(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton));
    ExeThis<void>(int(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock), al, p, size, 1u);
}
struct G4NStr { u32 len, p; };
__forceinline void G4FailString(u32 text, u32 n) {
    G4NStr s{0, 0};
    ExeThis<void>(int(::game::exe::fn::other::BSP_NativeString_Resize), A(&s), n, 1u);
    if (const u32 p = s.p) {
        const u32 len = s.len;
        ExeCdecl<void>(int(::game::exe::fn::other::memcpy), p, text, len + 1);      // memcpy
        G4FreeStr(p, len + 1);
    }
}
// function-local static "luakod" of every binding: built once, freed at once, word = 0
__forceinline void G4Luakod(u32 flagVa, u32 wordVa) {
    if (M<u8>(flagVa) & 1) return;
    M<u32>(flagVa) |= 1;
    G4NStr s;
    ExeThis<u32>(int(::game::exe::fn::other::BSP_NativeString_Assign), A(&s), ::game::exe::var::text::luakod);            // "luakod"
    const u32 p = s.p;
    M<u32>(wordVa) = 0;
    if (p) G4FreeStr(p, s.len + 1);
}
// LuaPlus objects of the exe (on our stack, same sizes): state owner B66C00 / ~B669A0, call frame B679B0, argument B677E0, new table B67930,
// LuaObject destructor B67700. Constructors and destructors in the exe's order (the exe's EH states: a C++ exception or an unwind through
// safepos's __except destroys the same objects).
struct G4Owner {
    u32 m[0x4C8 / 4];
    explicit G4Owner(u32 L) { ExeThis<void>(int(::game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed), A(this), L); }
    ~G4Owner() { ExeThis<void>(int(::game::exe::fn::mission::endScripts), A(this)); }
    G4Owner(const G4Owner&) = delete;
};
struct G4Frame {
    u32 m[5];
    explicit G4Frame(G4Owner& o) { ExeThis<void>(int(::game::exe::fn::script::BSP_LuaObject_OpenCallFrame), A(&o), A(this)); }
    ~G4Frame() { ExeThis<void>(int(::game::exe::fn::lua::end), A(this)); }
    G4Frame(const G4Frame&) = delete;
};
struct G4Arg {
    u32 m[5];
    u32 r;   // what ArgumentAt returns (the exe calls 888AA0 on it)
    G4Arg(G4Frame& f, u32 k) { r = ExeThis<u32>(int(::game::exe::fn::scriptArgs::argument), A(&f), A(this), k); }
    ~G4Arg() { ExeThis<void>(int(::game::exe::fn::lua::end), A(this)); }
    G4Arg(const G4Arg&) = delete;
};
struct G4Table {
    u32 m[5];
    explicit G4Table(G4Frame& f) { ExeThis<void>(int(::game::exe::fn::luaObject::newTable), A(&f), A(this)); }
    ~G4Table() { ExeThis<void>(int(::game::exe::fn::lua::end), A(this)); }
    G4Table(const G4Table&) = delete;
};
}  // namespace l46

extern "C" u32 __fastcall l46_414db0_dirty(l46::u32 self);   // g1 (same chain)
using l46::u8; using l46::u32; using l46::M; using l46::A;
// The two Lua bindings have C++ linkage (not extern "C"): under /EHsc an extern "C" function is assumed not to throw and MSVC then drops the
// unwind states of its locals. Here the states exist as in the exe (state per constructed LuaObject), so an exception or an unwind through
// safepos's __except (freed entity) destroys owner / frame / table as the exe's unwind table does (LuaObjects unlink from the state).
// safebuffers: no /GS cookie (the exe has none; the stack objects are written by the exe's own LuaPlus code only).
// 8A7B00 Lua GetPosition(unit) (ECX = lua_State, ret 0) -> results: t = {}, RefreshWorld when byte [e+C8h] == 0 (g1 body, same chain),
// 88BA30 sets t.x/y/z from e+FCh..104h. A freed entity faults at the same read as the exe (safepos catches it).
__declspec(safebuffers) u32 __fastcall l46_8a7b00(u32 L) {
    l46::G4FailString(::game::exe::var::text::luaMW_GetPosition_failed, 0x19);                       // "luaMW_GetPosition failed:"
    l46::G4Luakod(int(::game::exe::var::data::data_F88094), int(::game::exe::var::data::data_F88090));
    l46::G4Owner owner(L);
    l46::G4Frame frame(owner);
    u32 e;
    {
        l46::G4Arg arg(frame, 0);
        e = l46::ExeThis<u32>(int(::game::exe::fn::script::BSP_ObjectHandle_FromLuaTable), arg.r);               // unit.Ptr
    }
    l46::G4Table t(frame);
    if (!M<u8>(e + 0xC8)) l46_414db0_dirty(e);
    reinterpret_cast<void(__fastcall*)(u32, u32)>(static_cast<uintptr_t>(int(::game::exe::fn::script::BSP_LuaObject_SetVector3Fields)))(A(&t), e + 0xFC);
    return l46::ExeThis<u32>(int(::game::exe::fn::script::BSP_LuaObject_ResultCount), A(&frame));            // result count
}

// 8BE2F0 Lua GetPlayerActWeapon() (ECX = lua_State, ret 0): pushstring(names[E0CFC4][ [[[E198C4]+50h]+44h] ]).
// The exe does not check the index. Our patch at 8BE3DA does (garbage while a mission loads, "planeaim"): l46_role_name is that patch. A74 crashed without it.
__declspec(safebuffers) u32 __fastcall l46_8be2f0(u32 L) {
    l46::G4FailString(::game::exe::var::text::luaMW_GetPlayerActWeapon_failed, 0x20);                       // "luaMW_GetPlayerActWeapon failed:"
    l46::G4Luakod(int(::game::exe::var::data::data_F8858C), int(::game::exe::var::data::data_F88588));
    l46::G4Owner owner(L);
    l46::G4Frame frame(owner);
    const u32 i = M<u32>(M<u32>(M<u32>(int(::game::exe::var::view)) + 0x50) + 0x44);
    l46::ExeThis<void>(int(::game::exe::fn::script::BSP_LuaObject_PushCString), A(&frame), l46_role_name ? l46_role_name(i) : M<u32>(int(::game::exe::var::data::data_E0CFC4) + i * 4));
    return l46::ExeThis<u32>(int(::game::exe::fn::script::BSP_LuaObject_ResultCount), A(&frame));
}

extern "C" {
using l46::u8; using l46::u32; using l46::M; using l46::A;

// 71AD50 thiscall Model_FindNoteNode(holder, const char* note) ret 4 -> item or 0.
// Exe: note -> std::string, find over the vector {node, item} at holder+80h..84h (71AAE0 / 719FA0: per element node name (std::string at
// node+8) copied and compared with 4BEB60) -> item of the first node whose name equals the note (same size, same bytes).
// The exe's checked-iterator faults (begin > end: _invalid_parameter 0xBF6713) go to the exe code.
u32 __fastcall l46_71ad50(u32 holder, u32 edx, const char* note) {
    const u32 first = M<u32>(holder + 0x80), last = M<u32>(holder + 0x84);
    if (first > last) { ++l46_fallback[l46::L46_71AD50]; return l46::OldThis<u32>(l46::L46_71AD50, holder, edx, note); }
    const size_t n = strlen(note);
    for (u32 p = first; p != last; p += 8) {
        const u32 name = M<u32>(p) + 8;
        if (M<u32>(name + 0x14) == n && memcmp(l46::G4StrData(name), note, n) == 0) return M<u32>(p + 4);
    }
    return 0;
}

// 7DE1E0 thiscall PlaneActuatorChannel_Step(float dt) ret 4. Channel: +1 byte up, +4 float pos 0..1, +8 byte moving, +Ch speed, +18h time.
// At the end the channel stops (moving = 0); else pos += speed * (up ? 1 : -1) * dt (x87: product and sum each rounded to float),
// clamped to 0..1 (NaN kept), time = game clock [F876A4]. keepregs.inc: callers keep ECX and EDX (the body does not write them: offline test).
void __fastcall l46_7de1e0(u32 ch, u32, float dt) {
    const float x = M<float>(ch + 4);
    const bool up = M<u8>(ch + 1) != 0;
    if ((x == 1.0f && up) || (x == 0.0f && !up)) { M<u8>(ch + 8) = 0; return; }
    M<u8>(ch + 8) = 1;
    const double dir = up ? 1.0 : -1.0;
    const float step = static_cast<float>(static_cast<double>(M<float>(ch + 0xC)) * dir * dt);   // fld, fmul, fmul, fstp float
    float v = static_cast<float>(static_cast<double>(step) + x);                                  // fld, fadd, fstp float
    if (0.0f > v) v = 0.0f;
    else if (v > 1.0f) v = 1.0f;
    M<float>(ch + 4) = v;
    M<float>(ch + 0x18) = M<float>(int(::game::exe::var::gameTime));
}

// 7DE9A0 thiscall ActuatorBlock_PushPartAnimFrame() ret 0: anim time of the active channel (44h unless at its end, else 28h while it runs
// and is not at 0, else 60h; 7DE7E0 AnimTime -> st0), and when it changed: +7Ch = t, part (+20h) vt+24h(+24h, t, 1).
void __fastcall l46_7de9a0(u32 blk) {
    if (M<u8>(M<u32>(blk + 0x1C) + 0x5D)) return;
    const float old = M<float>(blk + 0x7C);
    float v = old;
    const u32 c44 = blk + 0x44, c28 = blk + 0x28, c60 = blk + 0x60;
    if (M<u8>(c44) && !(M<float>(c44 + 4) == 1.0f)) {
        v = l46::ExeThis<float>(int(::game::exe::fn::models::BSP_ActuatorChannel_AnimTime), c44);
    } else {
        bool done = false;
        if (M<u8>(c28)) {
            v = l46::ExeThis<float>(int(::game::exe::fn::models::BSP_ActuatorChannel_AnimTime), c28);
            done = M<u8>(c28) && !(M<float>(c28 + 4) == 0.0f);   // re-read after the call, as the exe
        }
        if (!done && M<u8>(c60)) v = l46::ExeThis<float>(int(::game::exe::fn::models::BSP_ActuatorChannel_AnimTime), c60);
    }
    if (old == v) return;                                     // fucompi: NaN differs
    const u32 part = M<u32>(blk + 0x20), a0 = M<u32>(blk + 0x24);
    M<float>(blk + 0x7C) = v;
    l46::VCall<void>(part, 0x24, a0, v, 1u);
}

// BE3150 thiscall JobPool_Dispatch(bool wake) ret 4: under the pool lock (BF2CE0 / BF2CF0), busy (+18h) = 1;
// wake: BE3110 then [CE22CC](event i) for every worker (+4h events, +14h count; the exe reads the import once);
// else every job (+10h) vt+4h() on this thread; then BE2FA0, busy = 0.
// The first 9 bytes hold a relative call: the trampoline cannot run, the body never falls back (mode 2 uses l46_be3150_old).
void __fastcall l46_be3150(u32 pool, u32, u32 wake) {
    l46::ExeCdecl<void>(int(::game::exe::fn::app::BSP_FrameJobScope_Enter));
    M<u32>(pool + 0x18) = 1;
    if (static_cast<u8>(wake)) {
        l46::ExeThis<void>(int(::game::exe::fn::ocean::BSP_FrameJobPool_WakeWorkers), pool);
        const u32 signal = M<u32>(int(::game::exe::var::shared::resumeThread));
        for (int i = 0; i < M<int>(pool + 0x14); ++i) l46::ExeStd<u32>(signal, M<u32>(M<u32>(pool + 4) + 4 * i));
    } else {
        for (int i = 0; i < M<int>(pool + 0x14); ++i) l46::VCall<void>(M<u32>(M<u32>(pool + 0x10) + 4 * i), 4);
    }
    l46::ExeThis<void>(int(::game::exe::fn::app::BSP_FrameJobPool_DrainAndWait), pool);
    M<u32>(pool + 0x18) = 0;
    l46::ExeCdecl<void>(int(::game::exe::fn::app::BSP_FrameJobScope_Leave));
}
// the exe's own code of BE3150 with an absolute call in place of the relative one (mode 2 compare)
__declspec(naked) void l46_be3150_old() {
    __asm {
        push esi
        push edi
        mov esi, ecx
        mov eax, 0xBF2CE0
        call eax
        mov eax, 0xBE3159
        jmp eax
    }
}

// 6AB820 thiscall InputSettings_PreserveDefaultBindings() ret 0 (once per settings object: byte +50h).
// Device ids 4Ah 4Bh 46h 47h 4Ch 4Dh 1 into the int set at +54h (6A1460); then for every id of the set (in order, 69C370 = ++it):
// count = 0xA92820(mgr, id) -> node +10h; for i < count (re-read): binding i (A92790) copied to slot i + 4 (A93750), slot i cleared
// ({-1, 0, 0, -1, byte 0, 0.0f}). Tail: 6AA640(this) (its EAX given back; no caller reads it, ret_bad.inc).
// The exe's checked-iterator faults (_invalid_parameter 0xBF6713 on a bad iterator) are not reproduced: they only fire on a broken set.
struct G4Bind { u32 a, b, c, d, e; };                   // A92790's binding (5 words, the exe clears the low byte of the last one only)
struct G4Iter { u32 cont, node; };                       // std::set<int>::iterator (checked: container, node)
__declspec(safebuffers) u32 __fastcall l46_6ab820(u32 self) {
    if (M<u8>(self + 0x50)) return 0;                         // exe: EAX as it came (void, not read)
    const u32 mgr = l46::ExeCdecl<u32>(int(::game::exe::fn::input::get));
    const u32 set = self + 0x54;
    static const int kIds[7] = {0x4A, 0x4B, 0x46, 0x47, 0x4C, 0x4D, 1};
    int key;
    for (int id : kIds) { key = id; l46::ExeThis<void>(int(::game::exe::fn::script::STL_Tree_MapIndex_IntKey_N18B), set, A(&key)); }
    G4Iter it{set, M<u32>(M<u32>(set + 4))};                 // leftmost node
    while (it.node != M<u32>(self + 0x58)) {
        const u32 node = it.node;
        M<int>(node + 0x10) = l46::ExeThis<int>(int(::game::exe::fn::camera_and_input::InputManager_CountBindings), mgr, M<int>(node + 0xC));
        for (int i = 0; i < M<int>(node + 0x10); ++i) {
            G4Bind b{0xFFFFFFFFu, 0, 0, 0, 0};
            u32 f;                                            // float bits (fld / fstp in the exe)
            l46::ExeThis<void>(int(::game::exe::fn::camera_and_input::InputManager_ReadBindingDescriptor), mgr, M<int>(node + 0xC), i, A(&b), A(&f));
            // A93750(id, slot, binding words, float): 6 words by value; copy to slot i + 4, then clear slot i
            l46::ExeThis<void>(int(::game::exe::fn::planes::BSP_InputManager_InstallActionBinding), mgr, M<int>(node + 0xC), i + 4, b.a, b.b, b.c, b.d, b.e, f);
            l46::ExeThis<void>(int(::game::exe::fn::planes::BSP_InputManager_InstallActionBinding), mgr, M<int>(node + 0xC), i, 0xFFFFFFFFu, 0u, 0u, 0xFFFFFFFFu, 0u, 0u);
        }
        l46::ExeThis<void>(int(::game::exe::fn::other::STL_Tree_Inc_IntKey_N18B_0069c370), A(&it));
    }
    return l46::ExeThis<u32>(int(::game::exe::fn::camera::BSP_InputSettings_ApplyKeyboardBindings), self);
}

// ---- mode 2 checks: run the exe code once, compare what the body would have done
void l46_check_7de1e0(l46::Frame& f) {
    const u32 ch = f.ecx;
    float dt; memcpy(&dt, &f.a[0], 4);
    const float x = M<float>(ch + 4);
    const bool up = M<u8>(ch + 1) != 0;
    const bool stop = (x == 1.0f && up) || (x == 0.0f && !up);
    float v = x;
    if (!stop) {
        const float step = static_cast<float>(static_cast<double>(M<float>(ch + 0xC)) * (up ? 1.0 : -1.0) * dt);
        v = static_cast<float>(static_cast<double>(step) + x);
        if (0.0f > v) v = 0.0f; else if (v > 1.0f) v = 1.0f;
    }
    l46::OldThis<void>(l46::L46_7DE1E0, f.ecx, f.edx, f.a[0]);
    const float r = M<float>(ch + 4);
    f.ok = M<u8>(ch + 8) == (stop ? 0 : 1) && (r == v || (r != r && v != v) || fabs(static_cast<double>(r) - v) <= 1e-6 * fabs(static_cast<double>(v)));
}
void l46_check_7de9a0(l46::Frame& f) {
    const u32 blk = f.ecx;
    const bool off = M<u8>(M<u32>(blk + 0x1C) + 0x5D) != 0;
    const u32 old = M<u32>(blk + 0x7C);
    l46::OldThis<void>(l46::L46_7DE9A0, f.ecx, f.edx);
    f.ok = !off || M<u32>(blk + 0x7C) == old;
}
void l46_check_lua(l46::Frame& f) {   // 8A7B00 / 8BE2F0: Lua stack side effects, the exe code runs once, its count is given back
    f.eax = l46::OldThis<u32>(f.id, f.ecx, f.edx);
    f.ok = f.eax < 16;
}
void l46_check_be3150(l46::Frame& f) {
    reinterpret_cast<void(__fastcall*)(u32, u32, u32)>(&l46_be3150_old)(f.ecx, f.edx, f.a[0]);
    f.ok = M<u32>(f.ecx + 0x18) == 0;
}
void l46_check_6ab820(l46::Frame& f) {
    const bool done = M<u8>(f.ecx + 0x50) != 0;
    const u32 r = l46::OldThis<u32>(l46::L46_6AB820, f.ecx, f.edx);
    if (!done) f.eax = r;
    f.ok = true;
}
}  // extern "C"
