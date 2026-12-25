// twin.h - offline twin test of a hand-written replacement: the frozen translation of an exe function and our C++ run from the same state and must leave
// the same registers, the same stack, the same memory and the same calls out. No game, no install (run.py builds and runs it).
//   Side A = the lifted body from the frozen store (run.py cuts it out), side B = the row our module registers. Every call that leaves the function goes
//   through x32::call: the test answers it the same way on both sides and writes down who was called with what.
//   run.py also marks every label and every not-taken branch of the lifted body: a branch no case reached fails the test (or is excused by name with a reason).
//
//   TWIN(length) {                                              // one test, run once per round; Random: number(), real(), chance()
//       u32 v = arena(12); mf(v) = real(-5, 5); ...
//       both({0x419210, "Vector2f_Length", 0, Pops::None, Gives::Float}, v, 0, {});
//   }
//   callee(0x867B10, {"stopAllParts", "i x", 0, Gives::Nothing});   a function of the game that may be called; anything else that is called is a fault
//   u32 f = madeUp({"vtable slot", ...});                           the same for a virtual function or an import: gives an address to put into a table
//   through(0x822770);                                              a helper that is run (its lifted body, both sides) instead of being answered: not logged
//   floats(address, count, tolerance);                              these words are floats and may differ by this share (all else is compared bit by bit)
// Words of a signature: "ecx edx stack..." each one of   i word   b low byte only   f float (1e-5)   x not an argument, ignored
//   pN pointer to N bytes (compared)   qN pointer to N bytes of floats (1e-5)   oN pointer to N bytes the callee writes (not compared)
#pragma once
#include "../../clean.h"
#include <cstdio>
#include <functional>
#include <initializer_list>
#include <string>
#include <vector>
namespace twin {
using x32::Cpu; using x32::u8; using x32::u16; using x32::u32; using x32::u64; using x32::s32;
using x32::m8; using x32::m16; using x32::m32; using x32::mf; using x32::md;
enum class Pops { None, All };                   // who takes the stack words away: the caller (cdecl) or the function itself
enum class Gives { Nothing, Eax, Al, Float, EdxEax };
struct Answer { u32 eax; double st0; };          // filled with chance values before act runs
struct Callee {
    const char* name; const char* words; int stack = 0; Gives gives = Gives::Nothing;
    std::function<void(Cpu&, Answer&)> act = {}; Pops pops = Pops::All;
    bool logged = true;                          // false: ours does the same without a call (memcpy)
};
struct Function { u32 va; const char* name; int stack; Pops pops; Gives gives; };
// ---- chance, the same in every run of the same seed
u32 number(u32 below); float real(float low, float high); bool chance(float share = 0.5f);
template <class T> T oneOf(std::initializer_list<T> v) { return v.begin()[number(static_cast<u32>(v.size()))]; }
// ---- the state: memory below 4 GB, zeroed for every round
u32 arena(u32 bytes);
u32 bigArea(u32 address, u32 bytes);              // for an object that does not fit into the arena (both numbers in steps of 64 KB): zeroed, kept and compared as the
                                                 // arena is. What of the object is not asked for is not there: a side that touches it fails
void fill(u32 address, u32 bytes);               // chance bytes
u32 table(std::initializer_list<u32> functions); // a class table
inline u32 argument(const Cpu& c, int i) { return m32(c.esp + 4 + 4 * i); }
inline float argumentFloat(const Cpu& c, int i) { return mf(c.esp + 4 + 4 * i); }
// ---- rules of this round (cleared before the next one)
void callee(u32 va, Callee);
u32 madeUp(Callee);
void through(u32 va);
void sameAs(u32 va, u32 other);                  // two entries of one function (operator new, free): a call of the first counts as one of the second
extern float looseness;                          // the share floats may differ by where nothing else is said (words f, blocks qN, floats(), results): 1e-5; a group that sets 0 asks for the same bits
void floats(u32 address, u32 count, float share = -1);   // -1 = looseness
void ignore(u32 address, u32 bytes);             // give the reason in a comment beside it
// ---- the comparison. Runs both sides twice: x87 at 24 bits (the game's main thread) and at 53 bits (workers)
bool both(const Function&, u32 ecx, u32 edx, std::initializer_list<u32> stack);
// a whole row of calls: the script makes them one after another, first on the exe's side and then on ours, each from the same state on. All results, all calls
// out and the state at the end must be equal. The script draws no chance: it runs four times
using Step = std::function<u32(const Function&, u32 ecx, std::initializer_list<u32> stack)>;   // gives eax
bool bothInTurn(const char* name, const std::function<void(const Step&)>& script);
u32 bits(float v);
void unreached(u32 label, const char* why);      // a branch of the lifted body that no state of the game reaches
struct Test { const char* name; void (*run)(); Test* next; Test(const char* n, void (*r)()); };
}  // namespace twin
#define TWIN(NAME) static void twin_##NAME(); static twin::Test twin_test_##NAME(#NAME, twin_##NAME); static void twin_##NAME()
