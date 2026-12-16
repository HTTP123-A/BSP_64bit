// xshareda64270_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda64270_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshareda64270 {
namespace {
// A64270
s32 function_A64270(s32 value) {
    exe::function_A6A4B0(value, 1);
    auto* result = exe::function_A67910(value, 1);
    exe::function_A67C40(value, -10000, kText_FILE);
    if (!result || exe::function_A67D50(value, 1) == 0 || exe::lua_rawequal(value, -2, -1) == 0) {
        exe::function_A679C0(value);
        return 1;
    }
    if (*result != 0) {
        exe::function_A67A10(value, kText_file, 4);
        return 1;
    }
    exe::function_A67A10(value, kText_closed_file, 11);
    return 1;
}

// A644B0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_A644B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    edx = 1;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::fn_A675A0, game::exe::fn::shared::fn_A644B0 + 0xD);
    if (eax != 0xFFFFFFFFu) goto atA644D0;
    word8 = 2;
    edx = u32(-10001);
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_A67CD0, game::exe::fn::shared::fn_A644B0 + 0x20);
atA644D0:
    word8 = game::exe::var::text::FILE;  // "FILE*"
    edx = 1;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::luaL_checkudata, game::exe::fn::shared::fn_A644B0 + 0x31);  // luaL_checkudata
    if (memory<u32>(eax) != 0) goto atA644F4;
    word8 = game::exe::var::text::attempt_to_use_a_closed_file;  // "attempt to use a closed file"
    wordC = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_A644B0 + 0x41);
atA644F4:
    edx = 1;
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::other::fn_A67DA0, game::exe::fn::shared::fn_A644B0 + 0x50);
    word8 = game::exe::var::text::close_D57994;  // "__close"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_A67C40, game::exe::fn::shared::fn_A644B0 + 0x5F);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::other::lua_tocfunction, game::exe::fn::shared::fn_A644B0 + 0x69);  // lua_tocfunction
    ecx = esi;
    esi = word4;
    { leaveTo(c, entry, eax); return; }
}

// A645C0
s32 function_A645C0(s32 value) {
    const s32 result = exe::function_A6A4E0(value, 1, 0);
    const s32 result2 = exe::function_A6A540(value, 2, s32(game::exe::var::rdata::rdata_D579B8), 0);
    auto* result3 = exe::function_A68480(value, 4);
    *result3 = 0;
    exe::function_A67C40(value, -10000, kText_FILE);
    exe::function_A67F70(value, -2);
    const s32 fopen = exe::fopen(result, result2);
    *result3 = fopen;
    if (fopen != 0) return 1;
    auto* unmatched = exe::unmatched();
    const s32 unmatched2 = *unmatched;
    exe::function_A679C0(value);
    exe::function_BFFA8A(unmatched2);
    if (result == 0) {
        exe::function_A67AF0(value, kText_s);
        exe::function_A679F0(value, unmatched2);
        return 3;
    }
    exe::function_A67AF0(value, kText_s_s);
    exe::function_A679F0(value, unmatched2);
    return 3;
}

// A64780
s32 function_A64780(s32 value) {
    auto* result = exe::function_A68480(value, 4);
    *result = 0;
    exe::function_A67C40(value, -10000, kText_FILE);
    exe::function_A67F70(value, -2);
    const s32 result2 = exe::function_C0031A();
    *result = result2;
    if (result2 != 0) return 1;
    auto* unmatched = exe::unmatched();
    const s32 unmatched2 = *unmatched;
    exe::function_A679C0(value);
    exe::function_BFFA8A(unmatched2);
    exe::function_A67AF0(value, kText_s);
    exe::function_A679F0(value, unmatched2);
    return 3;
}

// A64840
s32 g_iofile(s32 extra, s32 arg1, s32 arg2) {
    if (exe::function_A675A0(extra, 1) > 0) {
        const s32 result = exe::function_A67810(extra, 1, 0);
        if (result == 0) {
            auto* checkudata = exe::luaL_checkudata(extra, 1, kText_FILE);
            if (*checkudata == 0) exe::function_A698B0(extra, kText_attempt_to_use_a_closed_file);
            exe::function_A67570(extra, 1);
        }
        else {
            auto* result2 = exe::function_A68480(extra, 4);
            *result2 = 0;
            exe::function_A67C40(extra, -10000, kText_FILE);
            exe::function_A67F70(extra, -2);
            const s32 fopen = exe::fopen(result, arg2);
            *result2 = fopen;
            if (fopen == 0) exe::fileerror(extra, 1, result);
        }
        exe::function_A67F00(extra, -10001, arg1);
    }
    exe::function_A67CD0(extra, -10001, arg1);
    return 1;
}

