// world.h - offline twin test of own/runtime_library: the frozen translation of a function of the exe's C library and our C++ start from the same memory
// and the same small Windows, and must leave the same memory, answers and calls to Windows. No game, no install (run.py builds and runs it).
//   Side A = the lifted body; what it calls is lifted, too. Side B = our row; what it calls through x32::call is our row where we have one, else lifted.
//   Windows is played by Windows below (files, heap, locks, thread slots, code pages); every call to it is written down and compared, except asking for the
//   last error. stub() answers a function of the library that must not run (exit, _invalid_parameter) or that this test is not about.
//   compare(...) runs one function on both sides and goes on with the state of side A, so a test may be a whole story: open, read, seek, close.
//   throwIn: a stub may throw(); the frames of the exe on the way are unwound by the exe's own handlers (side A), those of our C++ by their destructors.
//   run.py marks every label and every not-taken branch of the lifted bodies under test: one that no case reached fails, or is excused with a reason.
#pragma once
#include "../../clean.h"
#include <functional>
#include <initializer_list>
#include <map>
#include <string>
#include <vector>
#include <cstring>
namespace crt_twin {
using x32::Cpu; using x32::u8; using x32::u16; using x32::u32; using x32::u64; using x32::s32; using x32::m8; using x32::m16; using x32::m32;
u32 number(u32 below); bool chance(double share);
template <class T> T oneOf(std::initializer_list<T> v) { return v.begin()[number(static_cast<u32>(v.size()))]; }
// ---- memory of this round, zeroed before it
u32 arena(u32 bytes); u32 text(const std::string&); u32 wide(const std::u16string&);
// ---- Windows
struct File { std::vector<u8> bytes; bool readOnly = false; };
struct Open { std::string name; u32 at = 0, access = 0, type = 1; };                         // type: 1 disk, 2 console, 3 pipe
struct Windows {
    std::map<std::string, File> files; std::map<u32, Open> open; std::map<u32, u32> heap; std::vector<u32> slots, fiberSlots;
    u32 nextHandle = 0x700, lastError = 0, heapAt = 0, ansi = 1252, oem = 437, calls = 0;
    std::map<std::string, std::vector<u32>> failures;                                         // the n-th next call of this name fails (0 = the next)
    bool wideFunctions = true, fibers = true, kernel = true, encodes = false;
};
extern Windows windows;
inline void failNext(const std::string& name, u32 n = 0) { windows.failures[name].push_back(n); }
// ---- answers
struct Call { Cpu& c; u32 word(int i) const { return m32(c.esp + 4 + 4 * i); } };
enum class Pops { None, All };
void stub(u32 va, const char* name, int words, Pops pops, std::function<u32(Call&)> answer = {}, bool quiet = false);
void note(const char* name, std::initializer_list<u32> words);                                 // a line of the list of calls that a stub writes itself
void unstub(u32 va);                                                                         // the function itself runs again
[[noreturn]] void throwNow(Cpu& c);                                                           // an exception of the guest that nobody takes
[[noreturn]] void endNow(Cpu& c);                                                             // the program ends here: exit and its like
// ---- the comparison
enum class Gives { Nothing, Eax, Al, EaxEdx, AllRegisters, Stack };                           // Stack: all registers, the words left on the stack and the head of the exception list
struct Function { u32 va; const char* name; Pops pops = Pops::None; Gives gives = Gives::Eax; bool clearsStatus = false; };      // clearsStatus: the x87 status word counts, too
struct Registers { u32 eax = 0xA0A0A0A0, ecx = 0xA1A1A1A1, edx = 0xA2A2A2A2, ebx = 0xB0B0B0B0, ebp = 0xB1B1B1B1, esi = 0xB2B2B2B2, edi = 0xB3B3B3B3; u16 cw = 0x27F; };
struct Frame { u32 ebp; };
u32 compare(const Function&, std::initializer_list<u32> stack, const Registers& = {});        // gives eax of the exe
bool threw();                                                                                 // the last compare ended with throwNow
void ignore(u32 address, u32 bytes);
u32 stackBytes(u32 bytes);                                                                    // a place on the game's stack above the call (a frame of a parent)
void unreached(u32 label, const char* why);
struct Test { const char* name; void (*run)(); Test* next; Test(const char* n, void (*r)()); };
}  // namespace crt_twin
#define TWIN(NAME) static void twin_##NAME(); static crt_twin::Test twin_test_##NAME(#NAME, twin_##NAME); static void twin_##NAME()
