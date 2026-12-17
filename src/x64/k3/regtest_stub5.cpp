// regtest_stub5.cpp - what the player modules need from runtime/ that the register test does not link (k5 register test only)
#include <string>
#include <cstdarg>
namespace x32 { struct Cpu; using Fn = void (*)(Cpu&);
bool k3_counting = false; void k3_count(unsigned) {}
void trap(Cpu&, unsigned) {}
Fn wrap_fn(unsigned, Fn f) { return f; }
void capture_calls_install() {}
Fn find(unsigned) { return nullptr; }
const std::string& home() { static std::string s("."); return s; }
Fn s_0125162A, s_00BF6713, s_00BD2F10, s_00A4CA40, s_00A48F00, s_00908A30, s_007EEF30, s_007BCCF0, s_006E3F90, s_00581290, s_004FBD20;
}
namespace mission { namespace ultra { void Log(const char*, ...) {} } }
