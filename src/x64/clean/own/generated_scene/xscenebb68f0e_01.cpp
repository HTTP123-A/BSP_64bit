// xscenebb68f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebb68f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebb68f0e {
namespace {
// BB68F0
// to polish: 3 places without a name
bool MpakProvider_SelectMemberDirectory(MpakProvider* self, String* string, String* string2) {
    struct { String part; u8 rest[12]; } string3_{};
    String& string3 = string3_.part;
    string3.length = 0;
    string3.characters.address = 0;
    String* resize{};
    if (&string3 == string) {
        resize = &string3;
    }
    else {
        resize = exe::NativeString_Resize(&string3, string->length, 1);
        if (string->length != 0) {
            resize = as<String>(std::memcpy(string3.characters.get(), string->characters.get(), u32(string3.length)));
        }
    }
    auto* object = &self->field_2C;
    auto* child_8 = object->field_8.get();
    at<s32>(&string3, 8) = 0;
    at<s32>(&string3, 12) = 0;
    at<s32>(&string3, 16) = 0;
    if (at<u32>(object, 4) > addressOf(child_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* mpakDirectoryVector_4 = object->mpakDirectoryVector_4.get();
    if (addressOf(mpakDirectoryVector_4) > at<u32>(object, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* member = exe::MpakDirectoryVector_FindMember(mpakDirectoryVector_4, child_8, resize, &string3);
    exe::MpakDirectoryRecord_Destroy(&string3, child_8);
    auto* child_82 = object->field_8.get();
    if (at<u32>(object, 4) > addressOf(child_82)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(object) == 0 || addressOf(object) != addressOf(object)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (member == child_82) return false;
    if (addressOf(object) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(member) >= at<u32>(object, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
    self->field_3C.address = addressOf(member);
    string2->assign(*member);
    return true;
}

// BB6A50
// to polish: 8 places without a name
void function_BB6A50(String* string, String* string2, String* string3) {
    const s32 value = addressOf(advance(string3, 20));
    for (; string != string2; string = advance(string, 36)) {
        string->assign(*string3);
        at<s32>(string, 8) = at<s32>(string3, 8);
        at<s32>(string, 12) = at<s32>(string3, 12);
        at<u8>(string, 16) = at<u8>(string3, 16);
        exe::function_BB6310(advance(string, 20), value);
    }
}

// BB7020
String* function_BB7020(Object_6* self, String* string, u32 arg2, MpakFileRecord* mpakFileRecord) {
    exe::function_BB6CD0(string, arg2, mpakFileRecord, self, mpakFileRecord, addressOf(self) & 0xFFFFFF00u);
    return advance(string, s32(arg2) * 36);
}

// BB7120
MpakDirectoryRecord* function_BB7120(Object_8* self, MpakDirectoryRecord* mpakDirectoryRecord, String* string, MpakDirectoryRecord* mpakDirectoryRecord2) {
    exe::function_BB6F00(mpakDirectoryRecord, string, mpakDirectoryRecord2, self, mpakDirectoryRecord2, addressOf(self) & 0xFFFFFF00u);
    return advance(mpakDirectoryRecord, s32(addressOf(string)) * 20);
}

// BB7160
void function_BB7160(String* string, MpakDirectoryRecord* mpakDirectoryRecord, MpakDirectoryRecord* mpakDirectoryRecord2) {
    for (; mpakDirectoryRecord != mpakDirectoryRecord2; mpakDirectoryRecord = advance(mpakDirectoryRecord, 20)) {
        exe::MpakDirectoryRecord_Destroy(mpakDirectoryRecord, string);
    }
}

// BB7240
// to polish: 7 places without a name
void function_BB7240(Object_6* self, u32, String* string, u32 arg3, s32 arg4) {
    struct { MpakFileRecord part; u8 rest[4]; } mpakFileRecord_{};
    MpakFileRecord& mpakFileRecord = mpakFileRecord_.part;
    mpakFileRecord.field_28.address = addressOf(self);
    exe::MpakFileRecord_CopyConstruct(&mpakFileRecord, arg4);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(child_4))) / 36;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 36;
            value3 = value4;
        }
        if (u32(s32(maxItems(36)) - value3) < arg3) exe::function_BB5D20();
        s32 value5{};
        if (!child_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 36;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            const u32 value7 = s32(addressOf(child_8) - addressOf(string)) / 36;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 36;
                String* string2 = pointer<String>(s32(addressOf(child_8)) - value8);
                self->field_8.address = addressOf(exe::function_BB7190(self, string2, child_8, child_8));
                exe::function_BB6ED0(string, string2, child_8);
                exe::function_BB6A50(string, advance(string, value8), &mpakFileRecord);
            }
            else {
                const s32 value9 = arg3 * 36;
                exe::function_BB7190(self, string, child_8, advance(string, value9));
                auto* child_82 = self->field_8.get();
                const s32 value10 = s32(addressOf(child_82) - addressOf(string)) / 36;
                exe::function_BB7020(self, child_82, s32(arg3) - value10, &mpakFileRecord);
                self->field_8.address = addressOf(advance(self->field_8.get(), value9));
                exe::function_BB6A50(string, s32(self->field_8.address) - value9, &mpakFileRecord);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(36)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!child_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 36;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::STL_Vector_Size(self) + s32(arg3));
            }
            auto* result = exe::function_BB4400(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            mpakFileRecord.field_24 = 0;
            auto* result2 = exe::function_BB7020(self, exe::function_BB6BD0(child_42, string, result, self, result, at<s32>(&mpakFileRecord, 36)), arg3, &mpakFileRecord);
            auto* child_83 = self->field_8.get();
            mpakFileRecord.field_24 = 0;
            exe::function_BB6BD0(string, child_83, result2, self, result2, at<s32>(&mpakFileRecord, 36));
            auto* child_43 = self->field_4.get();
            s32 value14{};
            if (!child_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->field_8.address - addressOf(child_43)) / 36;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (child_43) {
                exe::STL_MpakFileRange_Destroy(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 36));
            self->field_8.address = addressOf(advance(result, value16 * 36));
            self->field_4.address = addressOf(result);
        }
    }
    const s32 value_18 = mpakFileRecord.field_18;
    if (value_18 != 0) exe::free(value_18);
    auto* sizedStoragePool_4 = mpakFileRecord.sizedStoragePool_4.get();
    mpakFileRecord.field_18 = 0;
    mpakFileRecord.field_1C = 0;
    mpakFileRecord.field_20 = 0;
    if (sizedStoragePool_4) {
        const s32 value17 = mpakFileRecord.field_0 + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value17, 1);
    }
}

// BB7640
// to polish: 10 places without a name
void function_BB7640(Object_8* self, u32, MpakDirectoryRecord* mpakDirectoryRecord, String* string, s32 arg4) {
    struct { MpakDirectoryRecord part; u8 rest[4]; } mpakDirectoryRecord2_{};
    MpakDirectoryRecord& mpakDirectoryRecord2 = mpakDirectoryRecord2_.part;
    mpakDirectoryRecord2.field_18.address = addressOf(self);
    exe::MpakDirectoryRecord_CopyConstruct(&mpakDirectoryRecord2, arg4);
    auto* mpakDirectoryRecord_4 = self->mpakDirectoryRecord_4.get();
    u32 value{};
    if (!mpakDirectoryRecord_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(mpakDirectoryRecord_4))) / 20;
        value = value2;
    }
    if (string) {
        s32 value3{};
        if (!mpakDirectoryRecord_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->mpakDirectoryRecord_8.address - addressOf(mpakDirectoryRecord_4)) / 20;
            value3 = value4;
        }
        if (u32(s32(maxItems(20)) - value3) < addressOf(string)) exe::function_BB5D90();
        s32 value5{};
        if (!mpakDirectoryRecord_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->mpakDirectoryRecord_8.address - addressOf(mpakDirectoryRecord_4)) / 20;
            value5 = value6;
        }
        if (value >= addressOf(advance(string, value5))) {
            auto* mpakDirectoryRecord_8 = self->mpakDirectoryRecord_8.get();
            const u32 value7 = s32(addressOf(mpakDirectoryRecord_8) - addressOf(mpakDirectoryRecord)) / 20;
            if (value7 >= addressOf(string)) {
                const s32 value8 = s32(addressOf(string)) * 20;
                MpakDirectoryRecord* mpakDirectoryRecord3 = pointer<MpakDirectoryRecord>(s32(addressOf(mpakDirectoryRecord_8)) - value8);
                self->mpakDirectoryRecord_8.address = addressOf(exe::function_BB7550(self, mpakDirectoryRecord3, mpakDirectoryRecord_8, mpakDirectoryRecord_8));
                exe::function_BB6A20(mpakDirectoryRecord, mpakDirectoryRecord3, mpakDirectoryRecord_8);
                string = as<String>(advance(mpakDirectoryRecord, value8));
                exe::function_BB6280(mpakDirectoryRecord, string, &mpakDirectoryRecord2);
            }
            else {
                const s32 value9 = s32(addressOf(string)) * 20;
                exe::function_BB7550(self, mpakDirectoryRecord, mpakDirectoryRecord_8, advance(mpakDirectoryRecord, value9));
                auto* mpakDirectoryRecord_82 = self->mpakDirectoryRecord_8.get();
                const s32 value10 = s32(addressOf(mpakDirectoryRecord_82) - addressOf(mpakDirectoryRecord)) / 20;
                string = pointer<String>(s32(addressOf(string)) - value10);
                exe::function_BB7120(self, mpakDirectoryRecord_82, string, &mpakDirectoryRecord2);
                self->mpakDirectoryRecord_8.address = addressOf(advance(self->mpakDirectoryRecord_8.get(), value9));
                exe::function_BB6280(mpakDirectoryRecord, s32(self->mpakDirectoryRecord_8.address) - value9, &mpakDirectoryRecord2);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(20)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!mpakDirectoryRecord_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->mpakDirectoryRecord_8.address - addressOf(mpakDirectoryRecord_4)) / 20;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < addressOf(advance(string, value12))) {
                bad_alloc_std = as<Bad_alloc_std>(advance(string, exe::STL_Vector_Size_BB41E0(self)));
            }
            auto* result = exe::function_BB4460(bad_alloc_std);
            auto* mpakDirectoryRecord_42 = self->mpakDirectoryRecord_4.get();
            mpakDirectoryRecord2.field_14 = 0;
            auto* result2 = exe::function_BB7120(self, exe::function_BB6DD0(mpakDirectoryRecord_42, mpakDirectoryRecord, result, self, result, at<s32>(&mpakDirectoryRecord2, 20)), string, &mpakDirectoryRecord2);
            auto* mpakDirectoryRecord_83 = self->mpakDirectoryRecord_8.get();
            mpakDirectoryRecord2.field_14 = 0;
            exe::function_BB6DD0(mpakDirectoryRecord, mpakDirectoryRecord_83, result2, self, result2, at<s32>(&mpakDirectoryRecord2, 20));
            auto* mpakDirectoryRecord_43 = self->mpakDirectoryRecord_4.get();
            s32 value14{};
            if (!mpakDirectoryRecord_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->mpakDirectoryRecord_8.address - addressOf(mpakDirectoryRecord_43)) / 20;
                value14 = value15;
            }
            string = advance(string, value14);
            if (mpakDirectoryRecord_43) {
                exe::function_BB7160(mpakDirectoryRecord_43, self->mpakDirectoryRecord_8);
                exe::free(self->mpakDirectoryRecord_4);
            }
            self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 20));
            self->mpakDirectoryRecord_8.address = addressOf(advance(result, s32(addressOf(string)) * 20));
            self->mpakDirectoryRecord_4.address = addressOf(result);
        }
    }
    exe::MpakDirectoryRecord_Destroy(&mpakDirectoryRecord2, string);
}