// A64920
s32 function_A64920(s32 value) {
    return exe::g_iofile(value, 1, s32(game::exe::var::rdata::rdata_D579B8));
}

// A64930
s32 function_A64930(s32 value) {
    return exe::g_iofile(value, 2, s32(game::exe::var::rdata::rdata_CE3A2C));
}

// A64940
s32 read_number(s32 value, s32 arg1) {
    if (exe::function_C030B6(value, kText_lf) != 1) return 0;
    double local{};
    const double local2 = local;
    exe::function_A679D0(arg1, lowWord(local2), highWord(local2));
    return 1;
}

// A649C0
// to polish: 3 places without a name
bool read_line(s32 extra, s32 arg1) {
    s32 local[131]{};
    exe::luaL_buffinit(arg1, local);
    auto* prepbuffer = exe::luaL_prepbuffer(local);
    Object_1* object{};
    while (exe::function_BFE12F(prepbuffer, 512, extra) != 0) {
        auto* object2 = advance(prepbuffer, 1);
        auto* object3 = prepbuffer;
        for (;;) {
            object = advance(object3, 1);
            if (object3->field_0 == 0) break;
            object3 = object;
        }
        const s32 value = s32(std::strlen(as<char>(prepbuffer)));
        if (object != object2 && at<u8>(prepbuffer, value + -1) == 10) {
            *local = *local + value - 1;
            exe::luaL_pushresult(local);
            return true;
        }
        *local += value;
        prepbuffer = exe::luaL_prepbuffer(local);
    }
    exe::luaL_pushresult(local);
    return exe::lua_objlen(arg1, -1) != 0;
}

// A64A90
s32 read_chars(u32 extra, s32 extra2, s32 arg1) {
    s32 local[131]{};
    exe::luaL_buffinit(arg1, local);
    u32 value = 512u;
    u32 value2{};
    for (;;) {
        const s32 prepbuffer = addressOf(exe::luaL_prepbuffer(local));
        value = value > extra ? extra : value;
        const u32 unmatched = exe::unmatched_BFB483(prepbuffer, 1, value, extra2);
        *local += s32(unmatched);
        value2 = extra - unmatched;
        if (extra == unmatched || unmatched != value) break;
        extra = value2;
    }
    exe::luaL_pushresult(local);
    if (value2 != 0u && exe::lua_objlen(arg1, -1) == 0) return 0;
    return 1;
}

// A64B10
s32 g_read(s32 extra, s32 extra2, s32 arg1) {
    s32 value = exe::function_A673D0(extra2) - 1;
    exe::function_C03238(extra);
    s32 line{};
    s32 value2{};
    if (value == 0) {
        line = exe::read_line(extra, extra2);
        value2 = arg1 + 1;
    }
    else {
        exe::function_A69950(extra2, kText_too_many_arguments);
        line = 1;
        value2 = arg1;
        do {
            --value;
            if (line == 0) break;
            if (exe::function_A675A0(extra2, value2) == 3) {
                const u32 result = exe::function_A677A0(extra2, value2);
                if (result == 0u) {
                    const s32 result2 = exe::function_BFC72E(extra);
                    exe::function_BFCC1B(result2, extra);
                    exe::function_A67A10(extra2, 0, 0);
                    line = result2 != -1;
                }
                else {
                    line = exe::read_chars(result, extra, extra2);
                }
            }
            else {
                Object_2* result3 = pointer<Object_2>(exe::function_A67810(extra2, value2, 0));
                if (!result3 || result3->field_0 != 42) exe::function_A6A290(extra2, value2, kText_invalid_option);
                const s32 value3 = s8(result3->field_1);
                const s32 value4 = value3 - 97;
                if (value3 == 97) {
                    exe::read_chars(-1, extra, extra2);
                    line = 1;
                }
                else {
                    const s32 value5 = value4 - 11;
                    if (value4 == 11) {
                        line = exe::read_line(extra, extra2);
                    }
                    else {
                        if (value5 != 2) return exe::function_A6A290(extra2, value2, kText_invalid_format);
                        line = exe::read_number(extra, extra2);
                    }
                }
            }
            ++value2;
        } while (value != 0);
    }
    const s32 result4 = exe::function_C0315D(extra);
    if (result4 == 0) {
        if (line == 0) {
            exe::function_A673E0(extra2, line - 2, result4);
            exe::function_A679C0(extra2);
        }
        return value2 - arg1;
    }
    auto* unmatched = exe::unmatched();
    const s32 unmatched2 = *unmatched;
    exe::function_A679C0(extra2);
    exe::function_BFFA8A(unmatched2);
    exe::function_A67AF0(extra2, kText_s);
    exe::function_A679F0(extra2, unmatched2);
    return 3;
}

