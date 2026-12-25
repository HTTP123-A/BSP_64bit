// xshared8f7d00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared8f7d00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"
#include "../../../patches/image_id.h"

namespace game::xshared8f7d00e {
namespace {
// 8F7D00
void thunk_BSP_RandomThreads_UnregisterCurrent() {
    exe::RandomThreads_UnregisterCurrent();
}

// 8F7DB0
// to polish: 34 places without a name
void Startup_ResolveLanguage(Startup* self) {
    struct { String part; u8 rest[288]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 32) = 0;
    exe::NativeString_Assign(self, kText_english);
    at<s32>(&string, 32) = 1;
    call(imported(kImport_SHGetSpecialFolderPathA), 0, {0, advance(&string, 36), 5, 1});
    string.construct(pointer<char>(kText_Battlestations_Pacific));
    auto* characters = string.characters.get();
    at<s32>(&string, 8) = 0;
    at<s32>(&string, 12) = 0;
    exe::NativeString_Resize(advance(&string, 8), s32(std::strlen(as<char>(advance(&string, 36)))), 1);
    char* p = pointer<char>(at<s32>(&string, 12));
    const s32 value = at<s32>(&string, 8);
    if (p) std::memcpy(p, advance(&string, 36), u32(value + 1));
    exe::NativeString_Concat(advance(&string, 8), advance(&string, 20), &string);
    if (p) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, value + 1, 1);
    }
    if (characters) {
        const s32 value2 = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters2 = string.characters.get();
    MemoryBacking* length2 = pointer<MemoryBacking>(string.length);
    if (characters2) std::memcpy(characters2, pointer<void>(kText_options_txt), addressOf(advance(length2, 1)));
    if (length2) {
        const s32 value3 = at<s32>(&string, 20);
        exe::NativeString_Resize(advance(&string, 20), advance(length2, value3), 1);
        std::memcpy(pointer<void>(at<s32>(&string, 24) + value3), characters2, addressOf(length2));
    }
    if (characters2) {
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, advance(length2, 1), 1);
    }
    s32 value4 = at<s32>(&string, 24);
    if (value4 == 0) value4 = game::exe::var::data::data_F89984;
    const s32 fopen = exe::fopen(value4, kText_rt);
    if (fopen == 0) {
        if (call<s32>(imported(kImport_RegOpenKeyExA), 0, {-0x7FFFFFFE, kText_SOFTWARE_Eidos_Battlestations_Pacific, 0, 0x20019, advance(&string, 28)}) == 0) {
            at<s32>(&string, 8) = 1024;
            s32 local[256]{};
            if (call<s32>(imported(kImport_RegQueryValueExA), 0, {at<s32>(&string, 28), kText_language, 0, &string, local, advance(&string, 8)}) == 0 && string.length == 4) {
                const s32 value5 = *local - 1031;
                s32 value6{};
                switch (value5) {
                case 0: {
                    value6 = kText_german;
                    break;
                }
                case 3: {
                    value6 = kText_spanish;
                    break;
                }
                case 5: {
                    value6 = kText_french;
                    break;
                }
                case 9: {
                    value6 = kText_italian;
                    break;
                }
                default: {
                    value6 = kText_english;
                    break;
                }
                }
                exe::NativeString_AssignCString(self, value6);
            }
            call(imported(kImport_RegCloseKey), 0, {at<s32>(&string, 28)});
        }
    }
    else {
        exe::function_BFB72B(fopen, 0, 2);
        const s32 result = exe::function_BFB636(fopen);
        exe::function_BFB72B(fopen, 0, 0);
        auto* allocate2 = as<MemoryBacking>(allocate(16u));
        string.length = addressOf(allocate2);
        MemoryStream* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::MemoryBacking_Construct(allocate2, result);
        }
        exe::unmatched(construct->imports, 1, result, fopen);
        exe::function_BF8081(fopen);
        auto* fromBacking = exe::MemoryStream_CreateFromBacking(construct);
        struct { SceneTokenizer part; u8 rest[44]; } sceneTokenizer_{};   // 0x80C + 44 = 0x838, the exe's object (8D9F20 writes +0x830, +0x834), memguard ASan 24.12
        SceneTokenizer& sceneTokenizer = sceneTokenizer_.part;
        exe::SceneTokenizer_ConstructFromStream(&sceneTokenizer, fromBacking, 0);
        Object_4* object{};
        for (;;) {
            exe::SceneTokenizer_PeekToken(&sceneTokenizer);
            if (sceneTokenizer.field_80A != 0) break;
            auto* object2 = &sceneTokenizer.field_5;
            for (;;) {
                object = advance(object2, 1);
                if (object2->field_0 == 0) break;
                object2 = object;
            }
            if (object == &sceneTokenizer.field_6 && sceneTokenizer.reported == 0) break;
            if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(&sceneTokenizer), kText_Language) == 0) {
                exe::SceneTokenizer_ConsumeToken(&sceneTokenizer);
                exe::NativeString_AssignCString(self, exe::SceneTokenizer_ReadNonemptyString(&sceneTokenizer, advance(&string, 19)));
                break;
            }
            exe::SceneTokenizer_ConsumeToken(&sceneTokenizer);
        }
        const s32 global_CE2220 = g_CE2220;
        if (call<s32>(u32(global_CE2220), 0, {&construct->retainedMemory}) == 0) callVirtual(construct, 0 /* InvokeDeletingDestructor */);
        if (fromBacking && call<s32>(u32(global_CE2220), 0, {advance(fromBacking, 4)}) == 0) callVirtual(fromBacking, 0);
        exe::SceneTokenizer_Destroy(&sceneTokenizer);
    }
    advance(&string, 20)->destroy();
}

