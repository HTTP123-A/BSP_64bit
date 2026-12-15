// mission_world.h - made-up game, players and HUD for the tests of the mission subject, and stand-ins for game functions that only write down what they are told.
#pragma once
#include "harness.h"
#include "../../own/mission/objectives.h"

namespace ori { void put_fn(x32::u32 function, x32::Fn body); }
namespace test {
using namespace mission;

std::string& notes();                                                     // what the stand-ins were told in this run
std::string describe(const String& text);
void standIn(u32 function, x32::Fn body);
u32 hostFunction(x32::Fn body);                                           // for tables of functions
void openImports();                                                       // the import table of the exe can be written from now on
// the next arguments of the call a stand-in answers
inline u32 argument(const Cpu& c, int i) { return x32::m32(c.esp + 4 + 4 * i); }
inline const String& textArgument(const Cpu& c, int i) { return *reinterpret_cast<const String*>(static_cast<uintptr_t>(argument(c, i))); }
inline void leave(Cpu& c, int arguments, u32 result = 0) { c.eax = result; c.esp += 4 + 4 * arguments; }

struct World {
    Game* game;
    Hud* hud;
    Ref<Unit> units[6];
    explicit World(Random& random);
    Unit* unit(Random& random) const { return units[random.below(6)].get(); }
    int numberOf(const Unit* unit) const;
    static World* current;
};
const char* someName(Random& random);
String* newText(const char* text);
template <class T> struct Order {
    bool operator()(const T& a, const T& b) const { return a < b; }
};
}  // namespace test

#ifdef _MSC_VER
#pragma optimize("", off)                                                  // the tests only: the optimiser of cl worked for hours on the many lambdas of score_test.cpp
#endif
