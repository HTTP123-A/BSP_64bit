// xsharedbedb60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbedb60e_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedbedb60e {
namespace {
// BEDB60
void FrameClock_DisableFixedCounter(FrameClock* self) {
    self->fixedCounter = 0;
}

// BEDFA0
void FrameClockBase_DestroyThunk(FrameClockBase* self) {
    exe::FrameClockBase_Destroy(self);
}

// BEE060
void* FrameClock_GetPrevious(FrameClock* self) {
    return &self->previous;
}

// BEE110
FrameClock* FrameClock_ScalarDelete(FrameClock* self, u32 arg1) {
    self->accumulated = kTable_FrameClock;
    exe::FrameClockBase_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// C2F3E0
void function_C2F3E0(s32 extra) {
    u32 local[66]{};
    const s32 result = call<s32>(imported(kImport_GetModuleFileNameA), 0, {0, local, 261});
    if (result != 0 && result != 261) {
        auto* strrchr = exe::strrchr(local, local, 92);
        if (strrchr) {
            *strrchr = 0;
            exe::function_A6A820(extra, exe::function_A67810(extra, -1, 0), s32(game::exe::var::rdata::rdata_D76310), local);
            exe::function_A67430(extra, -2);
            return;
        }
    }
    exe::function_A698B0(extra, kText_unable_to_get_ModuleFileName);
}

// C2F470
void function_C2F470(s32 extra) {
    const s32 result = call<s32>(imported(kImport_GetLastError), 0);
    u32 local[32]{};
    if (call<s32>(imported(kImport_FormatMessageA), 0, {4608, 0, result, 0, local, 128, 0}) == 0) {
        exe::function_A67AF0(extra, kText_system_error_d);
        return;
    }
    exe::function_A67A50(extra, local);
}

// C2F520
s32* function_C2F520(s32 extra) {
    exe::function_A67AF0(extra, kText_s_s);
    exe::function_A67C20(extra, -10000);
    const s32 result = exe::function_A675A0(extra, -1);
    if (result != 0) {
        auto* index2adr = exe::index2adr(extra, -1);
        const s32 value_8 = index2adr->field_8;
        const s32 value = value_8 - 2;
        if (value_8 == 2) return index2adr->field_0.get();
        if (value == 5) return index2adr->field_0.get() + 6;
        return nullptr;
    }
    exe::function_A673E0(extra, -2, result);
    auto* result2 = exe::function_A68480(extra, 4);
    *result2 = 0;
    exe::function_A67C40(extra, -10000, kText_LOADLIB);
    exe::function_A67F70(extra, -2);
    exe::function_A67AF0(extra, kText_s_s);
    exe::function_A67570(extra, -2);
    exe::function_A67E10(extra, -10000);
    return result2;
}

// C2F5D0
s32 function_C2F5D0(s32 value) {
    auto* checkudata = exe::luaL_checkudata(value, 1, kText_LOADLIB);
    const s32 checkudata2 = *checkudata;
    if (checkudata2 != 0) call(imported(kImport_FreeLibrary), 0, {checkudata2});
    *checkudata = 0;
    return 0;
}

// C2F600
// to be polished: plain form, because: plain form asked for
void enter_C2F600(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    wordC = esi;
    word10 = edi;
    edi = ecx;
    ebx = eax;
    esi = edi;
    enter(c, entry - 0x10, game::exe::fn::shared::fn_C2F520, game::exe::fn::shared::fn_C2F600 + 0x11);
    esi = eax;
    if (memory<u32>(esi) != 0) goto atC2F63A;
    word14 = ebx;
    enter(c, entry - 0x14, memory<u32>(game::exe::var::import::kernel32_LoadLibraryA), game::exe::fn::shared::fn_C2F600 + 0x1F);
    ebx = eax;
    if (ebx != 0) goto atC2F62A;
    enter(c, entry - 0x10, game::exe::fn::shared::fn_C2F470, game::exe::fn::shared::fn_C2F600 + 0x2A);
atC2F62A:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u32>(esi) = ebx;
    if (!zero) goto atC2F63A;
    edi = word10;
    esi = wordC;
    eax = ebx + 1;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atC2F63A:
    eax = arg1;
    esi = memory<u32>(esi);
    word14 = eax;
    word18 = esi;
    enter(c, entry - 0x18, memory<u32>(game::exe::var::import::kernel32_GetProcAddress), game::exe::fn::shared::fn_C2F600 + 0x47);
    if (eax != 0) goto atC2F65C;
    enter(c, entry - 0x10, game::exe::fn::shared::fn_C2F470, game::exe::fn::shared::fn_C2F600 + 0x50);
    edi = word10;
    esi = wordC;
    eax = 2;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atC2F65C:
    word14 = 0;
    edx = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::fn_A67B20, game::exe::fn::shared::fn_C2F600 + 0x67);
    edi = word10;
    esi = wordC;
    eax = 0;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// C2F670
s32 function_C2F670(s32 value) {
    const s32 result = exe::function_A6A4E0(value, 1, 0);
    const s32 result2 = exe::function_C2F600(value, result, exe::function_A6A4E0(value, 2, 0));
    if (result2 == 0) return result2 + 1;
    exe::function_A679C0(value);
    exe::lua_insert(value, -2);
    const s32 value2 = result2 == 1 ? kText_open : kText_init;
    exe::function_A67A50(value, value2);
    return 3;
}

// C2F710
Object_4* function_C2F710(Object_4* object, s32 arg1) {
    while (object->field_0 == 59) object = advance(object, 1);
    if (object->field_0 == 0) return nullptr;
    auto* strchr = exe::strchr(object, 59);
    if (!strchr) strchr = advance(object, s32(std::strlen(as<char>(object))));
    exe::function_A67A10(arg1, object, s32(addressOf(strchr) - addressOf(object)));
    return strchr;
}

// C2F780
void* function_C2F780(s32 extra, s32 extra2, s32 arg1) {
    void* result = pointer<void>(exe::function_A6A820(extra2, arg1, s32(game::exe::var::strings::dot), s32(game::exe::var::rdata::rdata_CE7894)));
    exe::function_A67C40(extra2, -10001, extra);
    Object_4* result2 = pointer<Object_4>(exe::function_A67810(extra2, -1, 0));
    if (!result2) exe::function_A698B0(extra2, kText_package_s_must_be_a_string);
    exe::function_A67A50(extra2, s32(game::exe::var::strings::empty));
    auto* result3 = exe::function_C2F710(result2, extra2);
    while (result3) {
        void* result4 = pointer<void>(exe::function_A6A820(extra2, exe::function_A67810(extra2, -1, 0), s32(game::exe::var::rdata::rdata_D5809C), result));
        const s32 fopen = exe::fopen(result4, s32(game::exe::var::rdata::rdata_D579B8));
        if (fopen != 0) {
            exe::function_BF8081(fopen);
            return result4;
        }
        exe::function_A673E0(extra2, fopen - 3, fopen);
        exe::function_A6BF60(extra2, kText_no_file_s);
        exe::function_A683D0(extra2, 2);
        result3 = exe::function_C2F710(result3, extra2);
    }
    return nullptr;
}

// ---- functions whose arguments come in registers
void enter_C2F3E0(Cpu& c) { enterPrivate(c, 0, [&] { return function_C2F3E0(incoming<s32>(c.esi)); }); }
void enter_C2F470(Cpu& c) { enterPrivate(c, 0, [&] { return function_C2F470(incoming<s32>(c.edi)); }); }
void enter_C2F520(Cpu& c) { enterPrivate(c, 0, [&] { return function_C2F520(incoming<s32>(c.esi)); }); }
void enter_C2F710(Cpu& c) { enterPrivate(c, 1, [&] { return function_C2F710(incoming<Object_4*>(c.eax), incomingArgument<s32>(c, 0)); }); }
void enter_C2F780(Cpu& c) { enterPrivate(c, 1, [&] { return function_C2F780(incoming<s32>(c.eax), incoming<s32>(c.esi), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::FrameClock_DisableFixedCounter), "auto_mixed", "FrameClock_DisableFixedCounter", GAME_MEMBER(FrameClock_DisableFixedCounter)},
    {EXE_ROW(fn::mixed::FrameClockBase_DestroyThunk), "auto_mixed", "FrameClockBase_DestroyThunk", GAME_MEMBER(FrameClockBase_DestroyThunk)},
    {EXE_ROW(fn::mixed::FrameClock_GetPrevious), "auto_mixed", "FrameClock_GetPrevious", GAME_MEMBER(FrameClock_GetPrevious)},
    {EXE_ROW(fn::mixed::FrameClock_ScalarDelete), "auto_mixed", "FrameClock_ScalarDelete", GAME_MEMBER(FrameClock_ScalarDelete)},
    {s32(game::exe::fn::shared::fn_C2F3E0), "auto_mixed", "function_C2F3E0", enter_C2F3E0},
    {s32(game::exe::fn::shared::fn_C2F470), "auto_mixed", "function_C2F470", enter_C2F470},
    {s32(game::exe::fn::shared::fn_C2F520), "auto_mixed", "function_C2F520", enter_C2F520},
    {EXE_ROW(fn::shared::fn_C2F5D0), "auto_mixed", "function_C2F5D0", GAME_MEMBER(function_C2F5D0)},
    {s32(game::exe::fn::shared::fn_C2F600), "auto_mixed", "sub_C2F600", enter_C2F600},
    {EXE_ROW(fn::mixed::function_C2F670), "auto_mixed", "function_C2F670", GAME_MEMBER(function_C2F670)},
    {s32(game::exe::fn::shared::fn_C2F710), "auto_mixed", "function_C2F710", enter_C2F710},
    {s32(game::exe::fn::shared::fn_C2F780), "auto_mixed", "function_C2F780", enter_C2F780},
};
const bool installed = install(rows);
}  // namespace
}
