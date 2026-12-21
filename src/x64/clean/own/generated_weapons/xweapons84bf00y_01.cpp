#include "own/planes/airframe.h"
// xweapons84bf00y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons84bf00y_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons84bf00y {
namespace {
// 84BF00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_84BF00(Cpu& c) {
    using namespace plain;
    if (memory<u32>(c.esp + 8) == 0) { c.eax = 0; c.esp += 0x1C; return; }   // guard by hand: a step without a shot (second argument) hits nothing; the exe reads address 0
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::testLines);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xBCu;
    eax = memory<u32>(esp + 0xD0);
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = 0;
    ebp = 0;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edx;
    memory<u8>(esp + 0x14) = u8(u8(ecx));
    memory<u32>(esp + 0x44) = edi;
    memory<u8>(esp + 0x11) = u8(0);
    if (zero) goto at84BF71;
    esi = memory<u32>(eax + 0xCC);
    if (esi == edi) goto at84C063;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0xFu);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hit::testLines + 0x58);
    if (u8(eax) == 0) goto at84C063;
    eax = memory<u32>(esi + 0x9D4);
    ebp = esi;
    memory<u8>(esp + 0x11) = u8(1);
    memory<u32>(esp + 0x44) = eax;
at84BF71:
    esi = memory<u32>(esp + 0xDC);
    fpu.push(memory<float>(esi));
    { const u32 bits = memory<u32>(esi + 8); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x2C) = float(fpu.pop());
    ecx = esp + 0x78;
    fpu.push(memory<float>(esi + 4));
    memory<u32>(esp + 0x34) = x0.u[0];
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xC));
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x10));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hit::reset, game::exe::fn::hit::testLines + 0xAE);  // HitRecord_Reset
    push(c, 0x70u);
    ecx = esp + 0x60;
    push(c, edi);
    push(c, ecx);
    memory<u32>(esp + 0xE0) = edi;
    enter(c, esp, game::exe::fn::other::memset, game::exe::fn::hit::testLines + 0xC2);  // _memset
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    edx = memory<u32>(esp + 0xEC);
    ebx = memory<u32>(esp + 0xF0);
    edi = memory<u32>(esp + 0xF4);
    memory<float>(esp + 0x54) = float(fpu.pop());
    esp += 0xCu;
    fpu.push(memory<float>(esp + 0x54));
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x30));
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x60) = ebx;
    memory<u32>(esp + 0x64) = edi;
    memory<float>(esp + 0x40) = float(fpu.pop());
    memory<u32>(esp + 0x5C) = edx;
    fpu.push(memory<float>(esp + 0x58));
    { const u32 bits = memory<u32>(esp + 0x40); x1 = {}; x1.u[0] = bits; }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x34));
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x20) = x1.u[0];
    memory<u32>(esp + 0x2C) = x0.u[0];
    memory<float>(esp + 0x4C) = float(fpu.pop());
    memory<u32>(esp + 0x30) = x1.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esp + 0x24) = x2.u[0];
    memory<u32>(esp + 0x34) = x2.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::hit::testLines + 0x149);  // Vector3f_Length
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at84C06A;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    goto at84C075;
at84C063:
    ebp = 0;
    goto at84BF71;
at84C06A:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x18) = x0.u[0];
at84C075:
    fpu.push(memory<float>(esp + 0x1C));
    eax = memory<u32>(esp + 0xE0);
    fpu.push(memory<float>(esp + 0x18));
    eax = memory<u32>(eax + 0xCC);
    { const double copy = fpu[0]; fpu.push(copy); }
    push(c, eax);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    ecx = esp + 0x7C;
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x70) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x74) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x78) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hit::setShot, game::exe::fn::hit::testLines + 0x1C8);  // HitRecord_SetShot
    fpu.push(memory<float>(esp + 0x48));
    memory<u32>(esp + 0x18) = 0;
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D0B9C0));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at84C3F7;
    ecx = memory<u32>(esp + 0xE0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x2C);
    memory<u8>(esp + 0x13) = u8(0);
    enter(c, esp, eax, game::exe::fn::hit::testLines + 0x22F);
    if (eax == 0) goto at84C146;
    if (memory<u8>(edi + 0x74) != 0) goto at84C146;
    edx = esi;
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::hit::meetSeaFloor, game::exe::fn::hit::testLines + 0x244);  // Projectile_TraceWaterSurfaceExit
    goto at84C151;