// A64CC0
// to be polished: plain form, because: argument nobody takes at A64CE5
void enter_A64CC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = esi;
    word8 = edi;
    wordC = 1;
    edx = u32(-10001);
    esi = ecx;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67CD0, game::exe::fn::shared::fn_A64CC0 + 0x10);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::script::luaToUserDataCall, game::exe::fn::shared::fn_A64CC0 + 0x1A);
    edi = memory<u32>(eax);
    if (edi != 0) goto atA64CF4;
    eax = memory<u32>(game::exe::var::rdata::rdata_D57868);
    wordC = eax;
    word10 = game::exe::var::text::standard_s_file_is_closed;  // "standard %s file is closed"
    word14 = esi;
    enter(c, entry - 0x14, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_A64CC0 + 0x31);
atA64CF4:
    wordC = 1;
    eax = edi;
    enter(c, entry - 0xC, game::exe::fn::other::g_read, game::exe::fn::shared::fn_A64CC0 + 0x3D);  // g_read
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A64DE0
// to polish: block left with break
s32 g_write(s32 extra, s32 extra2, s32 arg1) {
    const s32 result = exe::function_A673D0(extra2);
    s32 value = result - 1;
    s32 local{};
    s32 value2{};
    if (result == 1) {
        value2 = 1;
    }
    else {
        value2 = 1;
        s32 result2{};
        s32 result3{};
        do {
            do {
                --value;
                if (exe::function_A675A0(extra2, extra) == 3) {
                    if (value2 == 0) {
                        value2 = 0;
                        break;
                    }
                    exe::lua_tonumber(extra2, extra);
                    if (exe::function_BF80FD(arg1, kText__14g) <= 0) {
                        value2 = 0;
                        break;
                    }
                }
                else {
                    result3 = exe::function_A6A4E0(extra2, extra, &local);
                    if (value2 == 0) {
                        value2 = 0;
                        break;
                    }
                    result2 = exe::function_BFB08B(result3, 1, local, arg1);
                    if (result2 != local) {
                        value2 = 0;
                        break;
                    }
                }
                value2 = 1;
            } while (false);
            ++extra;
        } while (value != 0);
    }
    auto* unmatched = exe::unmatched();
    const s32 unmatched2 = *unmatched;
    if (value2 != 0) {
        exe::function_A67BC0(extra2, 1);
        return 1;
    }
    exe::function_A679C0(extra2);
    exe::function_BFFA8A(unmatched2);
    exe::function_A67AF0(extra2, kText_s);
    exe::function_A679F0(extra2, unmatched2);
    return 3;
}

// A64ED0
// to be polished: plain form, because: argument nobody takes at A64EF5
void enter_A64ED0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = esi;
    word8 = edi;
    wordC = 2;
    edx = u32(-10001);
    edi = ecx;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67CD0, game::exe::fn::shared::fn_A64ED0 + 0x10);
    edx |= 0xFFFFFFFFu;
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::script::luaToUserDataCall, game::exe::fn::shared::fn_A64ED0 + 0x1A);
    esi = memory<u32>(eax);
    if (esi != 0) goto atA64F04;
    eax = memory<u32>(game::exe::var::rdata::rdata_D5786C);
    wordC = eax;
    word10 = game::exe::var::text::standard_s_file_is_closed;  // "standard %s file is closed"
    word14 = edi;
    enter(c, entry - 0x14, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_A64ED0 + 0x31);
