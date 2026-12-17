// xscriptb68d70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb68d70e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb68d70e {
namespace {
// B68D70
// to polish: block left with break
LuaObject* LuaObject_ResolveDotPath(LuaObject* self, LuaObject* luaObject, String* string, u8* to) {
    exe::LuaObject_CopyConstruct(luaObject, self);
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    char* characters{};
    s32 length2{};
    if (&string2 == string) {
        length2 = 0;
        characters = nullptr;
    }
    else {
        exe::NativeString_Resize(&string2, string->length, 1);
        characters = string2.characters.get();
        if (string->length != 0) std::memcpy(characters, string->characters.get(), u32(string2.length));
        length2 = string2.length;
    }
    *to = 1;
    String string3{};
    String string4{};
    String string5{};
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    if (length2 == 0) {
        if (!characters) return luaObject;
    }
    else {
        bool leave = false;
        s32 strcspn{};
        char* singleton{};
        char* p{};
        char* characters2{};
        char* singleton2{};
        char* characters3{};
        String* substring{};
        String* substring2{};
        do {
            do {
                string3.length = 0;
                string3.characters.address = 0;
                if (characters && length2 != 0) {
                    strcspn = exe::strcspn(characters, s32(game::exe::var::strings::dot));
                    if (strcspn != string2.length && strcspn >= 0) {
                        substring = exe::NativeString_Substring(&string2, &string4, 0, strcspn);
                        if (&string3 == substring) {
                            characters3 = nullptr;
                        }
                        else {
                            exe::NativeString_Resize(&string3, substring->length, 1);
                            characters3 = string3.characters.get();
                            if (substring->length != 0) std::memcpy(characters3, substring->characters.get(), u32(string3.length));
                        }
                        string4.destroy();
                        substring2 = exe::NativeString_Substring(&string2, &string5, strcspn + 1, 0x7fffffff);
                        if (&string2 != substring2) {
                            exe::NativeString_Resize(&string2, substring2->length, 1);
                            characters = string2.characters.get();
                            if (substring2->length != 0) std::memcpy(characters, substring2->characters.get(), u32(string2.length));
                        }
                        characters2 = string5.characters.get();
                        if (!characters2) {
                            length2 = string2.length;
                            break;
                        }
                        p = pointer<char>(string5.length + 1);
                        singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p, 1);
                        length2 = string2.length;
                        break;
                    }
                    length2 = string2.length;
                }
                exe::NativeString_Resize(&string3, length2, 1);
                if (length2 == 0) {
                    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), 0u);
                    characters3 = string3.characters.get();
                }
                else {
                    characters3 = string3.characters.get();
                    std::memcpy(characters3, characters, u32(string3.length));
                    if (characters) {
                        singleton = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                    }
                    string2.characters.address = 0;
                    string2.length = 0;
                    characters = nullptr;
                    length2 = string2.length;
                }
            } while (false);
            if (string3.length == 0) {
                leave = true;
                break;
            }
            const s32 kind = luaObject->kind;
            if (kind != 0 && (kind != 2 || exe::function_A675A0(luaObject->words->state, luaObject->index) == 5)) {
                exe::LuaObject_GetByNativeString(luaObject, &luaObject2, &string3);
                const s32 kind2 = luaObject2.kind;
                if (kind2 != 0 && kind2 == 2 && exe::function_A675A0(luaObject2.words->state, luaObject2.index) == 0) {
                    auto* p2 = characters3 ? characters3 : pointer<char>(game::exe::var::data::data_108FF2C);
                    auto* result = exe::function_BF8417(p2);
                    if (result || (characters3 && exe::stricmp(characters3, s32(game::exe::var::rdata::rdata_CE43BC)) == 0)) {
                        exe::LuaObject_Assign(&luaObject2, exe::LuaObject_GetByIndex(luaObject, &luaObject2.owned, result));
                        if (luaObject2.accuracy50percentRange != 0) {
                            exe::LuaStateOwner_ReleaseTrackedObject(luaObject2.owned, result, &luaObject2.owned, luaObject2.accuracy60percentRange, 1);
                        }
                    }
                }
                exe::LuaObject_Assign(luaObject, &luaObject2);
                if (luaObject2.kind != 0) exe::LuaStateOwner_ReleaseTrackedObject(luaObject2.words, luaObject, &luaObject2, luaObject2.index, 1);
            }
            else {
                *to = 0;
            }
            if (characters3) {
                char* p3 = pointer<char>(string3.length + 1);
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, p3, 1);
            }
        } while (length2 != 0);
        if (!leave) {
            if (!characters) return luaObject;
        }
        else {
            *to = 0;
            if (!characters3) {
                if (!characters) return luaObject;
            }
            else {
                auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, 1, 1);
                if (!characters) return luaObject;
            }
        }
    }
    auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
    exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters, length2 + 1, 1);
    return luaObject;
}

