// xships846320e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships846320e_calls.h"
#include "../auto/plain_support.h"

namespace game::xships846320e {
namespace {
// 846320
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_846320(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    fpu.push(part<float>(arg1, 0));
    word58 = ebp;
    ebp = ecx;
    word5C = ecx;
    part<float>(word5C, 0) = float(fpu.pop());
    word54 = ebp;
    enter(c, entry - 0x5C, game::exe::fn::ship::stepShip, game::exe::fn::ships::Shipyard_TickAdvance + 0x17);  // UnitGameObject_TickAdvance
    if (memory<u8>(ebp - 0x2B3) != 0) goto at846631;
    word5C = ebx;
    ebp += 0x470u;
    word60 = esi;
    esi = memory<u32>(ebp + 4);
    ebx = 0;
    { const u32 left = esi, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    arg1 = ebx;
    if (carry || zero) goto at84635F;
    enter(c, entry - 0x60, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x3F);  // LIBCRT_unmatched_00bf6713
at84635F:
    word64 = edi;
at846360:
    edi = memory<u32>(ebp + 8);
    if (memory<u32>(ebp + 4) <= edi) goto at84636D;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x4D);  // LIBCRT_unmatched_00bf6713
at84636D:
    if (ebp == ebp) goto at846376;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x56);  // LIBCRT_unmatched_00bf6713
at846376:
    if (esi == edi) goto at8464B4;
    if (esi < memory<u32>(ebp + 8)) goto at846388;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x68);  // LIBCRT_unmatched_00bf6713
at846388:
    if (memory<u32>(esi + 0xC) != ebx) goto at8463BE;
    eax = memory<u32>(esi + 4);
    if (memory<u8>(eax + 0x5C) == u8(ebx)) goto at8464A2;
    if (memory<u8>(eax + 0x5D) != u8(ebx)) goto at8464A2;
    if (memory<u8>(eax + 0x60) != u8(ebx)) goto at8464A2;
    if (memory<u8>(eax + 0x5E) != u8(ebx)) goto at8464A2;
    arg1 += 1;
    goto at8464A2;
at8463BE:
    ecx = memory<u32>(esi + 8);
    word68 = ebx;
    eax = entry - 0x30;
    word6C = eax;
    ecx += 0x1E4u;
    enter(c, entry - 0x6C, game::exe::fn::planes::pointOfPath, game::exe::fn::ships::Shipyard_TickAdvance + 0xB2);  // ScenePath_TransformPointToWorld
    word68 = 1;
    ecx = entry - 0x24;
    word6C = ecx;
    ecx = memory<u32>(esi + 8);
    ecx += 0x1E4u;
    edi = eax;
    enter(c, entry - 0x6C, game::exe::fn::planes::pointOfPath, game::exe::fn::ships::Shipyard_TickAdvance + 0xC9);  // ScenePath_TransformPointToWorld
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    edi = memory<u32>(esi + 0xC);
    { const u8 left = memory<u8>(edi + 0xC8), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(part<float>(word48, 0));
    fpu.push(part<float>(word40, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4C, 0) = float(fpu.pop());
    if (!zero) goto at846437;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::Shipyard_TickAdvance + 0x117);  // EntityPose_RefreshWorld
at846437:
    ecx = memory<u32>(esi + 8);
    word68 = ebx;
    edx = entry - 0x18;
    word6C = edx;
    ecx += 0x1E4u;
    enter(c, entry - 0x6C, game::exe::fn::planes::pointOfPath, game::exe::fn::ships::Shipyard_TickAdvance + 0x12B);  // ScenePath_TransformPointToWorld
    fpu.push(memory<float>(edi + 0xFC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 4));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu.push(part<float>(word3C, 0));
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    fpu.push(part<float>(word50, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at8464A2;
    memory<u32>(esi + 0xC) = ebx;
at8464A2:
    if (esi < memory<u32>(ebp + 8)) goto at8464AC;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x18C);  // LIBCRT_unmatched_00bf6713
at8464AC:
    esi += 0x10u;
    goto at846360;
at8464B4:
    ebp = word54;
    esi = memory<u32>(ebp + 0x484);
    ebp += 0x480u;
    if (esi <= memory<u32>(ebp + 8)) goto at8464CE;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x1AE);  // LIBCRT_unmatched_00bf6713
at8464CE:
    ebx = 2;
at8464D3:
    edi = memory<u32>(ebp + 8);
    if (memory<u32>(ebp + 4) <= edi) goto at8464E0;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x1C0);  // LIBCRT_unmatched_00bf6713
at8464E0:
    if (ebp == ebp) goto at8464E9;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x1C9);  // LIBCRT_unmatched_00bf6713
at8464E9:
    if (esi == edi) goto at84662E;
    if (esi < memory<u32>(ebp + 8)) goto at8464FB;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x1DB);  // LIBCRT_unmatched_00bf6713
