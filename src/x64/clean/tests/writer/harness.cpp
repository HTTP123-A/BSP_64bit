// harness.cpp - start of the test program: maps the exe as the oracle does, then runs the groups named on the command line (none = all).
#include "../../own/native64/marshal.h"
#include "harness.h"
#include "own/shared/k3_direct.h"
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <thread>
#if defined(_WIN32)
#include <windows.h>
#endif

namespace x32 {
extern Rep* g_rep;
bool set_fn(u32 va, Fn fn, const char* name);
}
namespace ori {
bool load(const char* exe, std::string& error);
int relaunch();
int enter(x32::Fn function, x32::Cpu& cpu, int budget);
extern x32::u32 g_fault;
extern unsigned long long g_fault_ip;
extern std::string g_note;
}
namespace ori { x32::Fn* slot_of(x32::u32 va); }                           // where the function that stands there now is written down
namespace test {
bool (*hasStandIn)(u32) = nullptr;
extern bool quickReset, resetGlobals, quiet, calleesAreMadeUp;
void (*putNotes)() = nullptr;
namespace {
Group* groups = nullptr;
int failures = 0, functions = 0, unusable = 0;
constexpr u32 kStackTop = 0x080F0000;
int status = 0;
const char* filter = nullptr;

x32::Fn bodyOf(u32 function) {
    for (x32::Rep* r = x32::g_rep; r; r = r->next)
        if (r->va == function) return r->fn;
    return nullptr;
}
std::vector<u32> standIns;
// As in the game: whoever calls a replaced function, also through a table of the exe, reaches ours. Without the library: its functions stand for themselves.
void putOurs(bool isOurs) {
    static bool isNow = false;
    if (isNow == isOurs || calleesAreMadeUp) return;
    isNow = isOurs;
    // the rows with their translation and slot looked up once: a switch is one pass of compares (with every row of the player's game, ~23k,
    // looking them up again on each switch took most of the 1.5 s CPU budget of a stay and the tests stopped as "endless loop")
    struct Row { const x32::Rep* rep; x32::Fn original; x32::Fn* slot; };
    static std::vector<Row> rows;
    static size_t standInsSeen = static_cast<size_t>(-1), rowsSeen = 0;
    size_t count = 0; for (x32::Rep* r = x32::g_rep; r; r = r->next) ++count;
    if (standInsSeen != standIns.size() || rowsSeen != count) {           // stand-ins or rows changed (recorder.h takes rows out): list again
        standInsSeen = standIns.size(); rowsSeen = count; rows.clear();
        for (x32::Rep* r = x32::g_rep; r; r = r->next) {
            if (std::strcmp(r->module, "shared_library") == 0 || std::find(standIns.begin(), standIns.end(), r->va) != standIns.end()) continue;
            if (const x32::Fn original = x32::core_fn(r->va)) if (x32::Fn* slot = ori::slot_of(r->va)) rows.push_back({r, original, slot});
        }
    }
    for (const Row& w : rows)
        if ((!hasStandIn || !hasStandIn(w.rep->va)) && *w.slot == (isOurs ? w.original : w.rep->fn))
            x32::set_fn(w.rep->va, isOurs ? w.rep->fn : w.original, w.rep->name);
    if (isOurs && putNotes) putNotes();
}
}  // namespace

x32::Fn (*countingCopy)(u32) = nullptr;                                   // tests/planes/branches_hook.cpp: the exe's function, counting which sides of its branches were reached
std::string (*branchesReached)(u32) = nullptr;
bool quickReset = false, resetGlobals = false, quiet = false;
bool calleesAreMadeUp = false;                                            // the test has put note takers in the place of the called functions: they stay
void keepStandIn(u32 function) { standIns.push_back(function); }
static u32 popped;                                                        // a sum over all calls of a case: the bytes each took off the stack must be those of the exe
Group::Group(const char* n, void (*r)()) : name(n), run(r), next(groups) { groups = this; }

u32 Run::operator()(u32 function, Word self, std::initializer_list<Word> arguments, Word second, bool isCounted) {
    x32::Fn body = own ? bodyOf(function) : x32::core_fn(function);
    if (!body) { status = -1; return 0; }
    if (!own && countingCopy) if (const x32::Fn counted = countingCopy(function)) body = counted;
    // Fixtures can initialize owners directly. The reference reads their shells.
    if (!own) game::native64::exportEverything();
    putOurs(own);
    Cpu& c = cpu();                                                       // the whole case runs inside one stay in the guest
    const Cpu before = c;
    c.esp -= 4 + 4 * static_cast<u32>(arguments.size());
    const u32 entry = c.esp;
    x32::m32(entry) = 0x0FFF0000;
    u32 at = entry;
    for (const Word& argument : arguments) x32::m32(at += 4) = argument.value;
    c.eax = eax; c.ebx = ebx; c.esi = esi; c.edi = edi; c.ebp = 0x44444444;
    c.ecx = self;
    c.edx = second;
    body(c);
    if (c.ebx != ebx || c.esi != esi || c.edi != edi || c.ebp != 0x44444444) status = 100;
    if (isCounted) popped = popped * 31 + c.esp - entry;
    number = ((c.top - before.top) & 7) ? c.st[c.top & 7] : 0.0;
    if (own) game::native64::exportEverything();                          // a test reads the shells; what our rows keep in 64-bit owners is written back first (U4 of B10.105: every ship stood still)
    result = c.eax;                                                       // the side stays until the stay ends (check() puts the exe back): all runs
    c.esp = before.esp; c.ebx = before.ebx; c.esi = before.esi; c.edi = before.edi; c.ebp = before.ebp; c.top = before.top;
    return result;
}
namespace {
// every case starts with the heap and the pool of small blocks as they were after the start of the program
void freshHeap() {
    constexpr u32 kHeap = 0x0D000000;                                     // the oracle's; its first word = end of the used part
    static const std::vector<u8> start(x32::gp<u8>(kHeap), x32::gp<u8>(x32::m32(kHeap)));
    if (quickReset && !std::getenv("FULL_RESET")) std::memcpy(x32::gp(kHeap), start.data(), 16);        // only forgets what was allocated
    else std::memcpy(x32::gp(kHeap), start.data(), start.size());
    static const std::vector<u8> globals(x32::gp<u8>(0xE08000), x32::gp<u8>(0x10A0000));
    if (resetGlobals) std::memcpy(x32::gp(0xE08000), globals.data(), globals.size());
}
const Case* current;
Run* currentRun;
Random* currentRandom;
std::string* currentAnswer;
void stay(Cpu&) { *currentAnswer = (*current)(*currentRun, *currentRandom); }
}  // namespace
std::string say(const char* format, ...) {
    char text[2048];
    va_list list;
    va_start(list, format);
    std::vsnprintf(text, sizeof text, format, list);
    va_end(list);
    return text;
}
float closeness = 1e-4f;
std::string about(float v) { return say("~%.9g ", v); }
// the same text, except that numbers written by about() may be a little apart
static size_t firstDifference;
static bool isClose(const std::string& a, const std::string& b) {
    if (a == b) return true;
    const char *p = a.c_str(), *q = b.c_str();
    while (*p && *p == *q) {
        firstDifference = p - a.c_str();
        if (*p != '~') { ++p; ++q; continue; }
        char *endP, *endQ;
        const double x = std::strtod(p + 1, &endP), y = std::strtod(q + 1, &endQ);
        if (!(std::fabs(x - y) <= closeness * std::max({std::fabs(x), std::fabs(y), 1.0})) && !(x == y)) return false;
        p = endP;
        q = endQ;
    }
    return *p == *q;
}
static std::string around(const std::string& t) {                         // the part where the two results start to differ
    const size_t start = firstDifference > 150 ? firstDifference - 150 : 0;
    return (start ? "..." : "") + (start < t.size() ? t.substr(start, 420) : std::string());
}
void compare(const char* name, u32 function, int rounds, const Case& make) {
    if (filter && !std::strstr(name, filter)) return;
    ++functions;
    int bad = 0, usable = 0;
    std::string first, sample;
    for (int i = 0; i < rounds; ++i) {
        std::string answer[2];
        int state[2];
        u32 stack[2], exeFault = 0;
        std::string exeNote;
        for (int side = 0; side < 2; ++side) {
            Random random{0x9E3779B97F4A7C15ull * static_cast<u64>(i + 1) + 77};
            random.next(); random.next();
            Run run{side == 1, 0, 0.0};
            status = 0;
            popped = 0;
            freshHeap();
            bsp_owners_reset();                                           // made-up objects lie at the same addresses in every case
            current = &make; currentRun = &run; currentRandom = &random; currentAnswer = &answer[side];
            Cpu c;
            std::memset(static_cast<void*>(&c), 0, sizeof c);
            c.df = 1;
            c.cw = i & 1 ? 0x27F : 0x7F;
            c.esp = kStackTop - 0x1000;
            const int s = ori::enter(stay, c, 1 << 28);
            putOurs(false);                                               // outside the stay: the 1.5 s CPU budget is the case's alone
            state[side] = s != 0 ? s : status;
            if (side == 0) { exeFault = ori::g_fault; exeNote = ori::g_note; }
            stack[side] = popped;
        }
        if (state[0] != 0 && state[0] < 100 && std::getenv("WHY")) std::printf("  round %d unusable: state %d fault %08X at %llX %s\n", i, state[0], ori::g_fault, ori::g_fault_ip, ori::g_note.c_str());
        if (state[0] != 0 && state[0] < 100) {                            // the exe itself faults, or -1: the translation left this copy out
            if (first.empty()) first = say("  (the exe ends with state %d fault %08X %s)", state[0], exeFault, exeNote.c_str());
            continue;
        }
        if (!usable) first.clear();
        if (state[0] == 0 && state[1] == 0 && stack[0] != stack[1]) state[1] = 101;
        ++usable;
        sample = answer[1];
        if (state[1] == 0 && isClose(answer[0], answer[1])) continue;
        if (!bad++) first = say("round %d: state %d fault %08X %s\n      exe  %s\n      ours %s", i, state[1], ori::g_fault, ori::g_note.c_str(), around(answer[0]).c_str(), around(answer[1]).c_str());
        if (std::getenv("EACH")) std::printf("  round %d\n   exe  %s\n   ours %s\n", i, around(answer[0]).c_str(), around(answer[1]).c_str());
    }
    if (bad) ++failures;
    if (!usable) ++unusable;
    if (std::getenv("SAMPLE")) std::printf("   %s\n", sample.substr(0, 400).c_str());
    if (branchesReached) std::printf("%08X %s%s\n", function, name, branchesReached(function).c_str());
    if (quiet && !bad && usable) return;
    std::printf("%-8s %08X %-28s %d rounds%s%s\n", bad ? "DIFF" : usable ? "equal" : "NOCASE", function, name, usable, bad ? say(", %d differ, ", bad).c_str() : "", first.c_str());
}
}  // namespace test

static int work(int count, char** names) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::string error;
    const char* exe = std::getenv("ORA_EXE");
    if (!ori::load(exe ? exe : "C:/BSP/BSP_Source/out/ref/bsp_hybrid.exe", error)) { std::printf("exe not mapped: %s\n", error.c_str()); return 2; }
    // Direct calls must see the same test callbacks as the translated code.
    x32::k3_hook = [](x32::Fn, x32::u32 va, x32::Cpu& c) { x32::call(c, va); };
    if (count > 2) test::filter = names[2];
    for (test::Group* g = test::groups; g; g = g->next)
        if (count < 2 || !std::strcmp(names[1], g->name) || !std::strcmp(names[1], "all")) g->run();
    std::printf("%d tests, %d not equal, %d without a usable case\n", test::functions, test::failures, test::unusable);
    return test::failures != 0;
}
int main(int count, char** names) {
#if defined(_WIN32)
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    if (!std::getenv("ORA_CHILD")) return ori::relaunch();
#endif
    int result = 0;
    std::thread runner([&] { result = work(count, names); });
    runner.join();
    return result;
}
