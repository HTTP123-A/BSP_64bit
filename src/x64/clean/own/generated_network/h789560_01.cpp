// by hand: fix_network, 15.12.2026; the judge: weak
#include "h789560_calls.h"

namespace game::h789560 {
namespace {
// 789560
// to polish: long
u8 NetworkPacketStatistics_StartCsvLog(NetworkPacketStatistics* self) {
    String string2{};
    string2.length = 0;
    Object_4 local{};
    auto* result = callVirtual<Object_5*>(g_1090AB0.get(), 8, {&local});
    String string{};
    string.length = bitsOf(float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))));
    const float length2 = floatOf(string.length);
    const u32 value = part<u16>(string.length, 0);
    self->field_76498C = length2;
    const s32 value_762900 = self->field_762900;
    String string3{};
    string3.length = value | 0xC00u;
    struct { String part; u8 rest[8]; } string21_{};
    String& string21 = string21_.part;
    string21.length = s32(length2);
    self->field_762968 = string21.length;
    if (value_762900 == 0) {
        call(imported(kImport_GetSystemTime), 0, {&local});
        String string22{};
        String string23{};
        String* assign{};
        s32 value2{};
        if (g_E188A8->field_1FE4 == 1) {
            assign = exe::NativeString_Assign(&string23, kText_server);
            value2 = 1;
        }
        else {
            assign = exe::NativeString_Assign(&string22, kText_client);
            value2 = 2;
        }
        string2.length = value2;
        string.length = 0;
        string.characters.address = 0;
        string.assign(*assign);
        if (value2 & 2) {
            auto* characters = string22.characters.get();
            value2 &= 0xFFFFFFFDu;
            string2.length = value2;
            if (characters) {
                char* p = pointer<char>(string22.length + 1);
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, p, 1);
            }
        }
        if (value2 & 1) string23.destroy();
        String string7{};
        exe::NativeString_Assign(&string7, kText_csv);
        String string5{};
        exe::NativeString_Assign(&string5, s32(game::exe::var::rdata::rdata_CEED40));
        String string6{};
        exe::NativeString_Assign(&string6, s32(game::exe::var::rdata::rdata_CEED40));
        String string4{};
        exe::NativeString_Assign(&string4, s32(game::exe::var::rdata::rdata_CEED40));
        exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CEED40));
        exe::NativeString_Assign(&string3, kText_send);
        auto* object_7 = g_109CEEC.get();
        auto* assign2 = exe::NativeString_Assign(&string21, kText_ns);
        auto* string24 = &self->field_7649AC;
        String string16{};
        String string18{};
        String string20{};
        auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(assign2, &string20, string24), &string18, &string), &string16, &string3);
        String string12{};
        String string14{};
        auto* concat2 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat, &string14, local.field_2), &string12, &string2);
        String string9{};
        String string10{};
        auto* concat3 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat2, &string10, local.field_6), &string9, &string4);
        String string15{};
        String string19{};
        auto* concat4 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat3, &string19, local.field_8), &string15, &string6);
        String string8{};
        String string13{};
        auto* concat5 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat4, &string13, local.field_A), &string8, &string5);
        String string11{};
        String string17{};
        self->field_7649A0.address = addressOf(callVirtual<Object_8*>(object_7, 1, {exe::NativeString_Concat(exe::NativeString_ConcatInt(concat5, &string17, local.field_C), &string11, &string7), 53}));
        string11.destroy();
        string17.destroy();
        string8.destroy();
        string13.destroy();
        string15.destroy();
        string19.destroy();
        string9.destroy();
        string10.destroy();
        string12.destroy();
        string14.destroy();
        string16.destroy();
        string18.destroy();
        string20.destroy();
        string21.destroy();
        string3.destroy();
        string2.destroy();
        string4.destroy();
        string6.destroy();
        string5.destroy();
        string7.destroy();
        exe::NativeString_Assign(&string2, kText_csv);
        exe::NativeString_Assign(&string3, s32(game::exe::var::rdata::rdata_CEED40));
        exe::NativeString_Assign(&string4, s32(game::exe::var::rdata::rdata_CEED40));
        exe::NativeString_Assign(&string6, s32(game::exe::var::rdata::rdata_CEED40));
        exe::NativeString_Assign(&string5, s32(game::exe::var::rdata::rdata_CEED40));
        exe::NativeString_Assign(&string7, kText_recv);
        auto* object_72 = g_109CEEC.get();
        auto* concat6 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string11, kText_ns), &string17, string24), &string8, &string), &string13, &string7);
        auto* concat7 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat6, &string15, local.field_2), &string19, &string5);
        auto* concat8 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat7, &string9, local.field_6), &string10, &string6);
        auto* concat9 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat8, &string12, local.field_8), &string14, &string4);
        auto* concat10 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat9, &string16, local.field_A), &string18, &string3);
        self->field_7649A4.address = addressOf(callVirtual<Object_9*>(object_72, 1, {exe::NativeString_Concat(exe::NativeString_ConcatInt(concat10, &string20, local.field_C), &string21, &string2), 53}));
        string21.destroy();
        string20.destroy();
        string18.destroy();
        string16.destroy();
        string14.destroy();
        string12.destroy();
        string10.destroy();
        string9.destroy();
        string19.destroy();
        string15.destroy();
        string13.destroy();
        string8.destroy();
        string17.destroy();
        string11.destroy();
        string7.destroy();
        string5.destroy();
        string6.destroy();
        string4.destroy();
        string3.destroy();
        string2.destroy();
        auto* object = &self->field_74F034;
        s32 value3 = 1001;
        for (;;) {
            object->field_6 = 0;
            object->field_0 = 0;
            at<s32>(object, -4) = 0;
            at<s32>(object, -8) = 0;
            object->field_4 = 9999;
            object->field_16 = 0;
            object->field_10 = 0;
            object->field_C = 0;
            object->field_8 = 0;
            object->field_14 = 9999;
            object = advance(object, 80);
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
        self->field_762960 = 0;
        self->field_762958 = 0;
        self->field_764994 = 0;
        self->field_764998 = self->field_76499C;
        self->field_76295C = 1000;
        auto* result2 = callVirtual<Object_10*>(g_1090AB0.get(), 8, {&string21});
        auto* characters2 = string.characters.get();
        string3.length = bitsOf(float(double(std::int64_t(result2->field_0)) / double(std::int64_t(result2->field_8))));
        const float length3 = floatOf(string3.length);
        self->field_764930 = length3;
        self->field_76492C = length3;
        if (characters2) {
            char* p2 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p2), characters2, p2, 1);
        }
    }
    else {
        exe::NetworkPacketStatistics_WriteCsvRow(self);
        auto* child_7649A0 = self->field_7649A0.get();
        const s32 global_CE2220 = g_CE2220;
        if (call<s32>(u32(global_CE2220), 0, {advance(child_7649A0, 4)}) == 0) callVirtual(child_7649A0, 0);
        auto* child_7649A4 = self->field_7649A4.get();
        if (call<s32>(u32(global_CE2220), 0, {advance(child_7649A4, 4)}) == 0) callVirtual(child_7649A4, 0);
    }
    const bool yes = self->field_762900 == 0;
    self->field_762900 = yes;
    return yes;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_StartCsvLog), "auto_network", "NetworkPacketStatistics_StartCsvLog", GAME_MEMBER(NetworkPacketStatistics_StartCsvLog)},
};
const bool installed = install(rows);
}  // namespace
}