// B69380
// to polish: block left with break
s32 function_B69380(Object_4* self, Object_4* object, Object_4* object2) {
    do {
        s32 stricmp{};
        if (object->field_0 == 0) {
            stricmp = self->field_0 != 0 ? -1 : 0;
        }
        else {
            if (self->field_0 == 0) break;
            stricmp = exe::stricmp(object->field_4, self->field_4);
        }
        if (stricmp < 0) exe::function_B68130(object, self);
    } while (false);
    s32 stricmp2{};
    do {
        s32 stricmp3{};
        if (object2->field_0 == 0) {
            stricmp3 = object->field_0 != 0 ? -1 : 0;
        }
        else {
            if (object->field_0 == 0) {
                stricmp2 = self->field_0 != 0 ? -1 : 0;
                break;
            }
            stricmp3 = exe::stricmp(object2->field_4, object->field_4);
        }
        if (stricmp3 < 0) stricmp3 = exe::function_B68130(object2, object);
        if (object->field_0 == 0) {
            stricmp2 = self->field_0 != 0 ? -1 : 0;
        }
        else {
            if (self->field_0 == 0) return stricmp3;
            stricmp2 = exe::stricmp(object->field_4, self->field_4);
        }
    } while (false);
    if (stricmp2 >= 0) return stricmp2;
    const s32 result = exe::function_B68130(object, self);
    return result;
}

// B69420
// to polish: 6 places without a name, block left with break
void function_B69420(String* self, s32 extra, s32 arg1, s32 arg2, char* to) {
    String& string2 = argumentObject<String>(2);
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        s32 stricmp{};
        for (;;) {
            do {
                if (at<s32>(self, value * 8) == 0) {
                    stricmp = at<s32>(self, value * 8 + -8) != 0 ? -1 : 0;
                }
                else {
                    if (at<s32>(self, value * 8 + -8) == 0) {
                        value2 = value;
                        break;
                    }
                    stricmp = exe::stricmp(at<s32>(self, value * 8 + 4), at<s32>(self, value * 8 + -4));
                }
                value2 = stricmp >= 0 ? value : value - 1;
            } while (false);
            auto* string3 = self + value2;
            auto* string4 = self + value3;
            string4->assign(*string3);
            value = value2 * 2 + 2;
            if (value >= arg1) break;
            value3 = value2;
        }
        yes = value != arg1;
    }
    if (!yes) {
        auto* string5 = advance(self, arg1 * 8 + -8);
        auto* string6 = self + value2;
        string6->assign(*string5);
        value2 = arg1 - 1;
    }
    auto* characters = string2.characters.get();
    String string{};
    string.length = 0;
    string.characters.address = 0;
    if (&string != &string2) {
        exe::NativeString_Resize(&string, string2.length, 1);
        if (string2.length != 0) std::memcpy(string.characters.get(), characters, u32(string.length));
    }
    exe::function_B68220(self, value2, extra, string.length, string.characters);
    if (characters) {
        char* p = pointer<char>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
}

// B695E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_B695E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::fn_B695E0;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ebx;
    word14 = ebp;
    word18 = esi;
    word1C = edi;
    ebx = edx;
    edi = ecx;
    esi = arg1;
    ebp = 0;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB6962E;
    eax = memory<u32>(edi);
    word20 = 1;
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::fn_B695E0 + 0x37);  // NativeString_Resize
    if (memory<u32>(edi) == ebp) goto atB6962E;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word20 = eax;
    eax = memory<u32>(edi + 4);
    word24 = eax;
    word28 = ecx;
    enter(c, entry - 0x28, game::exe::fn::other::memcpy, game::exe::fn::script::fn_B695E0 + 0x4B);  // _memcpy
