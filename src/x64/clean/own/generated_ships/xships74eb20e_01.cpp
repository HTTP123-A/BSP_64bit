// xships74eb20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships74eb20e_calls.h"

namespace game::xships74eb20e {
namespace {
// 74EB20
void ship_sink_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->direction, 6);
    auto* p = &self->entries;
    for (u32 i = 0u; i < self->direction; ++i) exe::BitCursor_WriteNumericFloat(bitCursor, p[i], 0, 1, 0x7f7fffff, 32);
}

// 74EB80
void ship_sink_read(SessionMessage* self, float x1) {
    float local{};
    local = x1;
    const float local2 = local;
    exe::SessionMessage_ReadExtendedHeader(self, local2);
    auto* p = &self->direction;
    BitCursor* bitCursor = pointer<BitCursor>(s32(bitsOf(local2)) + 4);
    exe::BitCursor_ReadUnsignedDword(bitCursor, p, 6);
    auto* p2 = &self->entries;
    for (u32 i = 0u; i < *p; ++i) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &local, 0, 1, 0x7f7fffff, 32);
        p2[i] = local;
    }
}

// 758140
bool ShipClass_DeriveTurnFieldsThunk(VehicleClass* self) {
    return exe::ShipClass_DeriveTurnFields(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ship_sink_write), "auto_ships", "ship_sink_write", GAME_MEMBER(ship_sink_write)},
    {EXE_ROW(fn::ships::ship_sink_read), "auto_ships", "ship_sink_read", GAME_MEMBER(ship_sink_read)},
    {EXE_ROW(fn::ships::ShipClass_DeriveTurnFieldsThunk), "auto_ships", "ShipClass_DeriveTurnFieldsThunk", GAME_MEMBER(ShipClass_DeriveTurnFieldsThunk)},
};
const bool installed = install(rows);
}  // namespace
}
