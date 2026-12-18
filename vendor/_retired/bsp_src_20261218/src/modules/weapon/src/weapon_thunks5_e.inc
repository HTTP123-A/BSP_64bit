// weapon_thunks5_e.inc - luot 5 nhom e: thunk x86 fn 204..216 (include trong weapon_game32.cpp). CHUA THU TRONG GAME.
extern "C" void __fastcall weapon32_rocket_goaway_enter_7b5f10(u32 s, u32) { CNT(204); Game32Env e; w5e::rocket_goaway_enter_7b5f10(e, s); }
extern "C" void __fastcall weapon32_rocket_attack_run_tick_7b4f60(u32 s, u32, u32 dt) { CNT(205); Game32Env e; w5e::rocket_attack_run_tick_7b4f60(e, s, F(dt)); }
extern "C" void __fastcall weapon32_rocket_go_towards_tick_7b4980(u32 s, u32, u32 dt) { CNT(206); Game32Env e; w5e::rocket_go_towards_tick_7b4980(e, s, F(dt)); }
extern "C" void __fastcall weapon32_rocket_goaway_tick_7b6240(u32 s, u32, u32 dt) { CNT(207); Game32Env e; w5e::rocket_goaway_tick_7b6240(e, s, F(dt)); }
static const u32 tick208_521ea0 = ::game::exe::fn::crew::orderedTarget;
static const u32 tick208_803510 = ::game::exe::fn::entity::areHostile;
static const u32 tick208_8fbce0 = ::game::exe::fn::crew::rest;
static const u32 tick208_8fc219 = ::game::exe::fn::other::fn_8FC219;
static const u32 tick208_8fc38a = ::game::exe::fn::other::fn_8FC38A;
static const u32 tick208_8fc3eb = ::game::exe::fn::other::fn_8FC3EB;
static const u32 tick208_927f10 = ::game::exe::fn::entity::isComputerPlayer;
static u32 __fastcall tick208_argument(u32 bot, u32* target) {
    guns::PcScope precision(guns::pc_bits_now() ? guns::PC53 : guns::PC24);
    Game32Env e;
    if (guns::pc_mode() == guns::PC53)
        return w5e::depth_charge_argument<double>(e, bot, *target);
    return w5e::depth_charge_argument<float>(e, bot, *target);
}
static __declspec(naked) void __fastcall old_weapon32_gunbot_depth_charge_tick_8fc080(u32, u32, float) {
    __asm {
        cmp weapon32_lift_checks, 0
        je plain_count
        lock inc dword ptr [weapon32_calls_hi3 + 64]
        jmp counted
    plain_count:
        inc dword ptr [weapon32_calls_hi3 + 64]
    counted:
        sub esp, 0x48
        push ebx
        push esi
        mov esi, ecx
        lea ecx, [esi + 0x38]
        call dword ptr [tick208_521ea0]
        test eax, eax
        mov ecx, dword ptr [esi + 0x50]
        je tick_8fc0c9
        xor bl, bl
        cmp byte ptr [eax + 0x5d], bl
        jne tick_8fc0be
        test ecx, ecx
        je tick_8fc0be
        mov edx, dword ptr [ecx + 0x3c]
        test edx, edx
        je tick_8fc0be
        cmp byte ptr [edx + 0x5d], bl
        jne tick_8fc0be
        mov eax, dword ptr [eax + 0x54]
        mov ecx, dword ptr [ecx + 0x54]
        mov edx, eax
        call dword ptr [tick208_803510]
        test eax, eax
        jne tick_8fc0c0
    tick_8fc0be:
        mov bl, 1
    tick_8fc0c0:
        test bl, bl
        sete al
        test al, al
        jne tick_8fc0d4
    tick_8fc0c9:
        mov eax, dword ptr [esi]
        mov edx, dword ptr [eax + 0x38]
        push 0
        mov ecx, esi
        call edx
    tick_8fc0d4:
        mov eax, dword ptr [esi + 0x58]
        fld dword ptr [esp + 0x54]
        push eax
        push ecx
        mov ecx, esi
        fstp dword ptr [esp]
        call dword ptr [tick208_8fbce0]
        movss xmm0, dword ptr [esi + 0x60]
        comiss xmm0, dword ptr ds:[0xd7a218]
        movss dword ptr [esp + 0xc], xmm0
        jbe tick_8fc234
        fld dword ptr [esp + 0xc]
        mov byte ptr [esp + 0xb], 1
        fsub dword ptr [esp + 0x54]
        fstp dword ptr [esi + 0x60]
    tick_8fc10f:
        mov ecx, dword ptr [esi + 0x50]
        mov eax, dword ptr [ecx + 0x1ac]
        cmp eax, 8
        je tick_8fc12b
        push eax
        call dword ptr [tick208_927f10]
        test al, al
        je tick_8fc3eb
    tick_8fc12b:
        cmp dword ptr [esi + 0x58], 0
        je tick_8fc3eb
        mov edx, dword ptr [esi]
        mov eax, dword ptr [edx + 0x44]
        mov ecx, esi
        call eax
        test eax, eax
        je tick_8fc3eb
        fld dword ptr [esi + 0x5c]
        fsub dword ptr [esp + 0x54]
        fstp dword ptr [esp + 0xc]
        fld dword ptr [esp + 0xc]
        fst dword ptr [esi + 0x5c]
        fldz 
        fxch st(1)
        _emit 0xDF
        _emit 0xF1
        fstp st(0)
        ja tick_8fc3eb
        push edi
        mov ecx, esi
        lea edx, [esp + 0x10]
        call tick208_argument
        cmp al, 0xff
        je tail_call
        mov edi, [esp + 0x10]
        mov [esp + 0x10], eax
        mov bl, al
        jmp dword ptr [tick208_8fc38a]
    tail_call:
        jmp dword ptr [tick208_8fc219]
    tick_8fc234:
        mov byte ptr [esp + 0xb], 0
        jmp tick_8fc10f
    tick_8fc3eb:
        jmp dword ptr [tick208_8fc3eb]
    }
}
extern "C" void __fastcall weapon32_gunbot_depth_charge_tick_8fc080(u32 s, u32, u32 dt) { const Weapon64Hooks* const h = weapon64_weapon_hooks; if (h && h->depthCharge) h->depthCharge(s, F(dt), &old_weapon32_gunbot_depth_charge_tick_8fc080); else old_weapon32_gunbot_depth_charge_tick_8fc080(s, 0, F(dt)); }
extern "C" u32 __fastcall weapon32_gunbot_turning_ship_lead_902290(u32 p, u32 tgt, u32 spd, u32 sv, u32 out, u32 m, u32 dist) { CNT(209); Game32Env e; return w5e::gunbot_turning_ship_lead_902290(e, p, tgt, spd, sv, out, m, dist); }
static void __fastcall old_weapon32_gunbot_turret_aim_fire_tick_8ffa20(u32 s, u32, float dt) { CNT(210); Game32Env e; w5e::gunbot_turret_aim_fire_tick_8ffa20(e, s, dt); }
extern "C" void __fastcall weapon32_gunbot_turret_aim_fire_tick_8ffa20(u32 s, u32, u32 dt) { const Weapon64Hooks* const h = weapon64_weapon_hooks; if (h && h->spot) h->spot(s, F(dt), &old_weapon32_gunbot_turret_aim_fire_tick_8ffa20); else old_weapon32_gunbot_turret_aim_fire_tick_8ffa20(s, 0, F(dt)); }
extern "C" void __fastcall weapon32_gunbot_read_props_turret_8feac0(u32 s, u32, u32 v) { CNT(211); Game32Env e; w5e::gunbot_read_props_turret_8feac0(e, s, v); }
extern "C" void __fastcall weapon32_gunbot_write_props_turret_8fecf0(u32 s, u32, u32 v) { CNT(212); Game32Env e; w5e::gunbot_write_props_turret_8fecf0(e, s, v); }
static const u32 tick213_child_521ea0 = ::game::exe::fn::crew::orderedTarget;
static const u32 tick213_child_803510 = ::game::exe::fn::entity::areHostile;
static const u32 tick213_child_8fbce0 = ::game::exe::fn::crew::rest;
static const u32 tick213_child_927f10 = ::game::exe::fn::entity::isComputerPlayer;
static u32 __fastcall tick213_argument(u32 bot, u32 dt) {
    guns::PcScope precision(guns::pc_bits_now() ? guns::PC53 : guns::PC24);
    Game32Env e;
    if (guns::pc_mode() == guns::PC53)
        return w5e::gunbot_ballistic_argument<double>(e, bot, F(dt));
    return w5e::gunbot_ballistic_argument<float>(e, bot, F(dt));
}
static __declspec(naked) void __fastcall old_weapon32_gunbot_ballistic_aim_fire_tick_9030c0(u32, u32, float) {
    __asm {
        cmp weapon32_lift_checks, 0
        je plain_count
        lock inc dword ptr [weapon32_calls_hi3 + 84]
        jmp counted
    plain_count:
        inc dword ptr [weapon32_calls_hi3 + 84]
    counted:
        sub esp, 0x20
        push ebx
        push esi
        mov esi, ecx
        lea ecx, [esi + 0x38]
        call dword ptr [tick213_child_521ea0]
        test eax, eax
        mov ecx, dword ptr [esi + 0x50]
        je tick_903109
        xor bl, bl
        cmp byte ptr [eax + 0x5d], bl
        jne tick_9030fe
        test ecx, ecx
        je tick_9030fe
        mov edx, dword ptr [ecx + 0x3c]
        test edx, edx
        je tick_9030fe
        cmp byte ptr [edx + 0x5d], bl
        jne tick_9030fe
        mov eax, dword ptr [eax + 0x54]
        mov ecx, dword ptr [ecx + 0x54]
        mov edx, eax
        call dword ptr [tick213_child_803510]
        test eax, eax
        jne tick_903100
    tick_9030fe:
        mov bl, 1
    tick_903100:
        test bl, bl
        sete al
        test al, al
        jne tick_903114
    tick_903109:
        mov eax, dword ptr [esi]
        mov edx, dword ptr [eax + 0x38]
        push 0
        mov ecx, esi
        call edx
    tick_903114:
        mov eax, dword ptr [esi + 0x68]
        fld dword ptr [esp + 0x2c]
        push eax
        push ecx
        mov ecx, esi
        fstp dword ptr [esp]
        call dword ptr [tick213_child_8fbce0]
        mov ecx, dword ptr [esi + 0x50]
        mov eax, dword ptr [ecx + 0x1ac]
        cmp eax, 8
        je tick_903143
        push eax
        call dword ptr [tick213_child_927f10]
        test al, al
        je tick_903416
    tick_903143:
        cmp dword ptr [esi + 0x68], 0
        je tick_903416
        mov edx, dword ptr [esi]
        mov eax, dword ptr [edx + 0x44]
        mov ecx, esi
        call eax
        test eax, eax
        je tick_903416
        mov edx, [esp + 0x2c]
        mov ecx, esi
        call tick213_argument
        mov ecx, [esi + 0x68]
        mov edx, [ecx]
        pop esi
        pop ebx
        add esp, 0x20
        mov [esp + 4], eax
        mov edx, [edx + 0x1e8]
        jmp edx
    tick_903416:
        pop esi
        pop ebx
        add esp, 0x20
        ret 4
    }
}
extern "C" void __fastcall weapon32_gunbot_ballistic_aim_fire_tick_9030c0(u32 s, u32, u32 dt) { const Weapon64Hooks* const h = weapon64_weapon_hooks; if (h && h->naval) h->naval(s, F(dt), &old_weapon32_gunbot_ballistic_aim_fire_tick_9030c0); else old_weapon32_gunbot_ballistic_aim_fire_tick_9030c0(s, 0, F(dt)); }
extern "C" void __fastcall weapon32_bottask_gun_set_aim_sticks_9f9fc0(u32 s, u32, u32 st, u32 dt) { CNT(214); Game32Env e; w5e::bottask_gun_set_aim_sticks_9f9fc0(e, s, st, F(dt)); }
extern "C" void __fastcall weapon32_bottask_gun_tick_9fc7c0(u32 s, u32, u32 dt) { CNT(215); Game32Env e; w5e::bottask_gun_tick_9fc7c0(e, s, F(dt)); }
extern "C" void __fastcall weapon32_wd_autotarget_tick_9f5da0(u32 s, u32, u32 dt) { CNT(216); Game32Env e; w5e::wd_autotarget_tick_9f5da0(e, s, F(dt)); }