at8464FB:
    edi = 0;
    if (memory<u32>(esi + 4) != 3) goto at8465FC;
    eax = memory<u32>(esi + 0x2C);
    if (memory<u32>(eax + 0xC) != edi) goto at8465FC;
    memory<u32>(esi + 4) = 4;
    memory<u32>(esi + 0x2C) = edi;
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(ecx + 0x1FE4) == ebx) goto at8465F7;
    if (memory<u32>(esi + 0x48) == edi) goto at8465F7;
    ecx = memory<u32>(esi + 0x30);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    word68 = 6;
    enter(c, entry - 0x68, eax, game::exe::fn::ships::Shipyard_TickAdvance + 0x224);
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(esi + 0x48);
    wordC = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    part<u16>(word18, 0) = u16(u16(edi));
    word8 = x0.u[0];
    word14 = eax;
    if (zero) goto at8465B9;
    if (eax != edi) goto at84659A;
    word68 = 1;
    edx = entry - 0x18;
    word6C = edx;
    part<u8>(word18, 0) = u8(0);
    part<u16>(word18, 2) = u16(u16(edi));
    word70 = game::exe::var::attackMoveOrder;
    goto at8465E6;
at84659A:
    word68 = 1;
    edx = entry - 0x18;
    part<u8>(word18, 0) = u8(1);
    setWord(ecx, memory<u16>(eax + 0x174));
    word6C = edx;
    part<u16>(word18, 2) = u16(u16(ecx));
    word70 = game::exe::var::attackMoveOrder;
    goto at8465E6;
at8465B9:
    if (eax != edi) goto at8465C9;
    part<u8>(word18, 0) = u8(0);
    part<u16>(word18, 2) = u16(u16(edi));
    goto at8465DA;
at8465C9:
    part<u8>(word18, 0) = u8(1);
    setWord(eax, memory<u16>(eax + 0x174));
    part<u16>(word18, 2) = u16(u16(eax));
at8465DA:
    word68 = 1;
    ecx = entry - 0x18;
    word6C = ecx;
    word70 = game::exe::var::orders;
at8465E6:
    x0 = {};
    ecx = memory<u32>(esi + 0x30);
    word4 = x0.u[0];
    enter(c, entry - 0x70, game::exe::fn::unit::orderGiven, game::exe::fn::ships::Shipyard_TickAdvance + 0x2D7);  // Entity_IssueCommand
at8465F7:
    arg1 += 1;
at8465FC:
    if (memory<u32>(esi + 4) != ebx) goto at84661C;
    if (s32(arg1) <= s32(edi)) goto at84661C;
    ecx = word54;
    word68 = esi;
    ecx += 0xFFFFFCF0u;
    enter(c, entry - 0x68, game::exe::fn::ships::BSP_Shipyard_CreateLaunchedUnit, game::exe::fn::ships::Shipyard_TickAdvance + 0x2F7);  // Shipyard_CreateLaunchedUnit
    arg1 -= 1;
at84661C:
    if (esi < memory<u32>(ebp + 8)) goto at846626;
    enter(c, entry - 0x64, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::Shipyard_TickAdvance + 0x306);  // LIBCRT_unmatched_00bf6713
at846626:
    esi += 0x4Cu;
    goto at8464D3;
at84662E:
    edi = word64;
    esi = word60;
    ebx = word5C;
at846631:
    ebp = word58;
    c.esp = entry + 8; return;
}


// 846640
// to polish: 4 places without a name
u8 Shipyard_ReadStockProperties(Shipyard* self, LuaObject* luaObject, Object_14* object) {
    exe::Unit_GetPropertyReconLevel(self, luaObject, object);
    s32 value_4 = object->field_4;
    String string{};
    String string2{};
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    if (value_4 != 0) {
        value_4 = exe::stricmp(value_4, kText_stock) == 0;
        if (u8(value_4) != 0) {
            exe::LuaObject_NewTable(luaObject, &luaObject3);
            auto* p = &self->field_770;
            Object_16* object2 = pointer<Object_16>(at<s32>(p, 4));
            s32 value = 1;
            checked::checkIteratorRange(addressOf(object2), at<u32>(p, 8));
            for (;;) {
                Object_16* object3 = pointer<Object_16>(at<s32>(p, 8));
                checked::checkIteratorRange(at<u32>(p, 4), addressOf(object3));
                checked::checkIteratorOwner(addressOf(p), addressOf(p));
                if (object2 == object3) break;
                checked::checkIterator(addressOf(p) != 0);
                checked::checkIterator(addressOf(object2) < at<u32>(p, 8));
                exe::LuaObject_SetNewTableAtIndex(&luaObject3, value);
                exe::LuaObject_GetByIndex(&luaObject3, &luaObject2, value);
                ++value;
                string.construct(pointer<char>(kText_classid));
                exe::LuaObject_SetNativeStringInteger(&luaObject2, &string, object2->field_4->field_70);
                string.destroy();
                string2.construct(pointer<char>(kText_count));
                exe::LuaObject_SetNativeStringInteger(&luaObject2, &string2, object2->field_8);
                auto* characters = string2.characters.get();
                if (characters) {
                    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                    characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                }
                exe::LuaObject_Destruct(&luaObject2, characters);
                checked::checkIterator(addressOf(object2) < at<u32>(p, 8));
                object2 = advance(object2, 32);
            }
            value_4 = exe::LuaObject_Destruct(&luaObject3, p);
        }
    }
    return u8(value_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::Shipyard_TickAdvance), "auto_ships", "Shipyard_TickAdvance", enter_846320},
    {EXE_ROW(fn::ships::Shipyard_ReadStockProperties), "auto_ships", "Shipyard_ReadStockProperties", GAME_MEMBER(Shipyard_ReadStockProperties)},
};
const bool installed = install(rows);
}  // namespace
}
