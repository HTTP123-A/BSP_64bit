// last3_ui.h - helpers shared by the two main menu pages of [last3] (58C010 mission detail page, 597870 mission list page).
// claude2 last3_1312, 13/12/2026. CHUA THU trong game. Every helper calls the same exe functions in the same order as the exe's inline code.
#pragma once

namespace l3ui {
using l3::u8; using l3::u32; using l3::M; using l3::A; using l3::ExeThis; using l3::ExeCdecl; using l3::VCall;

// precision of the x87 unit (the exe's float maths runs on it): true at 24 bit (the game's main thread). There each x87 operation
// rounds to float, so the body computes those chains in float; at 53 / 64 bit in double (rounded to float where the exe stores).
__forceinline bool X87Single() {
    unsigned short cw;
    __asm fnstcw cw
    return (cw & 0x300) == 0;
}

// checked iterators of the exe: _invalid_parameter_noinfo (does not return in the game)
__forceinline void InvalidParameter() { ExeCdecl<void>(::game::exe::fn::crt::invalidParameter); }

// exe NativeString {u32 len; char* p}, freed through the small allocator (419CC0 singleton, BD1510 Free(p, len + 1, 1)).
// A default-constructed NStr is NOT initialised: an exe function constructs it (41E870, or the out parameter of 4263B0 / 4261A0),
// or Lit() does it. The destructor frees in reverse order of construction, as the exe's unwind states do.
struct NStr {
    u32 len, p;
    NStr() {}
    ~NStr() {
        if (p) {
            const u32 al = ExeCdecl<u32>(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton);
            ExeThis<void>(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, al, p, len + 1, 1u);
        }
    }
    NStr(const NStr&) = delete;
    NStr& operator=(const NStr&) = delete;
};
// the exe's inlined ctor from a text of known length: {0, 0}, Resize (41DD40), copy len + 1 bytes (BF7680 memcpy)
__forceinline void Lit(NStr& s, u32 text, u32 n) {
    s.len = 0;
    s.p = 0;
    ExeThis<void>(::game::exe::fn::other::BSP_NativeString_Resize, A(&s), n, 1u);
    if (s.p) ExeCdecl<void>(::game::exe::fn::other::memcpy, s.p, text, s.len + 1);
}
__forceinline void FromC(NStr& s, u32 text) { ExeThis<u32>(::game::exe::fn::other::BSP_NativeString_Assign, A(&s), text); }   // 41E870 ctor(const char*)
// out = a + decimal n (4263B0), out = a + b (4261A0); both return &out
__forceinline u32 CatInt(u32 a, NStr& out, u32 n) { return ExeThis<u32>(::game::exe::fn::other::BSP_NativeString_ConcatInt, a, A(&out), n); }
__forceinline u32 Cat(u32 a, NStr& out, u32 b) { return ExeThis<u32>(::game::exe::fn::other::BSP_NativeString_Concat, a, A(&out), b); }

// widget "<prefix><n>_Icon" of the page [self+110h] (AA7E00 find(name, flag)); "_Icon" is built first, then the prefix (exe order).
// ctorLit: the strings are built inline (Lit) as in the page loops; else through 41E870 (58C010's first lookup).
__forceinline u32 FindNumberedIcon(u32 self, u32 prefix, u32 prefixLen, u32 n, u32 flag) {
    NStr icon; Lit(icon, ::game::exe::var::text::Icon, 5);                       // "_Icon"
    NStr name; Lit(name, prefix, prefixLen);
    NStr withNumber, full;
    Cat(CatInt(A(&name), withNumber, n), full, A(&icon));
    return ExeThis<u32>(::game::exe::fn::widget::findChild, M<u32>(self + 0x110), A(&full), flag);
}

// the selected campaign's mission vector: record [E194D8] of [[E198AC]+5Ch]+18h (34h bytes each), vector at +24h {+4 begin, +8 end}.
// Checked like the exe (bad index -> InvalidParameter, then the exe goes on).
__forceinline u32 CampaignMissionVector() {
    const u32 camp = M<u32>(M<u32>(::game::exe::var::menus::main) + 0x5C);
    const u32 idx = M<u32>(::game::exe::var::data::selectedCampaign);
    const u32 first = M<u32>(camp + 0x18);
    if (!first || idx >= static_cast<u32>(static_cast<int>(M<u32>(camp + 0x1C) - first) / 0x34)) InvalidParameter();
    return M<u32>(camp + 0x18) + idx * 0x34 + 0x24;
}
// loop test of the mission loops: the vector re-read, its iterator checks, true while it != end
__forceinline bool MissionLoopGoesOn(u32 vec, u32 it) {
    const u32 now = CampaignMissionVector();
    const u32 end = M<u32>(now + 8);
    if (M<u32>(now + 4) > end) InvalidParameter();
    if (vec != now) InvalidParameter();
    if (it == end) return false;
    if (it >= M<u32>(vec + 8)) InvalidParameter();
    return true;
}
// ++it (mission records are 434h bytes)
__forceinline u32 NextMission(u32 vec, u32 it) {
    if (it >= M<u32>(vec + 8)) InvalidParameter();
    return it + 0x434;
}
// number of map points of a page list (std::vector of 12-byte points at +4 begin / +8 end); 0 when not allocated
__forceinline int PointCount(u32 list) {
    const u32 first = M<u32>(list + 4);
    return first ? static_cast<int>(M<u32>(list + 8) - first) / 12 : 0;
}
// map point of a mission relative to the page origin (+124h..12Ch) appended to the page list (4215D0 push_back)
__forceinline void AddMapPoint(u32 self, u32 list, u32 widget) {
    float scratch[3];
    const u32 pos = ExeThis<u32>(::game::exe::fn::widget::place, widget, A(&scratch[0]));
    float d[3];
    d[0] = M<float>(pos) - M<float>(self + 0x124);
    d[1] = M<float>(pos + 4) - M<float>(self + 0x128);
    d[2] = M<float>(pos + 8) - M<float>(self + 0x12C);
    ExeThis<void>(::game::exe::fn::effect::appendMuzzle, list, A(&d[0]));
}
}  // namespace l3ui