atB6962E:
    esi = (entry - 0x24);
    edx = entry + 8;
    { const u32 left = esi, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = ebp;
    memory<u32>(esi + 4) = ebp;
    ebp = arg3;
    arg1 = (entry - 0x24);
    if (zero) goto atB6966D;
    eax = arg2;
    word28 = 1;
    word2C = eax;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::fn_B695E0 + 0x76);  // NativeString_Resize
    if (arg2 == 0) goto atB6966D;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word28 = eax;
    word2C = ebp;
    word30 = ecx;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::script::fn_B695E0 + 0x8A);  // _memcpy
atB6966D:
    ebx -= edi;
    ebx = u32(s32(ebx) >> 3);
    word28 = ebx;
    edx = 0;
    ecx = edi;
    enter(c, entry - 0x28, game::exe::fn::script::fn_B69420, game::exe::fn::script::fn_B695E0 + 0x9C);
    { const u32 result = u32(ebp); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB6969F;
    edx = arg2;
    word20 = 1;
    edx += 1;
    word24 = edx;
    word28 = ebp;
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::fn_B695E0 + 0xB8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::fn_B695E0 + 0xBF);  // SizedStoragePool_ReturnBlock
atB6969F:
    ecx = wordC;
    edi = word1C;
    esi = word18;
    ebp = word14;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word10;
    c.esp = entry + 0x14; return;
}

// B696C0
// to polish: 3 places without a name
void function_B696C0(Object_4* self, Object_4* object, Object_4* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(self)) >> 3;
    if (value <= 40) {
        exe::function_B69380(self, object, object2);
        return;
    }
    const s32 value2 = value + 1;
    const s32 value3 = value2 + s32((value2 >> 31) & 7) >> 3;
    const s32 value4 = value3 * 8;
    const s32 value5 = value3 * 16;
    auto* object3 = advance(self, value4);
    exe::function_B69380(self, object3, advance(self, value5));
    exe::function_B69380(s32(addressOf(object)) - value4, object, advance(object, value4));
    Object_4* object4 = pointer<Object_4>(s32(addressOf(object2)) - value4);
    exe::function_B69380(s32(addressOf(object2)) - value5, object4, object2);
    exe::function_B69380(object3, object, object4);
}

// B69740
void function_B69740(String* self, s32 extra, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 3;
    s32 value2 = value - (value >> 31) >> 1;
    auto* string2 = self + value2;
    String string{};
    while (value2 > 0) {
        --string2;
        --value2;
        string.length = 0;
        string.characters.address = 0;
        string.assign(*string2);
        exe::function_B69420(self, value2, value, string.length, string.characters);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaObject_ResolveDotPath), "auto_script", "LuaObject_ResolveDotPath", GAME_MEMBER(LuaObject_ResolveDotPath)},
    {EXE_ROW(fn::script::fn_B69380), "auto_script", "function_B69380", GAME_REGISTERS(function_B69380)},
    {EXE_ROW(fn::script::fn_B69420), "auto_script", "function_B69420", GAME_REGISTERS(function_B69420)},
    {EXE_ROW(fn::script::fn_B695E0), "auto_script", "function_B695E0", enter_B695E0},
    {EXE_ROW(fn::script::fn_B696C0), "auto_script", "function_B696C0", GAME_REGISTERS(function_B696C0)},
    {EXE_ROW(fn::script::fn_B69740), "auto_script", "function_B69740", GAME_REGISTERS(function_B69740)},
};
extern "C" const x32::Fn k3a_00B68D70 = GAME_MEMBER(LuaObject_ResolveDotPath); extern "C" void k3_00B68D70(x32::Cpu& c) { k3a_00B68D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B69380 = GAME_REGISTERS(function_B69380); extern "C" void k3_00B69380(x32::Cpu& c) { k3a_00B69380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B69420 = GAME_REGISTERS(function_B69420); extern "C" void k3_00B69420(x32::Cpu& c) { k3a_00B69420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B695E0 = enter_B695E0; extern "C" void k3_00B695E0(x32::Cpu& c) { k3a_00B695E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B696C0 = GAME_REGISTERS(function_B696C0); extern "C" void k3_00B696C0(x32::Cpu& c) { k3a_00B696C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B69740 = GAME_REGISTERS(function_B69740); extern "C" void k3_00B69740(x32::Cpu& c) { k3a_00B69740(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