// BB7920
void MpakProvider_Destroy(MpakProvider* self) {
    self->field_0 = kTable_MpakProvider;
    auto* child_14 = self->field_14.get();
    s32 result = call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_14, 4)});
    if (result == 0) result = callVirtual<s32>(child_14, 0);
    exe::function_4254B0(result, kText_PAK);
    exe::STL_MpakDirectoryVector_Destroy(&self->field_2C);
    const s32 value_4 = self->field_1C.field_4;
    auto* object = &self->field_1C;
    if (value_4 != 0) {
        exe::STL_MpakFileRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::FileProviderBase_Destroy(self);
}

// BB7A00
Object_13* MpakProvider_ClearResultDefault(Object_13* actualOutput, u32) {
    actualOutput->field_10 = 0;
    actualOutput->field_C = 0;
    actualOutput->field_8 = 0;
    actualOutput->field_4 = 0;
    actualOutput->field_0 = 0;
    return actualOutput;
}

// BB8240
MpakProvider* MpakProvider_Construct(MpakProvider* self, MpakProvider* actualSystemName) {
    exe::FileProviderBase_Construct(self, actualSystemName);
    self->field_0 = kTable_MpakProvider;
    auto* singleton = exe::PakArchiveRegistry_GetSingleton(0);
    self->field_18 = singleton->field_C;
    self->field_1C.field_4 = 0;
    self->field_1C.field_8 = 0;
    self->field_1C.field_C = 0;
    self->field_2C.mpakDirectoryVector_4.address = 0;
    self->field_2C.field_8.address = 0;
    self->field_38 = 0;
    self->field_3C.address = 0;
    self->field_40 = 0;
    s32 value_4 = actualSystemName->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_10904F0;
    exe::function_4254B0_2(value_4, kText_PAK_begin_s, value_4);
    self->field_14.address = addressOf(callVirtual<Object_12*>(g_109CEEC.get(), 1, {&self->field_8, 2}));
    exe::MpakProvider_LoadDirectory(self);
    return self;
}

