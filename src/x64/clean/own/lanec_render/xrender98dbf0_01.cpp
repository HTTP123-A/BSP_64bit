// xrender98dbf0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrender98dbf0_calls.h"
#include "../auto/plain_support.h"

namespace game::xrender98dbf0 {
namespace {
// 98DBF0
s32 StdCodecvt_Slot2ReturnOne() {
    return 1;
}

// 98DC00
s32 StdCodecvt_Slot3ReturnOne() {
    return 1;
}

// 98DC10
Facet_locale_std* function_98DC10(Facet_locale_std* self, u32 arg1) {
    self->field_0 = kTable_facet_locale_std;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 98DC60
Facet_locale_std* function_98DC60(Facet_locale_std* self, u32 arg1) {
    self->field_0 = kTable_facet_locale_std;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 98E170
Vtable_D1D210* function_98E170(Vtable_D1D210* self, u32 arg1) {
    self->field_0 = kTable_SystemOptions;
    exe::function_BF5EC3(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 98E490
Object_4* function_98E490(Object_3* self, Object_3* object, Object_4* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 98E570
s32 StdBasicStreambuf_Pbackfail(u32) {
    return -1;
}

// 98E580
s32 function_98E580() {
    return 0;
}

// 98E590
s32 function_98E590() {
    return -1;
}

// 98E5C0
StdBasicStreambuf* StdBasicStreambuf_Setbuf(StdBasicStreambuf* self, u32, u32) {
    return self;
}

// 98E5D0
s32 StdBasicStreambuf_Sync() {
    return 0;
}

// 98E5E0
void StdBasicStreambuf_Imbue(u32) {

}

// 98F2F0
void function_98F2F0(Object_6* self, s32 i, Object_7* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 98F890
// to polish: 4 places without a name
void function_98F890(Object_8* object, Object_8* object2, s32 arg3) {
    if (object != object2) {
        Object_9* object3 = pointer<Object_9>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 98F940
Object_11* function_98F940(Vtable_D1D46C* self) {
    if (self->field_24 < 16u) return &self->field_10;
    return self->field_10.field_0.get();
}

// 990A20
Vtable_D1D474* function_990A20(Vtable_D1D474* self, u32 arg1) {
    self->field_0 = kTable_vtable_D1D46C;
    if (self->field_24 >= 16u) exe::free(self->field_10);
    self->field_24 = 15u;
    self->field_20 = 0;
    part<u8>(self->field_10, 0) = 0;
    exe::AllocatorExceptionBase_Cleanup(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 991750
s32 StdCodecvt_DoInNoConv(u32, s32 arg2, u32, s32* to, s32 arg5, u32, s32* to2) {
    *to = arg2;
    *to2 = arg5;
    return 3;
}

// 9917C0
StdCodecvt* StdCodecvt_ScalarDeletingDtor(StdCodecvt* self, u32 arg1) {
    self->field_0 = kTable_facet_locale_std;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 993610
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_993610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    edx = arg3;
    wordC = ebx;
    ebx = arg1;
    word10 = esi;
    esi = arg2;
    word14 = edi;
    edi = arg3;
    setLow(eax, 0);
    part<u8>(word4, 0) = u8(u8(eax));
    ecx = word4;
    part<u8>(word8, 0) = u8(u8(eax));
    eax = word8;
    word18 = eax;
    word1C = ecx;
    word20 = edx;
    word24 = edi;
    word28 = esi;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::network::fn_9930A0, game::exe::fn::shared::fn_993610 + 0x33);
    esi -= ebx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax + eax * 4;
    eax = eax << 4;
    ecx = eax;
    eax = edi;
    edi = word14;
    esi = word10;
    eax -= ecx;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// 9940F0
void XLiveSystemBase_Nop_Slot78() {

}

// 994500
bool function_994500(u32) {
    return true;
}

// 994B10
// to polish: block left with break
u8 DownloadManager_EnumerateContent(DownloadManager* self) {
    const bool hasSelectedUser = exe::XenonSystemManager_HasSelectedUser(g_F8ABE8);
    if (!hasSelectedUser) return hasSelectedUser;
    auto* p = &self->field_838;
    self->field_840 = 0;
    *p = 0u;
    self->field_83C = 0u;
    struct { Object_16 part; u8 rest[508]; } local_{};
    Object_16& local = local_.part;
    local.field_2C = 0;
    std::memset(&local.field_3C, 0, 52u);
    local.field_38 = 1;
    local.field_3C = 2;
    local.field_40 = 0;
    const s32 result = exe::function_A4D4AC(64, &local.field_38, &local.field_2C, &local.field_C);
    bool yes = result < 0;
    if (result > 0) yes = s32(u16(result) | 0x80070000u) < 0;
    u32 value{};
    if (!yes) {
        const s32 value_C = local.field_C;
        auto* object = as<Object_15>(self->items_38);
        *p = 0u;
        if (exe::function_A4D3F8(value_C, object, 2048, p, 0) == -0x7FF8FFEE) *p = 0u;
        if (self->field_83C >= *p) self->field_83C = 0u;
        exe::function_A4D4A6(local.field_C);
        const u32 p2 = *p;
        local.field_10 = 0u;
        if (p2 != 0u) {
            local.field_8.address = addressOf(object);
            value = 0u;
            s32 length2{};
            s32 value2{};
            s32 packages2c{};
            s32 value3{};
            SizedStoragePool* singleton{};
            bool leave{};
            char* characters{};
            for (;;) {
                do {
                    local.field_0 = 0u;
                    local.field_14.length = 0;
                    local.field_14.characters.address = 0;
                    local.field_1C = 0;
                    local.field_20 = 0;
                    local.field_24 = 0;
                    local.field_25 = 0;
                    local.field_26 = 0;
                    local.field_27 = 0;
                    local.field_28 = -1;
                    if (exe::function_A4D4B2(0, object, 0, &local) == -0x7FF8FF86 && local.field_0 <= 256u) {
                        local.field_70 = 0;
                        exe::function_A4D4B2(0, object, &local.field_70, &local);
                        exe::NativeString_ConstructFromWideLowBytes(&local.field_30, &local.field_70);
                        length2 = local.field_30.length;
                        exe::NativeString_Resize(&local.field_14, length2, 1);
                        characters = local.field_30.characters.get();
                        if (length2 != 0) std::memcpy(local.field_14.characters.get(), characters, u32(local.field_14.length));
                        if (characters) {
                            singleton = exe::SizedStoragePool_GetSingleton(0);
                            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                        }
                        packages2c = self->packages2c;
                        local.field_4 = -1;
                        if (packages2c > 0) {
                            value3 = 0;
                            value2 = 0;
                            leave = false;
                            do {
                                if (local.field_4 != -1) {
                                    leave = true;
                                    break;
                                }
                                if (exe::NativeString_MatchesAtOffset(self->directories20 + value3, &local.field_14, 0)) local.field_4 = value2;
                                ++value2;
                                value3 += 24;
                            } while (value2 < self->packages2c);
                            if (leave) break;
                            if (local.field_4 != -1) break;
                        }
                        value = (value & 0xFFFFFFu) | 0x1000000u;
                        exe::NativeStringVector_Append(game::exe::var::data::data_F88A24, &local.field_14);
                    }
                } while (false);
                exe::ContentPackageRecord_Destruct(&local.field_14);
                const u32 value4 = local.field_10 + 1;
                object = advance(local.field_8.get(), 32);
                const u32 value_838 = self->field_838;
                local.field_10 = value4;
                local.field_8.address = addressOf(object);
                if (value4 >= value_838) return u8(value >> 24);
            }
        }
    }
    value = 0u;
    return u8(value >> 24);
}

// 994E90
bool function_994E90(u32) {
    return false;
}

// 994EA0
bool function_994EA0() {
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::StdCodecvt_Slot2ReturnOne), "lanec_render", "StdCodecvt_Slot2ReturnOne", GAME_STDCALL(StdCodecvt_Slot2ReturnOne)},
    {EXE_ROW(fn::render::StdCodecvt_Slot3ReturnOne), "lanec_render", "StdCodecvt_Slot3ReturnOne", GAME_STDCALL(StdCodecvt_Slot3ReturnOne)},
    {EXE_ROW(fn::render::function_98DC10), "lanec_render", "function_98DC10", GAME_MEMBER(function_98DC10)},
    {EXE_ROW(fn::render::function_98DC60), "lanec_render", "function_98DC60", GAME_MEMBER(function_98DC60)},
    {EXE_ROW(fn::render::function_98E170), "lanec_render", "function_98E170", GAME_MEMBER(function_98E170)},
    {EXE_ROW(fn::render::function_98E490), "lanec_render", "function_98E490", GAME_REGISTERS(function_98E490)},
    {EXE_ROW(fn::render::StdBasicStreambuf_Pbackfail), "lanec_render", "StdBasicStreambuf_Pbackfail", GAME_STDCALL(StdBasicStreambuf_Pbackfail)},
    {EXE_ROW(fn::render::function_98E580), "lanec_render", "function_98E580", GAME_STDCALL(function_98E580)},
    {EXE_ROW(fn::render::function_98E590), "lanec_render", "function_98E590", GAME_STDCALL(function_98E590)},
    {EXE_ROW(fn::render::StdBasicStreambuf_Setbuf), "lanec_render", "StdBasicStreambuf_Setbuf", GAME_MEMBER(StdBasicStreambuf_Setbuf)},
    {EXE_ROW(fn::render::StdBasicStreambuf_Sync), "lanec_render", "StdBasicStreambuf_Sync", GAME_STDCALL(StdBasicStreambuf_Sync)},
    {EXE_ROW(fn::render::StdBasicStreambuf_Imbue), "lanec_render", "StdBasicStreambuf_Imbue", GAME_STDCALL(StdBasicStreambuf_Imbue)},
    {EXE_ROW(fn::render::function_98F2F0), "lanec_render", "function_98F2F0", GAME_REGISTERS(function_98F2F0)},
    {EXE_ROW(fn::render::function_98F890), "lanec_render", "function_98F890", GAME_CDECL(function_98F890)},
    {EXE_ROW(fn::render::function_98F940), "lanec_render", "function_98F940", GAME_MEMBER(function_98F940)},
    {EXE_ROW(fn::render::function_990A20), "lanec_render", "function_990A20", GAME_MEMBER(function_990A20)},
    {EXE_ROW(fn::render::StdCodecvt_DoInNoConv), "lanec_render", "StdCodecvt_DoInNoConv", GAME_STDCALL(StdCodecvt_DoInNoConv)},
    {EXE_ROW(fn::render::StdCodecvt_ScalarDeletingDtor), "lanec_render", "StdCodecvt_ScalarDeletingDtor", GAME_MEMBER(StdCodecvt_ScalarDeletingDtor)},
    {s32(game::exe::fn::shared::fn_993610), "lanec_render", "sub_993610", enter_993610},
    {EXE_ROW(fn::render::XLiveSystemBase_Nop_Slot78), "lanec_render", "XLiveSystemBase_Nop_Slot78", GAME_STDCALL(XLiveSystemBase_Nop_Slot78)},
    {EXE_ROW(fn::render::function_994500), "lanec_render", "function_994500", GAME_STDCALL(function_994500)},
    {EXE_ROW(fn::render::DownloadManager_EnumerateContent), "lanec_render", "DownloadManager_EnumerateContent", GAME_MEMBER(DownloadManager_EnumerateContent)},
    {EXE_ROW(fn::render::function_994E90), "lanec_render", "function_994E90", GAME_STDCALL(function_994E90)},
    {EXE_ROW(fn::render::function_994EA0), "lanec_render", "function_994EA0", GAME_STDCALL(function_994EA0)},
};
const bool installed = install(rows);
}  // namespace
}
