// luatest: the game's Lua library (translation, or our C++ on top of it) runs a script. luatest.exe <exe> ; replace.ini is read from .\clean\replace.ini of the current
// folder, so one run with all=0 and one with all=1 must print the same text. The Ultra table (our new Lua functions) is called as the mission scripts do.
#include <tuple>
#include "../entry.h"
#undef A
#undef AF
#undef AP
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "lowstack.h"
#include <string>
namespace x32 { void load_image(const char* path); void bind_imports(); void replace_install(); }
using namespace x32;
static u32 A(const void* p) { return (u32)(uintptr_t)p; }
static u32 Fast(u32 va, u32 a, u32 b = 0, std::initializer_list<u32> st = {}) { u32 e, d; double f; s32 l; asm_call(va, a, b, Regs{va}, st.begin(), (int)st.size(), 1, e, d, f, l); return e; }
static void Alloc(Cpu& c) { const u32 p = gmalloc(m32(c.esp + 4)); c.eax = p; c.esp += 4; } static void Free(Cpu& c) { gfree(m32(c.esp + 4)); c.esp += 4; }
static std::string g_out; static char g_buf[1 << 16];
static void Out(Cpu& c) { const u32 L = c.ecx, sp = c.esp; for (u32 i = 1, n = Fast(0xA673D0, L); i <= n; ++i) { const u32 t = Fast(0xA67810, L, i, {0}); g_out += t ? (const char*)gp(t) : "(nil)"; g_out += i < n ? " " : "\n"; } c.eax = 0; c.esp = sp + 4; }
static const char kScript[] = R"L(
local f, t = string.format, {}
for i = 1, 200 do t[i] = (i * 7919) % 1009 + i / 8 end
table.sort(t); out(f("%.14g %.14g %.14g", t[1], t[100], t[200]), #t)
table.sort(t, function(a, b) return a > b end); out(t[1], table.concat(t, ",", 1, 5))
out(math.sin(1), math.cos(2), math.tan(0.5), math.sqrt(2), math.exp(1), math.log(10), math.atan2(1, 3), math.floor(-2.5), math.ceil(2.1), math.fmod(7, 3), math.max(1, 5, 3), 2 ^ 0.5, 7 % 3, -7 % 3, 1 / 3)
out(string.gsub("hello world from lua", "(%w+)", "<%1>")); out(string.find("key = value", "^(%w+)%s*=%s*(%w+)$")); out(string.rep("ab", 5), ("xyz"):upper(), ("%d %5.2f %s %q %x"):format(42, 3.14159, "s", 'a"b', 255))
out(pcall(function() error({1}) end) and 1 or 0, select(2, pcall(error, "text", 0)), select(2, pcall(function() local x = nil; return x.y end)))
local co = coroutine.create(function(a) local b = coroutine.yield(a + 1); error("in co " .. b) end); out(select(2, coroutine.resume(co, 5)), tostring(select(2, coroutine.resume(co, 7))), coroutine.status(co))
local mt = setmetatable({}, {__index = function(_, k) return k .. "!" end, __add = function() return 99 end, __call = function(_, x) return x * 2 end}); out(mt.foo, mt + 1, mt(21))
local s = 0; for k, v in pairs({a = 1, b = 2, 3, 4}) do s = s + v end; out(s, tostring(nil), tonumber("0x1F"), tonumber("12", 5), type(out), unpack({1, 2, 3}))
for i = 1, 300 do local q = {}; for j = 1, 50 do q[j] = tostring(j) .. i end end; collectgarbage(); out(#t, collectgarbage("count") > 10)
out("sandbox", os.execute("cmd /c exit 0"), io and select(2, io.popen("cmd /c exit 0")) or "no io", package and select(2, package.loadlib("x.dll", "f")) or "no package")   -- luabridge stubs: 1, blocked..., blocked...
if Ultra then
    out("Ultra", Ultra.version)
    for i = 0, 20 do out("guide", Ultra.MslGuide(12345, i * 0.2, i * 60, 400 - i * 8, 0, 5000, 10, 3000 + i * 4, 30, 0, 1.5, {turn = 28, dive = 20, climb = 15, glide = 1800, lead = 0.9, pitchOver = 70})) end
    local names = {}; for k in pairs(Ultra) do names[#names + 1] = k end; table.sort(names); out(table.concat(names, " "))
    for _, k in ipairs({"SmokeV2Think", "CIWSControl", "SubControl", "TubeDoorTick", "SmartAutoControl"}) do out(k, Ultra[k] and tostring(Ultra[k]()) or "-") end
end
out("end")   -- os.execute (blocked by the image) needs a game_core newer than obj/bsp_guest.exe
)L";
static int g_rc = 9;
static void WinMain64(Cpu& c) {                                           // stands in for the game's WinMain: the exe's C runtime is up, nothing of the game has started
    const u32 sp = c.esp, L = Fast(0xA6A260, 0); printf("state %s\n", L ? "ok" : "NULL"); if (!L) exit(1);
    for (u32 f : {0xA67210u, 0xA61C50u, 0xA63910u, 0xA66010u, 0xA64190u}) { const u32 t = Fast(0xA673D0, L); Fast(f, L); Fast(0xA673E0, L, t); }
    Fast(0xA67B20, L, host_fn("out", Out), {0}); Fast(0xA67E40, L, (u32)-10002, {A("out")});
    const u32 r = Fast(0xA6A190, L, A(kScript)), q = r ? r : Fast(0xA680E0, L, 0, {0, 0});
    fputs(g_out.c_str(), stdout); if (q) { const u32 t = Fast(0xA67810, L, (u32)-1, {0}); printf("error %u: %s\n", q, t ? (const char*)gp(t) : "?"); }
    Fast(0xA68A90, L); puts("closed"); fflush(stdout); ExitProcess(q);
}
static unsigned long long Main(void*) { Cpu& c = *attach("test", 0x100000); gcall(c, 0xC1815E); gcall(c, 0xBFD0DD); return 8; }
int main(int n, char** v) {
    load_image(v[1]); bind_imports(); set_fn(0xBD1780, Alloc, "test"); set_fn(0xBD17A0, Free, "test"); set_fn(0x8F81F0, WinMain64, "test"); replace_install();
    const u32 size = 0x1000000, st = gpages(size); low_stack(gp(st), size); return (int)run_on_stack(gp(st), size, Main, nullptr);
}
