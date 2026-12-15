// ui_menu/lift/ui_10.cpp of BSP_Source, unchanged (x32lift machine lift); own namespace because the whole-exe table has the same names
#define x32 x32ui
#include "x32lift.h"
namespace x32ui { __declspec(thread) u32 g_fs; }
#include "../../src32/src/modules/ui_menu/lift/ui_10.cpp"
#undef x32
#undef R
namespace x32 { struct Cpu; void call(Cpu&, unsigned); typedef void (*Fn)(Cpu&); void set_fn(unsigned, Fn); }
extern unsigned long long g_repo[4];
namespace x32ui { void call(Cpu& c, u32 t) { ::x32::call((::x32::Cpu&)c, t); } 
void f_008EEFE0(Cpu& c) { call(c, 0x008EEFE0u); }   // sits in another ui_*.cpp: through the table
void f_00AA6750(Cpu& c) { call(c, 0x00AA6750u); }   // sits in another ui_*.cpp: through the table
void f_00AA7E00(Cpu& c) { call(c, 0x00AA7E00u); }   // sits in another ui_*.cpp: through the table
void f_00AA87B0(Cpu& c) { call(c, 0x00AA87B0u); }   // sits in another ui_*.cpp: through the table
void f_00AC0820(Cpu& c) { call(c, 0x00AC0820u); }   // sits in another ui_*.cpp: through the table
static void v(Cpu& c) { ++g_repo[3]; f_008F0E20(c); } }
void use_repo_ui() { ::x32::set_fn(0x8F0E20, (::x32::Fn)&::x32ui::v); }