atA64F04:
    wordC = esi;
    eax = 1;
    enter(c, entry - 0xC, game::exe::fn::other::g_write, game::exe::fn::shared::fn_A64ED0 + 0x3F);  // g_write
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A650D0
// to be polished: plain form, because: argument nobody takes at A650F6
void enter_A650D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    word10 = 2;
    edx = u32(-10001);
    edi = ecx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67CD0, game::exe::fn::shared::fn_A650D0 + 0x11);
    edx |= 0xFFFFFFFFu;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::script::luaToUserDataCall, game::exe::fn::shared::fn_A650D0 + 0x1B);
    esi = memory<u32>(eax);
    if (esi != 0) goto atA65105;
    eax = memory<u32>(game::exe::var::rdata::rdata_D5786C);
    word10 = eax;
    word14 = game::exe::var::text::standard_s_file_is_closed;  // "standard %s file is closed"
    word18 = edi;
    enter(c, entry - 0x18, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_A650D0 + 0x32);
atA65105:
    word10 = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BFCE0B, game::exe::fn::shared::fn_A650D0 + 0x3B);
    esi = eax;
    { const u32 old = esi, result = u32(0 - old); esi = result; carry = old != 0; }
    esi = carry ? 0xFFFFFFFFu : 0;
    esi += 1;
    enter(c, entry - 0xC, game::exe::fn::other::LIBCRT_unmatched_00bffb8b, game::exe::fn::shared::fn_A650D0 + 0x4C);  // LIBCRT_unmatched_00bffb8b
    { const u32 result = u32(esi); zero = result == 0; }
    ebx = memory<u32>(eax);
    ecx = edi;
    if (zero) goto atA65137;
    edx = 1;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67BC0, game::exe::fn::shared::fn_A650D0 + 0x5E);
    edi = wordC;
    esi = word8;
    eax = 1;
    ebx = word4;
    c.esp = entry + 4; return;
atA65137:
    enter(c, entry - 0xC, game::exe::fn::other::fn_A679C0, game::exe::fn::shared::fn_A650D0 + 0x6C);
    word10 = ebx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BFFA8A, game::exe::fn::shared::fn_A650D0 + 0x72);
    word14 = eax;
    word18 = game::exe::var::rdata::rdata_CEB484;
    word1C = edi;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_A67AF0, game::exe::fn::shared::fn_A650D0 + 0x7E);
    edx = ebx;
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A679F0, game::exe::fn::shared::fn_A650D0 + 0x8A);
    edi = wordC;
    esi = word8;
    eax = 3;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A652B0
s32 function_A652B0(s32 value) {
    exe::function_A698F0(value, kText_FILE);
    exe::function_A67570(value, -1);
    exe::function_A67E40(value, -2, kText_index);
    exe::function_A6AA00(value, 0, s32(game::exe::var::rdata::rdata_D57908));
    exe::function_A67D10(value, 2, 1);
    exe::function_A674C0(value, -10001);
    exe::function_A6AA00(value, kText_io, s32(game::exe::var::rdata::rdata_D578A8));
    const s32 result = exe::function_BFE3F8();
    auto* result2 = exe::function_A68480(value, 4);
    *result2 = 0;
    exe::function_A67C40(value, -10000, kText_FILE);
    exe::function_A67F70(value, -2);
    *result2 = result;
    exe::function_A67570(value, -1);
    exe::function_A67F00(value, -10001, 1);
    exe::function_A67E40(value, -2, kText_stdin);
    const s32 result3 = exe::function_BFE3F8();
    auto* result4 = exe::function_A68480(value, 4);
    *result4 = 0;
    exe::function_A67C40(value, -10000, kText_FILE);
    exe::function_A67F70(value, -2);
    *result4 = result3 + 32;
    exe::function_A67570(value, -1);
    exe::function_A67F00(value, -10001, 2);
    exe::function_A67E40(value, -2, kText_stdout);
    const s32 result5 = exe::function_BFE3F8();
    auto* result6 = exe::function_A68480(value, 4);
    *result6 = 0;
    exe::function_A67C40(value, -10000, kText_FILE);
    exe::function_A67F70(value, -2);
    *result6 = result5 + 64;
    exe::function_A67E40(value, -2, kText_stderr);
    exe::function_A67C40(value, -1, kText_popen);
    exe::function_A67D10(value, 0, 1);
    exe::function_A67B20(value, kFunction_io_pclose, 0);
    exe::function_A67E40(value, -2, kText_close);
    exe::function_A673E0(value, -2, exe::function_A68010(value, -2));
    exe::function_A67B20(value, kFunction_io_fclose, 0);
    exe::function_A67E40(value, -10001, kText_close);
    return 1;
}

