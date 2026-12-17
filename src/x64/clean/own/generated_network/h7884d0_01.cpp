// by hand: fix_network, 15.12.2026; the judge: weak
#include "h7884d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7884d0 {
namespace {
// 7884D0
// to polish: 146 places without a name, long
void NetworkPacketStatistics_WriteCsvRow(NetworkPacketStatistics* self, u32 extra) {
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 8) = addressOf(self);
    struct { String part; u8 rest[208]; } string4_{};
    String& string4 = string4_.part;
    auto* result = callVirtual<Object_6*>(g_1090AB0.get(), 8, {advance(&string4, 196)});
    const float x = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    self->field_764930 = x;
    exe::NativeString_Resize(&string, 1, 1);
    auto* characters = string.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(string.length + 1));
    string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE5698));
    String string3{};
    auto* constructFromFloat = exe::NativeString_ConstructFromFloat(&string3, self->field_764930);
    auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string4, 16), kText_Time, extra, exe::NativeString_ConstructFromFloat(&string4, self->field_76492C)), advance(&string4, 32), &string2), advance(&string4, 24), constructFromFloat);
    const u32 value = (extra & 0xFFFFFF00u) | 6;
    auto* concat2 = exe::NativeString_Concat(concat, advance(&string4, 8), &string);
    callVirtual(self->field_7649A0.get(), 23, {concat2, 0});
    advance(&string4, 8)->destroy();
    advance(&string4, 24)->destroy();
    advance(&string4, 32)->destroy();
    advance(&string4, 16)->destroy();
    string4.destroy();
    string3.destroy();
    string2.destroy();
    string.destroy();
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
    string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE5698));
    auto* constructFromFloat2 = exe::NativeString_ConstructFromFloat(&string3, self->field_764930);
    auto* concat3 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string4, 16), kText_Time, value, exe::NativeString_ConstructFromFloat(&string4, self->field_76492C)), advance(&string4, 32), &string2), advance(&string4, 24), constructFromFloat2), advance(&string4, 8), &string);
    callVirtual(self->field_7649A4.get(), 23, {concat3, 0});
    advance(&string4, 8)->destroy();
    advance(&string4, 24)->destroy();
    advance(&string4, 32)->destroy();
    advance(&string4, 16)->destroy();
    string4.destroy();
    string3.destroy();
    string2.destroy();
    string.destroy();
    s32 value2 = self->field_764994 % 1001u;
    const u32 value3 = self->field_764998 % 1001u;
    at<s32>(&string4, 64) = value2;
    if (u32(value2) < value3) {
        Object_2* object = pointer<Object_2>(value2 * 7656 + at<s32>(&string2, 8) + 12);
        NetworkPacketStatistics* networkPacketStatistics{};
        NetworkPacketStatistics* networkPacketStatistics2{};
        s32 value4{};
        while (value2 < 1001) {
            at<u16>(object, 6) = 0;
            at<s32>(object, 0) = 0;
            at<s32>(object, -4) = 0;
            at<s32>(object, -8) = 0;
            at<u16>(object, 4) = 9999;
            auto* object2 = as<Object_7>(advance(object, -8));
            object->field_EF8 = 9999;
            object->field_EFA = 0;
            object->field_EF4 = 0;
            object->field_EF0 = 0;
            object->field_EEC = 0;
            s32 value5 = 234;
            for (;;) {
                object->field_E9C = s32(object->field_E9C) + object2->field_4;
                object->field_E98 = s32(object->field_E98) + object2->field_0;
                object->field_1D90 = s32(object->field_1D90) + object2->field_EF8;
                object->field_1D8C = s32(object->field_1D8C) + object2->field_EF4;
                object2 = advance(object2, 16);
                value4 = value5 - 1;
                if (value5 == 1) break;
                value5 = value4;
            }
            if (object->field_E98 != 0u) {
                advance(&string4, 48)->construct(pointer<char>(game::exe::var::rdata::rdata_CE5698));
                advance(&string4, 56)->construct(pointer<char>(game::exe::var::rdata::rdata_CE5698));
                advance(&string4, 40)->construct(pointer<char>(game::exe::var::rdata::rdata_CE5698));
                advance(&string4, 32)->construct(pointer<char>(game::exe::var::rdata::rdata_CEED40));
                const s32 value6 = at<s32>(&string4, 36);
                advance(&string4, 16)->construct(pointer<char>(game::exe::var::strings::empty));
                const s32 value7 = at<s32>(&string4, 20);
                auto* concat4 = exe::NativeString_Concat(exe::NativeString_ConcatInt(advance(&string4, 16), advance(&string4, 140), object->field_EE8), advance(&string4, 188), advance(&string4, 32));
                auto* concat5 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat4, advance(&string4, 124), object->field_EEA), advance(&string4, 156), advance(&string4, 40));
                auto* concat6 = exe::NativeString_Concat(exe::NetworkPacketStatistics_FormatField(concat5, advance(&string4, 108), object->field_E9C), advance(&string4, 172), advance(&string4, 56));
                auto* concat7 = exe::NativeString_Concat(exe::NetworkPacketStatistics_FormatField(concat6, advance(&string4, 92), object->field_E9C / object->field_E98), advance(&string4, 76), advance(&string4, 48));
                callVirtual(pointer<void>(at<s32>(pointer<u8>(at<s32>(&string2, 8)), 0x7649a0)), 23, {concat7, 0});
                advance(&string4, 76)->destroy();
                advance(&string4, 92)->destroy();
                advance(&string4, 172)->destroy();
                advance(&string4, 108)->destroy();
                advance(&string4, 156)->destroy();
                advance(&string4, 124)->destroy();
                advance(&string4, 188)->destroy();
                advance(&string4, 140)->destroy();
                if (value7 != 0) {
                    void* p = pointer<void>(at<s32>(&string4, 16) + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), value7, p, 1);
                }
                if (value6 != 0) {
                    void* p2 = pointer<void>(at<s32>(&string4, 32) + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), value6, p2, 1);
                }
                advance(&string4, 40)->destroy();
                advance(&string4, 56)->destroy();
                advance(&string4, 48)->destroy();
                auto* object3 = &object->field_10;
                s32 value8 = 1;
                do {
                    networkPacketStatistics2 = as<NetworkPacketStatistics>(advance(object3, -8));
                    exe::NetworkPacketStatistics_FormatTypeColumn(networkPacketStatistics2, networkPacketStatistics2, value8, at<s32>(pointer<u8>(at<s32>(&string2, 8)), 0x7649a0));
                    object3->field_6 = 0;
                    object3->field_0 = 0;
                    at<s32>(object3, -4) = 0;
                    object3->field_4 = 9999;
                    ++value8;
                    object3 = advance(object3, 16);
                    at<s32>(networkPacketStatistics2, 0) = 0;
                } while (value8 <= 234);
                string4.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
                callVirtual(pointer<void>(at<s32>(pointer<u8>(at<s32>(&string2, 8)), 0x7649a0)), 23, {&string4, 0});
                string4.destroy();
            }
            if (object->field_1D8C != 0u) {
                string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE5698));
                string.construct(pointer<char>(game::exe::var::rdata::rdata_CE5698));
                string3.construct(pointer<char>(game::exe::var::rdata::rdata_CE5698));
                advance(&string4, 8)->construct(pointer<char>(game::exe::var::rdata::rdata_CEED40));
                const s32 value9 = at<s32>(&string4, 12);
                advance(&string4, 24)->construct(pointer<char>(game::exe::var::strings::empty));
                const s32 value10 = at<s32>(&string4, 28);
                auto* concat8 = exe::NativeString_Concat(exe::NativeString_ConcatInt(advance(&string4, 24), advance(&string4, 196), object->field_1DDC), advance(&string4, 180), advance(&string4, 8));
                auto* concat9 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat8, advance(&string4, 164), object->field_1DDE), advance(&string4, 148), &string3);
                auto* concat10 = exe::NativeString_Concat(exe::NetworkPacketStatistics_FormatField(concat9, advance(&string4, 132), object->field_1D90), advance(&string4, 116), &string);
                auto* concat11 = exe::NativeString_Concat(exe::NetworkPacketStatistics_FormatField(concat10, advance(&string4, 100), object->field_1D90 / object->field_1D8C), advance(&string4, 84), &string2);
                callVirtual(pointer<void>(at<s32>(pointer<u8>(at<s32>(&string2, 8)), 0x7649a4)), 23, {concat11, 0});
                advance(&string4, 84)->destroy();
                advance(&string4, 100)->destroy();
                advance(&string4, 116)->destroy();
                advance(&string4, 132)->destroy();
                advance(&string4, 148)->destroy();
                advance(&string4, 164)->destroy();
                advance(&string4, 180)->destroy();
                advance(&string4, 196)->destroy();
                if (value10 != 0) {
                    void* p3 = pointer<void>(at<s32>(&string4, 24) + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), value10, p3, 1);
                }
                if (value9 != 0) {
                    void* p4 = pointer<void>(at<s32>(&string4, 8) + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), value9, p4, 1);
                }
                string3.destroy();
                string.destroy();
                string2.destroy();
                auto* object4 = &object->field_F04;
                s32 value11 = 1;
                do {
                    networkPacketStatistics = as<NetworkPacketStatistics>(advance(object4, -8));
                    exe::NetworkPacketStatistics_FormatTypeColumn(networkPacketStatistics, networkPacketStatistics, value11, at<s32>(pointer<u8>(at<s32>(&string2, 8)), 0x7649a4));
                    object4->field_6 = 0;
                    object4->field_0 = 0;
                    at<s32>(object4, -4) = 0;
                    object4->field_4 = 9999;
                    ++value11;
                    object4 = advance(object4, 16);
                    at<s32>(networkPacketStatistics, 0) = 0;
                } while (value11 <= 234);
                advance(&string4, 68)->construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
                callVirtual(pointer<void>(at<s32>(pointer<u8>(at<s32>(&string2, 8)), 0x7649a4)), 23, {advance(&string4, 68), 0});
                advance(&string4, 68)->destroy();
            }
            const u32 value12 = u32(at<s32>(pointer<u8>(at<s32>(&string2, 8)), 0x764998)) % 1001u;
            const s32 value13 = at<s32>(&string4, 64) + 1;
            object = advance(object, 7656);
            at<s32>(&string4, 64) = value13;
            if (u32(value13) >= value12) break;
            value2 = at<s32>(&string4, 64);
        }
    }
    NetworkPacketStatistics* networkPacketStatistics3 = pointer<NetworkPacketStatistics>(at<s32>(&string2, 8));
    const s32 value_76499C = networkPacketStatistics3->field_76499C;
    networkPacketStatistics3->field_764994 = s32(networkPacketStatistics3->field_764994) + value_76499C;
    networkPacketStatistics3->field_76492C = bitsOf(networkPacketStatistics3->field_764930);
    networkPacketStatistics3->field_764998 = s32(networkPacketStatistics3->field_764998) + value_76499C;
    networkPacketStatistics3->field_7649A8 = 0;
}

// ---- functions whose arguments come in registers
void enter_7884D0(Cpu& c) { enterPrivate(c, 0, [&] { return NetworkPacketStatistics_WriteCsvRow(incoming<NetworkPacketStatistics*>(c.ecx), incoming<u32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_NetworkPacketStatistics_WriteCsvRow), "auto_network", "NetworkPacketStatistics_WriteCsvRow", enter_7884D0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007884D0 = &::game::h7884d0::enter_7884D0; extern "C" void k3_007884D0(x32::Cpu& c) { k3a_007884D0(c); }   // K3 direct target (batch 6: adapter of this module)