at84C146:
    edx = esi;
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::hit::meetSea, game::exe::fn::hit::testLines + 0x251);  // Projectile_TraceWaterSurfaceEntry
at84C151:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    setLow(eax, memory<u8>(eax + 0xC));
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xF872D4u) == 0) goto at84C184;
    memory<u8>(esp + 0x13) = u8(1);
    memory<u32>(esp + 0x2C) = x0.u[0];
    memory<u32>(esp + 0x30) = x1.u[0];
    memory<u32>(esp + 0x34) = x2.u[0];
at84C184:
    fpu.push(memory<float>(edi + 0xB0));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(edi + 0xAC));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::hit::testLines + 0x2A4);  // Random_UniformFloatRange
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hit::widen, game::exe::fn::hit::testLines + 0x2AF);  // ProjectileTrace_HitLandingTroops
    if (ebx == 0) goto at84C1C3;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0xB0);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::hit::testLines + 0x2BF);
    edi = eax;
    goto at84C1C5;
at84C1C3:
    edi = 0;
at84C1C5:
    enter(c, esp, game::exe::fn::hit::space, game::exe::fn::hit::testLines + 0x2CA);  // SpatialIndex_GetSingleton
    ecx = esp + 0x78;
    push(c, ecx);
    push(c, edi);
    push(c, esi);
    ecx = eax;
    enter(c, esp, game::exe::fn::hit::meetsObject, game::exe::fn::hit::testLines + 0x2D8);  // SpatialIndex_SweepSegments
    esi = memory<u32>(esp + 0x44);
    { const u32 result = u32(esi); zero = result == 0; }
    ecx = memory<u32>(esp + 0x78);
    setLow(ebx, u8(eax));
    if (zero) goto at84C251;
    if (u8(ebx) == 0) goto at84C251;
    if (ecx == 0) goto at84C251;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    enter(c, esp, eax, game::exe::fn::hit::testLines + 0x2F7);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esp + 0x78);
    if (zero) goto at84C213;
    edx = memory<u32>(esp + 0x64);
    if (memory<u32>(edx + 8) != 0x11u) goto at84C213;
    if (memory<u32>(ecx + 0x9D4) != esi) goto at84C213;
    setLow(ebx, 0);
at84C213:
    { x0 = {}; x0.f[0] = game::planes::statusOf(pointer<game::planes::Plane>(ebp)).stateSeconds; }   // +908 lives in the owner
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at84C27A;
    eax = memory<u32>(ebp + 0xBF4);
    if (eax == 0) goto at84C27A;
    if (game::planes::landingOf(pointer<game::planes::Plane>(ebp)).landingTries <= 0) goto at84C27A;                 // the count lives in the owner only (word watch 21/12: the shell was read behind it)
    eax = memory<u32>(eax + 4);
    if (memory<u32>(eax + 0x7C) != ecx) goto at84C27A;
    setLow(ebx, 0);
    game::planes::landingOf(pointer<game::planes::Plane>(ebp)).landingTries = 5;
    goto at84C27A;
at84C251:
    if (ebp == 0) goto at84C27A;
    if (game::planes::landingOf(pointer<game::planes::Plane>(ebp)).landingTries <= 0) goto at84C27A;
    eax = memory<u32>(ebp + 0x72C);
    edx = memory<u32>(eax + 0x38);
    ecx = ebp + 0x72C;
    enter(c, esp, edx, game::exe::fn::hit::testLines + 0x36F);
    if (u8(eax) == 0) goto at84C27A;
    --game::planes::landingOf(pointer<game::planes::Plane>(ebp)).landingTries;
at84C27A:
    eax = memory<u32>(game::exe::var::theGame);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x12) = u8(0);
    edi = 2;
    if (zero) goto at84C2B9;
    if (memory<u32>(eax + 0x1FE4) != edi) goto at84C2B9;
    eax = memory<u32>(esp + 0x5C);
    if (eax == 0) goto at84C2B9;
    ecx = memory<u32>(eax + 0xCC);
    if (ecx == 0) goto at84C2B9;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x2Au);
    enter(c, esp, edx, game::exe::fn::hit::testLines + 0x3B0);
    if (u8(eax) == 0) goto at84C2B9;
    memory<u8>(esp + 0x12) = u8(1);
