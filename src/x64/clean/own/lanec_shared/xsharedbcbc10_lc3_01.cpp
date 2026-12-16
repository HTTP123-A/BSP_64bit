// xsharedbcbc10_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbcbc10_lc3_calls.h"

namespace game::xsharedbcbc10_lc3 {
namespace {
// BCBC10
// to polish: 9 places without a name, block left with break
void function_BCBC10(Object_1* object) {
    const u32 value_24 = object->field_24;
    u32 value{};
    u32 value2{};
    u32 value3{};
    s32 value4{};
    u32 value_6C{};
    s32 value_18{};
    s32 adler32{};
    s32 value5{};
    s32 value6{};
    do {
        const s32 value_64 = object->field_64;
        u32 value7 = object->field_34 - s32(object->field_6C) - value_64;
        if (u32(value_64) >= object->field_24 + value_24 - 262) {
            auto* child_30 = object->field_30.get();
            std::memcpy(child_30, advance(child_30, s32(value_24)), value_24);
            s32 value_44 = object->field_44;
            object->field_68 -= s32(value_24);
            object->field_64 -= s32(value_24);
            object->field_54 -= s32(value_24);
            auto* object3 = as<Object_3>(object->field_3C.get() + value_44);
            for (;;) {
                value2 = at<u16>(object3, -2);
                object3 = advance(object3, -2);
                value6 = value2 < value_24 ? 0 : u16(value2 - value_24);
                value5 = value_44 - 1;
                at<u16>(object3, 0) = u16(value6);
                if (value_44 == 1) break;
                value_44 = value5;
            }
            auto* object2 = as<Object_2>(object->field_38.get() + s32(value_24));
            u32 value8 = value_24;
            for (;;) {
                value = at<u16>(object2, -2);
                object2 = advance(object2, -2);
                value4 = value < value_24 ? 0 : u16(value - value_24);
                value3 = value8 - 1;
                at<u16>(object2, 0) = u16(value4);
                if (value8 == 1u) break;
                value8 = value3;
            }
            value7 += value_24;
        }
        auto* child_0 = object->field_0.get();
        if (child_0->field_4 == 0u) break;
        const u32 value_4 = child_0->field_4;
        const s32 value9 = addressOf(advance(object->field_30.get(), s32(object->field_6C) + object->field_64));
        const u32 value10 = value_4 > value7 ? value7 : value_4;
        if (value10 != 0u) {
            do {
                child_0->field_4 = value_4 - value10;
                value_18 = child_0->field_1C->field_18;
                if (value_18 == 1) {
                    adler32 = exe::adler32(child_0->field_30, child_0->field_0, value10);
                }
                else {
                    if (value_18 != 2) break;
                    adler32 = exe::function_BCDDF0(child_0->field_30, child_0->field_0, value10);
                }
                child_0->field_30 = adler32;
            } while (false);
            std::memcpy(pointer<void>(value9), pointer<void>(child_0->field_0), value10);
            child_0->field_0 += s32(value10);
            child_0->field_8 += s32(value10);
        }
        object->field_6C += value10;
        value_6C = object->field_6C;
        if (value_6C >= 3u) {
            auto* object4 = as<Object_7>(advance(object->field_30.get(), object->field_64));
            const s32 value_0 = object4->field_0;
            object->field_40 = value_0;
            const u32 value_4C = object->field_4C;
            const s32 value11 = ((u32(value_0) << s32(object->field_50 & 0x1Fu)) ^ object4->field_1) & value_4C;
            object->field_40 = value11;
        }
    } while (value_6C < 262u && object->field_0->field_4 != 0u);
}

// BCC2A0
// to polish: block left with break, long
s32 function_BCC2A0(Object_1* self, s32 extra) {
    s32 value = 0;
    u32 value_2{};
    u32 fast{};
    u32 value_4C{};
    u32 value2{};
    s32 value3{};
    s32 value_80{};
    s32 value_64{};
    s32 value4{};
    s32 value5{};
    for (;;) {
        u32 value_6C = self->field_6C;
        if (value_6C < 262u) {
            exe::function_BCBC10(self);
            value_6C = self->field_6C;
            if (value_6C < 262u && extra == 0) return 0;
            if (value_6C == 0u) break;
        }
        if (value_6C >= 3u) {
            const s32 value_642 = self->field_64;
            const u32 value_22 = self->field_30->items_2[value_642];
            const u32 value_4C2 = self->field_4C;
            const s32 value6 = ((u32(self->field_40) << s32(self->field_50 & 0x1Fu)) ^ value_22) & value_4C2;
            self->field_40 = value6;
            const s32 value7 = self->field_3C.get()[value6];
            self->field_38.get()[s32(self->field_2C & value_642)] = u16(value7);
            const s32 value8 = self->field_38.get()[s32(self->field_64 & self->field_2C)];
            value = u16(value8);
            self->field_3C.get()[self->field_40] = part<u16>(self->field_64, 0);
        }
        const u32 value_58 = self->field_58;
        self->field_5C = self->field_68;
        self->field_70 = value_58;
        self->field_58 = 2u;
        if (value != 0 && value_58 < self->field_78) {
            const u32 value9 = self->field_64 - value;
            if (value9 <= self->field_24 - 262) {
                do {
                    value_80 = self->field_80;
                    if (value_80 >= 2) {
                        if (value_80 != 3 || value9 != 1u) break;
                        fast = exe::longest_match_fast(self, value);
                    }
                    else {
                        fast = exe::function_BCB9C0(value, self);
                    }
                    self->field_58 = fast;
                } while (false);
                const u32 value_582 = self->field_58;
                if (value_582 <= 5u && (self->field_80 == 1 || (value_582 == 3u && u32(self->field_64 - self->field_68) > 4096u))) {
                    self->field_58 = 2u;
                }
            }
        }
        const u32 value_70 = self->field_70;
        bool yes{};
        if (value_70 >= 3u && self->field_58 <= value_70) {
            const u32 value10 = self->field_64 + s32(self->field_6C) - 3;
            const s32 value11 = part<u8>(self->field_70, 0);
            const s32 value12 = u16(u16(part<u16>(self->field_64, 0) - part<u16>(self->field_5C, 0)) - 1);
            self->field_169C.get()[self->field_1698] = u16(value12);
            const s32 value13 = u8(u8(value11) - 3);
            self->field_1690.get()[self->field_1698] = u8(value13);
            ++self->field_1698;
            const s32 value14 = pointer<u8>(u8(value13))[14057480];
            const s32 value15 = u16(at<u16>(self, value14 * 4 + 1168) + 1);
            at<u16>(self, value14 * 4 + 1168) = u16(value15);
            const s32 value16 = u16(value12 + 65535);
            s32 value17{};
            if (u16(value16) >= 256) {
                value17 = pointer<u8>(u16(value16) >> 7)[14057224];
            }
            else {
                value17 = pointer<u8>(u16(value16))[14056968];
            }
            const s32 value18 = u16(at<u16>(self, value17 * 4 + 2432) + 1);
            at<u16>(self, value17 * 4 + 2432) = u16(value18);
            const u32 value_702 = self->field_70;
            const bool yes2 = self->field_1698 == self->field_1694 - 1;
            self->field_6C = s32(self->field_6C) + 1 - s32(value_702);
            self->field_70 = value_702 - 2;
            do {
                ++self->field_64;
                value_64 = self->field_64;
                if (u32(value_64) <= value10) {
                    value_2 = self->field_30->items_2[value_64];
                    value_4C = self->field_4C;
                    value3 = ((u32(self->field_40) << s32(self->field_50 & 0x1Fu)) ^ value_2) & value_4C;
                    self->field_40 = value3;
                    value4 = self->field_3C.get()[value3];
                    self->field_38.get()[s32(value_64 & self->field_2C)] = u16(value4);
                    value5 = self->field_38.get()[s32(self->field_64 & self->field_2C)];
                    value = u16(value5);
                    self->field_3C.get()[self->field_40] = part<u16>(self->field_64, 0);
                }
                value2 = self->field_70 - 1;
                self->field_70 = value2;
            } while (value2 != 0u);
            ++self->field_64;
            const s32 value_643 = self->field_64;
            self->field_60 = 0;
            self->field_58 = 2u;
            if (!yes2) continue;
            const s32 value_54 = self->field_54;
            void* p = value_54 < 0 ? nullptr : as<void>(advance(self->field_30.get(), value_54));
            exe::function_BCF720(self, p, value_643 - value_54, 0);
            auto* child_0 = self->field_0.get();
            self->field_54 = self->field_64;
            auto* child_1C = child_0->field_1C.get();
            const u32 value_14 = child_1C->field_14;
            const u32 value_10 = child_0->field_10;
            const u32 value19 = value_14 > value_10 ? value_10 : value_14;
            if (value19 != 0u) {
                std::memcpy(pointer<void>(child_0->field_C), pointer<void>(child_1C->field_10), value19);
                auto* child_1C2 = child_0->field_1C.get();
                child_0->field_C += s32(value19);
                child_1C2->field_10 += s32(value19);
                child_0->field_14 += s32(value19);
                child_0->field_10 -= value19;
                auto* child_1C3 = child_0->field_1C.get();
                child_1C3->field_14 -= value19;
                auto* child_1C4 = child_0->field_1C.get();
                if (child_1C4->field_14 == 0u) child_1C4->field_10 = child_1C4->field_8;
            }
            yes = self->field_0->field_10 != 0u;
        }
        else {
            if (self->field_60 == 0) {
                ++self->field_64;
                --self->field_6C;
                self->field_60 = 1;
                continue;
            }
            const s32 value20 = at<u8>(self->field_30, self->field_64 + -1);
            self->field_169C.get()[self->field_1698] = 0;
            self->field_1690.get()[self->field_1698] = u8(value20);
            ++self->field_1698;
            const s32 value21 = u8(value20);
            const s32 value22 = u16(at<u16>(self, value21 * 4 + 140) + 1);
            at<u16>(self, value21 * 4 + 140) = u16(value22);
            if (self->field_1698 == self->field_1694 - 1) {
                const s32 value_542 = self->field_54;
                void* p2 = value_542 < 0 ? nullptr : as<void>(advance(self->field_30.get(), value_542));
                exe::function_BCF720(self, p2, self->field_64 - value_542, 0);
                auto* child_02 = self->field_0.get();
                self->field_54 = self->field_64;
                auto* child_1C5 = child_02->field_1C.get();
                const u32 value_142 = child_1C5->field_14;
                const u32 value_102 = child_02->field_10;
                const u32 value23 = value_142 > value_102 ? value_102 : value_142;
                if (value23 != 0u) {
                    std::memcpy(pointer<void>(child_02->field_C), pointer<void>(child_1C5->field_10), value23);
                    auto* child_1C6 = child_02->field_1C.get();
                    child_02->field_C += s32(value23);
                    child_1C6->field_10 += s32(value23);
                    child_02->field_14 += s32(value23);
                    child_02->field_10 -= value23;
                    auto* child_1C7 = child_02->field_1C.get();
                    child_1C7->field_14 -= value23;
                    auto* child_1C8 = child_02->field_1C.get();
                    if (child_1C8->field_14 == 0u) child_1C8->field_10 = child_1C8->field_8;
                }
            }
            ++self->field_64;
            --self->field_6C;
            yes = self->field_0->field_10 != 0u;
        }
        if (!yes) return 0;
    }
    if (self->field_60 != 0) {
        const s32 value24 = at<u8>(self->field_30, self->field_64 + -1);
        self->field_169C.get()[self->field_1698] = 0;
        self->field_1690.get()[self->field_1698] = u8(value24);
        ++self->field_1698;
        const s32 value25 = u8(value24);
        const s32 value26 = u16(at<u16>(self, value25 * 4 + 140) + 1);
        at<u16>(self, value25 * 4 + 140) = u16(value26);
        self->field_60 = 0;
    }
    const s32 value_543 = self->field_54;
    void* p3 = value_543 < 0 ? nullptr : as<void>(advance(self->field_30.get(), value_543));
    exe::function_BCF720(self, p3, self->field_64 - value_543, extra == 4);
    self->field_54 = self->field_64;
    exe::function_BCB220(self->field_0);
    if (self->field_0->field_10 != 0u) return (extra == 4) * 2 + 1;
    return ((extra != 4) - 1) & 2;
}

// ---- functions whose arguments come in registers
void enter_BCBC10(Cpu& c) { enterPrivate(c, 0, [&] { return function_BCBC10(incoming<Object_1*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_BCBC10), "lanec_shared", "function_BCBC10", enter_BCBC10},
    {EXE_ROW(fn::shared::function_BCC2A0), "lanec_shared", "function_BCC2A0", GAME_REGISTERS(function_BCC2A0)},
};
const bool installed = install(rows);
}  // namespace
}