// 8F81F0
// to be polished: plain form, because: stack at join
void enter_8F81F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp -= 0xC48u;
    push(c, esi);
    push(c, edi);
    push(c, 8);
    push(c, 0);
    enter(c, esp, memory<u32>(game::exe::var::import::ole32_CoInitializeEx), game::exe::fn::other::BSP_WinMain + 0x12);
    if (s32(eax) < 0) goto at8F82CC;
    push(c, 0);
    push(c, 0);
    push(c, 0);
    push(c, 3);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    push(c, 0xFFFFFFFFu);
    push(c, 0);
    enter(c, esp, memory<u32>(game::exe::var::import::ole32_CoInitializeSecurity), game::exe::fn::other::BSP_WinMain + 0x32);
    if (s32(eax) < 0) goto at8F82CC;
    eax = esp + 8;
    push(c, eax);
    push(c, game::exe::var::rdata::rdata_D16844);
    push(c, 0x17u);
    push(c, 0);
    push(c, game::exe::var::rdata::rdata_D16A94);
    memory<u32>(esp + 0x1C) = 0;
    enter(c, esp, memory<u32>(game::exe::var::import::ole32_CoCreateInstance), game::exe::fn::other::BSP_WinMain + 0x5B);
    if (s32(eax) < 0) goto at8F82BC;
    ecx = esp + 0x38;
    push(c, ecx);
    push(c, 0xBFEu);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetCurrentDirectoryA), game::exe::fn::other::BSP_WinMain + 0x6F);
    edi = esp + 0x38;
    edi += 0xFFFFFFFFu;
at8F8266:
    setLow(eax, memory<u8>(edi + 1));
    edi += 1;
    if (u8(eax) != 0) goto at8F8266;
    ecx = 6;
    esi = game::exe::var::text::battlestationspacific_exe;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    memory<u16>(edi) = memory<u16>(esi); edi += 2; esi += 2;
    edx = esp + 0x38;
    push(c, edx);
    ecx = esp + 0x18;
    memory<u8>(edi) = memory<u8>(esi); edi += 1; esi += 1;
    enter(c, esp, game::exe::fn::other::BSP_WideString_ConstructFromCString, game::exe::fn::other::BSP_WinMain + 0x9D);  // WideString_ConstructFromCString
    ecx = memory<u32>(esp + 0x18);
    if (ecx != 0) goto at8F829A;
    ecx = game::exe::var::data::data_F89988;
