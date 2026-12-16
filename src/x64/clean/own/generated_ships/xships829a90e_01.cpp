// xships829a90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships829a90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships829a90e {
namespace {
// 829A90
s32 function_829A90(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward24(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 36;
    return arg3 - value * 36;
}

// 829C90
Object_1* function_829C90(s32 value, s32 extra, Object_1* object, u32, u32, u32) {
    for (; value != extra; value += 64) {
        if (object) std::memcpy(object, pointer<void>(value), 64u);
        object = advance(object, 64);
    }
    return object;
}

// 82A1B0
s32 function_82A1B0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Copy40(arg1, arg2, arg3);
    return (arg2 - arg1 >> 6) * 64 + arg3;
}

// 82A2E0
Object_2* function_82A2E0(Object_2* self, s32 i, s32 arg1, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) std::memcpy(self, pointer<void>(arg1), 64u);
        self = advance(self, 64);
    }
    return self;
}

// 82AB30
void function_82AB30(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward40(arg1, arg2, arg3);
}

// 82AED0
s32 function_82AED0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillN24(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 36;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_829A90), "auto_ships", "function_829A90", GAME_CDECL(function_829A90)},
    {EXE_ROW(fn::ships::fn_829C90), "auto_ships", "function_829C90", GAME_REGISTERS(function_829C90)},
    {EXE_ROW(fn::ships::fn_82A1B0), "auto_ships", "function_82A1B0", GAME_CDECL(function_82A1B0)},
    {EXE_ROW(fn::ships::fn_82A2E0), "auto_ships", "function_82A2E0", GAME_REGISTERS(function_82A2E0)},
    {EXE_ROW(fn::ships::fn_82AB30), "auto_ships", "function_82AB30", GAME_CDECL(function_82AB30)},
    {EXE_ROW(fn::ships::fn_82AED0), "auto_ships", "function_82AED0", GAME_MEMBER(function_82AED0)},
};
extern "C" const x32::Fn k3a_0082A1B0 = GAME_CDECL(function_82A1B0); extern "C" void k3_0082A1B0(x32::Cpu& c) { k3a_0082A1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082AB30 = GAME_CDECL(function_82AB30); extern "C" void k3_0082AB30(x32::Cpu& c) { k3a_0082AB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082AED0 = GAME_MEMBER(function_82AED0); extern "C" void k3_0082AED0(x32::Cpu& c) { k3a_0082AED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00829C90 = GAME_REGISTERS(function_829C90); extern "C" void k3_00829C90(x32::Cpu& c) { k3a_00829C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082A2E0 = GAME_REGISTERS(function_82A2E0); extern "C" void k3_0082A2E0(x32::Cpu& c) { k3a_0082A2E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
