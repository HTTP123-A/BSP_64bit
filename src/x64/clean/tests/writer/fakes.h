// fakes.h - made-up game objects and callees for tests: a function of the exe is replaced for the length of a test, and what it is asked is written down.
#pragma once
#include "harness.h"
namespace ori { void put_fn(x32::u32 va, x32::Fn f); }
namespace x32 { extern Rep* g_rep; }

namespace test {
inline std::string fakeLog;
inline void note(const std::string& text) { fakeLog += text; }

struct FakeArguments {
    Cpu& c;
    u32 self() const { return c.ecx; }
    u32 operator[](int i) const { return x32::m32(c.esp + 4 + 4 * static_cast<u32>(i)); }
    float real(int i) const { float f; const u32 v = (*this)[i]; std::memcpy(&f, &v, 4); return f; }
};
// BODY(FakeArguments) -> u32 (eax); POP = number of arguments on the stack
template <int POP, class BODY> void fakeFunction(Cpu& c) {
    const u32 answer = BODY{}(FakeArguments{c});
    c.eax = answer;
    c.ecx = 0xECECECEC; c.edx = 0xEDEDEDED;                               // a callee may spoil these
    c.esp += 4 + 4 * POP;
}
template <int POP, class BODY> void fakeNumber(Cpu& c) {                  // BODY -> double, answer in st0
    const double answer = BODY{}(FakeArguments{c});
    c.top = (c.top - 1) & 7;
    c.st[c.top] = answer;
    c.esp += 4 + 4 * POP;
}
class Fakes {
public:
    ~Fakes() {
        for (u32 va : replaced_) ori::put_fn(va, x32::core_fn(va));
        for (size_t i = rows_.size(); i-- > 0;) rows_[i].row->fn = rows_[i].body;
    }
    template <int POP, class BODY> void replace(u32 va, BODY) { put(va, fakeFunction<POP, BODY>); }
    template <int POP, class BODY> void replaceNumber(u32 va, BODY) { put(va, fakeNumber<POP, BODY>); }
private:
    struct Row { x32::Rep* row; x32::Fn body; };
    void put(u32 va, x32::Fn fake) {                                      // also in our own row: the harness puts our functions in place before it calls ours
        ori::put_fn(va, fake);
        replaced_.push_back(va);
        for (x32::Rep* r = x32::g_rep; r; r = r->next) if (r->va == va) { rows_.push_back({r, r->fn}); r->fn = fake; }
    }
    std::vector<u32> replaced_;
    std::vector<Row> rows_;
};
inline u32 takeFakeAddress() { static u32 last = 0x0FFD0000; return last += 16; }
// an address for a made-up virtual function
template <int POP, class BODY> u32 fakeAddress(BODY) {
    static u32 address = 0;
    if (!address) address = takeFakeAddress();
    ori::put_fn(address, fakeFunction<POP, BODY>);
    return address;
}
}  // namespace test