at8F829A:
    eax = memory<u32>(esp + 8);
    edx = memory<u32>(eax);
    esi = esp + 0x10;
    push(c, esi);
    push(c, ecx);
    push(c, eax);
    eax = memory<u32>(edx + 0x18);
    enter(c, esp, eax, game::exe::fn::other::BSP_WinMain + 0xBC);
    if (memory<u32>(esp + 0x10) == 0) goto at8F82EE;
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_WideString_Destruct, game::exe::fn::other::BSP_WinMain + 0xCC);  // WideString_Destruct
at8F82BC:
    eax = memory<u32>(esp + 8);
    if (eax == 0) goto at8F82CC;
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 8);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::other::BSP_WinMain + 0xDC);
at8F82CC:
    enter(c, esp, memory<u32>(game::exe::var::import::ole32_CoUninitialize), game::exe::fn::other::BSP_WinMain + 0xE2);
    enter(c, esp, game::exe::fn::app::BSP_RandomThreads_Initialize, game::exe::fn::other::BSP_WinMain + 0xE7);  // RandomThreads_Initialize
    push(c, 1);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::other::BSP_WinMain + 0xEE);  // operator_new_00bf681b
    esi = eax;
    esp += 4;
    if (esi == 0) goto at8F82F5;
    enter(c, esp, game::exe::fn::shared::threadBegins, game::exe::fn::other::BSP_WinMain + 0xFC);  // RandomThreads_RegisterCurrent
    goto at8F82F7;
at8F82EE:
    push(c, 0);
    enter(c, esp, game::exe::fn::other::fn_BFBDBB, game::exe::fn::other::BSP_WinMain + 0x105);
at8F82F5:
    esi = 0;
at8F82F7:
    push(c, ebp);
    push(c, game::exe::var::text::MidwayThreadMutex);  // "MidwayThreadMutex"
    push(c, 1);
    push(c, 0);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_CreateMutexA), game::exe::fn::other::BSP_WinMain + 0x117);
    ebp = eax;
    if (ebp == 0) goto at8F83FC;
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetLastError), game::exe::fn::other::BSP_WinMain + 0x127);
    if (eax != 0xB7u) goto at8F83FC;
    ecx = esp + 0xC;
    enter(c, esp, game::exe::fn::other::BSP_Startup_ResolveLanguage, game::exe::fn::other::BSP_WinMain + 0x13B);  // Startup_ResolveLanguage
    push(c, game::exe::var::text::english);  // "english"
    ecx = esp + 0x10;
    esi = game::exe::var::rdata::rdata_D16A10;
    edi = game::exe::var::rdata::rdata_D16A00;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_WinMain + 0x153);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F8349;
    goto at8F83BA;
at8F8349:
    push(c, game::exe::var::text::french);  // "french"
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_WinMain + 0x167);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F8367;
    esi = game::exe::var::rdata::rdata_D16990;
    edi = game::exe::var::rdata::rdata_D1697C;
    goto at8F83BF;
at8F8367:
    push(c, game::exe::var::text::italian);  // "italian"
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_WinMain + 0x185);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F8385;
    esi = game::exe::var::rdata::rdata_D16920;
    edi = game::exe::var::rdata::rdata_D16910;
    goto at8F83BF;
at8F8385:
    push(c, game::exe::var::text::german);  // "german"
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_WinMain + 0x1A3);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F83A3;
    esi = game::exe::var::rdata::rdata_D168C0;
    edi = game::exe::var::rdata::rdata_D168B0;
    goto at8F83BF;
at8F83A3:
    push(c, game::exe::var::text::spanish);  // "spanish"
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::other::BSP_WinMain + 0x1C1);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F83BF;
    esi = game::exe::var::rdata::rdata_D16858;
