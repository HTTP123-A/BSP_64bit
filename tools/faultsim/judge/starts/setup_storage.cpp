#include "setup.h"
// JUDGE1219 20.12: the rows of the save folder. The exe keeps the four file names in a constant table (E15320 valid, quick, player, game: only read, never written); the judge makes
// that table up like any global, the exe then formats "(null)" where our C++ has the constant names ('argument 1: another text'). Start here = the table of the exe file, a kind of
// the three that exist (from 3 on the exe reads behind the table), and a file name that is a text.
namespace ori {
namespace storage {
constexpr u32 kTable = 0x00E15320, kTexts[4] = {0x00D68BF0, 0x00D68BE8, 0x00D199D0, 0x00D68BE0};
static void names() { for (u32 i = 0; i < 4; ++i) { touch(kTable + 4 * i, 4); m32(kTable + 4 * i) = kTexts[i]; } }
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static const char* anyName() { static const char* const all[] = {"valid", "quick", "player", "game"}; return all[random(4)]; }
static void table(x32::Cpu&, u32) { names(); }
static void ofKind(x32::Cpu&, u32) { names(); arg(2) = random(3); }
static void ofName(x32::Cpu&, u32) { arg(2) = text(anyName()); }
static void withAnswer(x32::Cpu&, u32) { arg(3) = text(anyName()); }                                             // (time, name, file)
static Many m0({0x00BEAD60, 0x00BEAF00, 0x00BEAF70}, table), m1({0x00BEABA0, 0x00BEACB0, 0x00BEAE60, 0x00BEB1E0}, ofKind), m2({0x00BEB040}, ofName), m3({0x00BEB0C0}, withAnswer);
}
}
