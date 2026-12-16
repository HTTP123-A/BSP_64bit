// xaia2f6f0_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia2f6f0_lc1g_calls.h"

namespace game::xaia2f6f0_lc1g {
namespace {
// A2F6F0
// to polish: 191 places without a name, long
String* AiGroup_DescribeDebug(AiGroup* self, String* string) {
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 8) = 0;
    String string3{};
    string3.length = addressOf(self);
    self->field_565C = 2;
    String string6{};
    string6.construct(pointer<char>(kText_objectiveMembers));
    struct { String part; u8 rest[328]; } string10_{};
    String& string10 = string10_.part;
    at<s32>(&string10, 40) = addressOf(exe::function_4C1630());
    at<s32>(&string10, 44) = 0;
    exe::AiGroup_CollectMembersInWorldSet(self, self->field_5638, advance(&string10, 36));
    String string7{};
    if (at<s32>(&string10, 44) == 0) {
        exe::NativeString_Assign(&string2, kText_x);
        String* length2 = pointer<String>(string2.length);
        auto* characters = string2.characters.get();
        if (length2) {
            String* length3 = pointer<String>(string6.length);
            exe::NativeString_Resize(&string6, advance(length2, s32(addressOf(length3))), 1);
            std::memcpy(string6.characters.get() + s32(addressOf(length3)), characters, addressOf(length2));
            self = pointer<AiGroup>(string3.length);
        }
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, advance(length2, 1), 1);
        }
    }
    else {
        char* characters2 = pointer<char>(at<s32>(pointer<u8>(at<s32>(&string10, 40)), 0));
        string2.length = addressOf(advance(&string10, 36));
        for (;;) {
            char* p = pointer<char>(at<s32>(&string10, 40));
            string2.characters.address = addressOf(characters2);
            if (characters2 == p) break;
            auto* constructPrefixedHeader = exe::NativeString_ConstructPrefixedHeader(&string7, s32(game::exe::var::rdata::rdata_CE3A90), 0, at<s32>(characters2, 8) + 340);
            const s32 value_0 = constructPrefixedHeader->field_0;
            if (value_0 != 0) {
                String* length4 = pointer<String>(string6.length);
                exe::NativeString_Resize(&string6, advance(length4, value_0), 1);
                std::memcpy(string6.characters.get() + s32(addressOf(length4)), pointer<void>(constructPrefixedHeader->field_4), u32(value_0));
                characters2 = string2.characters.get();
            }
            string7.destroy();
            characters2 = pointer<char>(at<s32>(characters2, 0));
        }
        self = pointer<AiGroup>(string3.length);
    }
    String string8{};
    string8.length = 0;
    string8.characters.address = 0;
    exe::NativeString_Resize(&string8, 10, 1);
    auto* characters3 = string8.characters.get();
    String* length5 = pointer<String>(string8.length);
    if (characters3) std::memcpy(characters3, pointer<void>(kText_unitTypes), addressOf(advance(length5, 1)));
    auto* result = exe::function_5827F0();
    at<s32>(&string10, 12) = addressOf(result);
    result[21] = 1;
    char* p2 = pointer<char>(at<s32>(&string10, 12));
    at<s32>(p2, 4) = addressOf(p2);
    char* p3 = pointer<char>(at<s32>(&string10, 12));
    at<s32>(p3, 0) = addressOf(p3);
    char* p4 = pointer<char>(at<s32>(&string10, 12));
    at<s32>(p4, 8) = addressOf(p4);
    at<s32>(&string10, 16) = 0;
    exe::AiGroup_CountUnitTypes(self, advance(&string10, 8));
    String string4{};
    String string5{};
    String string9{};
    if (at<s32>(&string10, 16) == 0) {
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, 2, 1);
        auto* characters4 = string2.characters.get();
        String* length6 = pointer<String>(string2.length);
        if (characters4) std::memcpy(characters4, pointer<void>(kText_x), addressOf(advance(length6, 1)));
        if (length6) {
            exe::NativeString_Resize(&string8, advance(length6, s32(addressOf(length5))), 1);
            std::memcpy(string8.characters.get() + s32(addressOf(length5)), characters4, addressOf(length6));
        }
        if (characters4) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters4, advance(length6, 1), 1);
        }
    }
    else {
        char* characters5 = pointer<char>(at<s32>(pointer<u8>(at<s32>(&string10, 12)), 0));
        string2.length = addressOf(advance(&string10, 8));
        string2.characters.address = addressOf(characters5);
        for (;;) {
            char* p5 = pointer<char>(at<s32>(&string10, 12));
            if (characters5 == p5) break;
            string4.construct(pointer<char>(game::exe::var::rdata::rdata_CF00B0));
            const s32 entry_E0B590 = table_E0B590[at<s32>(characters5, 12)];
            string5.construct(pointer<char>(entry_E0B590));
            string9.construct(pointer<char>(game::exe::var::rdata::rdata_CE3A90));
            auto* characters6 = string9.characters.get();
            auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(&string9, advance(&string10, 20), &string5), advance(&string10, 28), &string4);
            auto* concatInt = exe::NativeString_ConcatInt(concat, &string7, at<s32>(characters5, 16));
            String* length7 = pointer<String>(concatInt->length);
            if (length7) {
                String* length8 = pointer<String>(string8.length);
                exe::NativeString_Resize(&string8, advance(length7, s32(addressOf(length8))), 1);
                std::memcpy(string8.characters.get() + s32(addressOf(length8)), concatInt->characters.get(), addressOf(length7));
                characters6 = string9.characters.get();
            }
            string7.destroy();
            advance(&string10, 28)->destroy();
            advance(&string10, 20)->destroy();
            if (characters6) {
                char* p6 = pointer<char>(string9.length + 1);
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters6, p6, 1);
            }
            string5.destroy();
            string4.destroy();
            exe::function_57F4A0(&string2);
            characters5 = string2.characters.get();
        }
    }
    string->length = 0;
    string->characters.address = 0;
    at<s32>(&string2, 8) = 1;
    string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
    AiGroup* length9 = pointer<AiGroup>(string3.length);
    if (!length9->field_5654) {
        advance(&string10, 28)->construct(pointer<char>(game::exe::var::strings::empty));
        string9.length = addressOf(advance(&string10, 28));
        at<s32>(&string2, 8) = 17;
    }
    else {
        string7.construct(pointer<char>(kText_x_));
        auto* child_5654 = length9->field_5654.get();
        at<s32>(&string2, 8) = 3;
        auto* result2 = callVirtual<String*>(child_5654, 11, {&string10});
        at<s32>(&string2, 8) = 7;
        string9.length = addressOf(exe::NativeString_Concat(result2, advance(&string10, 280), &string7));
        at<s32>(&string2, 8) = 15;
    }
    advance(&string10, 20)->construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
    advance(&string10, 104)->construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
    advance(&string10, 72)->construct(pointer<char>(kText_x__));
    advance(&string10, 120)->construct(pointer<char>(kText_reconRatio));
    advance(&string10, 128)->construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
    const s32 value = length9->field_5648 != 0 ? kText_on : kText_off;
    advance(&string10, 112)->construct(pointer<char>(value));
    advance(&string10, 48)->construct(pointer<char>(kText_autoGrouping));
    advance(&string10, 80)->construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
    advance(&string10, 64)->construct(pointer<char>(kText_members));
    advance(&string10, 56)->construct(pointer<char>(kText_x___));
    advance(&string10, 88)->construct(pointer<char>(kText_party));
    advance(&string10, 96)->construct(pointer<char>(kText_player));
    string5.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
    AiGroup* length10 = pointer<AiGroup>(string3.length);
    auto* describeString = exe::AiCommand_DescribeString(length10->aiCommand_564C, advance(&string10, 264));
    string4.construct(pointer<char>(kText_leader));
    auto* child_5640 = length10->field_5640.get();
    auto* child_56402 = (*child_5640).get();
    auto* concat2 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string4, advance(&string10, 248), advance(child_56402->planeSquadron_8.get(), 340)), advance(&string10, 232), &string5), advance(&string10, 216), advance(&string10, 96));
    AiGroup* length11 = pointer<AiGroup>(string3.length);
    auto* concat3 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat2, advance(&string10, 200), length11->field_5634), advance(&string10, 184), advance(&string10, 88));
    auto* concat4 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(concat3, advance(&string10, 168), length11->field_5638), advance(&string10, 152), advance(&string10, 56)), advance(&string10, 144), advance(&string10, 64));
    auto* concat5 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(concat4, advance(&string10, 304), length11->field_5644), advance(&string10, 224), advance(&string10, 80)), advance(&string10, 272), advance(&string10, 48)), advance(&string10, 208), advance(&string10, 112)), advance(&string10, 320), advance(&string10, 128)), advance(&string10, 192), advance(&string10, 120));
    auto* concat6 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(concat5, advance(&string10, 256), s32(exe::AiGroup_ReconRatio(length11) * 1e+02f)), advance(&string10, 176), advance(&string10, 72)), advance(&string10, 288), &string6), advance(&string10, 160), advance(&string10, 104)), advance(&string10, 240), &string8), advance(&string10, 328), advance(&string10, 20));
    auto* concat7 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(concat6, advance(&string10, 136), string9.length), advance(&string10, 296), describeString), advance(&string10, 312), &string2);
    string->assign(*concat7);
    advance(&string10, 312)->destroy();
    advance(&string10, 296)->destroy();
    advance(&string10, 136)->destroy();
    advance(&string10, 328)->destroy();
    advance(&string10, 240)->destroy();
    advance(&string10, 160)->destroy();
    advance(&string10, 288)->destroy();
    advance(&string10, 176)->destroy();
    advance(&string10, 256)->destroy();
    advance(&string10, 192)->destroy();
    advance(&string10, 320)->destroy();
    advance(&string10, 208)->destroy();
    advance(&string10, 272)->destroy();
    advance(&string10, 224)->destroy();
    advance(&string10, 304)->destroy();
    advance(&string10, 144)->destroy();
    advance(&string10, 152)->destroy();
    advance(&string10, 168)->destroy();
    advance(&string10, 184)->destroy();
    advance(&string10, 200)->destroy();
    advance(&string10, 216)->destroy();
    advance(&string10, 232)->destroy();
    advance(&string10, 248)->destroy();
    string4.destroy();
    advance(&string10, 264)->destroy();
    string5.destroy();
    advance(&string10, 96)->destroy();
    advance(&string10, 88)->destroy();
    advance(&string10, 56)->destroy();
    advance(&string10, 64)->destroy();
    advance(&string10, 80)->destroy();
    advance(&string10, 48)->destroy();
    advance(&string10, 112)->destroy();
    advance(&string10, 128)->destroy();
    advance(&string10, 120)->destroy();
    advance(&string10, 72)->destroy();
    advance(&string10, 104)->destroy();
    advance(&string10, 20)->destroy();
    u32 value2 = at<s32>(&string2, 8);
    if (value2 & 0x10u) {
        char* p7 = pointer<char>(at<s32>(&string10, 32));
        value2 &= 0xFFFFFFEFu;
        at<s32>(&string2, 8) = value2;
        if (p7) {
            char* p8 = pointer<char>(at<s32>(&string10, 28) + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(p7);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, p7, p8, 1);
        }
    }
    if (value2 & 8) {
        char* p9 = pointer<char>(at<s32>(&string10, 284));
        value2 &= 0xFFFFFFF7u;
        at<s32>(&string2, 8) = value2;
        if (p9) {
            char* p10 = pointer<char>(at<s32>(&string10, 280) + 1);
            auto* singleton5 = exe::SizedStoragePool_GetSingleton(p9);
            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, p9, p10, 1);
        }
    }
    if (value2 & 4) {
        auto* characters7 = string10.characters.get();
        value2 &= 0xFFFFFFFBu;
        at<s32>(&string2, 8) = value2;
        if (characters7) {
            char* p11 = pointer<char>(string10.length + 1);
            auto* singleton6 = exe::SizedStoragePool_GetSingleton(characters7);
            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters7, p11, 1);
        }
    }
    if (value2 & 2) {
        auto* characters8 = string7.characters.get();
        at<s32>(&string2, 8) = value2 & 0xFFFFFFFDu;
        if (characters8) {
            char* p12 = pointer<char>(string7.length + 1);
            auto* singleton7 = exe::SizedStoragePool_GetSingleton(characters8);
            exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters8, p12, 1);
        }
    }
    string2.destroy();
    auto* child_56403 = length11->field_5640.get();
    auto* child_564032 = (*child_56403).get();
    if (child_564032->planeSquadron_8) {
        auto* child_56404 = length11->field_5640.get();
        auto* child_564042 = (*child_56404).get();
        auto* planeSquadron_8 = child_564042->planeSquadron_8.get();
        string3.length = 0;
        string3.characters.address = 0;
        String* length12{};
        char* characters9{};
        if (callVirtual<s32>(planeSquadron_8, 69) != 0 && exe::WeaponDirector_CurrentCommand(callVirtual<WeaponDirector*>(planeSquadron_8, 69))) {
            const s32 result3 = callVirtual<s32>(exe::WeaponDirector_CurrentCommand(callVirtual<WeaponDirector*>(planeSquadron_8, 69)), 1);
            string2.construct(pointer<char>(result3));
            auto* characters10 = string2.characters.get();
            String* length13 = pointer<String>(string2.length);
            exe::NativeString_Resize(&string3, length13, 1);
            characters9 = string3.characters.get();
            length12 = pointer<String>(string3.length);
            if (length13) std::memcpy(characters9, characters10, addressOf(length12));
            if (characters10) {
                char* p13 = pointer<char>(string2.length + 1);
                auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters10, p13, 1);
            }
            if (callVirtual<bool>(planeSquadron_8, 23 /* IsKindOf */, {24})) {
                auto* leaderFirstOrdnance = exe::PlaneSquadron_LeaderFirstOrdnance(planeSquadron_8);
                string9.length = addressOf(leaderFirstOrdnance);
                Object_3* assign{};
                if (!leaderFirstOrdnance) {
                    assign = exe::NativeString_Assign(&string10, kText_NoEquip);
                }
                else {
                    auto* assign2 = exe::NativeString_Assign(&string10, kText_x____);
                    const s32 value_02 = assign2->field_0;
                    if (value_02 != 0) {
                        exe::NativeString_Resize(&string3, advance(length12, value_02), 1);
                        characters9 = string3.characters.get();
                        std::memcpy(advance(length12, s32(addressOf(characters9))), pointer<void>(assign2->field_4), u32(value_02));
                        length12 = pointer<String>(string3.length);
                    }
                    string10.destroy();
                    assign = exe::NativeString_Assign(&string10, string9.length);
                }
                const s32 value_03 = assign->field_0;
                if (value_03 != 0) {
                    exe::NativeString_Resize(&string3, advance(length12, value_03), 1);
                    characters9 = string3.characters.get();
                    std::memcpy(advance(length12, s32(addressOf(characters9))), pointer<void>(assign->field_4), u32(value_03));
                    length12 = pointer<String>(string3.length);
                }
                string10.destroy();
            }
            if (length12) {
                String* length14 = pointer<String>(string->length);
                exe::NativeString_Resize(string, advance(length14, s32(addressOf(length12))), 1);
                std::memcpy(string->characters.get() + s32(addressOf(length14)), characters9, addressOf(length12));
            }
        }
        else {
            characters9 = nullptr;
            length12 = nullptr;
        }
        if (characters9) {
            auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters9, advance(length12, 1), 1);
        }
    }
    char* p14 = pointer<char>(at<s32>(&string10, 12));
    exe::STL_MissionScalarTree_EraseRange(advance(&string10, 8), &string10, advance(&string10, 8), at<s32>(p14, 0), advance(&string10, 8), p14);
    exe::free(at<s32>(&string10, 12));
    auto* characters11 = string8.characters.get();
    at<s32>(&string10, 12) = 0;
    at<s32>(&string10, 16) = 0;
    if (characters11) {
        char* p15 = pointer<char>(string8.length + 1);
        auto* singleton10 = exe::SizedStoragePool_GetSingleton(p15);
        exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters11, p15, 1);
    }
    char* p16 = pointer<char>(at<s32>(&string10, 40));
    char* p17 = pointer<char>(at<s32>(p16, 0));
    at<s32>(p16, 0) = addressOf(p16);
    char* p18 = pointer<char>(at<s32>(&string10, 40));
    at<s32>(p18, 4) = addressOf(p18);
    char* p19 = pointer<char>(at<s32>(&string10, 40));
    at<s32>(&string10, 44) = 0;
    if (p17 != p19) {
        for (;;) {
            char* p20 = pointer<char>(at<s32>(p17, 0));
            exe::free(p17);
            p19 = pointer<char>(at<s32>(&string10, 40));
            if (p20 == p19) break;
            p17 = p20;
        }
    }
    exe::free(p19);
    auto* characters12 = string6.characters.get();
    at<s32>(&string10, 40) = 0;
    if (characters12) {
        char* p21 = pointer<char>(string6.length + 1);
        auto* singleton11 = exe::SizedStoragePool_GetSingleton(p21);
        exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters12, p21, 1);
    }
    return string;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AiGroup_DescribeDebug), "lanec_ai", "AiGroup_DescribeDebug", GAME_MEMBER(AiGroup_DescribeDebug)},
};
const bool installed = install(rows);
}  // namespace
}