// A654E0
s32 function_A654E0(s32 value) {
    auto* checkudata = exe::luaL_checkudata(value, 1, kText_FILE);
    if (*checkudata == 0) exe::function_A698B0(value, kText_attempt_to_use_a_closed_file);
    exe::function_A67570(value, 1);
    exe::function_A67BC0(value, 0);
    exe::function_A67B20(value, kFunction_io_readline, 2);
    return 1;
}

// A65530
s32 function_A65530(s32 value) {
    if (exe::function_A675A0(value, 1) <= 0) {
        exe::function_A67CD0(value, -10001, 1);
        auto* checkudata = exe::luaL_checkudata(value, 1, kText_FILE);
        if (*checkudata == 0) exe::function_A698B0(value, kText_attempt_to_use_a_closed_file);
        exe::function_A67570(value, 1);
        exe::function_A67BC0(value, 0);
        exe::function_A67B20(value, kFunction_io_readline, 2);
        return 1;
    }
    const s32 result = exe::function_A6A4E0(value, 1, 0);
    auto* result2 = exe::function_A68480(value, 4);
    *result2 = 0;
    exe::function_A67C40(value, -10000, kText_FILE);
    exe::function_A67F70(value, -2);
    const s32 fopen = exe::fopen(result, s32(game::exe::var::rdata::rdata_D579B8));
    *result2 = fopen;
    if (fopen == 0) exe::fileerror(value, 1, result);
    exe::function_A67570(value, exe::function_A673D0(value));
    exe::function_A67BC0(value, 1);
    exe::function_A67B20(value, kFunction_io_readline, 2);
    return 1;
}

