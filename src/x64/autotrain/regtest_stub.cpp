// regtest_stub.cpp - what clean/replace.cpp calls at the start and the register test has no use for: time measuring (clean/time_calls.cpp needs the running game)
namespace x32 { void time_calls_install() {} void count_calls_install() {} }
// 17/12 lane B: laneF1's lanef_eh (exe exception funclets) calls run_resume (runtime/rt.cpp, not linked here); the register test only installs rows, never runs them
namespace x32 { struct Cpu; void run_resume(Cpu&, unsigned, void (*)(Cpu&, unsigned)) {} }