at8F83BA:
    edi = game::exe::var::rdata::rdata_D16A00;
at8F83BF:
    push(c, 0x10u);
    push(c, edi);
    push(c, esi);
    push(c, 0);
    enter(c, esp, memory<u32>(game::exe::var::import::user32_MessageBoxW), game::exe::fn::other::BSP_WinMain + 0x1DB);
    ecx = memory<u32>(esp + 0x10);
    if (ecx == 0) goto at8F848B;
    eax = memory<u32>(esp + 0xC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_WinMain + 0x1F7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_WinMain + 0x1FE);  // SizedStoragePool_ReturnBlock
    ebp = pop(c);
    edi = pop(c);
    eax = 0;
    esi = pop(c);
    esp += 0xC48u;
    c.esp = esp + 0x14; return;
at8F83FC:
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetCurrentThread), game::exe::fn::other::BSP_WinMain + 0x212);
    enter(c, esp, game::exe::fn::files::BSP_GameResourceFactory_GetSingleton, game::exe::fn::other::BSP_WinMain + 0x220);  // GameResourceFactory_GetSingleton
    ecx = esp + 0x20;
    memory<u32>(game::exe::var::effects::resourceKind) = eax;
    enter(c, esp, game::exe::fn::app::BSP_Application_Construct, game::exe::fn::other::BSP_WinMain + 0x22E);  // Application_Construct
    push(c, IMAGE_COMMAND_LINE);
    push(c, 0);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::app::BSP_Application_Initialize, game::exe::fn::other::BSP_WinMain + 0x23E);  // Application_Initialize
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_Platform_RunLoopDispatch, game::exe::fn::other::BSP_WinMain + 0x247);  // Platform_RunLoopDispatch
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::app::BSP_Application_Shutdown, game::exe::fn::other::BSP_WinMain + 0x250);  // Application_Shutdown
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::app::BSP_Application_Destruct, game::exe::fn::other::BSP_WinMain + 0x259);  // Application_Destruct
    ecx = memory<u32>(game::exe::var::shared::singletons);
    if (ecx == 0) goto at8F846D;
    edi = ecx;
    enter(c, esp, game::exe::fn::app::BSP_SingletonLifetime_Destroy, game::exe::fn::other::BSP_WinMain + 0x26A);  // SingletonLifetime_Destroy
    push(c, edi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_WinMain + 0x270);  // _free
    esp += 4;
    memory<u32>(game::exe::var::shared::singletons) = 0;
at8F846D:
    push(c, ebp);
    enter(c, esp, memory<u32>(game::exe::var::imports::closeHandle), game::exe::fn::other::BSP_WinMain + 0x284);
    if (esi == 0) goto at8F8486;
    enter(c, esp, game::exe::fn::shared::threadEnds, game::exe::fn::other::BSP_WinMain + 0x28D);  // RandomThreads_UnregisterCurrent
    push(c, esi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_WinMain + 0x293);  // _free
    esp += 4;
at8F8486:
    enter(c, esp, game::exe::fn::app::BSP_RandomThreads_Shutdown, game::exe::fn::other::BSP_WinMain + 0x29B);  // RandomThreads_Shutdown
at8F848B:
    ebp = pop(c);
    edi = pop(c);
    eax = 0;
    esi = pop(c);
    esp += 0xC48u;
    c.esp = esp + 0x14; return;
}

// 8FB4B0
void thunk_destroy_cstring_key(s32 value) {
    exe::destroy_cstring_key(value);
}