// A65B00
void auxsort(s32 value, s32 extra, s32 arg1) {
    s32 lessthan{};
    s32 lessthan2{};
    while (extra < arg1) {
        exe::function_A67CD0(value, 1, extra);
        exe::function_A67CD0(value, 1, arg1);
        s32 lessthan3{};
        if (exe::function_A675A0(value, 2) == 0) {
            lessthan3 = exe::lua_lessthan(value, -1, -2);
        }
        else {
            exe::function_A67570(value, 2);
            exe::function_A67570(value, -2);
            exe::function_A67570(value, -4);
            exe::function_A68090(value, 2, 1);
            lessthan3 = exe::function_A677E0(value, -1);
            exe::function_A673E0(value, -2, lessthan3);
        }
        if (lessthan3 == 0) {
            exe::function_A673E0(value, -3, lessthan3);
        }
        else {
            exe::function_A67F00(value, 1, extra);
            exe::function_A67F00(value, 1, arg1);
        }
        const s32 value2 = arg1 - extra;
        if (value2 == 1) break;
        const s32 value3 = extra + arg1;
        const s32 value4 = value3 - (value3 >> 31) >> 1;
        exe::function_A67CD0(value, 1, value4);
        exe::function_A67CD0(value, 1, extra);
        s32 lessthan4{};
        if (exe::function_A675A0(value, 2) == 0) {
            lessthan4 = exe::lua_lessthan(value, -2, -1);
        }
        else {
            exe::function_A67570(value, 2);
            exe::function_A67570(value, -3);
            exe::function_A67570(value, -3);
            exe::function_A68090(value, 2, 1);
            lessthan4 = exe::function_A677E0(value, -1);
            exe::function_A673E0(value, -2, lessthan4);
        }
        if (lessthan4 == 0) {
            exe::function_A673E0(value, -2, lessthan4);
            exe::function_A67CD0(value, 1, arg1);
            s32 lessthan5{};
            if (exe::function_A675A0(value, 2) == 0) {
                lessthan5 = exe::lua_lessthan(value, -1, -2);
            }
            else {
                exe::function_A67570(value, 2);
                exe::function_A67570(value, -2);
                exe::function_A67570(value, -4);
                exe::function_A68090(value, 2, 1);
                lessthan5 = exe::function_A677E0(value, -1);
                exe::function_A673E0(value, -2, lessthan5);
            }
            if (lessthan5 == 0) {
                exe::function_A673E0(value, -3, lessthan5);
            }
            else {
                exe::function_A67F00(value, 1, value4);
                exe::function_A67F00(value, 1, arg1);
            }
        }
        else {
            exe::function_A67F00(value, 1, value4);
            exe::function_A67F00(value, 1, extra);
        }
        if (value2 == 2) break;
        exe::function_A67CD0(value, 1, value4);
        exe::function_A67570(value, -1);
        const s32 value5 = arg1 - 1;
        exe::function_A67CD0(value, 1, value5);
        exe::function_A67F00(value, 1, value4);
        exe::function_A67F00(value, 1, value5);
        s32 value6 = arg1 - 1;
        s32 value7 = extra;
        s32 value8 = value6;
        for (;;) {
            ++value7;
            exe::function_A67CD0(value, 1, value7);
            if (exe::function_A675A0(value, 2) == 0) {
                lessthan = exe::lua_lessthan(value, -1, -2);
            }
            else {
                exe::function_A67570(value, 2);
                exe::function_A67570(value, -2);
                exe::function_A67570(value, -4);
                exe::function_A68090(value, 2, 1);
                lessthan = exe::function_A677E0(value, -1);
                exe::function_A673E0(value, -2, lessthan);
                value8 = value6;
            }
            if (lessthan == 0) {
                value6 = value8;
                for (;;) {
                    --value6;
                    exe::function_A67CD0(value, 1, value6);
                    if (exe::function_A675A0(value, 2) == 0) {
                        lessthan2 = exe::lua_lessthan(value, -3, -1);
                    }
                    else {
                        exe::function_A67570(value, 2);
                        exe::function_A67570(value, -4);
                        exe::function_A67570(value, -3);
                        exe::function_A68090(value, 2, 1);
                        lessthan2 = exe::function_A677E0(value, -1);
                        exe::function_A673E0(value, -2, lessthan2);
                    }
                    if (lessthan2 == 0) break;
                    if (value6 < extra) lessthan2 = exe::function_A698B0(value, kText_invalid_order_function_for_sorting);
                    exe::function_A673E0(value, -2, lessthan2);
                }
                if (value6 < value7) break;
                exe::function_A67F00(value, 1, value7);
                exe::function_A67F00(value, 1, value6);
                value8 = value6;
            }
            else {
                if (value7 > arg1) lessthan = exe::function_A698B0(value, kText_invalid_order_function_for_sorting);
                exe::function_A673E0(value, -2, lessthan);
            }
        }
        exe::function_A673E0(value, -4, lessthan2);
        const s32 value9 = arg1 - 1;
        exe::function_A67CD0(value, 1, value9);
        exe::function_A67CD0(value, 1, value7);
        exe::function_A67F00(value, 1, value9);
        exe::function_A67F00(value, 1, value7);
        s32 value10{};
        s32 value11{};
        if (value7 - extra >= arg1 - value7) {
            value11 = value7 + 1;
            const s32 value12 = value11 - 2;
            value10 = arg1;
            arg1 = value12;
        }
        else {
            value10 = value7 - 1;
            const s32 value13 = value10 + 2;
            value11 = extra;
            extra = value13;
        }
        exe::auxsort(value, value11, value10);
    }
}

// A66010
s32 function_A66010(s32 value) {
    exe::function_A6AA00(value, kText_table, s32(game::exe::var::rdata::rdata_D57A80));
    return 1;
}

// A66030
s32 function_A66030(s32 value) {
    const s32 result = exe::function_A673D0(value);
    exe::function_A67C40(value, -10002, kText_tostring);
    for (s32 i = 1; i <= result; ++i) {
        exe::function_A67570(value, -1);
        exe::function_A67570(value, i);
        exe::function_A68090(value, 1, 1);
        const s32 result2 = exe::function_A67810(value, -1, 0);
        if (result2 == 0) return exe::function_A698B0(value, kText_tostring_must_return_a_string_to_print);
        if (i > 1) exe::function_BFE2B6(s32(game::exe::var::rdata::rdata_D57D9C), exe::function_BFE3F8() + 32);
        exe::function_A673E0(value, -2, exe::function_BFE2B6(result2, exe::function_BFE3F8() + 32));
    }
    exe::function_BFE2B6(s32(game::exe::var::rdata::rdata_CE4390), exe::function_BFE3F8() + 32);
    return 0;
}

// A66350
// to be polished: plain form, because: argument nobody takes at A663D4
void enter_A66350(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, negative = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78);
    word4 = ebp;
    ebp = (entry - 4);
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x68, game::exe::fn::other::fn_A675A0, game::exe::fn::other::getfunc + 0x12);
    { const u32 left = eax, right = 6, result = u32(left - right); zero = result == 0; }
    edx = 1;
    ecx = esi;
    if (!zero) goto atA66377;
    enter(c, entry - 0x68, game::exe::fn::other::fn_A67570, game::exe::fn::other::getfunc + 0x23);
    ebp = word4;
    c.esp = entry + 4; return;
