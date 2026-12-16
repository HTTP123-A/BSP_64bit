// by hand: fix_scene, 15.12.2026; the judge: weak
#include "h9926a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9926a0 {
namespace {
// 9926A0
StdIfstream* std_basic_ifstream_ctor(StdIfstream* self, s32 name, u32 mode, s32 protection, s32 isComplete) {
    if (isComplete != 0) {
        self->offsets.address = game::exe::var::rdata::rdata_D1D5A4;
        self->iosBase.table = kTable_vtable_D1D210;
    }
    self->ios()->table = kTable_vtable_D1D20C;
    self->count = 0;
    auto* ios = self->ios();
    auto* buffer = &self->buffer;
    exe::function_991150(ios);
    ios->buffer.address = addressOf(buffer);
    ios->tie = 0;
    ios->fill = exe::function_991610(ios, ' ');
    if (!ios->buffer) exe::std_ios_base_clear(ios, ios->state | 4, 0);
    ios->field_4 = 0;
    self->ios()->table = kTable_vtable_D1D50C;
    exe::function_98F180(buffer);
    buffer->table = kTable_StdBasicStreambuf;
    buffer->field_48 = 0;
    buffer->field_41 = 0;
    exe::function_98E250(buffer);
    buffer->file = 0;
    buffer->field_44 = g_F8A2E8;
    buffer->field_3C = 0;
    if (exe::std_basic_filebuf_open(buffer, name, mode | 1, protection) == 0) {
        ios = self->ios();
        exe::std_ios_base_clear(ios, ios->buffer ? ios->state | 2 : ios->state | 2 | 4, 0);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::std_basic_ifstream_ctor_009926a0), "auto_scene", "std_basic_ifstream_ctor", GAME_MEMBER(std_basic_ifstream_ctor)},
};
extern "C" const x32::Fn k3a_009926A0 = GAME_MEMBER(std_basic_ifstream_ctor); extern "C" void k3_009926A0(x32::Cpu& c) { k3a_009926A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