at84C2B9:
    if (u8(ebx) == 0) goto at84C322;
    if (memory<u8>(esp + 0x12) != 0) goto at84C322;
    setLow(ebx, memory<u8>(esp + 0x14));
    if (u8(ebx) == 0) goto at84C2F7;
    ecx = memory<u32>(esp + 0x78);
    if (ecx == 0) goto at84C2F7;
    eax = memory<u32>(esp + 0xE0);
    eax = memory<u32>(eax + 0xCC);
    edx = esp + 0x24;
    push(c, edx);
    memory<u32>(esp + 0x28) = 1;
    memory<u32>(esp + 0x2C) = eax;
    enter(c, esp, game::exe::fn::hit::tellHit, game::exe::fn::hit::testLines + 0x3F7);  // Projectile_NotifyEntityHitChain
at84C2F7:
    eax = memory<u32>(esp + 0xEC);
    edx = memory<u32>(esp + 0x3C);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x64;
    push(c, ecx);
    ecx = memory<u32>(esp + 0xEC);
    push(c, edx);
    setLow(edx, u8(ebx));
    enter(c, esp, game::exe::fn::hit::shotHits, game::exe::fn::hit::testLines + 0x419);  // Projectile_OnImpact
    memory<u32>(esp + 0x18) = eax;
    goto at84C3F7;
at84C322:
    if (memory<u8>(esp + 0x13) == 0) goto at84C3F7;
    if (memory<u8>(esp + 0x11) == 0) goto at84C352;
    setLow(ebx, 0);
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0x3C) = u8(0);
    if (zero) goto at84C356;
    if (memory<u8>(ebp + 0x60) != u8(ebx)) goto at84C349;
    if (memory<u8>(ebp + 0x5D) == u8(ebx)) goto at84C356;
at84C349:
    ecx = ebp;
    enter(c, esp, game::exe::fn::hit::planeHitsWater, game::exe::fn::hit::testLines + 0x450);  // Plane_BindCrashEffect
    goto at84C356;
at84C352:
    setLow(ebx, memory<u8>(esp + 0x14));
at84C356:
    esi = memory<u32>(esp + 0xE0);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x2C);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hit::testLines + 0x466);
    if (eax != 0) goto at84C3DA;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x30);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hit::testLines + 0x473);
    if (u8(eax) == 0) goto at84C3DA;
    { const u8 left = memory<u8>(esp + 0x12), right = 0, result = u8(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x80) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x84) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x88) = x0.u[0];
    if (!zero) goto at84C3F7;
    if (memory<u8>(esp + 0x11) == 0) goto at84C3B8;
    memory<u32>(esp + 0x18) = edi;
    goto at84C3F7;
at84C3B8:
    eax = memory<u32>(esp + 0xEC);
    edx = memory<u32>(esp + 0x3C);
    push(c, eax);
    push(c, edi);
    ecx = esp + 0x64;
    push(c, ecx);
    push(c, edx);
    setLow(edx, u8(ebx));
    ecx = esi;
    enter(c, esp, game::exe::fn::hit::shotHits, game::exe::fn::hit::testLines + 0x4D4);  // Projectile_OnImpact
    memory<u32>(esp + 0x18) = eax;
    goto at84C3F7;
at84C3DA:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x2C);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hit::testLines + 0x4E3);
    { const u32 result = u32(eax); zero = result == 0; }
    eax = memory<u32>(esi);
    push(c, 1);
    ecx = esi;
    if (zero) goto at84C3F2;
    edx = memory<u32>(eax + 0x24);
    goto at84C3F5;
at84C3F2:
    edx = memory<u32>(eax + 0x28);
at84C3F5:
    enter(c, esp, edx, game::exe::fn::hit::testLines + 0x4F7);
at84C3F7:
    ecx = esp + 0x78;
    memory<u32>(esp + 0xD4) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::hit::letGo, game::exe::fn::hit::testLines + 0x50B);  // HitRecord_Destroy
    ecx = memory<u32>(esp + 0xCC);
    eax = memory<u32>(esp + 0x18);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0xC8u;
    c.esp = esp + 0x1C; return;
}