// BB82F0
void MpakProvider_ReplaceCached(MpakProvider* self) {
    auto* object_15 = g_10904E0.get();
    call(imported(kImport_EnterCriticalSection), 0, {object_15});
    ++object_15->field_18;
    const s32 value_4 = self->field_4;
    if (value_4 != 0 && exe::stricmp(value_4, s32(game::exe::var::strings::empty)) != 0) {
        auto* allocate2 = as<MpakProvider>(allocate(68u));
        MpakProvider* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::MpakProvider_Construct(allocate2, self);
        }
        g_10904DC.address = addressOf(construct);
    }
    else {
        g_10904DC.address = 0;
    }
    auto* object_152 = g_10904E0.get();
    --object_152->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {object_152});
}

// BB83A0
// to polish: block left with break
MpakProvider* MpakProviderFactory_Create(String* string, u32) {
    String string2{};
    s32 value{};
    u32 value2{};
    do {
        string2.length = 0;
        const s32 length2 = string->length;
        if (u32(length2) <= 4u) {
            value2 = 0u;
        }
        else {
            if (exe::NativeString_EqualsCStringInsensitive(exe::NativeString_Substring(string, &string2, length2 - 5, 0x7fffffff), kText_mpak)) {
                value2 = 1u;
                value = 1;
                break;
            }
            value2 = 1u;
        }
        value = 0;
    } while (false);
    if (value2 & 1) string2.destroy();
    if (u8(value) != 0) {
        auto* object_15 = g_10904E0.get();
        call(imported(kImport_EnterCriticalSection), 0, {object_15});
        ++object_15->field_18;
        auto* object_152 = g_10904E0.get();
        auto* mpakProvider = g_10904DC.get();
        --object_152->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {object_152});
        if (mpakProvider) {
            exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
            exe::MpakProvider_ReplaceCached(&string2);
            string2.destroy();
            return mpakProvider;
        }
        auto* allocate2 = as<MpakProvider>(allocate(68u));
        if (allocate2) return exe::MpakProvider_Construct(allocate2, string);
    }
    return nullptr;
}