atA66377:
    word6C = edi;
    word70 = 1;
    enter(c, entry - 0x70, game::exe::fn::other::luaL_optinteger, game::exe::fn::other::getfunc + 0x2F);  // luaL_optinteger
    edi = eax;
    if (s32(edi) >= 0) goto atA66396;
    word70 = game::exe::var::text::level_must_be_non_negative;  // "level must be non-negative"
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::other::fn_A6A290, game::exe::fn::other::getfunc + 0x46);
atA66396:
    eax = entry - 0x68;
    word70 = eax;
    edx = edi;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::other::fn_A6AB10, game::exe::fn::other::getfunc + 0x53);
    if (eax != 0) goto atA663B6;
    word70 = game::exe::var::text::invalid_level;  // "invalid level"
    edx = eax + 1;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::other::fn_A6A290, game::exe::fn::other::getfunc + 0x66);
atA663B6:
    ecx = entry - 0x68;
    word70 = ecx;
    edx = game::exe::var::rdata::rdata_D57E20;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::other::fn_A6B840, game::exe::fn::other::getfunc + 0x76);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x6C, game::exe::fn::other::fn_A675A0, game::exe::fn::other::getfunc + 0x80);
    if (eax != 0) goto atA663E3;
    word70 = edi;
    word74 = game::exe::var::text::no_function_environment_for_tail_call_at;  // "no function environment for tail call at level %d"
    word78 = esi;
    enter(c, entry - 0x78, game::exe::fn::other::fn_A698B0, game::exe::fn::other::getfunc + 0x90);
atA663E3:
    edi = word6C;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A66850
s32 function_A66850(s32 value) {
    if (exe::luaL_loadfile(value, exe::function_A6A540(value, 1, 0, 0)) == 0) return 1;
    exe::function_A679C0(value);
    exe::lua_insert(value, -2);
    return 2;
}

// A66DA0
s32 function_A66DA0(s32 extra, s32 extra2, s32 extra3) {
    if (exe::lua_checkstack(extra2, extra) == 0) exe::function_A698B0(extra3, kText_too_many_arguments_to_resume);
    s32 status = exe::lua_status(extra2);
    if (status == 0) {
        status = exe::function_A673D0(extra2);
        if (status == 0) {
            exe::function_A67A10(extra3, kText_cannot_resume_dead_coroutine, 28);
            return -1;
        }
    }
    exe::function_A67340(extra3, extra2, status, extra);
    const s32 result = exe::function_A69670(extra2, extra);
    if (result != 0 && result != 1) {
        exe::function_A67340(extra2, extra3, result, 1);
        return -1;
    }
    const s32 result2 = exe::function_A673D0(extra2);
    s32 checkstack = exe::lua_checkstack(extra3, result2);
    if (checkstack == 0) checkstack = exe::function_A698B0(extra3, kText_too_many_results_to_resume);
    exe::function_A67340(extra2, extra3, checkstack, result2);
    return result2;
}

// A68670
// to polish: 3 places without a name
void stack_init(Object_3* object, s32 extra) {
    auto* result = exe::luaM_realloc(extra, 0, 192);
    object->field_28.address = addressOf(result);
    object->field_14.address = addressOf(result);
    object->field_30 = 8;
    object->field_24 = addressOf(advance(result, 168));
    auto* result2 = as<Object_5>(exe::luaM_realloc(extra, 0, 720));
    object->field_8.address = addressOf(result2);
    object->field_20.address = addressOf(result2);
    object->field_1C = addressOf(advance(result2, 624));
    object->field_2C = 45;
    object->field_14->field_4.address = addressOf(result2);
    object->field_8->field_8 = 0;
    object->field_8.address = addressOf(advance(object->field_8.get(), 16));
    object->field_14->field_0.address = object->field_8.address;
    auto* child_14 = object->field_14.get();
    object->field_C.address = child_14->field_0.address;
    child_14->field_8.address = addressOf(&object->field_8->field_140);
}