// 872790
// to polish: block left with break
void RegisteredType4Effect_Update_Provisional(RegisteredType4Effect* self, float x1, u32) {
    auto* owner = self->owner.get();
    auto* definition = self->definition.get();
    const s32 waiting = self->waiting;
    self->time += x1;
    Vec3 place{};
    place.x = owner->field_68;
    place.y = owner->field_6C;
    place.z = owner->field_70;
    const float x_54 = owner->field_54;
    if (waiting != 0 && self->running != 0) {
        do {
            if (x_54 > definition->field_7C) {
                if (x_54 > 0.1f) {
                    if (definition->field_20 != 0) {
                        if (0.0f > self->startTime) self->startTime = 0.0f;
                        self->startTime = x1 + self->startTime;
                        break;
                    }
                }
                else if (definition->field_24 != 0) {
                    if (self->startTime > 0.0f) self->startTime = 0.0f;
                    self->startTime -= x1;
                    break;
                }
            }
            self->startTime = 0.0f;
        } while (false);
        const float startTime = self->startTime;
        if (std::fabs(startTime) > definition->field_78) {
            const bool yes = startTime > 0.0f;
            self->forwards = yes;
            self->waiting = 0;
            call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_F87684});
            ++g_F8769C;
            auto* allocateStaticRawSlot = exe::NativeTracerPool_AllocateStaticRawSlot();
            RegisteredType4Tracer* construct{};
            if (!allocateStaticRawSlot) {
                construct = nullptr;
            }
            else {
                auto* object_15 = g_E188A8.get();
                const s32 value_A8 = object_15->field_19F0->field_A8;
                const s32 value_98 = definition->field_98;
                construct = exe::NativeTracer_Construct(allocateStaticRawSlot, value_A8, object_15->field_19EC, value_98, definition->field_9C, definition->field_A4);
            }
            self->trail.address = addressOf(construct);
            --g_F8769C;
            call(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_F87684});
            const float x = definition->field_B8 / (1.0f / self->owner->field_50) + 0.5f;
            exe::RegisteredType4Tracer_SetReciprocal(self->trail, x);
            exe::RegisteredType4Tracer_SetLocalSpace(self->trail, definition->field_A0);
            exe::RegisteredType4Tracer_SetTextureRate(self->trail, definition->field_44);
            exe::RegisteredType4Tracer_SetAlphaScale(self->trail, definition->field_58);
            exe::RegisteredType4Tracer_SetWidthScale(self->trail, definition->field_5C);
            exe::RegisteredType4Tracer_SetWidthScaler(self->trail, definition->field_AC);
            exe::RegisteredType4Tracer_SetWidthOffset(self->trail, definition->field_A8);
            exe::RegisteredType4Tracer_SetBoneLength(self->trail, definition->field_B0);
            exe::RegisteredType4Tracer_SetHeightScale(self->trail, definition->field_60);
            exe::RegisteredType4Tracer_SetFadeIn(self->trail, definition->field_74);
            auto* child_8C = definition->field_8C.get();
            const float result = callVirtualFloat(child_8C, 2, {1.0f});
            const float result2 = callVirtualFloat(child_8C, 2, {0});
            exe::RegisteredType4Tracer_SetWidthEndpoints(self->trail, result2, result);
        }
    }
    if (self->waiting != 0) return;
    auto* owner2 = self->owner.get();
    float x2 = owner2->field_50 * x_54;
    if (x2 > 1.0f) x2 = 1.0f;
    if (self->trail) {
        auto* transform_110 = owner2->transform_110.get();
        const s32 value_58 = owner2->field_58;
        if (!(transform_110->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_110);
        struct { Object_18 part; u8 rest[12]; } local_{};
        Object_18& local = local_.part;
        std::memcpy(&local, &transform_110->world, 64u);
        auto* transform_1102 = self->owner->transform_110.get();
        if (!(transform_1102->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_1102);
        u32 local2[16]{};
        std::memcpy(local2, &transform_1102->world, 64u);
        exe::SkinedWaterTracer_Update(self->trail, local2, self->time, &local.field_30, &place, x2, value_58);
    }
    if (self->running == 1) {
        if (definition->field_84 > x_54) {
            self->stopTime += x1;
        }
        else {
            self->stopTime = 0.0f;
        }
        if (self->stopTime > definition->field_80) {
            self->running = 0;
            callVirtual(self, 12 /* Provisional */);
        }
        else if (x_54 > 0.1f && self->forwards == 0) {
            self->running = 0;
            callVirtual(self, 12 /* Provisional */);
        }
    }
    auto* trail = self->trail.get();
    if (trail && exe::SkinedWaterTracer_IsComplete(trail)) {
        self->idle = 0.0f;
        return;
    }
    self->idle += x1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hit::testLines), "auto_weapons", "Projectile_TraceSegmentAndImpact", enter_84BF00},
    {EXE_ROW(fn::fx::foamUpdate), "auto_weapons", "RegisteredType4Effect_Update_Provisional", GAME_MEMBER(RegisteredType4Effect_Update_Provisional)},
};
const bool installed = install(rows);
}  // namespace
}
