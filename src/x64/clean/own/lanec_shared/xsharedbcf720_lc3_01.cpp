// xsharedbcf720_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbcf720_lc3_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedbcf720_lc3 {
namespace {
// BCF720
// to polish: block left with break
void function_BCF720(Object_1* self, s32 extra, s32 arg1, s32 arg2) {
    u32 value{};
    u32 value2{};
    s32 result{};
    do {
        if (self->field_7C <= 0) {
            value2 = arg1 + 5;
            result = 0;
        }
        else {
            if (self->field_1C == 2) exe::set_data_type(self);
            exe::function_BCF1C0(self, &self->field_B10);
            exe::function_BCF1C0(self, &self->field_B1C);
            result = exe::function_BCF3C0(self, extra);
            const u32 value3 = u32(self->field_16A0 + 10) >> 3;
            value2 = u32(self->field_16A4 + 10) >> 3;
            if (value2 > value3) {
                value = value2;
                value2 = value3;
                break;
            }
        }
        value = value2;
    } while (false);
    if (u32(arg1 + 4) <= value2 && extra != 0) {
        exe::function_BCF490(self, extra, arg1, arg2);
    }
    else {
        const s32 value_16B4 = self->field_16B4;
        void* p{};
        void* p2{};
        if (value == value2) {
            const s32 value4 = arg2 + 2;
            if (value_16B4 <= 13) {
                self->field_16B0 = u16(self->field_16B0 | u16(u32(value4) << s32(value_16B4 & 0x1Fu)));
                self->field_16B4 = value_16B4 + 3;
                p = pointer<void>(game::exe::var::rdata::rdata_D67910);
                p2 = pointer<void>(game::exe::var::rdata::rdata_D67D90);
            }
            else {
                self->field_16B0 = u16(self->field_16B0 | u16(u32(value4) << s32(value_16B4 & 0x1Fu)));
                self->field_8.get()[self->field_14] = part<u8>(self->field_16B0, 0);
                ++self->field_14;
                self->field_8.get()[self->field_14] = part<u8>(self->field_16B0, 1);
                const s32 value_16B42 = self->field_16B4;
                ++self->field_14;
                self->field_16B4 = value_16B42 - 13;
                self->field_16B0 = u16(u16(value4) >> s32((16 - u8(value_16B42)) & 0x1Fu));
                p = pointer<void>(game::exe::var::rdata::rdata_D67910);
                p2 = pointer<void>(game::exe::var::rdata::rdata_D67D90);
            }
        }
        else {
            const s32 value5 = arg2 + 4;
            if (value_16B4 <= 13) {
                self->field_16B0 = u16(self->field_16B0 | u16(u32(value5) << s32(value_16B4 & 0x1Fu)));
                self->field_16B4 = value_16B4 + 3;
            }
            else {
                self->field_16B0 = u16(self->field_16B0 | u16(u32(value5) << s32(value_16B4 & 0x1Fu)));
                self->field_8.get()[self->field_14] = part<u8>(self->field_16B0, 0);
                ++self->field_14;
                self->field_8.get()[self->field_14] = part<u8>(self->field_16B0, 1);
                const s32 value_16B43 = self->field_16B4;
                ++self->field_14;
                self->field_16B4 = value_16B43 - 13;
                self->field_16B0 = u16(u16(value5) >> s32((16 - u8(value_16B43)) & 0x1Fu));
            }
            exe::function_BCE780(self, self->field_B14 + 1, self->field_B20 + 1, result + 1);
            p2 = &self->field_980;
            p = &self->field_8C;
        }
        exe::function_BCEA80(self, p, p2);
    }
    exe::init_block(self);
    if (arg2 != 0) exe::bi_windup(self);
}

// BDAB20
Object_2* VFSFactoryNode_Allocate(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_2>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_BCF720), "lanec_shared", "function_BCF720", GAME_REGISTERS(function_BCF720)},
    {EXE_ROW(fn::files::BSP_VFSFactoryNode_Allocate), "lanec_shared", "VFSFactoryNode_Allocate", GAME_STDCALL(VFSFactoryNode_Allocate)},
};
extern "C" const x32::Fn k3a_00BCF720 = GAME_REGISTERS(function_BCF720); extern "C" void k3_00BCF720(x32::Cpu& c) { k3a_00BCF720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDAB20 = GAME_STDCALL(VFSFactoryNode_Allocate); extern "C" void k3_00BDAB20(x32::Cpu& c) { k3a_00BDAB20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
