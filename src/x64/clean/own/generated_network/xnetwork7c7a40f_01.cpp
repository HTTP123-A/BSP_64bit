// xnetwork7c7a40f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7c7a40f_calls.h"

namespace game::xnetwork7c7a40f {
namespace {
// 7C7A40
// to polish: block left with break, long
void SessionMessage_PLANE_SYNC_Write(SessionMessage* self, BitCursor* bitCursor) {
    auto* writeExtendedHeader = exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    const bool yes = self->field_4 == 1;
    if (self->field_8C != 7) {
        writeExtendedHeader = self->direction.get();
        writeExtendedHeader->field_2C = 5;
    }
    do {
        const s32 value = (addressOf(writeExtendedHeader) & 0xFFFFFF00u) | (self->direction->field_2C == 0);
        self->field_A0 = u8(value);
        exe::BitCursor_WriteBoolean(bitCursor, value);
        exe::IndexBlock_DecrementAll(self->direction);
        if (self->field_A0 == 0) {
            self->field_94 = 0;
        }
        else {
            exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_94, 2);
            if (self->field_94 == 0) {
                exe::BitCursor_WriteBoolean(bitCursor, self->field_9D);
                break;
            }
        }
        self->field_9D = 0;
    } while (false);
    Object_4 local{};
    do {
        if (self->field_9D == 0) {
            const float position = self->position;
            const s32 value2 = self->field_94 * 3;
            const s32 value3 = 22 - value2;
            const s32 value4 = 20 - value2;
            if (-2.4e+04f > position) {
                local.field_0 = -2.4e+04f;
            }
            else if (position > 2.4e+04f) {
                local.field_0 = 2.4e+04f;
            }
            else {
                local.field_0 = position;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, local.field_0, 0, 1, s32(floatBits(2.4e+04f)), value3);
            local.field_0 = self->field_30 + 1.5e+02f;
            const float x_0 = local.field_0;
            const float x = !(0.0f > x_0) ? (!(x_0 > 2047.0f) ? local.field_0 : 2047.0f) : 0.0f;
            local.field_0 = x;
            exe::BitCursor_WriteNumericFloat(bitCursor, local.field_0, 0, 0, 2048.0f, value4);
            const float x_34 = self->field_34;
            if (-2.4e+04f > x_34) {
                local.field_0 = -2.4e+04f;
            }
            else if (x_34 > 2.4e+04f) {
                local.field_0 = 2.4e+04f;
            }
            else {
                local.field_0 = x_34;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, local.field_0, 0, 1, s32(floatBits(2.4e+04f)), value3);
            auto* direction = self->direction.get();
            const s32 value_94 = self->field_94;
            local.field_0 = self->entries - direction->field_48;
            const s32 value5 = (7 - value_94) * 2;
            const float x2 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
            do {
                s32 value6{};
                if (x2 > 0.0005f) {
                    value6 = 1;
                }
                else {
                    if (self->field_9C == 0 && value_94 != 0 && !yes && direction->field_3C >= 0) {
                        exe::BitCursor_WriteBoolean(bitCursor, 0);
                        break;
                    }
                    value6 = 0;
                }
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                exe::BitCursor_WriteNumericFloat(bitCursor, self->entries, 0, 1, 0x40490fdb, value5);
                self->direction->field_48 = self->entries;
                self->direction->field_3C = (u8(value6) != 0) - 1;
            } while (false);
            auto* direction2 = self->direction.get();
            local.field_0 = self->field_24 - direction2->field_4C;
            const float x3 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
            do {
                s32 value7{};
                if (x3 > 0.0005f) {
                    value7 = 1;
                }
                else {
                    if (self->field_9C == 0 && self->field_94 != 0 && !yes && direction2->field_40 >= 0) {
                        exe::BitCursor_WriteBoolean(bitCursor, 0);
                        break;
                    }
                    value7 = 0;
                }
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x40490fdb, value5);
                self->direction->field_4C = self->field_24;
                self->direction->field_40 = (u8(value7) != 0) - 1;
            } while (false);
            auto* direction3 = self->direction.get();
            local.field_0 = self->field_28 - direction3->field_50;
            const float x4 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
            s32 value8{};
            if (x4 > 0.0005f) {
                value8 = 1;
            }
            else {
                if (self->field_9C == 0 && self->field_94 != 0 && !yes && direction3->field_44 >= 0) {
                    exe::BitCursor_WriteBoolean(bitCursor, 0);
                    break;
                }
                value8 = 0;
            }
            exe::BitCursor_WriteBoolean(bitCursor, 1);
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x40490fdb, value5);
            self->direction->field_50 = self->field_28;
            self->direction->field_44 = (u8(value8) != 0) - 1;
        }
    } while (false);
    Object_5 local2{};
    do {
        const s32 value_A0 = self->field_A0;
        part<u8>(local.field_0, 0) = 0;
        if (value_A0 == 0) {
            const float x_50 = self->field_50;
            if (x_50 > 0.0f) {
                local.field_0 = x_50;
            }
            else {
                local.field_0 = -0.0f - x_50;
            }
            s32 value9{};
            float x5{};
            if (6e+01f > local.field_0) {
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                x5 = 6e+01f;
                value9 = 10;
            }
            else {
                exe::BitCursor_WriteBoolean(bitCursor, 0);
                x5 = 1024.0f;
                value9 = 16;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_50, 0, 1, x5, value9);
            const float x_54 = self->field_54;
            if (x_54 > 0.0f) {
                local.field_0 = x_54;
            }
            else {
                local.field_0 = -0.0f - x_54;
            }
            float x6{};
            s32 value10{};
            if (6e+01f > local.field_0) {
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                x6 = 6e+01f;
                value10 = 10;
            }
            else {
                exe::BitCursor_WriteBoolean(bitCursor, 0);
                x6 = 1024.0f;
                value10 = 16;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_54, 0, 1, x6, value10);
            const float x_58 = self->field_58;
            if (x_58 > 0.0f) {
                local.field_0 = x_58;
            }
            else {
                local.field_0 = -0.0f - x_58;
            }
            float x7{};
            s32 value11{};
            if (6e+01f > local.field_0) {
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                x7 = 6e+01f;
                value11 = 10;
            }
            else {
                exe::BitCursor_WriteBoolean(bitCursor, 0);
                x7 = 1024.0f;
                value11 = 16;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_58, 0, 1, x7, value11);
            float x_68 = self->field_68;
            if (!(x_68 > 0.0f)) x_68 = -0.0f - x_68;
            float x8{};
            s32 value12{};
            if (0.5f > x_68) {
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                x8 = 0.5f;
                value12 = 14;
            }
            else {
                exe::BitCursor_WriteBoolean(bitCursor, 0);
                x8 = 6.0f;
                value12 = 18;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_68, 0, 1, x8, value12);
            float x_6C = self->field_6C;
            if (!(x_6C > 0.0f)) x_6C = -0.0f - x_6C;
            float x9{};
            s32 value13{};
            if (0.5f > x_6C) {
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                x9 = 0.5f;
                value13 = 14;
            }
            else {
                exe::BitCursor_WriteBoolean(bitCursor, 0);
                x9 = 6.0f;
                value13 = 18;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_6C, 0, 1, x9, value13);
            float x_70 = self->field_70;
            if (!(x_70 > 0.0f)) x_70 = -0.0f - x_70;
            float x10{};
            s32 value14{};
            if (0.5f > x_70) {
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                x10 = 0.5f;
                value14 = 14;
            }
            else {
                exe::BitCursor_WriteBoolean(bitCursor, 0);
                x10 = 6.0f;
                value14 = 18;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_70, 0, 1, x10, value14);
        }
        else if (self->field_9D == 0) {
            local2.field_8 = self->field_5C.field_0;
            local2.field_C = self->field_60.field_0;
            local2.field_10 = self->field_64;
            const float x_10 = local2.field_10;
            local2.field_8 /= x_10;
            local2.field_C /= x_10;
            const float x11 = !(local2.field_8 > 0.0f) ? -0.0f - local2.field_8 : local2.field_8;
            s32 value15{};
            do {
                if (0.01f > x11) {
                    float x_C = local2.field_C;
                    if (!(x_C > 0.0f)) x_C = -0.0f - x_C;
                    if (0.01f > x_C) {
                        part<u8>(local.field_0, 0) = 1;
                        value15 = 1;
                        break;
                    }
                }
                value15 = 0;
            } while (false);
            do {
                exe::BitCursor_WriteBoolean(bitCursor, local.field_0);
                const s32 value_942 = self->field_94;
                const s32 value16 = (8 - value_942) * 2;
                local2.field_4 = (9 - value_942) * 2;
                local2.field_0 = 1e+02f;
                if (u8(value15) == 0) {
                    auto* direction4 = self->direction.get();
                    local.field_0 = self->field_5C.field_0 - direction4->field_60;
                    const float x12 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
                    do {
                        local.field_0 = x12;
                        s32 value17{};
                        if (local.field_0 > 0.05f) {
                            value17 = 1;
                        }
                        else {
                            if (!yes && self->field_9C == 0 && direction4->field_54 >= 0) {
                                exe::BitCursor_WriteBoolean(bitCursor, 0);
                                break;
                            }
                            value17 = 0;
                        }
                        exe::BitCursor_WriteBoolean(bitCursor, 1);
                        local.field_0 = -1e+02f;
                        exe::BitCursor_WriteNumericFloat(bitCursor, exe::Math_ClampFloatByRef(&self->field_5C, &local, &local2), 0, 1, 1e+02f, value16);
                        self->direction->field_60 = self->field_5C.field_0;
                        self->direction->field_54 = (u8(value17) != 0) - 1;
                    } while (false);
                    auto* direction5 = self->direction.get();
                    local.field_0 = self->field_60.field_0 - direction5->field_64;
                    const float x13 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
                    local.field_0 = x13;
                    s32 value18{};
                    if (local.field_0 > 0.05f) {
                        value18 = 1;
                    }
                    else {
                        if (!yes && self->field_9C == 0 && direction5->field_58 >= 0) {
                            exe::BitCursor_WriteBoolean(bitCursor, 0);
                            break;
                        }
                        value18 = 0;
                    }
                    exe::BitCursor_WriteBoolean(bitCursor, 1);
                    auto* math = &self->field_60;
                    local.field_0 = -1e+02f;
                    exe::BitCursor_WriteNumericFloat(bitCursor, exe::Math_ClampFloatByRef(math, &local, &local2), 0, 1, 1e+02f, value16);
                    self->direction->field_64 = math->field_0;
                    self->direction->field_58 = (u8(value18) != 0) - 1;
                }
                else {
                    self->direction->field_58 = 0;
                    self->direction->field_54 = 0;
                }
            } while (false);
            auto* direction6 = self->direction.get();
            local.field_0 = self->field_64 - direction6->field_68;
            const float x14 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
            do {
                local2.field_0 = x14;
                s32 value19{};
                if (local2.field_0 > 0.1f) {
                    value19 = 1;
                }
                else {
                    if (!yes && self->field_9C == 0 && direction6->field_5C >= 0) {
                        exe::BitCursor_WriteBoolean(bitCursor, 0);
                        break;
                    }
                    value19 = 0;
                }
                do {
                    exe::BitCursor_WriteBoolean(bitCursor, 1);
                    local2.field_0 = self->field_64 + 8e+01f;
                    float x_02{};
                    if (0.0f > local2.field_0) {
                        x_02 = 0.0f;
                    }
                    else {
                        x_02 = local2.field_0;
                        if (x_02 > 1024.0f) {
                            local.field_0 = 1024.0f;
                            break;
                        }
                    }
                    local.field_0 = x_02;
                } while (false);
                exe::BitCursor_WriteNumericFloat(bitCursor, local.field_0, 0, 0, 1024.0f, local2.field_4);
                self->direction->field_68 = self->field_64;
                self->direction->field_5C = (u8(value19) != 0) - 1;
            } while (false);
            auto* direction7 = self->direction.get();
            const s32 value20 = self->field_94 * 2;
            local.field_0 = self->field_68 - direction7->field_78;
            const s32 value21 = 15 - value20;
            const float x15 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
            do {
                s32 value22{};
                if (x15 > 0.0005f) {
                    value22 = 1;
                }
                else {
                    if (!yes && self->field_9C == 0 && direction7->field_6C >= 0) {
                        exe::BitCursor_WriteBoolean(bitCursor, 0);
                        break;
                    }
                    value22 = 0;
                }
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                const float x_682 = self->field_68;
                if (-8.0f > x_682) {
                    local.field_0 = -8.0f;
                }
                else if (x_682 > 8.0f) {
                    local.field_0 = 8.0f;
                }
                else {
                    local.field_0 = x_682;
                }
                exe::BitCursor_WriteNumericFloat(bitCursor, local.field_0, 0, 1, 8.0f, value21);
                self->direction->field_78 = self->field_68;
                self->direction->field_6C = (u8(value22) != 0) - 1;
            } while (false);
            auto* direction8 = self->direction.get();
            local.field_0 = self->field_6C - direction8->field_7C;
            const float x16 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
            do {
                s32 value23{};
                if (x16 > 0.0005f) {
                    value23 = 1;
                }
                else {
                    if (!yes && self->field_9C == 0 && direction8->field_70 >= 0) {
                        exe::BitCursor_WriteBoolean(bitCursor, 0);
                        break;
                    }
                    value23 = 0;
                }
                exe::BitCursor_WriteBoolean(bitCursor, 1);
                const float x_6C2 = self->field_6C;
                if (-8.0f > x_6C2) {
                    local.field_0 = -8.0f;
                }
                else if (x_6C2 > 8.0f) {
                    local.field_0 = 8.0f;
                }
                else {
                    local.field_0 = x_6C2;
                }
                exe::BitCursor_WriteNumericFloat(bitCursor, local.field_0, 0, 1, 8.0f, value21);
                self->direction->field_7C = self->field_6C;
                self->direction->field_70 = (u8(value23) != 0) - 1;
            } while (false);
            auto* direction9 = self->direction.get();
            local.field_0 = self->field_70 - direction9->field_80;
            const float x17 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
            s32 value24{};
            if (x17 > 0.0005f) {
                value24 = 1;
            }
            else {
                if (!yes && self->field_9C == 0 && direction9->field_74 <= 12) {
                    exe::BitCursor_WriteBoolean(bitCursor, 0);
                    break;
                }
                value24 = 0;
            }
            exe::BitCursor_WriteBoolean(bitCursor, 1);
            const float x_702 = self->field_70;
            if (-8.0f > x_702) {
                local.field_0 = -8.0f;
            }
            else if (x_702 > 8.0f) {
                local.field_0 = 8.0f;
            }
            else {
                local.field_0 = x_702;
            }
            exe::BitCursor_WriteNumericFloat(bitCursor, local.field_0, 0, 1, 8.0f, value21);
            self->direction->field_80 = self->field_70;
            self->direction->field_74 = (u8(value24) != 0) - 1;
        }
    } while (false);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_9F);
    if (self->field_9D == 0) {
        float x_44 = self->field_44;
        if (0.0f > x_44) {
            x_44 = 0.0f;
        }
        else if (x_44 > 1.0f) x_44 = 1.0f;
        self->field_44 = x_44;
        auto* direction10 = self->direction.get();
        local.field_0 = direction10->field_C - self->field_44;
        const float x18 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
        const bool yes2 = x18 > 0.08f;
        if (!yes && self->field_9C == 0 && !yes2 && direction10->field_18 >= 0) {
            exe::BitCursor_WriteBoolean(bitCursor, 0);
        }
        else {
            exe::BitCursor_WriteBoolean(bitCursor, 1);
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_44, 1, 0, 1.0f, 7);
            self->direction->field_18 = 0;
            self->direction->field_C = self->field_44;
            self->direction->field_18 = yes2 - 1;
        }
        auto* direction11 = self->direction.get();
        local.field_0 = direction11->field_0 - self->field_38;
        const float x19 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
        const bool yes3 = x19 > 0.08f;
        if (!yes && self->field_9C == 0 && !yes3 && direction11->field_1C <= 24) {
            exe::BitCursor_WriteBoolean(bitCursor, 0);
        }
        else {
            exe::BitCursor_WriteBoolean(bitCursor, 1);
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_38, 1, 1, 1.0f, 8);
            self->direction->field_1C = 0;
            self->direction->field_0 = self->field_38;
            self->direction->field_1C = yes3 - 1;
        }
        auto* direction12 = self->direction.get();
        local.field_0 = direction12->field_8 - self->field_40;
        const float x20 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
        const bool yes4 = x20 > 0.08f;
        if (!yes && self->field_9C == 0 && !yes4 && direction12->field_20 <= 24) {
            exe::BitCursor_WriteBoolean(bitCursor, 0);
        }
        else {
            exe::BitCursor_WriteBoolean(bitCursor, 1);
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_40, 1, 1, 1.0f, 8);
            self->direction->field_20 = 0;
            self->direction->field_8 = self->field_40;
            self->direction->field_20 = yes4 - 1;
        }
        auto* direction13 = self->direction.get();
        local.field_0 = direction13->field_4 - self->field_3C;
        const float x21 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
        const bool yes5 = x21 > 0.08f;
        if (!yes && self->field_9C == 0 && !yes5 && direction13->field_24 <= 24) {
            exe::BitCursor_WriteBoolean(bitCursor, 0);
        }
        else {
            exe::BitCursor_WriteBoolean(bitCursor, 1);
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_3C, 1, 1, 1.0f, 8);
            self->direction->field_24 = 0;
            self->direction->field_4 = self->field_3C;
            self->direction->field_24 = yes5 - 1;
        }
        auto* direction14 = self->direction.get();
        local.field_0 = direction14->field_10 - self->field_48;
        const float x22 = !(local.field_0 > 0.0f) ? -0.0f - local.field_0 : local.field_0;
        const bool yes6 = x22 > 0.08f;
        if (!yes && self->field_9C == 0 && !yes6 && direction14->field_28 <= 24) {
            exe::BitCursor_WriteBoolean(bitCursor, 0);
        }
        else {
            exe::BitCursor_WriteBoolean(bitCursor, 1);
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_48, 1, 0, 1.0f, 7);
            self->direction->field_28 = 0;
            self->direction->field_10 = self->field_48;
            self->direction->field_28 = yes6 - 1;
        }
        exe::BitCursor_WriteBoolean(bitCursor, self->field_4E);
        exe::BitCursor_WriteBoolean(bitCursor, self->field_75);
        exe::BitCursor_WriteBoolean(bitCursor, self->field_74);
    }
    if (self->field_A0 == 0) {
        exe::BitCursor_WriteByteBits(bitCursor, self->field_8C, 3);
        exe::BitCursor_WriteBoolean(bitCursor, self->field_9E);
        if (self->field_8C == 4) {
            auto* singleton = exe::GameTuning_GetSingleton(0);
            exe::BitCursor_WriteNumericFloat(bitCursor, self->field_78, 0, 0, singleton->field_51C, 10);
        }
    }
    auto* direction15 = self->direction.get();
    if (direction15->field_2C > 0) --direction15->field_2C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_PLANE_SYNC_Write), "auto_network", "SessionMessage_PLANE_SYNC_Write", GAME_MEMBER(SessionMessage_PLANE_SYNC_Write)},
};
const bool installed = install(rows);
}  // namespace
}