// ---- functions whose arguments come in registers
void enter_A64840(Cpu& c) { enterPrivate(c, 2, [&] { return g_iofile(incoming<s32>(c.eax), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_A649C0(Cpu& c) { enterPrivate(c, 1, [&] { return read_line(incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_A64A90(Cpu& c) { enterPrivate(c, 1, [&] { return read_chars(incoming<u32>(c.eax), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }
void enter_A64B10(Cpu& c) { enterPrivate(c, 1, [&] { return g_read(incoming<s32>(c.eax), incoming<s32>(c.esi), incomingArgument<s32>(c, 0)); }); }
void enter_A64DE0(Cpu& c) { enterPrivate(c, 1, [&] { return g_write(incoming<s32>(c.eax), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_A66DA0(Cpu& c) { enterPrivate(c, 0, [&] { return function_A66DA0(incoming<s32>(c.eax), incoming<s32>(c.esi), incoming<s32>(c.edi)); }); }
void enter_A68670(Cpu& c) { enterPrivate(c, 0, [&] { return stack_init(incoming<Object_3*>(c.esi), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_A64270), "lanec_shared", "function_A64270", GAME_MEMBER(function_A64270)},
    {s32(game::exe::fn::shared::fn_A644B0), "lanec_shared", "sub_A644B0", enter_A644B0},
    {EXE_ROW(fn::shared::function_A645C0), "lanec_shared", "function_A645C0", GAME_MEMBER(function_A645C0)},
    {EXE_ROW(fn::shared::function_A64780), "lanec_shared", "function_A64780", GAME_MEMBER(function_A64780)},
    {s32(game::exe::fn::other::g_iofile), "lanec_shared", "g_iofile", enter_A64840},
    {EXE_ROW(fn::shared::function_A64920), "lanec_shared", "function_A64920", GAME_MEMBER(function_A64920)},
    {EXE_ROW(fn::shared::function_A64930), "lanec_shared", "function_A64930", GAME_MEMBER(function_A64930)},
    {EXE_ROW(fn::other::read_number), "lanec_shared", "read_number", GAME_MEMBER(read_number)},
    {s32(game::exe::fn::other::read_line), "lanec_shared", "read_line", enter_A649C0},
    {s32(game::exe::fn::other::read_chars), "lanec_shared", "read_chars", enter_A64A90},
    {s32(game::exe::fn::other::g_read), "lanec_shared", "g_read", enter_A64B10},
    {s32(game::exe::fn::shared::fn_A64CC0), "lanec_shared", "sub_A64CC0", enter_A64CC0},
    {s32(game::exe::fn::other::g_write), "lanec_shared", "g_write", enter_A64DE0},
    {s32(game::exe::fn::shared::fn_A64ED0), "lanec_shared", "sub_A64ED0", enter_A64ED0},
    {s32(game::exe::fn::shared::fn_A650D0), "lanec_shared", "sub_A650D0", enter_A650D0},
    {EXE_ROW(fn::shared::function_A652B0), "lanec_shared", "function_A652B0", GAME_MEMBER(function_A652B0)},
    {EXE_ROW(fn::shared::function_A654E0), "lanec_shared", "function_A654E0", GAME_MEMBER(function_A654E0)},
    {EXE_ROW(fn::shared::function_A65530), "lanec_shared", "function_A65530", GAME_MEMBER(function_A65530)},
    {EXE_ROW(fn::other::auxsort), "lanec_shared", "auxsort", GAME_REGISTERS(auxsort)},
    {EXE_ROW(fn::shared::function_A66010), "lanec_shared", "function_A66010", GAME_MEMBER(function_A66010)},
    {EXE_ROW(fn::shared::function_A66030), "lanec_shared", "function_A66030", GAME_MEMBER(function_A66030)},
    {s32(game::exe::fn::other::getfunc), "lanec_shared", "getfunc", enter_A66350},
    {EXE_ROW(fn::shared::function_A66850), "lanec_shared", "function_A66850", GAME_MEMBER(function_A66850)},
    {s32(game::exe::fn::script::fn_A66DA0), "lanec_shared", "function_A66DA0", enter_A66DA0},
    {s32(game::exe::fn::app::stack_init), "lanec_shared", "stack_init", enter_A68670},
};
extern "C" const x32::Fn k3a_00A64940 = GAME_MEMBER(read_number); extern "C" void k3_00A64940(x32::Cpu& c) { k3a_00A64940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A65B00 = GAME_REGISTERS(auxsort); extern "C" void k3_00A65B00(x32::Cpu& c) { k3a_00A65B00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