// 90D340
LuaObjectHolder* function_90D340(LuaObjectHolder* self, u32 arg1) {
    self->field_0 = kTable_LuaObjectHolder;
    exe::LuaObjectVector_Tidy(&self->field_4);
    self->field_0 = kTable_PlayerProfile;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 90E740
void* function_90E740(Object_12* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_13 part; u8 rest[4]; } local_{};
    Object_13& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0.0f;
        auto* result = exe::function_90DE80(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 911890
void* function_911890(Object_16* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_17 local3{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        auto* result = exe::function_5827F0();
        local3.field_4.address = addressOf(result);
        result->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        local3.field_C = *key;
        exe::function_58D4B0(&local3.field_10, &local3);
        auto* result2 = exe::function_9114E0(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::STL_MissionScalarTree_EraseRange(&local3.field_10, local2, &local3.field_10, *child_14, &local3.field_10, child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::STL_MissionScalarTree_EraseRange(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 915610
void* function_915610(Object_21* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_22 local3{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        auto* result = exe::function_5827A0();
        local3.field_4.address = addressOf(result);
        result->field_1D = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        local3.field_C = *key;
        exe::function_591D90(&local3.field_10, &local3);
        auto* result2 = exe::function_915450(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::STL_MissionNestedCounterTree_EraseRange(&local3.field_10, local2, &local3.field_10, *child_14, &local3.field_10, child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::STL_MissionNestedCounterTree_EraseRange(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 922950
WatchList* function_922950(WatchList* self, u32 arg1) {
    auto* pooledStringList = &self->field_4;
    self->field_0 = kTable_WatchList;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 923620
void SingletonResetBase0109ce90(BSP* self) {
    g_109CE90 = 0;
    self->model = kText_A;
}

// 923680
void SingletonResetBase00f899ec(BSP* self) {
    g_F899EC = 0;
    self->model = kText_A;
}

// 92BE90
s32 function_92BE90(Object_29* self) {
    return self->field_374;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::thunk_BSP_RandomThreads_UnregisterCurrent), "auto_mixed", "thunk_BSP_RandomThreads_UnregisterCurrent", GAME_STDCALL(thunk_BSP_RandomThreads_UnregisterCurrent)},
    {EXE_ROW(fn::other::BSP_Startup_ResolveLanguage), "auto_mixed", "Startup_ResolveLanguage", GAME_MEMBER(Startup_ResolveLanguage)},
    {s32(game::exe::fn::other::BSP_WinMain), "auto_mixed", "WinMain", enter_8F81F0},
    {EXE_ROW(fn::mixed::thunk_destroy_cstring_key), "auto_mixed", "thunk_destroy_cstring_key", GAME_MEMBER(thunk_destroy_cstring_key)},
    {EXE_ROW(fn::mixed::function_90D340), "auto_mixed", "function_90D340", GAME_MEMBER(function_90D340)},
    {EXE_ROW(fn::score::ofKind), "auto_mixed", "function_90E740", GAME_MEMBER(function_90E740)},
    {EXE_ROW(fn::shared::fn_911890), "auto_mixed", "function_911890", GAME_MEMBER(function_911890)},
    {EXE_ROW(fn::mixed::function_915610), "auto_mixed", "function_915610", GAME_MEMBER(function_915610)},
    {EXE_ROW(fn::mixed::function_922950), "auto_mixed", "function_922950", GAME_MEMBER(function_922950)},
    {EXE_ROW(fn::mixed::SingletonResetBase0109ce90), "auto_mixed", "SingletonResetBase0109ce90", GAME_MEMBER(SingletonResetBase0109ce90)},
    {EXE_ROW(fn::mixed::SingletonResetBase00f899ec), "auto_mixed", "SingletonResetBase00f899ec", GAME_MEMBER(SingletonResetBase00f899ec)},
    {EXE_ROW(fn::unitLife::hasBreakPointsB), "auto_mixed", "function_92BE90", GAME_MEMBER(function_92BE90)},
};
extern "C" const x32::Fn k3a_0090E740 = GAME_MEMBER(function_90E740); extern "C" void k3_0090E740(x32::Cpu& c) { k3a_0090E740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00911890 = GAME_MEMBER(function_911890); extern "C" void k3_00911890(x32::Cpu& c) { k3a_00911890(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