// ---- functions whose arguments come in registers
void enter_BB7160(Cpu& c) { enterPrivate(c, 2, [&] { return function_BB7160(incoming<String*>(c.ebx), incomingArgument<MpakDirectoryRecord*>(c, 0), incomingArgument<MpakDirectoryRecord*>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::MpakProvider_SelectMemberDirectory), "auto_scene", "MpakProvider_SelectMemberDirectory", GAME_MEMBER(MpakProvider_SelectMemberDirectory)},
    {EXE_ROW(fn::scene::fn_BB6A50), "auto_scene", "function_BB6A50", GAME_CDECL(function_BB6A50)},
    {EXE_ROW(fn::scene::fn_BB7020), "auto_scene", "function_BB7020", GAME_MEMBER(function_BB7020)},
    {EXE_ROW(fn::scene::fn_BB7120), "auto_scene", "function_BB7120", GAME_MEMBER(function_BB7120)},
    {s32(game::exe::fn::scene::fn_BB7160), "auto_scene", "function_BB7160", enter_BB7160},
    {EXE_ROW(fn::scene::function_BB7240), "auto_scene", "function_BB7240", GAME_MEMBER(function_BB7240)},
    {EXE_ROW(fn::scene::function_BB7640), "auto_scene", "function_BB7640", GAME_MEMBER(function_BB7640)},
    {EXE_ROW(fn::scene::MpakProvider_Destroy), "auto_scene", "MpakProvider_Destroy", GAME_MEMBER(MpakProvider_Destroy)},
    {EXE_ROW(fn::scene::MpakProvider_ClearResultDefault), "auto_scene", "MpakProvider_ClearResultDefault", GAME_STDCALL(MpakProvider_ClearResultDefault)},
    {EXE_ROW(fn::files::BSP_MpakProvider_Construct), "auto_scene", "MpakProvider_Construct", GAME_MEMBER(MpakProvider_Construct)},
    {EXE_ROW(fn::files::BSP_MpakProvider_ReplaceCached), "auto_scene", "MpakProvider_ReplaceCached", GAME_MEMBER(MpakProvider_ReplaceCached)},
    {EXE_ROW(fn::scene::MpakProviderFactory_Create), "auto_scene", "MpakProviderFactory_Create", GAME_STDCALL(MpakProviderFactory_Create)},
};
extern "C" const x32::Fn k3a_00BB6A50 = GAME_CDECL(function_BB6A50); extern "C" void k3_00BB6A50(x32::Cpu& c) { k3a_00BB6A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB7020 = GAME_MEMBER(function_BB7020); extern "C" void k3_00BB7020(x32::Cpu& c) { k3a_00BB7020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB7120 = GAME_MEMBER(function_BB7120); extern "C" void k3_00BB7120(x32::Cpu& c) { k3a_00BB7120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB8240 = GAME_MEMBER(MpakProvider_Construct); extern "C" void k3_00BB8240(x32::Cpu& c) { k3a_00BB8240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB82F0 = GAME_MEMBER(MpakProvider_ReplaceCached); extern "C" void k3_00BB82F0(x32::Cpu& c) { k3a_00BB82F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BB7160 = &::game::xscenebb68f0e::enter_BB7160; extern "C" void k3_00BB7160(x32::Cpu& c) { k3a_00BB7160(c); }   // K3 direct target (batch 6: adapter of this module)
